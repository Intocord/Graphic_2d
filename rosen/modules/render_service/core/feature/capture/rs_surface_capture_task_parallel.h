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

#ifndef RS_SURFACE_CAPTURE_TASK_PARALLEL
#define RS_SURFACE_CAPTURE_TASK_PARALLEL
#define EGL_EGLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES

#include "drawable/rs_render_node_drawable.h"
#include "feature/capture/rs_surface_capture_task.h"
#include "pixel_map.h"
#include "system/rs_system_parameters.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
#if defined(ROSEN_OHOS) && defined(RS_ENABLE_VK)
class DmaMem {
public:
    DmaMem() = default;
    ~DmaMem();
    sptr<SurfaceBuffer> DmaMemAlloc(Drawing::ImageInfo &dstInfo, const std::unique_ptr<Media::PixelMap>& pixelMap,
    bool isHdrPixelMap = false);
    std::shared_ptr<Drawing::Surface> GetSurfaceFromSurfaceBuffer(sptr<SurfaceBuffer> surfaceBuffer,
        std::shared_ptr<Drawing::GPUContext> gpuContext);
    void ReleaseDmaMemory();
    sptr<SurfaceBuffer> GetSurfaceBuffer(Drawing::ImageInfo& dstInfo, const std::unique_ptr<Media::PixelMap>& pixelMap,
        const RSSurfaceCaptureConfig& captureConfig, bool isHdrPixelMap = false);
private:
    OHNativeWindowBuffer* nativeWindowBuffer_ = nullptr;
};
#endif

struct CopyTaskParameters {
    NodeId id = 0;
    int32_t rotation = 0;
    RSSurfaceCaptureConfig captureConfig;
};

struct WrapperPara {
    std::unique_ptr<Media::PixelMap> pixelMap = nullptr;
    std::shared_ptr<Drawing::Surface> surface = nullptr;
    Drawing::BackendTexture backendTexture;
};

enum CM_HDR_Metadata_Type {
    CM_METADATA_NONE,
    CM_VIDEO_HLG,               //HLG
    CM_VIDEO_HDR10,             //HDR10
    CM_VIDEO_HDR_VIVID,         //video HDR vivid
    CM_VIDEO_HDR_VIVID_DUAL,
    CM_IMAGE_HDR_VIVID_SINGLE,
    CM_IMAGE_HDR_ISO_DUAL,
    CM_IMAGE_HDR_ISO_SINGLE,   
};

class RSSurfaceCaptureTaskParallel {
public:
    explicit RSSurfaceCaptureTaskParallel(NodeId nodeId, const RSSurfaceCaptureConfig& captureConfig,
        std::shared_ptr<RSCapturePixelMap> rsCapturePixelMap): nodeId_(nodeId), captureConfig_(captureConfig),
        rsCapturePixelMap_(rsCapturePixelMap) {}
    ~RSSurfaceCaptureTaskParallel() = default;

    // Confirm whether the node is occlusive which should apply modifiers
    static void CheckModifiers(NodeId id, bool useCurWindow);
    // Do capture pipeline task
    static void Capture(sptr<RSISurfaceCaptureCallback> callback, const RSSurfaceCaptureParam& captureParam,
        std::shared_ptr<RSCapturePixelMap> rsCapturePixelMap);

#ifdef RS_ENABLE_UNI_RENDER
    static std::function<void()> CreateSurfaceSyncCopyTask(std::shared_ptr<Drawing::Surface> surface,
        std::unique_ptr<Media::PixelMap> pixelMap, NodeId id, const RSSurfaceCaptureConfig& captureConfig,
        sptr<RSISurfaceCaptureCallback> callback, int32_t rotation = 0);

    static bool CopyDataToPixelIfDMA(std::shared_ptr<WrapperPara> wrapper,
        const std::unique_ptr<Media::PixelMap>& pixelMap, sptr<RSISurfaceCaptureCallback> callback,
        const CopyTaskParameters& para, bool isHdrPixelMap = false);

    static void CopyDataToPixelTaskIfDMA(std::shared_ptr<WrapperPara> wrapper,
        std::shared_ptr<WrapperPara> hdrWrapper, sptr<RSISurfaceCaptureCallback> callback,
        const CopyTaskParameters& para);

    std::function<void()> CreateHdrSurfaceSyncCopyTask(std::shared_ptr<Drawing::Surface> surface,
        std::shared_ptr<Drawing::Surface> hdrSurface, sptr<RSISurfaceCaptureCallback> callback,
        const CopyTaskParameters& para);
#endif

    bool CreateResources();

    bool Run(sptr<RSISurfaceCaptureCallback> callback, const RSSurfaceCaptureParam& captureParam);
    std::shared_ptr<RSSurfaceRenderNode> GetCaptureSurfaceNode(const std::shared_ptr<RSRenderNode>& node);

    static void ClearCacheImageByFreeze(NodeId id);

private:
    bool OnCapture(const std::shared_ptr<Drawing::Surface>& surface, const RSSurfaceCaptureParam& captureParam,
        RSSurfaceRenderParams* curNodeParams, bool isHdrOn = false);

    std::shared_ptr<Drawing::Surface> CreateSurface(const std::unique_ptr<Media::PixelMap>& pixelmap,
        std::shared_ptr<Drawing::ColorSpace>& colorSpace, bool isHdrPixelMap = false);

    std::shared_ptr<RSPaintFilterCanvas> CreateCanvas(const std::shared_ptr<Drawing::Surface>& surface);

    std::unique_ptr<Media::PixelMap> CreatePixelMapBySurfaceNode(std::shared_ptr<RSSurfaceRenderNode> node,
        OHOS::Media::PixelFormat type = OHOS::Media::PixelFormat::UNKNOWN);

    std::unique_ptr<Media::PixelMap> CreatePixelMapByDisplayNode(std::shared_ptr<RSDisplayRenderNode> node,
        OHOS::Media::PixelFormat type = OHOS::Media::PixelFormat::UNKNOWN);
#if (defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)) && \
    (defined(RS_ENABLE_EGLIMAGE) && defined(RS_ENABLE_UNI_RENDER))
    bool CopySurfaceDataToPixelMap(const std::shared_ptr<Drawing::Surface>& surface,
        const std::shared_ptr<RSCapturePixelMap>& pixelmap, const std::shared_ptr<Drawing::ColorSpace>& colorSpace);
#endif
    void RotatePixelAndOnCallBack(sptr<RSISurfaceCaptureCallback> callback,
        std::shared_ptr<RSCapturePixelMap> pixelmap, std::shared_ptr<RSCapturePixelMap> hdrPixelmap);
    
    bool CreateResourcesForClientPixelMap(const std::shared_ptr<RSRenderNode>& node);

    void AddBlur(RSPaintFilterCanvas& canvas, const std::shared_ptr<Drawing::Surface>& surface, float blurRadius);

    void SetupGpuContext();
    void SetSurfaceCaptureColorSpace(const std::shared_ptr<RSSurfaceRenderNode>& node,
        const std::unique_ptr<Media::PixelMap>& pixelMap);
    int32_t CalPixelMapRotation();

#ifdef USE_VIDEO_PROCESSING_ENGINE
    static void SetMetadata(const std::unique_ptr<Media::PixelMap>& pixelMap, uint32_t value);
    static void SetMetadata(const std::unique_ptr<Media::PixelMap>& pixelMap,
        const OHOS::Media::VideoProcessingEngine::CM_ColorSpaceInfo& colorspaceInfo);
#endif

    std::shared_ptr<DrawableV2::RSRenderNodeDrawable> surfaceNodeDrawable_ = nullptr;
    std::shared_ptr<DrawableV2::RSRenderNodeDrawable> displayNodeDrawable_ = nullptr;
    std::shared_ptr<RSSurfaceRenderNode> surfaceNode_ = nullptr;
    NodeId nodeId_;
    RSSurfaceCaptureConfig captureConfig_;
    std::shared_ptr<Drawing::ColorSpace> colorSpace_ = nullptr;
    std::shared_ptr<Drawing::ColorSpace> hdrColorSpace_ = nullptr;
    ScreenRotation screenCorrection_ = ScreenRotation::ROTATION_0;
    ScreenRotation screenRotation_ = ScreenRotation::ROTATION_0;
    std::shared_ptr<RSCapturePixelMap> rsCapturePixelMap_;
    std::shared_ptr<RSCapturePixelMap> rsCaptureHDRPixelMap_;
    ScreenId screenId_ = INVALID_SCREEN_ID;
    int32_t finalRotationAngle_ = RS_ROTATION_0;
    std::shared_ptr<Drawing::ColorSpace> colorSpace_ = nullptr;
    bool inline IsCaptureSurfaceShouldPaint(const std::shared_ptr<RSSurfaceRenderNode>& surfaceNode)
    {
        if (!surfaceNode->ShouldPaint()) {
            RS_LOGW("RSSurfaceCaptureTaskParallel::CreateResources: curNode should not paint!");
            return false;
        }
        if (surfaceNode->GetSortedChildren()->size() == 0) {
            RS_LOGW("RSSurfaceCaptureTaskParallel::CreateResources: curNode has no childrenList!");
        }
        return true;
    }

    bool inline IsCaptureConfigValid(const RSSurfaceCaptureConfig& captureConfig)
    {
        if (ROSEN_EQ(captureConfig.scaleX, 0.f) || ROSEN_EQ(captureConfig.scaleY, 0.f) ||
            captureConfig.scaleX < 0.f || captureConfig.scaleY < 0.f ||
            captureConfig.scaleX > 1.f || captureConfig.scaleY > 1.f) {
            return false;
        }
        return true;
    }

    // only used for RSUniRenderThread
    std::shared_ptr<Drawing::GPUContext> gpuContext_ = nullptr;
};

} // namespace Rosen
} // namespace OHOS

#endif // RS_SURFACE_CAPTURE_TASK_PARALLEL
