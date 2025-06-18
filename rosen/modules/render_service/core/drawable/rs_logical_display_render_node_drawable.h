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

#ifndef RENDER_SERVICE_DRAWABLE_RS_SCREEN_RENDER_NODE_DRAWABLE_H
#define RENDER_SERVICE_DRAWABLE_RS_SCREEN_RENDER_NODE_DRAWABLE_H

#include <memory>

#include "common/rs_common_def.h"

#include "drawable/rs_render_node_drawable.h"
#include "drawable/rs_screen_render_node_drawable.h"
#include "params/rs_render_thread_params.h"
#include "params/rs_logical_display_render_params.h"
#include "pipeline/render_thread/rs_uni_render_virtual_processor.h"
#include "pipeline/rs_render_node.h"

namespace OHOS::Rosen {
namespace DrawableV2 {
class RSLogicalDisplayRenderNodeDrawable : public RSRenderNodeDrawable {
public:
    ~RSLogicalDisplayRenderNodeDrawable() override = default;

    static RSRenderNodeDrawable::Ptr OnGenerate(std::shared_ptr<const RSRenderNode> node);

    void OnDraw(Drawing::Canvas& canvas) override;
    void OnCapture(Drawing::Canvas& canvas) override;

    void SetCanvasBlack(RSProcessor& processor);
    void SetSecurityMask(RSProcessor& processor);
    void CheckDirtyRefresh(CompositeType type, bool hasSecLayerInVisibleRect);
    void ScaleAndRotateMirrorForWiredScreen(RSLogicalDisplayRenderNodeDrawable& mirroredDrawable);

    void WiredScreenProjection(RSLogicalDisplayRenderParams& params, std::shared_ptr<RSProcessor> processor);
    void DrawMirror(RSLogicalDisplayRenderParams& params, std::shared_ptr<RSUniRenderVirtualProcessor> virtualProcesser,
        DrawFuncPtr drawFunc, RSRenderThreadParams& uniParam);
    void DrawMirrorCopy(RSLogicalDisplayRenderNodeDrawable& mirrorDrawable, RSLogicalDisplayRenderParams& params,
        std::shared_ptr<RSUniRenderVirtualProcessor> virtualProcesser, RSRenderThreadParams& uniParam);
    void DrawWiredMirrorCopy(RSLogicalDisplayRenderNodeDrawable& mirroredDrawable);
    void DrawWiredMirrorOnDraw(RSLogicalDisplayRenderNodeDrawable& mirroredDrawable, RSLogicalDisplayRenderParams& params);
    void DrawMirrorScreen(RSLogicalDisplayRenderParams& params,
        std::shared_ptr<RSProcessor> processor);
    int32_t GetSpecialLayerType(RSLogicalDisplayRenderParams& params, bool isSecLayerInVisivleRect = true);
    void UpdateSlrScale(ScreenInfo& screenInfo, RSLogicalDisplayRenderParams* params = nullptr);
    void SetOriginScreenRotation(const ScreenRotation& rotate)
    {
        originScreenRotation_ = rotate;
        isFirstTimeToProcessor_ = false;
    }

    ScreenRotation GetOriginScreenRotation() const
    {
        return originScreenRotation_;
    }

    bool IsFirstTimeToProcessor() const
    {
        return isFirstTimeToProcessor_;
    }

    void RotateMirrorCanvas(ScreenRotation& rotation, float width, float height);
protected:
    explicit RSLogicalDisplayRenderNodeDrawable(std::shared_ptr<const RSRenderNode>&& node);

private:
    void PrepareOffscreenRender(const RSLogicalDisplayRenderNodeDrawable& displayDrawable,
        bool useFixedSize = false);
    void FinishOffscreenRender(const Drawing::SamplingOptions& sampling,
        bool isSamplingOn = false);
    std::vector<RectI> CalculateVirtualDirtyForWiredScreen(
        RSScreenRenderNodeDrawable& curScreenDrawable, Drawing::Matrix canvasMatrix);
    std::vector<RectI> CalculateVirtualDirty(std::shared_ptr<RSUniRenderVirtualProcessor> virtualProcesser,
        RSScreenRenderNodeDrawable& curScreenDrawable, RSLogicalDisplayRenderParams& params,
        Drawing::Matrix canvasMatrix);
    void UpdateDisplayDirtyManager(std::shared_ptr<RSDirtyManager> dirtyManager, int32_t bufferage, bool useAlignedDirtyRegion = false);
    void DrawHardwareEnabledNodes(Drawing::Canvas& canvas, RSLogicalDisplayRenderParams& params);
    void DrawAddtionalContent(RSPaintFilterCanvas& canvas);
    void DrawWatermarkIfNeed(RSPaintFilterCanvas& canvas);

    void MirrorRedrawDFX(bool mirrorRedraw, ScreenId screenId);

    using AncestorParams = std::pair<RSScreenRenderNodeDrawable*, RSScreenRenderParams*>;
    AncestorParams GetScreenParams(RSRenderParams& params);
    using MirrorSourceParams = std::pair<RSLogicalDisplayRenderNodeDrawable*, RSLogicalDisplayRenderParams*>;
    MirrorSourceParams GetMirrorSourceParams(RSRenderParams& params);

    ScreenRotation originScreenRotation_ = ScreenRotation::INVALID_SCREEN_ROTATION;
    bool useFixedOffscreenSurfaceSize_ = false;
    int32_t offscreenTranslateX_ = 0;
    int32_t offscreenTranslateY_ = 0;
    std::shared_ptr<Drawing::Surface> offscreenSurface_ = nullptr; // temporarily holds offscreen surface
    std::shared_ptr<RSPaintFilterCanvas> offscreenCanvas_ = nullptr;
    mutable std::shared_ptr<RSPaintFilterCanvas> curCanvas_ = nullptr;
    std::shared_ptr<RSPaintFilterCanvas> canvasBackup_ = nullptr; // backup current canvas before offscreen render
    std::unordered_set<NodeId> currentBlackList_ = {};
    std::unordered_set<NodeType> currentTypeBlackList_ = {};
    std::unordered_set<NodeId> lastBlackList_ = {};
    std::unordered_set<NodeType> lastTypeBlackList_ = {};

    using Registrar = RenderNodeDrawableRegistrar<RSRenderNodeType::DISPLAY_NODE, OnGenerate>;
    static Registrar instance_;
    std::shared_ptr<RSSurfaceHandler> surfaceHandler_ = nullptr;
    bool curSecExemption_ = false;
    bool lastSecExemption_ = false;
    std::shared_ptr<Drawing::Image> cacheImgForCapture_ = nullptr;
    int32_t specialLayerType_ = 0;
    bool castScreenEnableSkipWindow_ = false;
    bool isDisplayNodeSkip_ = false;
    bool isDisplayNodeSkipStatusChanged_ = false;
    Drawing::Matrix lastMatrix_;
    Drawing::Matrix lastMirrorMatrix_;
    Drawing::Matrix visibleClipRectMatrix_;
    std::shared_ptr<RSLogicalDisplayRenderNodeDrawable> mirrorSourceDrawable_ = nullptr;
    uint64_t virtualSurfaceUniqueId_ = 0;
    bool resetRotate_ = false;
    bool isFirstTimeToProcessor_ = true;
    // dirty manager
    std::shared_ptr<RSDirtyRegionManager> syncDirtyManager_ = nullptr;
    std::vector<RectI> dirtyRects_;

    // surface create in render thread
    static constexpr uint32_t BUFFER_SIZE = 4;
    bool surfaceCreated_ = false;
    std::shared_ptr<RSSurface> surface_ = nullptr;
    std::shared_ptr<RSSurface> virtualSurface_ = nullptr;
    std::unique_ptr<RSSLRScaleFunction> slrScale_;

    static std::shared_ptr<Drawing::RuntimeEffect> brightnessAdjustmentShaderEffect_;

    std::shared_ptr<RSSLRScaleFunction> scaleManager_ = nullptr;
    bool isMirrorSLRCopy_ = false;
#ifndef ROSEN_CROSS_PLATFORM
    sptr<IBufferConsumerListener> consumerListener_ = nullptr;
#endif
    int64_t lastRefreshTime_ = 0;
    bool virtualDirtyRefresh_ = false;
    bool enableVisibleRect_ = false;
    Drawing::RectI curVisibleRect_;
    Drawing::RectI lastVisibleRect_;
    int32_t offscreenTranslateX_ = 0;
    int32_t offscreenTranslateY_ = 0;

    bool isRenderSkipIfScreenOff_ = false;
    bool hardCursorLastCommitSuccess_ = false;

    // mirror screen drawing path dfx
    bool mirrorRedraw_ = false;
};
} // namespace DrawableV2
} // namespace OHOS::Rosen
#endif // RENDER_SERVICE_DRAWABLE_RS_SCREEN_RENDER_NODE_DRAWABLE_H