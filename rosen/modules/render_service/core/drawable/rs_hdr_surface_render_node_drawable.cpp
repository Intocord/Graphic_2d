/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <memory>

#include "impl_interface/region_impl.h"
#include "rs_trace.h"

#include "common/rs_color.h"
#include "common/rs_common_def.h"
#include "common/rs_obj_abs_geometry.h"
#include "common/rs_optional_trace.h"
#include "draw/brush.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "memory/rs_tag_tracker.h"
#include "params/rs_display_render_params.h"
#include "params/rs_surface_render_params.h"
#include "feature/uifirst/rs_sub_thread_manager.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/rs_paint_filter_canvas.h"
#include "pipeline/rs_surface_render_node.h"
#include "feature/uifirst/rs_uifirst_manager.h"
#include "pipeline/rs_hdr_manager.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/sk_resource_manager.h"
#include "platform/common/rs_log.h"
#include "rs_profiler.h"
#include "rs_frame_report.h"
#include "utils/rect.h"
#include "utils/region.h"
#ifdef RS_ENABLE_VK
#include "include/gpu/GrBackendSurface.h"
#include "platform/ohos/backend/native_buffer_utils.h"
#include "platform/ohos/backend/rs_vulkan_context.h"
#endif
#include "feature/hwc/rs_uni_hwc_prevalidate_util.h"
#include "metadata_helper.h"
#include "pipeline/rs_hdr_pattern_manager.h"
constexpr float GAMMA2_2 = 2.2f;

namespace OHOS::Rosen::DrawableV2 {
bool RSSurfaceRenderNodeDrawable::IsVideoFrameWithHDR()
{
    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());
    bool is HDRFrame = true;

    bool isSelfDrawingSurface = surfaceParams->GetSurfaceNodeType() == RSSurfaceNodeType::SELF_DRAWING_NODE &&
        !surfaceParams->IsSpherizeValid();
    
    if (name_.find("Surface") == std::string::npos || name_.find("funtionSurface") != std::string::npos ||
        (!isSelfDrawingSurface) || surfaceParams->GetBuffer() == nullptr) {
            return false;
        }
    const auto &surfaceBuffer = surfaceParams->GetBuffer();

    if (surfaceBuffer->GetFormat() != GRAPHIC_PIXEL_FMT_YCBCR_P010 &&
        surfaceBuffer->GetFormat() != GRAPHIC_PIXEL_FMT_YCRCB_P010) {
            isHDRFrame = false;
        }
    using namespace HDI::Display::Graphic::Common::V1_0;
    CM_ColorSpaceInfo colorSpaceInfo;

    if (MetadataHelper::GetColorSpaceInfo(surfaceBuffer, colorSpaceInfo) != GSERROR_OK){
        isHDRFrame = false;
    }
    if (colorSpaceInfo.transfunc != TRANSFUNC_PQ && colorSpaceInfo.transfunc != TRANSFUNC_HLG) {
        isHDRFrame = false;
    }
    RS_LOGE("Yaolin RSSurfaceRenderNodeDrawable::IsVideoFrameWithHDR() isHDRFrame %{public}d", isHDRFrame);
    return isHDRFrame;
}

bool RSSurfaceRenderNodeDrawable::GetCurHeterogComputingHdr()
{
    return curHeterogComputingHdr_;
}


void RSSurfaceRenderNodeDrawable::SetCurHeterogComputingHdr(bool curCondition)
{
    curHeterogComputingHdr_ = curCondition;
}


bool RSSurfaceRenderNodeDrawable::DrawHDRCacheWithDmaFFRT(RSPaintFilterCanvas &canvas,
    RSSurfaceRenderParams &surfaceParams)
{
    curHeterogComputingHdr_ = false;
    if (surfaceParams.GetHardwareEnabled()) {
        return false;
    }
    if (RSHdrManager::Instance().IsHeterogComputingHdrOn() && IsVideoFrameWithHDR()) {
        // RSHdrManager::Instance().WaitTaskById(surfaceParams.GetId());
        if (hdrSurfaceHandler_ == nullptr) {
            RS_LOGE("QM hdrSurfaceHandler_ is nullptr!!");
            return false;
        }
        if (!RSBaseRenderUtil::ConsumeAndUpdateBuffer(*hdrSurfaceHandler_) || !hdrSurfaceHandler_->GetBuffer()) {
            RS_LOGE("QM DrawHDRCacheWithDmaFFRT ConsumeAndUpdateBuffer or GetBuffer return false");
            return false;
        }
        RSHDRPatternManager::Instance().SetThreadId();
        DrawHDRBufferWithGPU(canvas);
        curHeterogComputingHdr_ = true;
        return true;
    }
    return false;
}

void RSSurfaceRenderNodeDrawable::ConsumeAndUpdateBuffer()
{
    if (hdrSurfaceHandler_ == nullptr) {
        RS_LOGE("QM hdrSurfaceHandler_ is nullptr");
        return;
    }
    RSBaseRenderUtil::ConsumeAndUpdateBuffer(*hdrSurfaceHandler_);
    RSBaseRenderUtil::ReleaseBuffer(*hdrSurfaceHandler_);
}

void RSSurfaceRenderNodeDrawable::SetNodeDrawableNodeDstRect(bool isFixedDstBuffer, RectI boundSize)
{
    isFixedDstBuffer_ = isFixedDstBuffer;
    boundSize_ = boundSize;
}

void RSSurfaceRenderNodeDrawable::DrawHDRBufferWithGPU(RSPaintFilterCanvas &canvas)
{
    auto buffer = hdrSurfaceHandler_->GetBuffer();
    RS_TRACE_NAME_FMT("DrawHDRBufferWithGPU hdrSurfaceHandler_(id: %" PRIu64 "), seq = %" PRIu32 ".",
    hdrSurfaceHandler_->GetNodeId(), buffer->GetSeqNum());

    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());
    auto dstRect = surfaceParams->GetLayerInfo().dstRect;

    BufferDrawParam param;
    if (isFixedDstBuffer_) {
        auto cacheSize = surfaceParams->GetCacheSize();
        param.dstRect = { 0, 0, cacheSize.x_, cacheSize.y_ };
        param.srcRect = { 0, 0, aaeDstRect_.right, aaeDstRect.bottom };
    } else {
        param.srcRect = { 0, 0, aaeDstRect_.right, aaeDstRect.bottom };
        param.dstRect = { dstRect.x, dstRect.y, dstRect.x + dstRect.w + dstRect.y + dstRect.h};
    }


    Drawing::Matrix matrixLoc;
    auto sx = param.dstRect.GetWidth() / param.srcRect.GetWidth();
    auto sy = param.dstRect.GetHeight() / param.srcRect.GetHeight();
    auto tx = param.dstRect.GetLeft() - param.srcRect.GetLeft() * sx;
    auto ty = param.dstRect.GetTop() - param.srcRect.GetTop() * sy;
    matrixLoc.SetScaleTranslate(sx, sy, tx, ty);

    Drawing::Matrix matrix = surfaceParams->GetLayerInfo().matrix;


    if (!isFixedDstBuffer_) {
        RS_TRACE_NAME("Yaolin::Convert matrix");
        Drawing::Matrix matrixInv;
        matrix.Invert(matrixInv);
        canvas.ConcatMatrix(matrixInv);
    }

    canvas.ConcatMatrix(matrixLoc);
    matrix = canvas.GetTotalMatrix();

    RS_LOGE("Yaolin::DrawHDRBufferWithGPU::canvas.GetTotalMatrix() [%{public}f,%{public}f,%{public}f],[%{public}f,[%{public}f,[%{public}f] ",
        matrix.Get(0),matrix.Get(1),matrix.Get(2),matrix.Get(3),matrix.Get(4),matrix.Get(5),matrix.Get(6),matrix.Get(7),matrix.Get(8));

    param.dstRect = param.srcRect;

    param.threadIndex = 0;
    param.buffer = buffer;

    param.sdrNits = surfaceParams->GetSdrNit();
    param.tmoNits = surfaceParams->GetDisplayNit();
    param.displayNits = params.tmoNits / std::pow(surfaceParams->GetBrightnessRatio()), GAMMA2_2);

    param.acquireFence = hdrSurfaceHandler_->GetAcquireFence();
    auto renderEngine = RSUniRenderThread::Instance().GetRenderEngine();
    renderEngine->RegisterDeleteBufferListener(hdrSurfaceHandler_->GetConsumer());
    renderEngine->RegisterDeleteBufferListener(*hdrSurfaceHandler_);
    renderEngine->DrawHDRCacheWithParams(canvas, param);
    RSBaseRenderUtil::ReleaseBuffer(*hdrSurfaceHandler_);
}

BufferRequestConfig RsSurfaceRenderNodeDrawable::GetFrameHDRBufferRequestConfig()
{
    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());

    auto layerTransform = surfaceParams->GetLayerInfo().transformType;
    int realRotation = RSBaseRenderUtil::RotateEnumToInt(RSBaseRenderUtil::GetRotateTransform(layerTransform));
    RS_LOGE("Yaolin GetTransform1 %{public}d", realRotation);
    RS_TRACE_NAME_FMT("Yaolin GetTransform1 [%d]", realRotation);


    ScreenId paramScreenId = static_cast<RSDisplayRenderParams *>(GetRenderParams().get())->GetScreenId();
    ScreenInfo curScreenInfo = CreateOrGetScreenManager()->QueryScreenInfo(paramScreenId);

    BufferRequestConfig config{};
    if (realRotation == 90 || realRotation == 270) {
        config.width = static_cast<int32_t>(curScreenInfo.height);
        config.height = static_cast<int32_t>(curScreenInfo.width);
    } else {
        config.width = static_cast<int32_t>(curScreenInfo.width);
        config.height = static_cast<int32_t>(curScreenInfo.height);
    }


    config.strideAlignment = 0x8;
    // config.colorGamut = GRAPHIC_COLOR_GAMUT_SRGB;
    config.colorGamut = GRAPHIC_COLOR_GAMUT_DISPLAY_P3;
    // config.format = GRAPHIC_PIXEL_FMT_RGBA_8888;
    // config.format = GRAPHIC_PIXEL_FMT_YCRCB_P010;
    config.format = GRAPHIC_PIXEL_FMT_RGBA_1010102;
    config.usage = BUFFER_USAGE_HW_RENDER | BUFFER_USAGE_HW_TEXTURE | BUFFER_USAGE_HW_COMPOSER | BUFFER_USAGE_MEM_DMA;
    config.timeout = 0;
    return config;
}

sptr<SurfaceBuffer> RSSurfaceRenderNodeDrawable::PrepareHDRDstBuffer()
{
    // dst
    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());
    auto dstSize = surfaceParams->GetDstRect();
    BufferRequestConfig layerConfig = GetFrameHDRBufferRequestConfig();

    RS_LOGD("QM: layerConfig.size: %{public}d, %{public}d, screen id = %{public}lu", layerConfig.width,
        layerConfig.height, GetRsSubThreadCache().GetScreenId());
    int32_t releaseFence = -1;
    sptr<SurfaceBuffer> dstBuffer = renderLayer_->RequestSurfaceBuffer(layerConfig, releaseFence);
    if (!dstBuffer) {
        RS_LOGE(
            "QM: Rs dstSurfaceHandler get buffer failed! layerConfig: %{public}d, %{public}d, screen id = %{public}lu",
            layerConfig.width, layerConfig.height, GetRsSubThreadCache().GetScreenId());
        return nullptr;
    }
    return dstBuffer;
}

void RSSurfaceRenderNodeDrawable::FlushHDRDstBuffer(sptr<SurfaceBuffer> dstBuffer)
{
    RS_TRACE_NAME("RSSurfaceRenderNodeDrawable::FlushHDRDstBuffer()");
    BufferFlushConfig flushConfig;
    flushConfig.damage = {
        .x = 0,
        .y = 0,
        .w = dstBuffer->GetSurfaceBufferWidth(),
        .h = dstBuffer->GetSurfaceBufferHeight()
    };
    flushConfig.timestamp = 0;
    renderLayer_ ->FlushSurfaceBuffer(dstBuffer, -1, flushConfig);
    hdrSurfaceHandler_ = renderLayer_->GetMutableRSSurfaceHandler();
    return;
}

int32_t RSSurfaceRenderNodeDrawable::BuildHDRTask(mdc_rect_t srcRect, sptr<SurfaceBuffer> dstBuff, uint32_t* taskId, void** taskPtr)
{
    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());
    auto dstRect = surfaceParams->GetLayerInfo().dstRect;
    // auto dstSize = surfaceParams->GetDstRect();
    BufferHandle *dstHandle = dstBuff->GetBufferHandle();
    if (!dstHandle) {
        RS_LOGE("QM: dstHandle is not available");
        return -1;
    }

    RS_TRACE_NAME_FMT("RSSurfaceRenderNodeDrawable::BuildHDRTask() bufferId [%d], GetUsage [%d]",
        dstBuff->GetSeqNum(),
        dstBuff->GetUsage());

    // aaeDstRect_ = { 0, 0, dstRect.w, dstRect.h };
    aaeDstRect_ = { boundSize_.GetLeft(), boundSize_.GetTop(), boundSize_.GetRight(), boundSize_.GetBottom()};

    sptr<SurfaceBuffer> srcBuffer = surfaceParams->GetBuffer();
    float sdrNits = surfaceParams->GetSdrNit();
    float tmoNits = surfaceParams->GetDisplayNit();
    float displayHDRNits = tmoNits / std::pow(surfaceParams->GetBrightnessRatio(), GAMMA2_2); // gamma 2.2

    RS_TRACE_NAME_FMT("Yaolin::BuildHDRTask() left top right bottom dst  [%d,%d,%d,%d], src  [%d,%d,%d,%d]",
        aaeDstRect_.left, aaeDstRect_.top, aaeDstRect_.right, aaeDstRect_.bottom, srcRect.left, srcRect.top, srcRect.right,
        srcRect.bottom);
    RS_LOGE("BuildHDRTask() dst[%d,%d,%d,%d], src[%d,%d,%d,%d]", aaeDstRect_.left, aaeDstRect_.top, aaeDstRect_.right, aaeDstRect_.bottom, srcRect.left, srcRect.top, srcRect.right,
        srcRect.bottom);
    return RSUniHwcPrevalidateUtil::GetInstance().BuildAAEHdrTask(taskPtr, taskId, srcRect, aaeDstRect_, 0,
        srcBuffer->GetBufferHandle(), dstHandle, -1, -1, sdrNits, displayHDRNits);
}

void RSSurfaceRenderNodeDrawable::DrawHDRFFRT(RectI src)
{
    // dst
    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());
    auto dstSize = surfaceParams->GetDstRect();
    BufferRequestConfig layerConfig = GetFrameHDRBufferRequestConfig();

    int32_t releaseFence = -1;
    sptr<SurfaceBuffer> dstBuffer = renderLayer_->RequestSurfaceBuffer(layerConfig, releaseFence);
    if (!dstBuffer) {
        RS_LOGE(
            "QM: Rs dstSurfaceHandler get buffer failed! layerConfig: %{public}d, %{public}d, screen id = %{public}lu",
            layerConfig.width, layerConfig.height, GetRsSubThreadCache().GetScreenId());
        return;
    }
    BufferHandle *dstHandle = dstBuffer->GetBufferHandle();
    if (!dstHandle) {
        RS_LOGE("QM: dstHandle is not available");
        return;
    }

    RS_TRACE_NAME_FMT("RSSurfaceRenderNodeDrawable::DrawHDRFFRT() bufferId [%d], GetUsage [%d]",
        dstBuffer->GetSeqNum(), dstBuffer->GetUsage());
    auto pendingNodes = RSUifirstManager::Instance().GetPendingPostNodes();
    dstRect_ = { 0, 0, dstSize.GetWidth(), dstSize.GetHeight() };
    if (pendingNodes.size() > 0) {
        dstRect_.right = boundsWidth_;
        dstRect_.bottom = boundsHeight_;
    }
    // src
    sptr<SurfaceBuffer> srcBuffer = surfaceParams->GetBuffer();
    mdc_rect_t srcRect{ src.GetLeft(), src.GetTop(), src.GetRight(), src.GetBottom() };
    auto consumer = GetConsumerOnDraw();
    if (consumer == nullptr) {
        RS_LOGE("RSSurfaceRenderNodeDrawable::QM consumer is nullptr");
        return;
    }
    auto transform = consumer->GetTransform();
    float tmoNits = surfaceParams->GetDisplayNit();
    float displayNits = tmoNits / std::pow(surfaceParams->GetBrightnessRatio(), GAMMA2_2); // gamma 2.2
    RS_LOGE("msy DrawHDRFFRT displayNits %{public}f", displayNits);

    RS_TRACE_NAME_FMT("Yaolin::ProcessHdrByCopybit() left top right bottom dst  [%d,%d,%d,%d], src  [%d,%d,%d,%d]",
        dstRect_.left, dstRect_.top, dstRect_.right, dstRect_.bottom, srcRect.left, srcRect.top, srcRect.right,
        srcRect.bottom);
    // RSUniHwcPrevalidateUtil::GetInstance().ProcessHdrByCopybit(srcRect, dstRect_, transform,
    //     srcBuffer->GetBufferHandle(), dstHandle, -1, -1, displayNits);
    FlushHDRDstBuffer(dstBuffer);
}

bool RSSurfaceRenderNodeDrawable::IsHDRSurfaceNodeSkipped()
{
    if (RSUniRenderUtil::CheckRenderSkipIfScreenOff(true, renderParams_->GetScreenId())) {
        return true;
    }
    if (!ShouldPaint()) {
        RS_TRACE_NAME_FMT("RSSurfaceRenderNodeDrawable::OnDraw %s should not paint", name_.c_str());
        return true;
    }
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (UNLIKELY(!uniParam)) {
        RS_LOGE("RSSurfaceRenderNodeDrawable::OnDraw uniParam is nullptr");
        return true;
    }
    auto surfaceParams = static_cast<RSSurfaceRenderParams *>(GetRenderParams().get());
    if (!surfaceParams) {
        RS_LOGE("RSSurfaceRenderNodeDrawable::OnDraw params is nullptr");
        return true;
    }
    if (surfaceParams->GetOccludedByFilterCache()) {
        RS_TRACE_NAME("RSSurfaceRenderNodeDrawable::FilterCache Skip");
        return true;
    }
    auto enableType = surfaceParams->GetUifirstNodeEnableParam();
    auto cacheState = GetRsSubThreadCache().GetCacheSurfaceProcessedStatus();
    if ((!RSUniRenderThread::GetCaptureParam().isSnapshot_ && enableType == MultiThreadCacheType::NONE &&
        // WAITING may change to DOING in subThread at any time
        cacheState != CacheProcessStatus::WAITING && cacheState != CacheProcessStatus::DOING) ||
        (RSUniRenderThread::GetCaptureParam().isSnapshot_ && !GetRsSubThreadCache().HasCachedTecture())) {
            return false;
        }
        return true;
}
} // namespace OHOS::Rosen