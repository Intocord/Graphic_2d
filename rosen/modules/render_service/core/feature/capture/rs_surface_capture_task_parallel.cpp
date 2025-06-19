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

#include "feature/capture/rs_surface_capture_task_parallel.h"

#include <memory>
#include <sys/mman.h>

#include "draw/surface.h"
#include "draw/color.h"
#include "rs_trace.h"

#include "common/rs_background_thread.h"
#include "common/rs_obj_abs_geometry.h"
#include "feature/uifirst/rs_uifirst_manager.h"
#include "feature_cfg/graphic_feature_param_manager.h"
#include "memory/rs_tag_tracker.h"
#include "params/rs_surface_render_params.h"
#include "pipeline/render_thread/rs_base_render_engine.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/rs_base_render_node.h"
#include "pipeline/rs_display_render_node.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/rs_paint_filter_canvas.h"
#include "pipeline/rs_pointer_window_manager.h"
#include "pipeline/main_thread/rs_render_service_connection.h"
#include "pipeline/rs_surface_render_node.h"
#include "pipeline/rs_uni_render_judgement.h"
#include "platform/drawing/rs_surface.h"
#include "render/rs_drawing_filter.h"
#include "render/rs_skia_filter.h"
#include "screen_manager/rs_screen_manager.h"
#include "screen_manager/rs_screen_mode_info.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr GraphicPixelFormat HDR_GRAPHIC_PIXEL_FMT = GRAPHIC_PIXEL_FMT_RGBA16_FLOAT;

#ifdef RS_ENABLE_GPU
#ifdef USE_VIDEO_PROCESSING_ENGINE
constexpr OHOS::Media::VideoProcessingEngine::CM_ColorSpaceInfo COLORSPACE_INFO_HDR_BT2020_HLG = {
    OHOS::Media::VideoProcessingEngine::COLORPRIMARIES_BT2020,
    OHOS::Media::VideoProcessingEngine::TRANSFUNC_SRGB,
    OHOS::Media::VideoProcessingEngine::MATRIX_BT2020,
    OHOS::Media::VideoProcessingEngine::RANGE_FULL
};

constexpr OHOS::Media::VideoProcessingEngine::CM_ColorSpaceInfo COLORSPACE_INFO_SDR_P3_SRGB = {
    OHOS::Media::VideoProcessingEngine::COLORPRIMARIES_P3_D65,
    OHOS::Media::VideoProcessingEngine::TRANSFUNC_SRGB,
    OHOS::Media::VideoProcessingEngine::MATRIX_BT601_N,
    OHOS::Media::VideoProcessingEngine::RANGE_FULL
};

#endif
inline void DrawCapturedImg(Drawing::Image& image,
    Drawing::Surface& surface, const Drawing::BackendTexture& backendTexture,
    Drawing::TextureOrigin& textureOrigin, Drawing::BitmapFormat& bitmapFormat)
{
    RSPaintFilterCanvas canvas(&surface);
    auto gpuContext = canvas.GetGPUContext();
    if (gpuContext == nullptr) {
        RS_LOGE("DrawCapturedImg failed: gpuContext is nullptr");
        return;
    }
    auto colorSpace = surface.GetImageInfo().GetColorSpace();
    image.BuildFromTexture(*gpuContext, backendTexture.GetTextureInfo(),
        textureOrigin, bitmapFormat, colorSpace);
    canvas.DrawImage(image, 0.f, 0.f, Drawing::SamplingOptions());
    surface.FlushAndSubmit(true);
}
#endif

uint32_t PixelMapSamplingDump(std::unique_ptr<Media::PixelMap>& pixelmap, int32_t x, int32_t y)
{
    if (pixelmap == nullptr) {
        RS_LOGE("PixelMapSamplingDump fail, pixelmap is nullptr");
        return 0;
    }
    if (x < 0 || x >= pixelmap->GetWidth() || y < 0 || y >= pixelmap->GetHeight()) {
        RS_LOGE("PixelMapSamplingDump fail, x or y is invalid");
        return 0;
    }
    uint32_t pixel = 0;
    pixelmap->ReadPixel({x, y}, pixel);
    return pixel;
}
}

void RSSurfaceCaptureTaskParallel::CheckModifiers(NodeId id, bool useCurWindow)
{
    RS_TRACE_NAME("RSSurfaceCaptureTaskParallel::CheckModifiers");
    bool needSync = RSMainThread::Instance()->IsOcclusionNodesNeedSync(id, useCurWindow) ||
        RSPointerWindowManager::Instance().GetBoundHasUpdate() ||
        RSMainThread::Instance()->IsHardwareEnabledNodesNeedSync();
    if (!needSync) {
        return;
    }
    std::function<void()> syncTask = []() -> void {
        RS_TRACE_NAME("RSSurfaceCaptureTaskParallel::SyncModifiers");
        RS_LOGI("RSSurfaceCaptureTaskParallel::SyncModifiers");
        RSPointerWindowManager::Instance().UpdatePointerInfo();
        auto& pendingSyncNodes = RSMainThread::Instance()->GetContext().pendingSyncNodes_;
        int skipTimes = 0;
        for (auto& [id, weakPtr] : pendingSyncNodes) {
            auto node = weakPtr.lock();
            if (node == nullptr) {
                continue;
            }
            if (!RSUifirstManager::Instance().CollectSkipSyncNode(node)) {
                node->Sync();
            } else {
                node->SkipSync();
                skipTimes++;
            }
        }
        if (skipTimes != 0) {
            RS_LOGW("RSSurfaceCaptureTaskParallel::CheckModifiers SkipSync times: [%{public}d]", skipTimes);
        }
        pendingSyncNodes.clear();
        RSUifirstManager::Instance().UifirstCurStateClear();
    };
    RSUniRenderThread::Instance().PostSyncTask(syncTask);
}

void RSSurfaceCaptureTaskParallel::Capture(sptr<RSISurfaceCaptureCallback> callback,
    const RSSurfaceCaptureParam& captureParam, std::shared_ptr<RSCapturePixelMap> rsCapturePixelMap)
{
    if (callback == nullptr) {
        RS_LOGE(
            "RSSurfaceCaptureTaskParallel::Capture nodeId:[%{public}" PRIu64 "], callback is nullptr", captureParam.id);
        return;
    }

    if (rsCapturePixelMap == nullptr) {
        RS_LOGE(
        "RSSurfaceCaptureTaskParallel::Capture nodeId:[%{public}" PRIu64 "], callback is nullptr", captureParam.id);
        return;
    }
    std::shared_ptr<RSSurfaceCaptureTaskParallel> captureHandle =
        std::make_shared<RSSurfaceCaptureTaskParallel>(captureParam.id, captureParam.config, rsCapturePixelMap);
    if (!captureHandle->CreateResources()) {
        callback->OnSurfaceCapture(captureParam.id, captureParam.config, nullptr);
        return;
    }

    std::function<void()> captureTask = [captureHandle, callback, captureParam]() -> void {
        RS_TRACE_NAME("RSSurfaceCaptureTaskParallel::TakeSurfaceCapture");
        if (!captureHandle->Run(callback, captureParam)) {
            callback->OnSurfaceCapture(captureParam.id, captureParam.config, nullptr);
        }
    };
    RSUniRenderThread::Instance().PostSyncTask(captureTask);
}

void RSSurfaceCaptureTaskParallel::ClearCacheImageByFreeze(NodeId id)
{
    auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode(id);
    if (node == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateResources: Invalid nodeId:[%{public}" PRIu64 "]", id);
        return;
    }
    if (auto surfaceNode = node->ReinterpretCastTo<RSSurfaceRenderNode>()) {
        auto surfaceNodeDrawable = std::static_pointer_cast<DrawableV2::RSRenderNodeDrawable>(
            DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(surfaceNode));
        std::function<void()> clearCacheTask = [id, surfaceNodeDrawable]() -> void {
            surfaceNodeDrawable->SetCacheImageByCapture(nullptr);
        };
        RSUniRenderThread::Instance().PostTask(clearCacheTask);
    }
}

std::shared_ptr<RSSurfaceRenderNode> RSSurfaceCaptureTaskParallel::GetCaptureSurfaceNode(
    const std::shared_ptr<RSRenderNode>& node)
{
    auto surfaceNode = node->ReinterpretCastTo<RSSurfaceRenderNode>();
    if (surfaceNode == nullptr) {
        return nullptr;
    }
    surfaceNode_ = surfaceNode;
    auto curNode = surfaceNode;
    // if parentNode is LeashWindow and shoulPaint, ponit parent Node
    if (!captureConfig_.useCurWindow) {
        auto parentNode = RSBaseRenderNode::ReinterpretCast<RSSurfaceRenderNode>(surfaceNode->GetParent().lock());
        if (parentNode && parentNode->IsLeashWindow() && parentNode->ShouldPaint()) {
            curNode = parentNode;
        }
    }
    return curNode;
}

bool RSSurfaceCaptureTaskParallel::CreateResourcesForClientPixelMap(const std::shared_ptr<RSRenderNode>& node)
{
    auto surfaceNode = GetCaptureSurfaceNode(node);
    if (surfaceNode == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateResourcesForClientPixelMap: Invaild RSRenderNodeType");
        return false;
    }

    if (!IsCaptureSurfaceShouldPaint(surfaceNode)) {
        return false;
    }
    surfaceNodeDrawable_ = std::static_pointer_cast<DrawableV2::RSRenderNodeDrawable>(
        DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(surfaceNode));
    if (rsCapturePixelMap_ == nullptr || rsCapturePixelMap_->GetPixelMap() == nullptr) {
        return false;
    }
    SetSurfaceCaptureColorSpace(surfaceNode, rsCapturePixelMap_->GetPixelMap());
    if (captureConfig_.isHDRCapture && surfaceNode->GetHDRPresent()) {
        auto hdrPixelMap = CreatePixelMapBySurfaceNode(surfaceNode, Media::PixelFormat::RGBA_F16);
        SetSurfaceCaptureColorSpace(surfaceNode, hdrPixelMap);
        rsCaptureHDRPixelMap_ = std::make_shared<RSCapturePixelMap>(std::move(hdrPixelMap));
        // surfaceNode capture HDR pixelmap the sdr should be nullptr
        rsCapturePixelMap_ = nullptr;
    }
    return true;
}

bool RSSurfaceCaptureTaskParallel::CreateResources()
{
    RS_LOGD("RSSurfaceCaptureTaskParallel capture nodeId:[%{public}" PRIu64 "] scaleX:%{public}f"
        " scaleY:%{public}f useCurWindow:%{public}d", nodeId_, captureConfig_.scaleX,
        captureConfig_.scaleY,  captureConfig_.useCurWindow);
    if (!IsCaptureConfigValid(captureConfig_)) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateResources: SurfaceCapture scale is invalid.");
        return false;
    }
    auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode(nodeId_);
    if (node == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateResources: Invalid nodeId:[%{public}" PRIu64 "]",
            nodeId_);
        return false;
    }
    if (captureConfig_.isClientPixelMap) {
        return CreateResourcesForClientPixelMap(node);
    }
    auto pixelMap = std::make_unique<Media::PixelMap>();
    auto hdrPixelMap = std::make_unique<Media::PixelMap>();
    if (auto surfaceNode = GetCaptureSurfaceNode(node)) {
        if (!IsCaptureSurfaceShouldPaint(surfaceNode)) {
            return false;
        }
        surfaceNodeDrawable_ = std::static_pointer_cast<DrawableV2::RSRenderNodeDrawable>(
            DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(surfaceNode));
        if (captureConfig_.isHDRCapture && surfaceNode->GetHDRPresent()) {
            hdrPixelMap = CreatePixelMapBySurfaceNode(surfaceNode, Media::PixelFormat::RGBA_F16);
            SetSurfaceCaptureColorSpace(surfaceNode, hdrPixelMap);
        } else {
            pixelMap = CreatePixelMapBySurfaceNode(surfaceNode);
            SetSurfaceCaptureColorSpace(surfaceNode, pixelMap);
        }
        screenId_ = surfaceNode->GetScreenCaptureId();
    } else if (auto displayNode = node->ReinterpretCastTo<RSDisplayRenderNode>()) {
        displayNodeDrawable_ = std::static_pointer_cast<DrawableV2::RSRenderNodeDrawable>(
            DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(displayNode));
        pixelMap = CreatePixelMapByDisplayNode(displayNode);
        hdrPixelMap = (displayNodeDrawable_ != nullptr && captureConfig_.isHDRCapture &&
            displayNode->GetDisplayHdrStatus() != HdrStatus::NO_HDR) ? CreatePixelMapByDisplayNode(displayNode,
            Media::PixelFormat::RGBA_F16) : nullptr;
        screenId_ = displayNode->GetScreenId();
        RS_LOGD("RSSurfaceCaptureTaskParallel::CreateResources: hdrOn %{public}d isHdr %{public}d",
            static_cast<int>(displayNode->GetDisplayHdrStatus() != HdrStatus::NO_HDR),
            static_cast<int>(captureConfig_.isHDRCapture));
    } else {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateResources: Invalid RSRenderNodeType!");
        return false;
    }
    if (pixelMap == nullptr && hdrPixelMap == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateResources: pixelMap_ and hdrPixelMap_ is nullptr!");
        return false;
    }
    rsCapturePixelMap_ = std::make_shared<RSCapturePixelMap>(std::move(pixelMap));
    rsCaptureHDRPixelMap_ = std::make_shared<RSCapturePixelMap>(std::move(hdrPixelMap));
    return true;
}

bool RSSurfaceCaptureTaskParallel::OnCapture(const std::shared_ptr<Drawing::Surface>& surface,
    const RSSurfaceCaptureParam& captureParam, RSSurfaceRenderParams* curNodeParams, bool isHdrOn)
{
    if (surface == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::OnCapture: surface is nullptr!");
        return false;
    }

    auto canvas = CreateCanvas(surface);
    // Currently, capture do not support HDR display
    canvas->SetOnMultipleScreen(!isHdrOn); // disable colorspace convert
    auto captureType = isHdrOn ? (displayNodeDrawable_ != nullptr ? RSPaintFilterCanvas::HDRCaptureType::SCREEN :
        RSPaintFilterCanvas::HDRCaptureType::WINDOW) : RSPaintFilterCanvas::HDRCaptureType::NONE;
    canvas->SetHdrCaptureType(captureType);
    if (surfaceNodeDrawable_) {
        curNodeParams = static_cast<RSSurfaceRenderParams*>(surfaceNodeDrawable_->GetRenderParams().get());
        RSUiFirstProcessStateCheckerHelper stateCheckerHelper(
            curNodeParams->GetFirstLevelNodeId(), curNodeParams->GetUifirstRootNodeId());
        RSUniRenderThread::SetCaptureParam(CaptureParam(true, true, false, true, captureParam.isSystemCalling,
            captureParam.isSelfCapture, captureParam.blurParam.isNeedBlur));
        canvas->SetIsWindowFreezeCapture(captureParam.isFreeze);
        surfaceNodeDrawable_->OnCapture(*canvas);
        if (captureParam.isFreeze) {
            surfaceNodeDrawable_->SetCacheImageByCapture(surface->GetImageSnapshot());
        }
        if (captureParam.blurParam.isNeedBlur) {
            AddBlur(*canvas, surface, captureParam.blurParam.blurRadius);
        }
    } else if (displayNodeDrawable_) {
        RSUniRenderThread::SetCaptureParam(CaptureParam(true, false, false));
        // Screenshot blacklist, exclude surfaceNode in blacklist while capturing displaynode
        std::unordered_set<NodeId> blackList(captureConfig_.blackList.begin(), captureConfig_.blackList.end());
        RSUniRenderThread::Instance().SetBlackList(blackList);
        displayNodeDrawable_->OnCapture(*canvas);
        RSUniRenderThread::Instance().SetBlackList({});
        RS_LOGE("RSSurfaceCaptureTaskParallel::OnCapture: displayNode OnCapture!");
    } else {
        RS_LOGE("RSSurfaceCaptureTaskParallel::OnCapture: Invalid RSRenderNodeDrawable!");
        return false;
    }
    RSUniRenderThread::ResetCaptureParam();
    return true;
}

bool RSSurfaceCaptureTaskParallel::Run(
    sptr<RSISurfaceCaptureCallback> callback, const RSSurfaceCaptureParam& captureParam)
{
    if (callback == nullptr) {
        return false;
    }
#if defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)
    SetupGpuContext();
    std::string nodeName("RSSurfaceCaptureTaskParallel");
    RSTagTracker tagTracker(gpuContext_, nodeId_, RSTagTracker::TAGTYPE::TAG_CAPTURE, nodeName);
#endif
    RSSurfaceRenderParams* curNodeParams = nullptr;
    std::shared_ptr<Drawing::Surface> surface = nullptr;
    if (rsCapturePixelMap_ && rsCapturePixelMap_->pixelMap_) {
        RS_TRACE_NAME("RSSurfaceCaptureTaskParallel::TakeSurfaceCapture OnCapture SDR");
        surface = CreateSurface(rsCapturePixelMap_->pixelMap_, colorSpace_);
        if (surface == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel::run surface is nullptr!");
            return false;
        }
        if (!OnCapture(surface, captureParam, curNodeParams)) {
            RS_LOGE("RSSurfaceCaptureTaskParallel::run capture sdr failed!");
            return false;
        }
    }
    std::shared_ptr<Drawing::Surface> hdrSurface = nullptr;
    if (rsCaptureHDRPixelMap_ && rsCaptureHDRPixelMap_->pixelMap_) {
        RS_TRACE_NAME("RSSurfaceCaptureTaskParallel::TakeSurfaceCapture OnCapture HDR");
        hdrSurface = CreateSurface(rsCaptureHDRPixelMap_->pixelMap_, hdrColorSpace_, true);
        if (hdrSurface == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel::run hdrSurface is nullptr!");
            return false;
        }
        if (!OnCapture(hdrSurface, captureParam, curNodeParams, true)) {
            RS_LOGE("RSSurfaceCaptureTaskParallel::run capture hdr failed!");
            return false;
        }
    }
#if (defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)) && \
    (defined(RS_ENABLE_EGLIMAGE) && defined(RS_ENABLE_UNI_RENDER))
    RSUniRenderUtil::OptimizedFlushAndSubmit(surface, gpuContext_.get(), GetFeatureParamValue("CaptureConfig",
        &CaptureBaseParam::IsSnapshotWithDMAEnabled).value_or(false));
    bool snapshotDmaEnabled = system::GetBoolParameter("rosen.snapshotDma.enabled", true);
    bool isEnableFeature = GetFeatureParamValue("CaptureConfig",
        &CaptureBaseParam::IsSnapshotWithDMAEnabled).value_or(false);
    if (snapshotDmaEnabled && isEnableFeature) {
        if (rsCaptureHDRPixelMap_ == nullptr || rsCaptureHDRPixelMap_->pixelMap_ == nullptr) {
            auto copytask = CreateSurfaceSyncCopyTask(surface, std::move(rsCapturePixelMap_->pixelMap_),
                nodeId_, captureConfig_, callback, finalRotationAngle_);
            if (!copytask) {
                RS_LOGE("RSSurfaceCaptureTaskParallel::Run: create capture task failed!");
                return false;
            }
            RSBackgroundThread::Instance().PostTask(copytask);
        } else {
            auto copytask = CreateHdrSurfaceSyncCopyTask(surface, hdrSurface, callback,
                CopyTaskParameters{nodeId_, finalRotationAngle_, captureConfig_});
            if (!copytask) {
                RS_LOGE("RSSurfaceCaptureTaskParallel::Run: create capture task failed!");
                return false;
            }
            RSBackgroundThread::Instance().PostTask(copytask);
        }
        RS_LOGD("RSSurfaceCaptureTaskParallel::Run: create capture task end");
        return true;
    } else {
        if (rsCapturePixelMap_ && rsCapturePixelMap_->pixelMap_) {
            if (!CopySurfaceDataToPixelMap(surface, rsCapturePixelMap_, colorSpace_)) {
                RS_LOGE("RSSurfaceCaptureTaskParallel::Run: CopySurfaceDataToPixelMap sdr failed");
                return false;
            }
        }
        if (rsCaptureHDRPixelMap_ && rsCaptureHDRPixelMap_->pixelMap_) {
            if (!CopySurfaceDataToPixelMap(hdrSurface, rsCaptureHDRPixelMap_, hdrColorSpace_)) {
                RS_LOGE("RSSurfaceCaptureTaskParallel::Run: CopySurfaceDataToPixelMap hdr failed");
                return false;
            }
        }
        RotatePixelAndOnCallBack(callback, rsCapturePixelMap_, rsCaptureHDRPixelMap_);
        return true;
    }
#endif
    RotatePixelAndOnCallBack(callback, rsCapturePixelMap_, rsCaptureHDRPixelMap_);
    return true;
}

#if (defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)) && \
    (defined(RS_ENABLE_EGLIMAGE) && defined(RS_ENABLE_UNI_RENDER))
bool RSSurfaceCaptureTaskParallel::CopySurfaceDataToPixelMap(const std::shared_ptr<Drawing::Surface>& surface,
    const std::shared_ptr<RSCapturePixelMap>& pixelMap, const std::shared_ptr<Drawing::ColorSpace>& colorSpace)
{
    if (surface == nullptr || pixelMap == nullptr || pixelMap->pixelMap_ == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CopySurfaceDataToPixelMap surface nullptr");
        return false;
    }
    std::shared_ptr<Drawing::Image> img(surface.get()->GetImageSnapshot());
    if (!img) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CopySurfaceDataToPixelMap img nullptr");
        return false;
    }
    if (!CopyDataToPixelMap(img, pixelMap->pixelMap_,
            captureConfig_, UniRenderEnabledType::UNI_RENDER_ENABLED_FOR_ALL, colorSpace)) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CopySurfaceDataToPixelMap CopyDataToPixelMap failed");
        return false;
    }
    RS_LOGD("RSSurfaceCaptureTaskParallel::CopySurfaceDataToPixelMap success pixelMap %{public}d",
        static_cast<int>(pixelMap->pixelMap_ != nullptr));
    return true;
}
#endif

void RSSurfaceCaptureTaskParallel::RotatePixelAndOnCallBack(sptr<RSISurfaceCaptureCallback> callback,
    std::shared_ptr<RSCapturePixelMap> pixelmap, std::shared_ptr<RSCapturePixelMap> hdrPixelmap)
{
    std::unique_ptr<Media::PixelMap> sdr = nullptr;
    std::unique_ptr<Media::PixelMap> hdr = nullptr;
    if (pixelMap && pixelMap->pixelMap_) {
        sdr = std::move(pixelMap->pixelMap_);
    }
    if (hdrPixelMap && hdrPixelMap->pixelMap_) {
        hdr = std::move(hdrPixelMap->pixelMap_);
    }
    if (finalRotationAngle_ && sdr) {
        sdr->rotate(finalRotationAngle_);
        // To get dump image
        // execute "param set rosen.dumpsurfacetype.enabled 3 && setenforce 0"
        RSBaseRenderUtil::WritePixelMapToPng(*sdr);
        RS_LOGD("RSSurfaceCaptureTaskParallel::Run CaptureTask make a pixelMap with colorSpaceName: %{public}d",
            sdr->InnerGetGrColorSpace().GetColorSpaceName());
    }
    if (finalRotationAngle_ && hdr) {
        hdr->rotate(finalRotationAngle_);
    }
    RS_LOGD("RSSurfaceCaptureTaskParallel::RotatePixelAndOnCallBack success %{public}d %{public}d",
        static_cast<int>(sdr != nullptr), static_cast<int>(hdr != nullptr));
    if (hdr) {
        callback->OnSurfaceCaptureHDR(nodeId_, captureConfig_, sdr.get(), hdr.get());
    } else {
        callback->OnSurfaceCapture(nodeId_, captureConfig_, sdr.get());
    }
}

void RSSurfaceCaptureTaskParallel::SetSurfaceCaptureColorSpace(const std::shared_ptr<RSSurfaceRenderNode>& node,
    const std::unique_ptr<Media::PixelMap>& pixelMap)
{
    if (node == nullptr || pixelMap == nullptr) {
        return;
    }

    GraphicColorGamut windowColorGamut = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB;
    if (node->IsLeashWindow()) {
        windowColorGamut = node->GetFirstLevelNodeColorGamut();
    } else {
        windowColorGamut = node->GetColorSpace();
    }
    auto colorType = windowColorGamut == GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB ?
        OHOS::ColorManager::ColorSpace(OHOS::ColorManager::ColorSpaceName::SRGB) :
        OHOS::ColorManager::ColorSpace(OHOS::ColorManager::ColorSpaceName::DISPLAY_P3);
    if (pixelMap->GetPixelFormat() == Media::PixelFormat::RGBA_F16) {
        colorType = OHOS::ColorManager::ColorSpace(OHOS::ColorManager::ColorSpaceName::EXTENDED_SRGB);
    }
    pixelMap->InnerSetColorSpace(colorType);
}

std::unique_ptr<Media::PixelMap> RSSurfaceCaptureTaskParallel::CreatePixelMapBySurfaceNode(
    std::shared_ptr<RSSurfaceRenderNode> node, Media::PixelFormat type)
{
    if (node == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreatePixelMapBySurfaceNode: node == nullptr");
        return nullptr;
    }
    int pixmapWidth = node->GetRenderProperties().GetBoundsWidth();
    int pixmapHeight = node->GetRenderProperties().GetBoundsHeight();

    Media::InitializationOptions opts;
    opts.pixelFormat = type;
    opts.size.width = ceil(pixmapWidth * captureConfig_.scaleX);
    opts.size.height = ceil(pixmapHeight * captureConfig_.scaleY);
    // Surface Node currently does not support regional screenshot
    captureConfig_.mainScreenRect = {};
    RS_LOGI("RSSurfaceCaptureTaskParallel::CreatePixelMapBySurfaceNode: NodeId:[%{public}" PRIu64 "],"
        " origin pixelmap size: [%{public}u, %{public}u],"
        " scale: [%{public}f, %{public}f],"
        " useDma: [%{public}d], useCurWindow: [%{public}d],"
        " isOnTheTree: [%{public}d], isVisible: [%{public}d]",
        node->GetId(), pixmapWidth, pixmapHeight, captureConfig_.scaleX, captureConfig_.scaleY,
        captureConfig_.useDma, captureConfig_.useCurWindow, node->IsOnTheTree(),
        !surfaceNode_->GetVisibleRegion().IsEmpty());
    return Media::PixelMap::Create(opts);
}

std::unique_ptr<Media::PixelMap> RSSurfaceCaptureTaskParallel::CreatePixelMapByDisplayNode(
    std::shared_ptr<RSDisplayRenderNode> node, Media::PixelFormat type)
{
    if (node == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreatePixelMapByDisplayNode: node is nullptr");
        return nullptr;
    }
    uint64_t screenId = node->GetScreenId();
    sptr<RSScreenManager> screenManager = CreateOrGetScreenManager();
    if (!screenManager) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreatePixelMapByDisplayNode: screenManager is nullptr!");
        return nullptr;
    }
    auto screenInfo = screenManager->QueryScreenInfo(screenId);
    screenCorrection_ = screenManager->GetScreenCorrection(screenId);
    screenRotation_ = node->GetScreenRotation();
    finalRotationAngle_ = CalPixelMapRotation();
    uint32_t pixmapWidth = screenInfo.width;
    uint32_t pixmapHeight = screenInfo.height;
    const Drawing::Rect& rect = captureConfig_.mainScreenRect;
    float rectWidth = rect.GetWidth();
    float rectHeight = rect.GetHeight();
    if (rectWidth > 0 && rectHeight > 0 && rectWidth <= pixmapWidth && rectHeight <= pixmapHeight) {
        pixmapWidth = floor(rectWidth);
        pixmapHeight = floor(rectHeight);
    }

    Media::InitializationOptions opts;
    opts.pixelFormat = type;
    opts.size.width = ceil(pixmapWidth * captureConfig_.scaleX);
    opts.size.height = ceil(pixmapHeight * captureConfig_.scaleY);
    RS_LOGI("RSSurfaceCaptureTaskParallel::CreatePixelMapByDisplayNode: NodeId:[%{public}" PRIu64 "],"
        " origin pixelmap size: [%{public}u, %{public}u],"
        " scale: [%{public}f, %{public}f],"
        " ScreenRect: [%{public}f, %{public}f, %{public}f, %{public}f],"
        " useDma: [%{public}d], screenRotation: [%{public}d], screenCorrection: [%{public}d], blackList: [%{public}zu]",
        node->GetId(), pixmapWidth, pixmapHeight, captureConfig_.scaleX, captureConfig_.scaleY,
        rect.GetLeft(), rect.GetTop(), rect.GetWidth(), rect.GetHeight(),
        captureConfig_.useDma, screenRotation_, screenCorrection_, captureConfig_.blackList.size());
    std::unique_ptr<Media::PixelMap> pixelMap = Media::PixelMap::Create(opts);
    if (pixelMap) {
        GraphicColorGamut windowColorGamut = node->GetColorSpace();
        auto colorSpace = windowColorGamut == GraphicColorGamut::GRAPHIC_COLOR_GRAMUT_SRGB ?
            OHOS::ColorManager::ColorSpace(OHOS::ColorManager::ColorSpaceName::SRGB) :
            OHOS::ColorManager::ColorSpace(OHOS::ColorManager::ColorSpaceName::DISPLAY_P3));
        colorSpace = type == Media::PixelFormat::RGBA_F16 ?
            OHOS::ColorManager::ColorSpace(HDR_COLOR_SPACE_NAME) : colorSpace;
            pixelMap->InnerSetColorSpace(colorSpace);
    }
    return pixelMap;
}

std::shared_ptr<Drawing::Surface> RSSurfaceCaptureTaskParallel::CreateSurface(
    const std::unique_ptr<Media::PixelMap>& pixelmap, std::shared_ptr<Drawing::ColorSpace>& colorSpace,
    bool isHdrPixelMap)
{
    if (pixelmap == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateSurface: pixelmap == nullptr");
        return nullptr;
    }
    auto cnt = pixelMap->GetPixelBytes();
    RS_LOGD("RSSurfaceCaptureTaskParallel::CreateSurface pixelMap bytes cnt %{public}d", cnt);
    auto address = const_cast<uint8_t*>(pixelmap->GetPixels());
    if (address == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateSurface: address == nullptr");
        return nullptr;
    }
    OHOS::ColorManager::ColorSpaceName colorSpaceName = pixelmap->InnerGetGrColorSpace().GetColorSpaceName();
    colorSpace = RSBaseRenderEngine::ConvertColorSpaceNameToDrawingColorSpace(colorSpaceName);
    auto colorType = isHdrPixelMap ? Drawing::ColorType::COLORTYPE_RGBA_F16 :
        Drawing::ColorType::COLORTYPE_RGBA_8888;
    colorSpace_ = RSBaseRenderEngine::ConvertColorSpaceNameToDrawingColorSpace(colorSpaceName);
    Drawing::ImageInfo info = Drawing::ImageInfo{pixelmap->GetWidth(), pixelmap->GetHeight(),
        colorType, Drawing::AlphaType::ALPHATYPE_PREMUL, colorSpace};

#if (defined(RS_ENABLE_GL) && defined(RS_ENABLE_EGLIMAGE))
    if (RSSystemProperties::GetGpuApiType() == GpuApiType::OPENGL) {
        auto renderEngine = RSUniRenderThread::Instance().GetRenderEngine();
        if (renderEngine == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel::CreateSurface: renderEngine is nullptr");
            return nullptr;
        }
#if (defined(RS_ENABLE_GPU) && (defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)))
        auto renderContext = renderEngine->GetRenderContext();
#else
        auto renderContext = nullptr;
#endif
        if (renderContext == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel::CreateSurface: renderContext is nullptr");
            return nullptr;
        }
        renderContext->SetUpGpuContext(nullptr);
        return Drawing::Surface::MakeRenderTarget(renderContext->GetDrGPUContext(), false, info);
    }
#endif
#ifdef RS_ENABLE_VK
    if (RSSystemProperties::GetGpuApiType() == GpuApiType::VULKAN ||
        RSSystemProperties::GetGpuApiType() == GpuApiType::DDGR) {
        return Drawing::Surface::MakeRenderTarget(gpuContext_.get(), false, info);
    }
#endif

    return Drawing::Surface::MakeRasterDirect(info, address, pixelmap->GetRowBytes());
}

std::shared_ptr<RSPaintFilterCanvas> RSSurfaceCaptureTaskParallel::CreateCanvas(
    const std::shared_ptr<Drawing::Surface>& surface)
{
    if (surface == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::CreateCanvas: create surface is nullptr");
        return nullptr;
    }
    std::shared_ptr<RSPaintFilterCanvas> canvas = std::make_shared<RSPaintFilterCanvas>(surface.get());
    canvas->Scale(captureConfig_.scaleX, captureConfig_.scaleY);
    const Drawing::Rect& rect = captureConfig_.mainScreenRect;
    if (rect.GetWidth() > 0 && rect.GetHeight() > 0) {
        canvas->ClipRect({0, 0, rect.GetWidth(), rect.GetHeight()});
        canvas->Translate(0 - rect.GetLeft(), 0 - rect.GetTop());
    }
    canvas->SetDisableFilterCache(true);
    canvas->SetScreenId(screenId_);
    return canvas;
}

#ifdef RS_ENABLE_GPU
void RSSurfaceCaptureTaskParallel::SetupGpuContext()
{
    auto renderEngine = RSUniRenderThread::Instance().GetRenderEngine();
    if (renderEngine == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::SetupGpuContext: renderEngine is nullptr");
        return;
    }
    auto renderContext = renderEngine->GetRenderContext();
    gpuContext_ = renderContext != nullptr ? renderContext->GetSharedDrGPUContext() : nullptr;
    if (gpuContext_ == nullptr) {
        RS_LOGW("RSSurfaceCaptureTaskParallel::SetupGpuContext gpuContext_ is nullptr");
    }
}
#endif

int32_t RSSurfaceCaptureTaskParallel::CalPixelMapRotation()
{
    auto screenRotation = ScreenRotationMapping(screenRotation_);
    auto screenCorrection = ScreenRotationMapping(screenCorrection_);
    int32_t rotation = screenRotation - screenCorrection;
    return rotation;
}

void RSSurfaceCaptureTaskParallel::AddBlur(
    RSPaintFilterCanvas& canvas, const std::shared_ptr<Drawing::Surface>& surface, float blurRadius)
{
    Drawing::AutoCanvasRestore autoRestore(canvas, true);
    canvas.ResetMatrix();
    auto image = surface->GetImageSnapshot();
    if (!image) {
        RS_LOGE("RSSurfaceCaptureTaskParallel::AddBlur image is null");
        return;
    }
    auto hpsParam = Drawing::HpsBlurParameter(Drawing::Rect(0, 0, image->GetWidth(), image->GetHeight()),
        Drawing::Rect(0, 0, image->GetWidth(), image->GetHeight()), blurRadius, 1.f, 1.f);
    auto filter = HpsBlurFilter::GetHpsBlurFilter();
    filter.ApplyHpsBlur(canvas, image, hpsParam, 1.f);
}

#ifdef RS_ENABLE_UNI_RENDER
    std::function<void()> RSSurfaceCaptureTaskParallel::CreateSurfaceSyncCopyTask(
        std::shared_ptr<Drawing::Surface> surface, std::unique_ptr<Media::PixelMap> pixelMap, NodeId id,
        const RSSurfaceCaptureConfig& captureConfig, sptr<RSISurfaceCaptureCallback> callback,
        int32_t rotation)
{
    if (surface == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel: nodeId:[%{public}" PRIu64 "], surface is nullptr", id);
        return {};
    }
    Drawing::BackendTexture backendTexture = surface->GetBackendTexture();
    if (!backendTexture.IsValid()) {
        RS_LOGE("RSSurfaceCaptureTaskParallel: SkiaSurface bind Image failed: BackendTexture is invalid");
        return {};
    }
    auto wrapper = std::make_shared<std::tuple<std::unique_ptr<Media::PixelMap>>>();
    std::get<0>(*wrapper) = std::move(pixelMap);
    auto wrapperSf = std::make_shared<std::tuple<std::shared_ptr<Drawing::Surface>>>();
    std::get<0>(*wrapperSf) = std::move(surface);
    std::function<void()> copytask = [wrapper, captureConfig, callback, backendTexture, wrapperSf, id,
        rotation]() -> void {
        RS_TRACE_NAME_FMT("copy and send capture useDma:%d", captureConfig.useDma);
        if (callback == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: nodeId:[%{public}" PRIu64 "], callback is nullptr", id);
            return;
        }
        auto colorSpace = std::get<0>(*wrapperSf)->GetImageInfo().GetColorSpace();
        if (!backendTexture.IsValid()) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: Surface bind Image failed: BackendTexture is invalid");
            callback->OnSurfaceCapture(id, captureConfig, nullptr);
            RSUniRenderUtil::ClearNodeCacheSurface(
                std::move(std::get<0>(*wrapperSf)), nullptr, UNI_MAIN_THREAD_INDEX, 0);
            return;
        }
        auto pixelmap = std::move(std::get<0>(*wrapper));
        if (pixelmap == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: pixelmap == nullptr");
            callback->OnSurfaceCapture(id, captureConfig, nullptr);
            RSUniRenderUtil::ClearNodeCacheSurface(
                std::move(std::get<0>(*wrapperSf)), nullptr, UNI_MAIN_THREAD_INDEX, 0);
            return;
        }

        Drawing::ImageInfo info = Drawing::ImageInfo{ pixelmap->GetWidth(), pixelmap->GetHeight(),
            Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_PREMUL, colorSpace};
        Drawing::TextureOrigin textureOrigin = Drawing::TextureOrigin::BOTTOM_LEFT;
        Drawing::BitmapFormat bitmapFormat =
            Drawing::BitmapFormat{ Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_PREMUL };
        std::shared_ptr<Drawing::Surface> surface;
        auto grContext = RSBackgroundThread::Instance().GetShareGPUContext();
        if (!grContext) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: grContext == nullptr");
            callback->OnSurfaceCapture(id, captureConfig, nullptr);
            RSUniRenderUtil::ClearNodeCacheSurface(
                std::move(std::get<0>(*wrapperSf)), nullptr, UNI_MAIN_THREAD_INDEX, 0);
            return;
        }
#if defined(ROSEN_OHOS) && defined(RS_ENABLE_VK)
        DmaMem dmaMem;
        if (captureConfig.useDma &&
            (RSSystemProperties::GetGpuApiType() == GpuApiType::VULKAN ||
            RSSystemProperties::GetGpuApiType() == GpuApiType::DDGR)) {
            sptr<SurfaceBuffer> surfaceBuffer = dmaMem.GetSurfaceBuffer(info, pixelmap, captureConfig);
            if (surfaceBuffer != nullptr && colorSpace != nullptr && !colorSpace->IsSRGB()) {
                surfaceBuffer->SetSurfaceBufferColorGamut(GraphicColorGamut::GRAPHIC_COLOR_GAMUT_DISPLAY_P3);
            }
            surface = dmaMem.GetSurfaceFromSurfaceBuffer(surfaceBuffer, grContext);
            if (surface == nullptr) {
                RS_LOGE("RSSurfaceCaptureTaskParallel: GetSurfaceFromSurfaceBuffer fail.");
                callback->OnSurfaceCapture(id, captureConfig, nullptr);
                RSUniRenderUtil::ClearNodeCacheSurface(
                    std::move(std::get<0>(*wrapperSf)), nullptr, UNI_MAIN_THREAD_INDEX, 0);
                return;
            }
            auto tmpImg = std::make_shared<Drawing::Image>();
            DrawCapturedImg(*tmpImg, *surface, backendTexture, textureOrigin, bitmapFormat);
            RS_LOGI("RSSurfaceCaptureTaskParallel::Capture DMA capture success nodeId:[%{public}]" PRIu64
                "], pixelMap width: %{public}d, height: %{public}d",
                id, pixelmap->GetWidth(), pixelmap->GetHeight());
        } else {
#else
        {
#endif
            auto tmpImg = std::make_shared<Drawing::Image>();
            tmpImg->BuildFromTexture(*grContext, backendTexture.GetTextureInfo(),
                textureOrigin, bitmapFormat, colorSpace);
            if (!CopyDataToPixelMap(tmpImg, pixelmap, captureConfig,
                UniRenderEnabledType::UNI_RENDER_ENABLED_FOR_ALL, colorSpace)) {
                RS_LOGE("RSSurfaceCaptureTaskParallel: CopyDataToPixelMap failed");
                callback->OnSurfaceCapture(id, captureConfig, nullptr);
                RSUniRenderUtil::ClearNodeCacheSurface(
                    std::move(std::get<0>(*wrapperSf)), nullptr, UNI_MAIN_THREAD_INDEX, 0);
                return;
            }
        }
        if (rotation) {
            pixelmap->rotate(rotation);
        }

        RSUniRenderUtil::FlushDmaSurfaceBuffer(pixelmap.get());
        // To get dump image
        // execute "param set rosen.dumpsurfacetype.enabled 3 && setenforce 0"
        RS_LOGI("RSSurfaceCaptureTaskParallel: CopyDataToPixelMap PixelMapSamplingDump TopCenter: ARGB-0x%{public}x, "
                "LeftCenter: ARGB-0x%{public}x, Center: ARGB-0x%{public}x, RightCenter: ARGB-0x%{public}x, "
                "BottomCenter: ARGB-0x%{public}x",
                PixelMapSamplingDump(pixelmap, pixelmap->GetWidth() / 2, 0),
                PixelMapSamplingDump(pixelmap, 0, pixelmap->GetHeight() / 2),
                PixelMapSamplingDump(pixelmap, pixelmap->GetWidth() / 2, pixelmap->GetHeight() / 2),
                PixelMapSamplingDump(pixelmap, pixelmap->GetWidth() - 1, pixelmap->GetHeight() / 2),
                PixelMapSamplingDump(pixelmap, pixelmap->GetWidth() / 2, pixelmap->GetHeight() - 1));
        RSBaseRenderUtil::WritePixelMapToPng(*pixelmap);
        pixelmap->SetMemoryName("RSSurfaceCaptureForClient");
        callback->OnSurfaceCapture(id, captureConfig, pixelmap.get());
        RS_LOGI("RSSurfaceCaptureTaskParallel::Capture capture success nodeId:[%{public}]" PRIu64
            "], pixelMap width: %{public}d, height: %{public}d",
            id, pixelmap->GetWidth(), pixelmap->GetHeight());
        RSBackgroundThread::Instance().CleanGrResource();
        RSUniRenderUtil::ClearNodeCacheSurface(
            std::move(std::get<0>(*wrapperSf)), nullptr, UNI_MAIN_THREAD_INDEX, 0);
    };
    return copytask;
}
#endif

#ifdef RS_ENABLE_UNI_RENDER
bool RSSurfaceCaptureTaskParallel::CopyDataToPixelIfDMA(std::shared_ptr<WrapperPara> wrapper,
    const std::unique_ptr<Media::PixelMap>& pixelMap, sptr<RSISurfaceCaptureCallback> callback,
    const CopyTaskParameters& para, bool isHdrPixelMap)
{
    if (wrapper == nullptr || pixelMap == nullptr || wrapper->surface == nullptr) {
        return false;
    }
    OHOS::ColorManager::ColorSpaceName colorSpaceName = pixelMap->InnerGetGrColorSpace().GetColorSpaceName();
    auto colorType = isHdrPixelMap ?
        Drawing::ColorType::COLORTYPE_RGBA_F16 : Drawing::ColorType::COLORTYPE_RGBA_8888;
    auto colorSpace = wrapper->surface->GetImageInfo().GetColorSpace();
    Drawing::ImageInfo info = Drawing::ImageInfo{ pixelMap->GetWidth(), pixelMap->GetHeight(),
        colorType, Drawing::ALPHATYPE_PREMUL, colorSpace};
    Drawing::TextureOrigin textureOrigin = Drawing::TextureOrigin::BOTTOM_LEFT;
    Drawing::BitmapFormat bitmapFormat = Drawing::BitmapFormat{ colorType, Drawing::ALPHATYPE_PREMUL };
    auto backendTexture = wrapper->backendTexture;
    auto grContext = RSBackgroundThread::Instance().GetShareGPUContext();
    if (!grContext) {
        return false;
    }
#if defined(ROSEN_OHOS) && defined(RS_ENABLE_VK)
    DmaMem dmaMem;
    if (para.captureConfig.useDma &&
        (RSSystemProperties::GetGpuApiType() == GpuApiType::VULKAN ||
            RSSystemProperties::GetGpuApiType() == GpuApiType::DDGR)) {
        sptr<SurfaceBuffer> surfaceBuffer = dmaMem.GetSurfaceBuffer(info, pixelMap, para.captureConfig, isHdrPixelMap);
        if (surfaceBuffer != nullptr && colorSpace != nullptr && !colorSpace->IsSRGB()) {
            surfaceBuffer->SetSurfaceBufferColorGamut(GraphicColorGamut::GRAPHIC_COLOR_GAMUT_DISPLAY_P3);
        }
        std::shared_ptr<Drawing::Surface> surface = dmaMem.GetSurfaceFromSurfaceBuffer(surfaceBuffer, grContext);
        if (surface == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: GetSurfaceFromSurfaceBuffer fail.");
            return false;
        }
        auto tmpImg = std::make_shared<Drawing::Image>();
        DrawCapturedImg(*tmpImg, *surface, backendTexture, textureOrigin, bitmapFormat);
    } else {
#else
        {
#endif
        auto tmpImg = std::make_shared<Drawing::Image>();
        tmpImg->BuildFromTexture(*grContext, backendTexture.GetTextureInfo(),
            textureOrigin, bitmapFormat, colorSpace);
        if (!CopyDataToPixelMap(tmpImg, pixelMap, para.captureConfig,
                UniRenderEnabledType::UNI_RENDER_ENABLED_FOR_ALL, colorSpace)) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: CopyDataToPixelMap failed");
            return false;
        }
    }
    return true;
}
#ifdef USE_VIDEO_PROCESSING_ENGINE
void RSSurfaceCaptureTaskParallel::SetMetadata(const std::unique_ptr<Media::PixelMap>& pixelMap, uint32_t value)
{
    SurfaceBuffer* buffer = reinterpret_cast<SurfaceBuffer*>(pixelMap->GetFd());
    if (buffer == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel: SetMeatadata failed buffer nullptr");
        return;
    }
    std::vector<uint8_t> metadata;
    metadata.resize(sizeof(value));
    errno_t ret = memcpy_s(metadata.data(), metadata.size(), &value, sizeof(value));
    if (ret != EOK) {
        RS_LOGE("RSSurfaceCaptureTaskParallel: SetMeatadata memcpy_s failed %{public}d", ret);
        return;
    }
    uint32_t err = buffer->SetMetadata(Media::VideoProcessingEngine::ATTRKEY_HDR_METADATA_TYPE, metadata);
    RS_LOGI("RSSurfaceCaptureTaskParallel: SetMeatadata %{public}u with %{public}u", value, err);
}
 
void RSSurfaceCaptureTaskParallel::SetMetadata(const std::unique_ptr<Media::PixelMap>& pixelMap,
    const OHOS::Media::VideoProcessingEngine::CM_ColorSpaceInfo &colorspaceInfo)
{
    SurfaceBuffer* buffer = reinterpret_cast<SurfaceBuffer*>(pixelMap->GetFd());
    if (buffer == nullptr) {
        RS_LOGE("RSSurfaceCaptureTaskParallel: SetMetadata colorSpace failed buffer nullptr");
        return;
    }
    std::vector<uint8_t> metadata;
    metadata.resize(sizeof(OHOS::Media::VideoProcessingEngine::CM_ColorSpaceInfo));
    errno_t ret = memcpy_s(metadata.data(), metadata.size(), &colorspaceInfo,
        sizeof(OHOS::Media::VideoProcessingEngine::CM_ColorSpaceInfo));
    if (ret != EOK) {
        RS_LOGE("RSSurfaceCaptureTaskParallel: SetMetadata colorSpace memcpy_s failed %{public}d", ret);
        return;
    }
    uint32_t err = buffer->SetMetadata(Media::VideoProcessingEngine::ATTRKEY_COLORSPACE_INFO, metadata);
    RS_LOGI("RSSurfaceCaptureTaskParallel: SetMetadata colorSpace %{public}d %{public}d %{public}d %{public}d with "
        "%{public}u", static_cast<int>(colorspaceInfo.primaries), static_cast<int>(colorspaceInfo.transfunc) ,
        static_cast<int>(colorspaceInfo.matrix), static_cast<int>(colorspaceInfo.range), err);
}
#endif
void RSSurfaceCaptureTaskParallel::CopyDataToPixelTaskIfDMA(
    std::shared_ptr<WrapperPara> wrapper, std::shared_ptr<WrapperPara> hdrWrapper,
    sptr<RSISurfaceCaptureCallback> callback, const CopyTaskParameters& para)
{
    if (callback == nullptr) {
        return;
    }
    RS_TRACE_NAME_FMT("RSSurfaceCaptureTaskParallel::CopyDataToPixelTaskIfDMA useDma:%d", para.captureConfig.useDma);
    std::unique_ptr<Media::PixelMap> hdrPixelMap = nullptr;
    if (hdrWrapper != nullptr && hdrWrapper->pixelMap != nullptr && hdrWrapper->surface != nullptr) {
        RS_TRACE_NAME("RSSurfaceCaptureTaskParallel Copy HDR");
        RS_LOGI("RSSurfaceCaptureTaskParallel: hdrPixelMap copy");
        hdrPixelMap = std::move(hdrWrapper->pixelMap);
        if (hdrPixelMap == nullptr || !CopyDataToPixelIfDMA(hdrWrapper, hdrPixelMap, callback, para, true)) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: hdrPixelMap == nullptr or copy failed");
            callback->OnSurfaceCaptureHDR(para.id, para.captureConfig, nullptr, nullptr);
            RSUniRenderUtil::ClearNodeCacheSurface(std::move(hdrWrapper->surface), nullptr, UNI_MAIN_THREAD_INDEX, 0);
            return;
        }
        if (para.rotation) {
            hdrPixelMap->rotate(para.rotation);
        }
        RSUniRenderUtil::FlushDmaSurfaceBuffer(hdrPixelMap.get());
        // To get dump image
        // execute "param set rosen.dumpsurfacetype.enabled 3 && setenforce 0"
        hdrPixelMap->SetMemoryName("RSSurfaceCaptureForClientHdr");
#ifdef USE_VIDEO_PROCESSING_ENGINE
        SetMetadata(hdrPixelMap, static_cast<uint32_t>(CM_HDR_Metadata_Type::CM_IMAGE_HDR_VIVID_SINGLE));
        SetMetadata(hdrPixelMap, COLORSPACE_INFO_HDR_BT2020_HLG);
#endif
    }
    std::unique_ptr<Media::PixelMap> pixelmap = nullptr;
    if (wrapper != nullptr && wrapper->pixelMap != nullptr && wrapper->surface != nullptr) {
        RS_TRACE_NAME("RSSurfaceCaptureTaskParallel Copy SDR");
        RS_LOGI("RSSurfaceCaptureTaskParallel: sdrPixelMap copy");
        pixelmap = std::move(wrapper->pixelMap);
        if (wrapper == nullptr || !CopyDataToPixelIfDMA(wrapper, pixelmap, callback, para, false)) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: pixelmap == nullptr or copy failed");
            callback->OnSurfaceCaptureHDR(para.id, para.captureConfig, nullptr, nullptr);
            RSUniRenderUtil::ClearNodeCacheSurface(std::move(wrapper->surface), nullptr, UNI_MAIN_THREAD_INDEX, 0);
            return;
        }
        if (para.rotation) {
            pixelmap->rotate(para.rotation);
        }
        RSUniRenderUtil::FlushDmaSurfaceBuffer(pixelmap.get());
        // To get dump image
        // execute "param set rosen.dumpsurfacetype.enabled 3 && setenforce 0"
        pixelmap->SetMemoryName("RSSurfaceCaptureForClient");
#ifdef USE_VIDEO_PROCESSING_ENGINE
        SetMetadata(pixelmap, static_cast<uint32_t>(CM_HDR_Metadata_Type::CM_IMAGE_HDR_VIVID_DUAL));
        SetMetadata(pixelmap, COLORSPACE_INFO_SDR_P3_SRGB);
#endif
    }
    RS_LOGI("RSSurfaceCaptureTaskParallel: PixelMap copy success");
    callback->OnSurfaceCaptureHDR(para.id, para.captureConfig, pixelmap.get(), hdrPixelMap.get());
    RSBackgroundThread::Instance().CleanGrResource();
    RSUniRenderUtil::ClearNodeCacheSurface(std::move(wrapper->surface), nullptr, UNI_MAIN_THREAD_INDEX, 0);
    RSUniRenderUtil::ClearNodeCacheSurface(std::move(hdrWrapper->surface), nullptr, UNI_MAIN_THREAD_INDEX, 0);
}
std::function<void()> RSSurfaceCaptureTaskParallel::CreateHdrSurfaceSyncCopyTask(
    std::shared_ptr<Drawing::Surface> surface, std::shared_ptr<Drawing::Surface> hdrSurface,
    sptr<RSISurfaceCaptureCallback> callback, const CopyTaskParameters& para)
{
    Drawing::BackendTexture backendTexture(false);
    if (surface != nullptr) {
        backendTexture = surface->GetBackendTexture();
        if (!backendTexture.IsValid()) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: SkiaSurface bind Image failed: backendTexture is invalid");
            return {};
        }
    }
 
    Drawing::BackendTexture backendHdrTexture(false);
    if (hdrSurface != nullptr) {
        backendHdrTexture = hdrSurface->GetBackendTexture();
        if (!backendHdrTexture.IsValid()) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: SkiaSurface bind Image failed: backendHdrTexture is invalid");
            return {};
        }
    }
 
    auto wrapper = std::make_shared<WrapperPara>();
    bool canGetPixelMap = rsCapturePixelMap_ != nullptr && rsCapturePixelMap_->pixelMap_ != nullptr &&
        rsCaptureHDRPixelMap_ != nullptr && rsCaptureHDRPixelMap_->pixelMap_ != nullptr;
    if (!canGetPixelMap) {
        return;
    }
    wrapper->pixelMap = std::move(rsCapturePixelMap_->pixelMap_);
    wrapper->surface = surface;
    wrapper->backendTexture = backendTexture;
    auto hdrWrapper = std::make_shared<WrapperPara>();
    hdrWrapper->pixelMap = std::move(rsCaptureHDRPixelMap_->pixelMap_);
    hdrWrapper->surface = hdrSurface;
    hdrWrapper->backendTexture = backendHdrTexture;
    std::function<void()> copytask = [wrapper, hdrWrapper, para, callback]() -> void {
        RS_TRACE_NAME_FMT("copy and send capture useDma hdr:%d", para.captureConfig.useDma);
        if (callback == nullptr) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: nodeId:[%{public}" PRIu64 "], callback is nullptr", para.id);
            return;
        }
 
        if (!wrapper->backendTexture.IsValid() && !hdrWrapper->backendTexture.IsValid()) {
            RS_LOGE("RSSurfaceCaptureTaskParallel: Surface bind Image failed: BackendTexture is invalid");
            callback->OnSurfaceCaptureHDR(para.id, para.captureConfig, nullptr, nullptr);
            RSUniRenderUtil::ClearNodeCacheSurface(
                std::move(wrapper->surface), nullptr, UNI_MAIN_THREAD_INDEX, 0);
            return;
        }
        CopyDataToPixelTaskIfDMA(wrapper, hdrWrapper, callback, para);
    };
    return copytask;
}
#endif

#if defined(ROSEN_OHOS) && defined(RS_ENABLE_VK)
DmaMem::~DmaMem()
{
    ReleaseDmaMemory();
}

void DmaMem::ReleaseDmaMemory()
{
    if (nativeWindowBuffer_ != nullptr) {
        DestroyNativeWindowBuffer(nativeWindowBuffer_);
        nativeWindowBuffer_ = nullptr;
    }
}

sptr<SurfaceBuffer> DmaMem::DmaMemAlloc(Drawing::ImageInfo &dstInfo, const std::unique_ptr<Media::PixelMap>& pixelmap,
    bool isHdrPixelMap)
{
#if defined(_WIN32) || defined(_APPLE) || defined(A_PLATFORM) || defined(IOS_PLATFORM)
    RS_LOGE("Unsupport dma mem alloc");
    return nullptr;
#else
    if (pixelmap == nullptr) {
        RS_LOGE("DmaMem::DmaMemAlloc: pixelmap is nullptr");
        return nullptr;
    }
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    if (!surfaceBuffer) {
        RS_LOGE("DmaMem::DmaMemAlloc: surfaceBuffer create failed");
        return nullptr;
    }
    auto format = isHdrPixelMap ? HDR_GRAPHIC_PIXEL_FMT : GRAPHIC_PIXEL_FMT_RGBA_8888;
    BufferRequestConfig requestConfig = {
        .width = dstInfo.GetWidth(),
        .height = dstInfo.GetHeight(),
        .strideAlignment = 0x8, // set 0x8 as default value to alloc SurfaceBufferImpl
        .format = format, // PixelFormat
        .usage = BUFFER_USAGE_CPU_READ | BUFFER_USAGE_HW_RENDER | BUFFER_USAGE_HW_TEXTURE |
            BUFFER_USAGE_MEM_DMA | BUFFER_USAGE_MEM_MMZ_CACHE,
        .timeout = 0,
        .colorGamut = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB,
        .transform = GraphicTransformType::GRAPHIC_ROTATE_NONE,
    };
    GSError ret = surfaceBuffer->Alloc(requestConfig);
    if (ret != GSERROR_OK) {
        RS_LOGE("DmaMem::DmaMemAlloc: surfaceBuffer alloc failed, %{public}s", GSErrorStr(ret).c_str());
        return nullptr;
    }
    void* nativeBuffer = surfaceBuffer.GetRefPtr();
    OHOS::RefBase *ref = reinterpret_cast<OHOS::RefBase *>(nativeBuffer);
    ref->IncStrongRef(ref);
    int32_t bufferSize = pixelmap->GetByteCount();
    pixelmap->SetPixelsAddr(surfaceBuffer->GetVirAddr(), nativeBuffer, bufferSize,
        Media::AllocatorType::DMA_ALLOC, nullptr);
    return surfaceBuffer;
#endif
}

static inline void DeleteVkImage(void *context)
{
    NativeBufferUtils::VulkanCleanupHelper *cleanupHelper =
        static_cast<NativeBufferUtils::VulkanCleanupHelper *> (context);
    if (cleanupHelper != nullptr) {
        cleanupHelper->UnRef();
    }
}

sptr<SurfaceBuffer> DmaMem::GetSurfaceBuffer(Drawing::ImageInfo& dstInfo,
    const std::unique_ptr<Media::PixelMap>& pixelMap, const RSSurfaceCaptureConfig& captureConfig,
    bool isHdrPixelMap)
{
    if (captureConfig.isClientPixelMap) {
        void* nativeBuffer = pixelMap->GetFd();
        if (nativeBuffer == nullptr) {
            RS_LOGE("DmaMem::GetSurfaceBuffer nativeBuffer is nullptr");
            return nullptr;
        }
        SurfaceBuffer* surfaceBufferRawptr = static_cast<SurfaceBuffer*>(nativeBuffer);
        Sptr<SurfaceBuffer> surfaceBuffer(surfaceBufferRawptr);
        return surfaceBuffer;
    }
    return DmaMemAlloc(info, pixelMap, isHdrPixelMap);
}

std::shared_ptr<Drawing::Surface> DmaMem::GetSurfaceFromSurfaceBuffer(
    sptr<SurfaceBuffer> surfaceBuffer, std::shared_ptr<Drawing::GPUContext> gpuContext)
{
    if (surfaceBuffer == nullptr || gpuContext == nullptr) {
        RS_LOGE("GetSurfaceFromSurfaceBuffer surfaceBuffer or gpuContext is nullptr");
        return nullptr;
    }
    if (nativeWindowBuffer_ == nullptr) {
        nativeWindowBuffer_ = CreateNativeWindowBufferFromSurfaceBuffer(&surfaceBuffer);
        if (!nativeWindowBuffer_) {
            RS_LOGE("DmaMem::GetSurfaceFromSurfaceBuffer: nativeWindowBuffer_ is nullptr");
            return nullptr;
        }
    }

    Drawing::BackendTexture backendTextureTmp =
        NativeBufferUtils::MakeBackendTextureFromNativeBuffer(nativeWindowBuffer_,
            surfaceBuffer->GetWidth(), surfaceBuffer->GetHeight());
    if (!backendTextureTmp.IsValid()) {
        return nullptr;
    }

    auto vkTextureInfo = backendTextureTmp.GetTextureInfo().GetVKTextureInfo();
    if (vkTextureInfo == nullptr) {
        return nullptr;
    }
    vkTextureInfo->imageUsageFlags = vkTextureInfo->imageUsageFlags | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    auto cleanUpHelper = new NativeBufferUtils::VulkanCleanupHelper(RsVulkanContext::GetSingleton(),
        vkTextureInfo->vkImage, vkTextureInfo->vkAlloc.memory);
    if (cleanUpHelper == nullptr) {
        return nullptr;
    }
    // attention: cleanUpHelper will be delete by NativeBufferUtils::DeleteVkImage, don't delete again
    auto colorSpace =
        RSBaseRenderEngine::ConvertColorGamutToDrawingColorSpace(surfaceBuffer->GetSurfaceBufferColorGamut());
    auto colorType = surfaceBuffer->GetFormat() == HDR_GRAPHIC_PIXEL_FMT ? Drawing::ColorType::COLORTYPE_RGBA_F16 :
        Drawing::ColorType::COLORTYPE_RGBA_8888;
    auto drawingSurface = Drawing::Surface::MakeFromBackendTexture(
        gpuContext.get(),
        backendTextureTmp.GetTextureInfo(),
        Drawing::TextureOrigin::TOP_LEFT,
        1, colorType, colorSpace,
        NativeBufferUtils::DeleteVkImage, cleanUpHelper);
    return drawingSurface;
}
#endif
} // namespace Rosen
} // namespace OHOS
