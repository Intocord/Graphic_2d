/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "common/rs_ImageDetailEnhancer_thread.h"
#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"
#include "rs_trace.h"
#include <thread>
#include "render/rs_pixel_map_util.h"
#include "platform/ohos/backend/rs_vulkan_context.h"
#ifdef RES_BASE_SCHED_ENABLE
#include "qos.h"
#endif

namespace OHOS::Rosen {
RSImageDetailEnhancerThread& RSImageDetailEnhancerThread::Instance()
{
    static RSImageDetailEnhancerThread instance;
    return instance;
}

RSImageDetailEnhancerThread::RSImageDetailEnhancerThread()
{
    runner_ = AppExecFwk::EventRunner::Create("RSImageDetailEnhancerThread");
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
#ifdef RES_BASE_SCHED_ENABLE
    PostTask([this]() {
        auto ret = OHOS::QOS::SetThreadQos(OHOS::QOS::QosLevel::QOS_USER_INTERACTIVE);
        RS_LOGI("RSImageDetailEnhancerThread: SetThreadQos retcode = %{public}d", ret);
    });
#endif
}

void RSImageDetailEnhancerThread::PostTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

int RSImageDetailEnhancerThread::RegisterCallback(const std::shared_ptr<DetailEnhancerCallback>& callback)
{
    if (callback != nullptr) {
        std::lock_guard<std::mutex> lock(lock_);
        callback_ = callback;
        if (callback_ != nullptr) {
            return 1;
        }
    }
    return 0;
}

void RSImageDetailEnhancerThread::MarkDirty(uint64_t nodeId)
{
    if (callback != nullptr) {
        std::lock_guard<std::mutex> lock(lock_);
        callback_->MarkNodeImageDirty(nodeId);
    } else {
        RS_LOGE("DetailEnhancerCallbackTest-RSImageDetailEnhancerThread::callback_ == nullptr, MarkNodeDirty failed");
    }
}

bool RSImageDetailEnhancerThread::IsSizeSupport(int srcWidth, int SrcHeight, int dstWidth, int dstHeight)
{
    if (srcWidth != dstWidth && SrcHeight != dstHeight &&
        dstWidth > 350 && dstHeight > 350 && dstWidth < 3000 && dstHeight < 3000) {
        float scaleX = (float) (dstWidth * 1.0 / srcWidth * 1.0);
        float scaleY = (float) (dstHeight * 1.0 / SrcHeight * 1.0);
        if ((scaleX > 1.09 && scaleY > 1.09) || (scaleX < 0.89 && scaleY < 0.89)) {
            return true;
        }
        return false;
    }
}

void RSImageDetailEnhancerThread::ScaleImageAsync(std::shared_ptr<Media::PixelMap> pixelMap, Drawing::Rect dst, uint64_t nodeId,
    uint64_t imageId, std::shared_ptr<Drawing::Image> image)
{
    int srcWidth = image->GetWidth();
    int srcHeight = image->GetHeight();
    int dstWidth = int(dst.GetWidth());
    int dstHeight = int(dst.GetHeight());
    if (GetProcessStatus(imageId) && GetProcessReady(imageId) && IsSizeSupport(srcWidth, srcHeight, dstWidth, dstHeight)) {
        std::shared_ptr<Drawing::Image> dstImage = GetOutImage(imageId);
        if (dstImage != nullptr) {
            int dstImageWidth = dstImage->GetWidth();
            int dstImageHeight = dstImage->GetHeight();
            if (dstImageWidth != dstWidth && dstImageHeight != dstHeight && abs(dstImageWidth - dstWidth) > 2 &&
                abs(dstImageHeight - dstHeight) > 2) {
                SetProcessStatus(imageId, false);
            }
        }
    }

    if (!pixelMap->IsEditable() && !pixelMap->IsHdr() &&
        IsSizeSupport(srcWidth, srcHeight, dstWidth, dstHeight) &&
        !GetProcessStatus(imageId)) {
        void* srcpixelmapPixels = pixelMap->GetWritablePixels();
        SetProcessStatus(imageId, true);
        auto asyncEnhancerTask = [this, nodeId, imageId, srcWidth, srcHeight, dstWidth, dstHeight, image, pixelMap] () {
            auto colorspaceForRenderTarget = Drawing::ColorSpace::CreateRGB(Drawing::CMSTransferFuncType::DOT2, Drawing::CMSMatrixType::DCIP3);
            Drawing::ImageInfo imageInfoForRenderTarget(dstWidth, dstHeight, Drawing::ColorType::COLORTYPE_RGBA_8888, Drawing::AlphaType::ALPHATYPE_OPAQUE,
                colorspaceForRenderTarget);
            auto context = RsVulkanContext::GetSingleton().GetDrawingContext();
            auto new_surface = Drawing::Surface::MakeRenderTarget(context.get(), false, imageInfoForRenderTarget);
            auto new_canvas = new_surface->GetCanvas();
            auto src = Drawing::Rect(0, 0, srcWidth, srcHeight);
            auto dst = Drawing::Rect(0, 0, dstWidth, dstHeight);
            Drawing::Brush brush;
            Drawing::HDSampleInfo info;
            if (srcWidth > dstWidth && srcHeight > dstHeight) {
                info.type = Drawing::HDSampleType::SLR;
                info.alpha = 0.5;
                info.isUniformScale = false;
            } else if (srcWidth < dstWidth && srcHeight < dstHeight) {
                info.type = Drawing::HDSampleType::ESR;
            }
            auto imageFilter = Drawing::ImageFilter::CreateSampleImageFilter(image, src, dst, info);
            auto filter = Drawing::Filter();
            filter.SetImageFilter(imageFilter);
            brush.SetFilter(filter);
            new_canvas->AttachBrush(brush);
            auto samplint = Drawing::SamplingOptions(Drawing::FimageIditlerMode::LINEAR, Draing::MipmapMode::NONE);
            new_canvas->DrawImageRect(*image, src, dst, sampling);
            new_surface->FlushAndSubmit(true);
            new_canvas->DetachBrush();
            auto snapShotImage = new_surface->GetImageSnapshot();
            if (snapShotImage != nullptr) {
                ReleaseOutImage(imageId);
                SetProcessStatus(imageId, true);
                SetOutImage(imageId, snapShotImage);
                MarkDirty(nodeId);
            }
        };
        RSImageDetailEnhancerThread::Instance().PostTask(asyncEnhancerTask);
    }
}

void RSImageDetailEnhancerThread::SetOutImage(uint64_t imageId, std::shared_ptr<Drawing::Image> iamge)
{
    std::lock_guard<std::mutex> outImageMapMutex(outImageMapMutex_);
    outImageMap_[imageId] = image;
}

std::shared_ptr<Drawing::Image> RSImageDetailEnhancerThread::GetOutImage(uint64_t imageId)
{
    std::lock_guard<std::mutex> outImageMapMutex(outImageMapMutex_);
    auto it = outImageMap_.find(imageId);
    return it != outImageMap_.end() ? it->second : nullptr;
}

void RSImageDetailEnhancerThread::ReleaseOutImage(uint64_t imageId)
{
    std::lock_guard<std::mutex> outImageMapMutex(outImageMapMutex_);
    outImageMap_.erase(imageId);
    SetProcessStatus(imageId, false);
}

void RSImageDetailEnhancerThread::SetProcessStatus(uint64_t imageId, bool flag)
{
    processStatusMap_[imageId] = flag;
}

bool RSImageDetailEnhancerThread::GetProcessStatus(uint64_t ImageId)
{
    auto it = processStatusMap_.find(ImageId);
    return it != processStatusMap_.end() ? it->second : false;
}

void RSImageDetailEnhancerThread::SetProcessReady(uint64_t imageId, bool flag)
{
    processReadyMap_[imageId] = flag;
}

bool RSImageDetailEnhancerThread:: GetProcessReady(uint64_t imageId)
{
    auto it = processReadyMap_.find(imageId);
    return it != processReadyMap_.end() ? it->second : false;
}
}