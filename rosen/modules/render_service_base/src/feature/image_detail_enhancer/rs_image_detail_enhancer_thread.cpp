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

#include <linux/dma-buf.h>
#include <sys/ioctl.h>
#include <thread>

#include "feature/image_detail_enhancer/rs_image_detail_enhancer_thread.h"
#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"
#include "platform/ohos/backend/native_buffer_utils.h"
#include "platform/ohos/backend/rs_vulkan_context.h"
#include "render/rs_pixel_map_util.h"
#include "rs_trace.h"

#ifdef RES_BASE_SCHED_ENABLE
#include "qos.h"
#endif

namespace OHOS {
namespace Rosen {
const int IMAGE_MAX_SIZE = 3000;
const int IMAGE_MIN_SIZE = 500;
const float IMAGE_MIN_SCALE_RATIO = 0.89;
const float IMAGE_MAX_SCALE_RATIO = 1.09;
const int IMAGE_DIFF_VALUE = 2;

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

bool RSImageDetailEnhancerThread::RegisterCallback(std::function<void(uint64_t)>& callback)
{
    if (callback != nullptr) {
        std::lock_guard<std::mutex> lock(lock_);
        callback_ = callback;
        return true;
    }
    return false;
}

void RSImageDetailEnhancerThread::MarkDirty(uint64_t nodeId)
{
    if (callback != nullptr) {
        std::lock_guard<std::mutex> lock(lock_);
        callback_(nodeId);
    } else {
        RS_LOGE("RSImageDetailEnhancerThread, MarkDirty failed");
    }
}

bool RSImageDetailEnhancerThread::IsSizeSupport(int srcWidth, int SrcHeight, int dstWidth, int dstHeight)
{
    if (srcWidth > 0 && SrcHeight > 0 && srcWidth != dstWidth && SrcHeight != dstHeight &&
        dstWidth > IMAGE_MIN_SIZE && dstHeight > IMAGE_MIN_SIZE && dstWidth < IMAGE_MAX_SIZE && dstHeight < IMAGE_MAX_SIZE) {
        float scaleX = (float) (dstWidth * 1.0 / srcWidth * 1.0);
        float scaleY = (float) (dstHeight * 1.0 / SrcHeight * 1.0);
        if ((scaleX > IMAGE_MAX_SCALE_RATIO && scaleY > IMAGE_MAX_SCALE_RATIO) ||
            (scaleX < IMAGE_MIN_SCALE_RATIO && scaleY < IMAGE_MIN_SCALE_RATIO)) {
            return true;
        }
    }
    return false;
}

bool RSImageDetailEnhancerThread::IsTypeSupport(const std::shared_ptr<Media::PixelMap>& pixelMap)
{
    if (pixelMap != nullptr && !pixelMap->IsEditable() && !pixelMap->IsHdr() &&
        pixelMap->GetAllocatorType() == Meida::AllocatorType::DMA_ALLOC) {
        return true;
    }
    return false;
}

std::shared_ptr<Drawing::Image> RSImageDetailEnhancerThread::ScaleByAAE(sptr<SurfaceBuffer>& dstSurfaceBuffer,
    const std::shared_ptr<Media::PixelMap>& pixelMap, std::shared_ptr<Drawing::Canvas>& new_canvas)
{
    Drawing::ScaleImageResult ret = Drawing::ScaleImageResult::SCALE_ERROR_UNSUPPORTED;
    if (pixelMap == nullptr) {
        return nullptr;
    }
    sptr<SurfaceBuffer> srcSurfaceBuffer = reinterpret_cast<SurfaceBuffer*>(pixelMap->GetFd());
    std::shared_ptr<Drawing::Image> srcImage = MakeImageFromSurfaceBuffer(new_canvas, srcSurfaceBuffer);
    std::shared_ptr<Drawing::Image> dstImage = MakeImageFromSurfaceBuffer(new_canvas, dstSurfaceBuffer);
    if (srcImage != nullptr && dstImage != nullptr && srcSurfaceBuffer != nullptr && dstSurfaceBuffer != nullptr) {
        Drawing::RectI srcRect = Drawing::RectI(0, 0, srcSurfaceBuffer->GetWidth(), srcSurfaceBuffer->GetHeight());
        Drawing::RectI dstRect = Drawing::RectI(0, 0, dstSurfaceBuffer->GetWidth(), dstSurfaceBuffer->GetHeight());
        Drawing::ScalingOption option = {srcRect, dstRect, Drawing::ScalingType::OPTION_AAE_ARSR};
        ret = Drawing::Image::ScaleImage(srcImage, dstImage, option);
        if (ret == Drawing::ScaleImageResult::SCALE_RESULT_SUCCESS) {
            return dstImage;
        } else {
            RS_LOGE("RSImageDetailEnhancerThread, ImageAsyncScaling Scaling Image with AAE failed");
        }
    }
    return nullptr;
}

std::shared_ptr<Drawing::Image> RSImageDetailEnhancerThread::ScaleByHDSampler(int srcWidth, int srcHeight,
    int dstWidth, int dstHeight, std::shared_ptr<Drawing::Surface>& new_surface, std::shared_ptr<Drawing::Canvas>& new_canvas,
    std::shared_ptr<Drawing::Image>& srcImage)
{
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
    auto imageFilter = Drawing::ImageFilter::CreateHDSampleImageFilter(srcImage, src, dst, info);
    auto filter = Drawing::Filter();
    filter.SetImageFilter(imageFilter);
    brush.SetFilter(filter);
    new_canvas->AttachBrush(brush);
    auto sampling = Drawing::SamplingOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);
    new_canvas->DrawImageRect(*srcImage, src, dst, sampling);
    new_surface->FlushAndSubmit(true);
    new_canvas->DetachBrush();
    return new_surface->GetImageSnapshot();
}

void RSImageDetailEnhancerThread::ResetStatus(int srcWidth, int srcHeight,
    int dstWidth, int dstHeight, uint64_t imageId)
{
    if (GetProcessStatus(imageId) && GetProcessReady(imageId) &&
        IsSizeSupport(srcWidth, srcHeight, dstWidth, dstHeight)) {
        std::shared_ptr<Drawing::Image> dstImage = GetOutImage(imageId);
        if (dstImage != nullptr) {
            int dstImageWidth = dstImage->GetWidth();
            int dstImageHeight = dstImage->GetHeight();
            if (dstImageWidth != dstWidth && dstImageHeight != dstHeight &&
                abs(dstImageWidth- dstWidth) > IMAGE_DIFF_VALUE &&
                abs(dstImageHeight - dstHeight) > IMAGE_DIFF_VALUE) {
                SetProcessStatus(imageId, false);
                SetProcessReady(imageId, false);
            }
        }

    }
}

std::shared_ptr<Drawing::Surface> RSImageDetailEnhancerThread::InitSurface(int dstWidth, int dstHeight,
    sptr<SurfaceBuffer>& dstSurfaceBuffer, const std::shared_ptr<Drawing::Image>& image)
{
    auto colorSpace = image->GetColorSpace();
    Drawing::ImageInfo imageInfoForRenderTarget(dstWidth, dstHeight, Drawing::ColorType::COLORTYPE_RGBA_8888,
        Drawing::AlphaType::ALPHATYPE_OPAQUE, colorSpace);
    auto context = RsVulkanContext::GetSingleton().GetDrawingContext();
    std::unique_ptr<NativeBufferUtils::NativeSurfaceInfo> nativeSurfaceInfo =
        std::make_unique<NativeBufferUtils::NativeSurfaceInfo>();
    OHNativeWindowBuffer* nativeWindowBuffer = CreaetNativeWindowBufferFromSurfaceBuffer(&dstSurfaceBuffer);
    nativeSurfaceInfo->nativeWindowBuffer = nativeWindowBuffer;
    std::shared_ptr<Drawing::Surface> new_surface = NativeBufferUtils::CreateFromNativeWindowBuffer(context.get(),
        imageInfoForRenderTarget, *nativeSurfaceInfo);
    DestroyNativeWindowBuffer(nativeWindowBuffer);
    return new_surface;
}

void RSImageDetailEnhancerThread::ImageAsyncScaling(const std::shared_ptr<Media::PixelMap>& pixelMap,
    Drawing::Rect dst, uint64_t nodeId, uint64_t imageId, const std::shared_ptr<Drawing::Image>& image);
{
    if (image == nullptr) {
        return;
    }
    int srcWidth = image->GetWidth();
    int srcHeight = image->GetHeight();
    int dstWidth = int(dst.GetWidth());
    int dstHeight = int(dst.GetHeight());
    ResetStatus(srcWidth, srcHeight, dstWidth, dstHeight, imageId);
    if (IsSizeSupport(pixelMap) && IsSizeSupport(srcWidth, srcHeight, dstWidth, dstHeight) &&
        !GetProcessStatus(imageId)) {
        SetProcessStatus(imageId, true);
        auto asyncEnhancerTask = [this, nodeId, imageId, srcWidth, srcHeight, dstWidth, dstHeight, image, pixelMap] () {
            sptr<SurfaceBuffer> dstSurfaceBuffer = CreateSurfaceBuffer(dstWidth, dstHeight);
            if (dstSurfaceBuffer == nullptr) {
                RS_LOGE("RSImageDetailEnhancerThread ImageAsyncScaling create dstSurfaceBuffer failed");
                return;
            }
            if (SetMemoryName(dstSurfaceBuffer) != 0) {
                return;
            }
            std::shared_ptr<Drawing::Surface> new_surface = InitSurface(dstWidth, dstHeight, dstSurfaceBuffer, image);
            if (new_surface == nullptr) {
                RS_LOGE("RSImageDetailEnhancerThread ImageAsyncScaling create new_surface failed");
                return;
            }
            auto new_canvas = new_surface->GetCanvas();
            if (new_canvas == nullptr) {
                RS_LOGE("RSImageDetailEnhancerThread ImageAsyncScaling create new_canvas failed");
                return;
            }
            std::shared_ptr<Drawing::Image> dstImage = nullptr;
            if (srcWidth < dstWidth && srcHeight < dstHeight) {
                dstImage = ScaleByAAE(dstSurfaceBuffer, pixelMap, new_canvas);
            }
            if (dstImage == nullptr) {
                dstImage = ScaleByHDSampler(srcWidth, srcHeight, dstWidth, dstHeight, new_surface, new_canvas, image);
            }
            if (dstImage != nullptr) {
                SetProcessStatus(imageId, true);
                SetProcessReady(imageId, true);
                SetOutImage(imageId, dstImage);
                MarkDirty(nodeId);
            }
        };
        RSImageDetailEnhancerThread::Instance().PostTask(asyncEnhancerTask);
    }
}

int RSImageDetailEnhancerThread::SetMemoryName(sptr<SurfaceBuffer>& buffer)
{
#if !define(_WIN32) && !define(_APPLE) && !defined(IOS_PLATFORM) && !defined(ANDROID_PLATFORM)
    std::string MemoryName = "hape_memory_asyncscaling";
    int fd = buffer->GetFileDescriptor();
    if (fd < 0) {
        return -1;
    }
    int ret = TEMP_FAILURE_RETRY(ioctl(fd, DMA_BUF_SET_NAME_A, MemoryName.c_str()));
    if (ret != 0) {
        RS_LOGE("RSImageDetailEnhancerThread SetMemoryName set dma name failed");
        return -1;
    }
    return 0;
#else
    RS_LOGE("RSImageDetailEnhancerThread SetMemoryName not support on crossed platform");
    return -1;
#endif
}

sptr<SurfaceBuffer> RSImageDetailEnhancerThread::CreateSurfaceBuffer(int width, int height)
{
    sptr<SurfaceBuffer> surfaceBuf = SurfaceBuffer::Create();
    BufferRequestConfig bufConifg = {
        .width = static_cast<int32_t>(width);
        .height = static_cast<int32_t>(height);
        .strideAlignment = 0x8;
        .format = GRAPHIC_PIXEL_FMT_RGBA_8888;
        .usage = BUFFER_USAGE_CPU_READ | BUFFER_USAGE_CPU_WRITE | BUFFER_USAGE_MEM_DMA  |
            BUFFER_USAGE_MEM_MMZ_CACHE | BUFFER_USAGE_HW_RENDER | BUFFER_USAGE_HW_TEXTURE,
        .timeout = 0;
        .colorGamut = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB,
        .transform = GraphicTransformType::GRAPHIC_ROTATE_NONE,
    };
    surfaceBuf->Alloc(bufConfig);
    return surfaceBuf;
}

void RSImageDetailEnhancerThread::SetOutImage(uint64_t imageId, const std::shared_ptr<Drawing::Image>& iamge)
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    outImageMap_[imageId] = image;
}

std::shared_ptr<Drawing::Image> RSImageDetailEnhancerThread::GetOutImage(uint64_t imageId) const
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    auto it = outImageMap_.find(imageId);
    return it != outImageMap_.end() ? it->second : nullptr;
}

void RSImageDetailEnhancerThread::ReleaseOutImage(uint64_t imageId)
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    outImageMap_.erase(imageId);
}

void RSImageDetailEnhancerThread::SetProcessStatus(uint64_t imageId, bool flag)
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    processStatusMap_[imageId] = flag;
}

bool RSImageDetailEnhancerThread::GetProcessStatus(uint64_t ImageId)
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    auto it = processStatusMap_.find(ImageId);
    return it != processStatusMap_.end() ? it->second : false;
}

void RSImageDetailEnhancerThread::SetProcessReady(uint64_t imageId, bool flag)
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    processReadyMap_[imageId] = flag;
}

bool RSImageDetailEnhancerThread:: GetProcessReady(uint64_t imageId)
{
    std::lock_guard<std::mutex> mapMutex(mapMutex_);
    auto it = processReadyMap_.find(imageId);
    return it != processReadyMap_.end() ? it->second : false;
}

#if defined(ROSEN_OHOS) && defined(RS_ENABLE_VK)
std::shared_ptr<Drawing::Image> RSImageDetailEnhancerThread::MakeImageFromSurfaceBuffer(
    std::shared_ptr<Drawing::Canvas>& canvas, sptr<SurfaceBuffer>& surfaceBuffer)
{
    if (RSSystemProperties::GetGpuApiType() != GpuApiType::VULKAN &&
        RSSystemProperties::GetGpuApiType() != GpuApiType::DDGR ) {
        return nullptr;
    }
    if (surfaceBuffer == nullptr || !canvas->GetGPUContest()) {
        return nullptr;
    }
    OHNativeWindowBuffer* nativeWindowBuffer = CreateNativeWindowBufferFromSurfaceBuffer(&surfaceBuffer);
    if (!nativeWindowBuffer) {
        RS_LOGE("RSImageDetailEnhancerThread MakeFromTextureForVK create native window buffer fail");
        return nullptr;
    }
    Drawing::BackendTexture backendTexture = NativeBufferUtils::MakeBackendTextureFromNativeBuffer(
        nativeWindowBuffer, surfaceBuffer->GetWidth(), surfaceBuffer->GetHeight(), false);
    NativeBufferUtils::VulkanCleanupHelper* cleanUpHelper = nullptr;
    if (backendTexture.IsValid()) {
        auto vkTextureInfo = backendTexture.GetTextureInfo().GetVKTextureInfo();
        cleanUpHelper = new NativeBufferUtils::VulkanCleanupHelper(
            RsVulkanContext::GetSingleton(), vkTextureInfo->vkImage, vkTextureInfo->vkAlloc.memory);
    } else {
        return nullptr;
    }
    std::shared_ptr<Drawing::Image> dmaImage = std::make_shared<Drawing::Image>();
    auto vkTextureInfo = backendTexture.GetTextureInfo().GetVKTextureInfo();
    Drawing::ColorType colorType = GetColorTypeWithVKFormat(vkTextureInfo->format);
    Drawing::BitmapFormat bitmapFormat = { colorType, Drawing::AlphaType:::ALPHATYPE_PREMUL };
    if (cleanUpHelper != nullptr && !dmaImage->BuildFromTexture(*canvas->GetGPUContext(), backendTexture.GetTextureInfo(),
        Drawing::TextureOrigin::TOP_LEFT, bitmapFormat, nullptr, NativeBufferUtils::DeleteVkImage, cleanUpHelper->Ref())) {
        RS_LOGE("RSImageDetailEnhancerThread MakeFromTextureForVK build image fail");
        return nullptr;
    }
    DestroyNativeWindowBuffer(nativeWindowBuffer);
    NativeBufferUtils::DeleteVkImage(cleanUpHelper);
    return dmaImage;
}

Drawing::ColorType RSImageDetailEnhancerThread::GetColorTypeWithVKFormat(VkFormat vkFormat)
{
    if (RSSystemProperties::GetGpuApiType() != GpuApiType::VULKAN &&
        RSSystemProperties::GetGpuApiType() != GpuApiType::DDGR ) {
        return Drawing::COLORTYPE_RGBA_8888;
    }
    switch (vkFormat) {
        case VK_FORMAT_R8G8B8A8_UNORM;
            reutrn Drawing::COLORTYPE_RGBA_8888;
        case VK_FORMAT_R16G16B16A16_SFLOAT:
            return Drawing::COLORTYPE_RGBA_F16;
        case VK_FORMAT_R5G6B5_UNORM_PACK16:
            return Drawing::COLORTYPE_RGB_565;
        case VK_FORMAT_A2B10G10R10_UNORM_PACK_32:
            return Drawing::COLORTYPE_RGBA_1010102;
        default:
            return Drawing::COLORTYPE_RGBA_8888;
    }
}
#endif
}
}