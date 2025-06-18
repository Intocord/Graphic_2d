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

#ifndef RENDER_SERVICE_BASE_PARAMS_RS_SURFACE_RENDER_PARAMS_H
#define RENDER_SERVICE_BASE_PARAMS_RS_SURFACE_RENDER_PARAMS_H

#include <memory>
#include <string>
#include <unordered_map>

#include "common/rs_occlusion_region.h"
#include "common/rs_special_layer_manager.h"
#include "drawable/rs_render_node_drawable_adapter.h"
#include "params/rs_render_params.h"
#include "pipeline/rs_base_render_node.h"
#include "platform/common/rs_system_properties.h"
#ifndef ROSEN_CROSS_PLATFORM
#include "surface_buffer.h"
#include "sync_fence.h"
#endif
#include "surface_type.h"

namespace OHOS::Rosen {
class RSSurfaceRenderNode;

struct RSWindowInfo {
    bool isMainWindow = false;
    bool isLeashWindow = false;
    bool isAppWindow = false;
    void SetWindowInfo(bool isMain, bool isLeash, bool isApp)
    {
        isMainWindow = isMain;
        isLeashWindow = isLeash;
        isAppWindow = isApp;
    }
};

struct RSSurfaceBaseInfo {
    std::string name= "";
    std::string bundleName= "";
    RSSurfaceNodeType rsSurfaceNodeType = RSSurfaceNodeType::DEFAULT;
    SelfDrawingNodeType selfDrawingType = SelfDrawingNodeType::DEFAULT;
    RSWindowInfo windowInfo;
    LeashPersistentId leashPersistentId = INVALID_LEASH_PERSISTENTID;
    float alpha = 0;
    bool isTransparent = false;
    bool isSpherizeValid = false;
    bool isAttractionValid = false;
    bool needBilinearInterpolation = false;
    bool animateState = false;
    bool isOutOfScreen = false;
    bool isRotating = false;
    bool isSubSurfaceNode = false;
    bool isGlobalPositionEnabled = false;
    bool isSkipDraw = false;
    bool needOffscreen = false;
    Color backgroundColor = RgbPalette::Transparent();
};

struct RSSurfaceTreeInfo {
    RSRenderNode::WeakPtr ancestorDisplayNode;
    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr ancestorDisplayDrawable;
    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr clonedNodeRenderDrawable;
    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr sourceDisplayRenderNodeDrawable;
    bool isCrossNode = false;
    bool isCloneNode = false;
    bool isClonedNodeOnTheTree = false;
    bool clonedSourceNode = false;
    bool hasFingerprint = false;
    bool hasSubSurfaceNodes = false;
    std::unordered_set<NodeId> allSubSurfaceNodeIds = {};
};

struct RSSurfaceGeometryInfo {
    RectI dstRect;
    RectI absDrawRect;
    RRect rrect;
    float positionZ = 0.0f;
    Drawing::Matrix totalMatrix;
};

struct RSSurfaceExtendedInfo {
    bool isFixRotationByUser = false;
    bool isInFixedRotation = false;
    bool IsUnobscuredUIExtension = false;
    bool isGpuOverDrawBufferOptimizeNode = false;
    bool needCacheSurface = false;
    bool isFrameGravityNewVersionEnabled = false;
    bool isForceRefresh = false;
    uint32_t apiCompatibleVersion = 0;
    uint32_t ancoFlags = 0;
    uint64_t tunnelLayerId = 0;
    Rect ancoSrcCrop{};
    Vector4f regionToBeMagnified;
    Vector4f overDrawBufferNodeCornerRadius;
    std::unordered_map<std::string, bool> watermarkHandles = {};
};

struct RSLayerInfo {
#ifndef ROSEN_CROSS_PLATFORM
    GraphicIRect srcRect;
    GraphicIRect dstRect;
    GraphicIRect boundRect;
    Drawing::Matrix matrix;
    int32_t gravity = 0;
    int32_t zOrder = 0;
    float alpha = 1.f;
    GraphicBlendType blendType;
    GraphicTransformType transformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    GraphicLayerType layerType = GraphicLayerType::GRAPHIC_LAYER_TYPE_GRAPHIC;
    int32_t layerSource;
    bool arsrTag = true;
    bool copybitTag = false;
    uint32_t ancoFlags = 0;
    GraphicIRect ancoCropRect{};
    bool operator==(const RSLayerInfo& layerInfo) const
    {
        return (srcRect == layerInfo.srcRect) && (dstRect == layerInfo.dstRect) &&
            (boundRect == layerInfo.boundRect) && (matrix == layerInfo.matrix) && (gravity == layerInfo.gravity) &&
            (zOrder == layerInfo.zOrder) && (blendType == layerInfo.blendType) &&
            (transformType == layerInfo.transformType) && (ROSEN_EQ(alpha, layerInfo.alpha)) &&
            (layerSource == layerInfo.layerSource) && (layerType == layerInfo.layerType) &&
            (arsrTag == layerInfo.arsrTag) && (copybitTag == layerInfo.copybitTag) &&
            (ancoCropRect == layerInfo.ancoCropRect) && (ancoFlags == layerInfo.ancoFlags);
    }
#endif
};

struct RSBufferInfo {
#ifndef ROSEN_CROSS_PLATFORM
    sptr<SurfaceBuffer> buffer = nullptr;
    sptr<SurfaceBuffer> preBuffer = nullptr;
    sptr<SyncFence> acquireFence = SyncFence::InvalidFence();
    Rect damageRect = {0, 0, 0, 0};

    // non-synchronized params
    bool bufferSynced = true;

    // Only include params that need to sync.
    void Sync(const RSBufferInfo& other)
    {
        buffer = other.buffer;
        preBuffer = other.preBuffer;
        acquireFence = other.acquireFence;
        damageRect = other.damageRect;
        bufferSynced = true;
    }
#endif
};

struct RSUifirstInfo {
    MultiThreadCacheType uiFirstFlag = MultiThreadCacheType::NONE;
    NodeId uifirstUseStarting = INVALID_NODEID;
    Gravity uiFirstFrameGravity = Gravity::TOP_LEFT;
    RectI screenRect;
    bool uiFirstParentFlag = false;
    bool surfaceCacheContentStatic = false;
    bool subHighPriorityType = false;

    // non-synchronized params
    bool preSurfaceCacheContentStatic = false;

    // Only include params that need to sync.
    void Sync(const RSUifirstInfo& other)
    {
        uiFirstFlag = other.uiFirstFlag;
        uifirstUseStarting = other.uifirstUseStarting;
        uiFirstFrameGravity = other.uiFirstFrameGravity;
        screenRect = other.screenRect;
        uiFirstParentFlag = other.uiFirstParentFlag;
        surfaceCacheContentStatic = other.surfaceCacheContentStatic;
        subHighPriorityType = other.subHighPriorityType;
    }
};

struct RSHwcInfo {
    bool isHardwareEnabled = false;
    bool isHwcEnabledBySolidLayer = false;
    bool isLastFrameHardwareEnabled = false;
    bool needMakeImage = false;
    bool isHardCursor = false;
    Color solidLayerColor = RgbPalette::Transparent();
};

struct RSDrmInfo {
    std::vector<float> drmCornerRadiusInfo;
    bool isForceDisableClipHoleForDRM = false;
    bool isHwcGlobalPositionEnabled = false;
    bool isHwcCrossNode = false;

    // non-synchronized params
    int32_t offsetX = 0;
    int32_t offsetY = 0;
    float rogWidthRatio = 1.0f;

    // Only include params that need to sync.
    void Sync(const RSDrmInfo& other)
    {
        drmCornerRadiusInfo = other.drmCornerRadiusInfo;
        isForceDisableClipHoleForDRM = other.isForceDisableClipHoleForDRM;
        isHwcGlobalPositionEnabled = other.isHwcGlobalPositionEnabled;
        isHwcCrossNode = other.isHwcCrossNode;
    }
};

struct RSColorInfo {
    // color temperature
    std::vector<float> layerLinearMatrix; // matrix for linear colorspace
    bool hasMetadata = false; // SDR with metadata
};

struct RSHdrInfo {
    bool hasHdrPresent = false;
    float sdrNit = 500.0f; // default sdrNit
    float displayNit = 500.0f; // default displayNit
    float brightnessRatio = 1.0f; // 1.0f means no discount.
    bool colorFollow = false;
};

struct RSPartialRenderInfo {
    Drawing::Matrix dirtyRegionMatrix;
    RectI oldDirtyInSurface;
    RectI childrenDirtyRect;
    Occlusion::Region transparentRegion;
    Occlusion::Region roundedCornerRegion;
    Occlusion::Region opaqueRegion;
    Occlusion::Region visibleRegion;
    Occlusion::Region visibleRegionInVirtual;
    bool isParentScaling = false;
    bool isSubTreeDirty = false;
    bool occlusionVisible = false;
    bool isLeashWindowVisibleRegionEmpty = false;
    bool isOcclusionCullingOn = false;
    bool isOccludedByFilterCache = false;
    bool isBufferFlushed = false;
    int64_t stencilVal = -1;
    std::vector<NodeId> visibleFilterChild;
    std::unordered_map<NodeId, Drawing::Matrix> crossNodeSkipDisplayConversionMatrices = {};
    std::unordered_set<NodeId> culledNodes;
    std::unordered_set<NodeId> culledEntireSubtree;

    // non-synchronized params
    // if current surfaceNode has filter cache to occlude the back surfaceNode
    bool isFilterCacheFullyCovered = false;

    // Only include params that need to sync.
    void Sync(const RSPartialRenderInfo& other)
    {
        dirtyRegionMatrix = other.dirtyRegionMatrix;
        oldDirtyInSurface = other.oldDirtyInSurface;
        childrenDirtyRect = other.childrenDirtyRect;
        transparentRegion = other.transparentRegion;
        roundedCornerRegion = other.roundedCornerRegion;
        opaqueRegion = other.opaqueRegion;
        visibleRegion = other.visibleRegion;
        visibleRegionInVirtual = other.visibleRegionInVirtual;
        isParentScaling = other.isParentScaling;
        isSubTreeDirty = other.isSubTreeDirty;
        occlusionVisible = other.occlusionVisible;
        isLeashWindowVisibleRegionEmpty = other.isLeashWindowVisibleRegionEmpty;
        isOcclusionCullingOn = other.isOcclusionCullingOn;
        isOccludedByFilterCache = other.isOccludedByFilterCache;
        isBufferFlushed = other.isBufferFlushed;
        stencilVal = other.stencilVal;
        visibleFilterChild = other.visibleFilterChild;
        crossNodeSkipDisplayConversionMatrices = other.crossNodeSkipDisplayConversionMatrices;
        culledNodes = std::move(other.culledNodes);
        culledEntireSubtree = std::move(other.culledEntireSubtree);
    }
};

class RSB_EXPORT RSSurfaceRenderParams : public RSRenderParams {
public:
    explicit RSSurfaceRenderParams(NodeId id);
    ~RSSurfaceRenderParams() override = default;
    inline bool IsMainWindowType() const
    {
        return baseInfo_.windowInfo.isMainWindow;
    }
    inline bool IsLeashWindow() const override
    {
        return baseInfo_.windowInfo.isLeashWindow;
    }
    bool IsAppWindow() const override
    {
        return baseInfo_.windowInfo.isAppWindow;
    }
    void SetWindowInfo(bool isMainWindow, bool isLeashWindow, bool isAppWindow)
    {
        baseInfo_.windowInfo.SetWindowInfo(isMainWindow, isLeashWindow, isAppWindow);
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
    }
    RSSurfaceNodeType GetSurfaceNodeType() const
    {
        return baseInfo_.rsSurfaceNodeType;
    }
    SelfDrawingNodeType GetSelfDrawingNodeType() const
    {
        return baseInfo_.selfDrawingType;
    }
    void SetAncestorDisplayNode(const RSRenderNode::WeakPtr& ancestorDisplayNode)
    {
        treeInfo_.ancestorDisplayNode = ancestorDisplayNode;
        auto node = ancestorDisplayNode.lock();
        treeInfo_.ancestorDisplayDrawable = node ? node->GetRenderDrawable() : nullptr;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_TREE_INFO_DIRTY);
    }

    RSRenderNode::WeakPtr GetAncestorDisplayNode() const
    {
        return treeInfo_.ancestorDisplayNode;
    }
    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr GetAncestorDisplayDrawable() const
    {
        return treeInfo_.ancestorDisplayDrawable;
    }

    float GetAlpha() const
    {
        return baseInfo_.alpha;
    }
    bool IsClonedNodeOnTheTree() const
    {
        return treeInfo_.isClonedNodeOnTheTree;
    }
    bool IsCrossNode() const
    {
        return treeInfo_.isCrossNode;
    }
    bool IsSpherizeValid() const
    {
        return baseInfo_.isSpherizeValid;
    }
    bool IsAttractionValid() const
    {
        return baseInfo_.isAttractionValid;
    }
    bool NeedBilinearInterpolation() const
    {
        return baseInfo_.needBilinearInterpolation;
    }
    const Color& GetBackgroundColor() const
    {
        return baseInfo_.backgroundColor;
    }
    const RectI& GetAbsDrawRect() const override
    {
        return geometryInfo_.absDrawRect;
    }
    const RRect& GetRRect() const
    {
        return geometryInfo_.rrect;
    }
    bool GetAnimateState() const
    {
        return baseInfo_.animateState;
    }
    void SetStencilVal(int64_t stencilVal)
    {
        partialRenderInfo_.stencilVal = stencilVal;
        dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
    }
    int64_t GetStencilVal() const
    {
        return partialRenderInfo_.stencilVal;
    }
    void SetOffsetX(int32_t offsetX)
    {
        drmInfo_.offsetX = offsetX;
    }
    int32_t GetOffsetX() const
    {
        return drmInfo_.offsetX;
    }
    void SetOffsetY(int32_t offsetY)
    {
        drmInfo_.offsetY = offsetY;
    }
    int32_t GetOffsetY() const
    {
        return drmInfo_.offsetY;
    }
    void SetRogWidthRatio(float rogWidthRatio)
    {
        drmInfo_.rogWidthRatio = rogWidthRatio;
    }
    float GetRogWidthRatio() const
    {
        return drmInfo_.rogWidthRatio;
    }
    void SetIsOutOfScreen(bool isOutOfScreen)
    {
        if (baseInfo_.isOutOfScreen == isOutOfScreen) {
            return;
        }
        baseInfo_.isOutOfScreen = isOutOfScreen;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
    }
    bool GetIsOutOfScreen()
    {
        return baseInfo_.isOutOfScreen;
    }
    bool GetIsRotating() const
    {
        return baseInfo_.isRotating;
    }
    RSSpecialLayerManager& GetMultableSpecialLayerMgr()
    {
        return specialLayerManager_;
    }
    const RSSpecialLayerManager& GetSpecialLayerMgr() const
    {
        return specialLayerManager_;
    }

    bool HasBlackListByScreenId(ScreenId screenId)
    {
        if (blackListIds_.find(screenId) != blackListIds_.end()) {
            return blackListIds_[screenId].size() != 0;
        }
        return false;
    }

    bool HasPrivacyContentLayer()
    {
        return privacyContentLayerIds_.size() != 0;
    }

    LeashPersistentId GetLeashPersistentId() const
    {
        return baseInfo_.leashPersistentId;
    }

    std::string GetName() const
    {
        return baseInfo_.name;
    }

    std::string GetBundleName() const
    {
        return baseInfo_.bundleName;
    }

    // [Attention] The function only used for unlocking screen for PC currently
    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr GetClonedNodeRenderDrawable();

    void SetLeashWindowVisibleRegionEmptyParam(bool isLeashWindowVisibleRegionEmpty)
    {
        if (partialRenderInfo_.isLeashWindowVisibleRegionEmpty == isLeashWindowVisibleRegionEmpty) {
            return;
        }
        partialRenderInfo_.isLeashWindowVisibleRegionEmpty = isLeashWindowVisibleRegionEmpty;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
    }

    bool GetLeashWindowVisibleRegionEmptyParam() const
    {
        return partialRenderInfo_.isLeashWindowVisibleRegionEmpty;
    }

    bool SetUifirstNodeEnableParam(MultiThreadCacheType isUifirst)
    {
        if (uifirstInfo_.uiFirstFlag == isUifirst) {
            return false;
        }
        uifirstInfo_.uiFirstFlag = isUifirst;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
        return true;
    }

    MultiThreadCacheType GetUifirstNodeEnableParam() const
    {
        return uifirstInfo_.uiFirstFlag;
    }

    void SetIsParentUifirstNodeEnableParam(bool isUifirstParent)
    {
        if (uifirstInfo_.uiFirstParentFlag == isUifirstParent) {
            return;
        }
        uifirstInfo_.uiFirstParentFlag = isUifirstParent;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
    }

    void SetUifirstUseStarting(NodeId id)
    {
        if (uifirstInfo_.uifirstUseStarting == id) {
            return;
        }
        uifirstInfo_.uifirstUseStarting = id;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
    }

    NodeId GetUifirstUseStarting() const
    {
        return uifirstInfo_.uifirstUseStarting;
    }

    void SetUifirstChildrenDirtyRectParam(const RectI& rect)
    {
        partialRenderInfo_.childrenDirtyRect = rect;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
    }

    RectI& GetUifirstChildrenDirtyRectParam()
    {
        return partialRenderInfo_.childrenDirtyRect;
    }
    const RectI& GetDstRect() const
    {
        return geometryInfo_.dstRect;
    }

    void SetAncoSrcCrop(const Rect& srcCrop)
    {
        extendedInfo_.ancoSrcCrop = srcCrop;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
    }
    const Rect& GetAncoSrcCrop() const { return extendedInfo_.ancoSrcCrop; }
    void SetAncoFlags(const uint32_t ancoFlags)
    {
        extendedInfo_.ancoFlags = ancoFlags;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
    }
    uint32_t GetAncoFlags() const { return extendedInfo_.ancoFlags; }

    void SetSurfaceCacheContentStatic(bool contentStatic, bool lastFrameSynced);
    bool GetSurfaceCacheContentStatic() const;
    bool GetPreSurfaceCacheContentStatic() const;

    float GetPositionZ() const;

    void SetSurfaceSubTreeDirty(bool isSubTreeDirty);
    bool GetSurfaceSubTreeDirty() const;

    bool GetParentUifirstNodeEnableParam()
    {
        return uifirstInfo_.uiFirstParentFlag;
    }

    void SetUIFirstFrameGravity(Gravity gravity)
    {
        if (uifirstInfo_.uiFirstFrameGravity == gravity) {
            return;
        }
        uifirstInfo_.uiFirstFrameGravity = gravity;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
    }

    Gravity GetUIFirstFrameGravity() const
    {
        return uifirstInfo_.uiFirstFrameGravity;
    }

    RectI GetScreenRect() const;
    void RecordScreenRect(RectI rect);
    void RecordDirtyRegionMatrix(const Drawing::Matrix& matrix);
    const Drawing::Matrix& GetDirtyRegionMatrix();

    void SetOcclusionVisible(bool visible);
    bool GetOcclusionVisible() const override;

    void SetIsParentScaling(bool isParentScaling);
    bool IsParentScaling() const;

    void SetTransparentRegion(const Occlusion::Region& transparentRegion);
    const Occlusion::Region& GetTransparentRegion() const;

    void SetOldDirtyInSurface(const RectI& oldDirtyInSurface) override;
    RectI GetOldDirtyInSurface() const override;

    void SetVisibleRegion(const Occlusion::Region& visibleRegion);
    Occlusion::Region GetVisibleRegion() const override;

    void SetVisibleRegionInVirtual(const Occlusion::Region& visibleRegion);
    Occlusion::Region GetVisibleRegionInVirtual() const;

    void SetOccludedByFilterCache(bool val);
    bool GetOccludedByFilterCache() const;

    void SetFilterCacheFullyCovered(bool val);
    bool GetFilterCacheFullyCovered() const;

    const std::vector<NodeId>& GetVisibleFilterChild() const;
    bool IsTransparent() const;
    void CheckValidFilterCacheFullyCoverTarget(
        bool isFilterCacheValidForOcclusion, const RectI& filterCachedRect, const RectI& targetRect);

    void SetLayerInfo(const RSLayerInfo& layerInfo);
    const RSLayerInfo& GetLayerInfo() const override;
    void SetHardwareEnabled(bool enabled);
    bool GetHardwareEnabled() const override;
    void SetNeedMakeImage(bool enabled);
    bool GetNeedMakeImage() const override;
    void SetHardCursorStatus(bool status);
    bool GetHardCursorStatus() const override;
    void SetPreSubHighPriorityType(bool enabledType);
    bool GetPreSubHighPriorityType() const;
    void SetLastFrameHardwareEnabled(bool enabled);
    bool GetLastFrameHardwareEnabled() const override;
    void SetFixRotationByUser(bool flag);
    bool GetFixRotationByUser() const;
    void SetInFixedRotation(bool flag);
    bool IsInFixedRotation() const;
    // source crop tuning
    void SetLayerSourceTuning(int32_t needSourceTuning);
    int32_t GetLayerSourceTuning() const;
    void SetTunnelLayerId(const uint64_t& tunnelLayerId);
    uint64_t GetTunnelLayerId() const;

    void SetGpuOverDrawBufferOptimizeNode(bool overDrawNode);
    bool IsGpuOverDrawBufferOptimizeNode() const;
    void SetOverDrawBufferNodeCornerRadius(const Vector4f& radius);
    const Vector4f& GetOverDrawBufferNodeCornerRadius() const;

    void SetIsSubSurfaceNode(bool isSubSurfaceNode);
    bool IsSubSurfaceNode() const;

    void SetGlobalPositionEnabled(bool isEnabled);
    bool GetGlobalPositionEnabled() const;

    void SetHwcGlobalPositionEnabled(bool isEnabled);
    bool GetHwcGlobalPositionEnabled() const;

    void SetHwcCrossNode(bool isCrossNode);
    bool IsDRMCrossNode() const;

    void SetSkipDraw(bool skip);
    bool GetSkipDraw() const;

    void SetHidePrivacyContent(bool needHidePrivacyContent);
    bool GetHidePrivacyContent() const;

    void SetLayerTop(bool isTop);
    bool IsLayerTop() const;

    void SetForceRefresh(bool isForceRefresh);
    bool IsForceRefresh() const;

    bool IsVisibleDirtyRegionEmpty(const Drawing::Region curSurfaceDrawRegion) const;
    
    void SetWatermarkEnabled(const std::string& name, bool isEnabled);
    const std::unordered_map<std::string, bool>& GetWatermarksEnabled() const;
    bool IsWatermarkEmpty() const;

#ifndef ROSEN_CROSS_PLATFORM
    void SetBuffer(const sptr<SurfaceBuffer>& buffer, const Rect& damageRect) override;
    sptr<SurfaceBuffer> GetBuffer() const override;
    void SetPreBuffer(const sptr<SurfaceBuffer>& preBuffer) override;
    sptr<SurfaceBuffer> GetPreBuffer() override;
    void SetAcquireFence(const sptr<SyncFence>& acquireFence) override;
    sptr<SyncFence> GetAcquireFence() const override;
    const Rect& GetBufferDamage() const override;
    inline void SetBufferSynced(bool bufferSynced)
    {
        bufferInfo_.bufferSynced = bufferSynced;
    }
    bool IsBufferSynced() const
    {
        return bufferInfo_.bufferSynced;
    }
#endif

    virtual void OnSync(const std::unique_ptr<RSRenderParams>& target) override;

    void SetRoundedCornerRegion(const Occlusion::Region& roundedCornerRegion)
    {
        partialRenderInfo_.roundedCornerRegion = roundedCornerRegion;
        dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
    }

    const Occlusion::Region& GetRoundedCornerRegion() const
    {
        return partialRenderInfo_.roundedCornerRegion;
    }

    // DFX
    std::string ToString() const override;
    // Set/Get OpaqueRegion, currently only used for DFX
    void SetOpaqueRegion(const Occlusion::Region& opaqueRegion);
    const Occlusion::Region& GetOpaqueRegion() const;

    void SetNeedOffscreen(bool needOffscreen)
    {
        if (baseInfo_.needOffscreen == needOffscreen) {
            return;
        }
        baseInfo_.needOffscreen = needOffscreen;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
    }

    bool GetNeedOffscreen() const
    {
        return RSSystemProperties::GetSurfaceOffscreenEnadbled() ? baseInfo_.needOffscreen : false;
    }

    void SetLayerCreated(bool layerCreated) override
    {
        layerCreated_ = layerCreated;
    }

    bool GetLayerCreated() const override
    {
        return layerCreated_;
    }
    void SetTotalMatrix(const Drawing::Matrix& totalMatrix) override
    {
        if (geometryInfo_.totalMatrix == totalMatrix) {
            return;
        }
        geometryInfo_.totalMatrix = totalMatrix;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_GEOMETRY_INFO_DIRTY);
    }
    const Drawing::Matrix& GetTotalMatrix() override
    {
        return geometryInfo_.totalMatrix;
    }
    void SetFingerprint(bool hasFingerprint) override
    {
        if (treeInfo_.hasFingerprint == hasFingerprint) {
            return;
        }
        treeInfo_.hasFingerprint = hasFingerprint;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_TREE_INFO_DIRTY);
    }
    bool GetFingerprint() override {
        return false;
    }

    void SetCornerRadiusInfoForDRM(const std::vector<float>& drmCornerRadiusInfo)
    {
        if (drmInfo_.drmCornerRadiusInfo == drmCornerRadiusInfo) {
            return;
        }
        drmInfo_.drmCornerRadiusInfo = drmCornerRadiusInfo;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::DRM_INFO_DIRTY);
    }

    void SetForceDisableClipHoleForDRM(bool isForceDisable)
    {
        if (drmInfo_.isForceDisableClipHoleForDRM == isForceDisable) {
            return;
        }
        drmInfo_.isForceDisableClipHoleForDRM = isForceDisable;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::DRM_INFO_DIRTY);
    }

    bool GetForceDisableClipHoleForDRM() const
    {
        return drmInfo_.isForceDisableClipHoleForDRM;
    }

    const std::vector<float>& GetCornerRadiusInfoForDRM() const
    {
        return drmInfo_.drmCornerRadiusInfo;
    }

    void SetHDRPresent(bool hasHdrPresent)
    {
        if (hdrInfo_.hasHdrPresent == hasHdrPresent) {
            return;
        }
        hdrInfo_.hasHdrPresent = hasHdrPresent;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::HDR_INFO_DIRTY);
    }

    bool GetHDRPresent() const
    {
        return hdrInfo_.hasHdrPresent;
    }

    void SetSdrNit(float sdrNit)
    {
        if (ROSEN_EQ(hdrInfo_.sdrNit, sdrNit)) {
            return;
        }
        hdrInfo_.sdrNit = sdrNit;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::HDR_INFO_DIRTY);
    }

    float GetSdrNit() const
    {
        return hdrInfo_.sdrNit;
    }

    void SetColorFollow(bool colorFollow)
    {
        if (hdrInfo_.colorFollow == colorFollow) {
            return;
        }
        hdrInfo_.colorFollow = colorFollow;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::HDR_INFO_DIRTY);
    }

    bool GetColorFollow() const
    {
        return hdrInfo_.colorFollow;
    }

    void SetDisplayNit(float displayNit)
    {
        if (ROSEN_EQ(hdrInfo_.displayNit, displayNit)) {
            return;
        }
        hdrInfo_.displayNit = displayNit;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::HDR_INFO_DIRTY);
    }

    float GetDisplayNit() const
    {
        return hdrInfo_.displayNit;
    }

    void SetBrightnessRatio(float brightnessRatio)
    {
        if (ROSEN_EQ(hdrInfo_.brightnessRatio, brightnessRatio)) {
            return;
        }
        hdrInfo_.brightnessRatio = brightnessRatio;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::HDR_INFO_DIRTY);
    }

    float GetBrightnessRatio() const
    {
        return hdrInfo_.brightnessRatio;
    }

    void SetLayerLinearMatrix(const std::vector<float>& layerLinearMatrix)
    {
        if (colorInfo_.layerLinearMatrix == layerLinearMatrix) {
            return;
        }
        colorInfo_.layerLinearMatrix = layerLinearMatrix;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::COLOR_INFO_DIRTY);
    }

    std::vector<float> GetLayerLinearMatrix() const
    {
        return colorInfo_.layerLinearMatrix;
    }

    void SetSdrHasMetadata(bool hasMetadata)
    {
        if (colorInfo_.hasMetadata == hasMetadata) {
            return;
        }
        colorInfo_.hasMetadata = hasMetadata;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::COLOR_INFO_DIRTY);
    }

    bool GetSdrHasMetadata() const
    {
        return colorInfo_.hasMetadata;
    }

    // [Attention] The function only used for unlocking screen for PC currently
    bool IsCloneNode() const;

    bool GetIsHwcEnabledBySolidLayer() const
    {
        return hwcInfo_.isHwcEnabledBySolidLayer;
    }

    void SetIsHwcEnabledBySolidLayer(bool isHwcEnabledBySolidLayer)
    {
        hwcInfo_.isHwcEnabledBySolidLayer = isHwcEnabledBySolidLayer;
        dirtyType_.set(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
    }

    Color GetSolidLayerColor() const { return hwcInfo_.solidLayerColor; }
    void SetSolidLayerColor(const Color& solidLayerColor)
    {
        hwcInfo_.solidLayerColor = solidLayerColor;
        dirtyType_.set(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
    }

    void SetNeedCacheSurface(bool needCacheSurface);
    bool GetNeedCacheSurface() const;
    inline bool HasSubSurfaceNodes() const
    {
        return treeInfo_.hasSubSurfaceNodes;
    }
    const std::unordered_set<NodeId>& GetAllSubSurfaceNodeIds() const
    {
        return treeInfo_.allSubSurfaceNodeIds;
    }
    const std::unordered_map<NodeId, Drawing::Matrix>& GetCrossNodeSkipDisplayConversionMatrix() const
    {
        return partialRenderInfo_.crossNodeSkipDisplayConversionMatrices;
    }

    void SetApiCompatibleVersion(uint32_t apiCompatibleVersion)
    {
        if (ROSEN_EQ(extendedInfo_.apiCompatibleVersion, apiCompatibleVersion)) {
            return;
        }
        extendedInfo_.apiCompatibleVersion = apiCompatibleVersion;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
    }
    uint32_t GetApiCompatibleVersion() const
    {
        return extendedInfo_.apiCompatibleVersion;
    }

    bool IsOcclusionCullingOn() const
    {
        return partialRenderInfo_.isOcclusionCullingOn;
    }

    std::unordered_set<NodeId> TakeCulledNodes()
    {
        return std::move(partialRenderInfo_.culledNodes);
    }

    const std::unordered_set<NodeId>& GetCulledNodes() const
    {
        return partialRenderInfo_.culledNodes;
    }

    std::unordered_set<NodeId> TakeCulledEntireSubtree()
    {
        return std::move(partialRenderInfo_.culledEntireSubtree);
    }

    const std::unordered_set<NodeId>& GetCulledEntireSubtree() const
    {
        return partialRenderInfo_.culledEntireSubtree;
    }

    // [Attention] The function only used for unlocking screen for PC currently
    bool ClonedSourceNode() const
    {
        return treeInfo_.clonedSourceNode;
    }

    // [Attention] The function only used for unlocking screen for PC currently
    void SetIsCloned(bool isCloned)
    {
        if (treeInfo_.clonedSourceNode == isCloned) {
            return;
        }
        treeInfo_.clonedSourceNode = isCloned;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::SURFACE_TREE_INFO_DIRTY);
    }

    void SetIsBufferFlushed(bool isBufferFlushed)
    {
        if (partialRenderInfo_.isBufferFlushed == isBufferFlushed) {
            return;
        }
        partialRenderInfo_.isBufferFlushed = isBufferFlushed;
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
    }

    bool GetIsBufferFlushed() const
    {
        return partialRenderInfo_.isBufferFlushed;
    }

    void SetIsUnobscuredUEC(bool flag)
    {
        extendedInfo_.IsUnobscuredUIExtension = flag;
    }

    bool IsUnobscuredUIExtension() const
    {
        return extendedInfo_.IsUnobscuredUIExtension;
    }

    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr GetSourceDisplayRenderNodeDrawable() const
    {
        return treeInfo_.sourceDisplayRenderNodeDrawable;
    }

    bool IsAbilityMagnificationNode()
    {
        return baseInfo_.rsSurfaceNodeType == RSSurfaceNodeType::ABILITY_MAGNIFICATION_NODE;
    }

    const Vector4f& GetRegionToBeMagnified() const
    {
        return extendedInfo_.regionToBeMagnified;
    }

    void SetFrameGravityNewVersionEnabled(bool isEnabled);
    bool GetFrameGravityNewVersionEnabled() const;

private:
    RSSurfaceBaseInfo baseInfo_;
    RSSurfaceTreeInfo treeInfo_;
    RSSurfaceGeometryInfo geometryInfo_;
    RSSurfaceExtendedInfo extendedInfo_;
    RSLayerInfo layerInfo_;
    RSBufferInfo bufferInfo_;
    RSUifirstInfo uifirstInfo_;
    RSHwcInfo hwcInfo_;
    RSDrmInfo drmInfo_;
    RSColorInfo colorInfo_;
    RSHdrInfo hdrInfo_;
    RSPartialRenderInfo partialRenderInfo_;
    // special layer info
    RSSpecialLayerManager specialLayerManager_;
    std::unordered_map<ScreenId, std::unordered_set<NodeId>> blackListIds_ = {};
    std::set<NodeId> privacyContentLayerIds_ = {};
    bool needHidePrivacyContent_ = false;
    // params to be classified
    int32_t layerSource_ = 0;
    bool layerCreated_ = false;
    bool isLayerTop_ = false;
    int32_t releaseInHardwareThreadTaskNum_ = 0;

    friend class RSSurfaceRenderNode;
    friend class RSUniRenderProcessor;
    friend class RSUniRenderThread;
};
} // namespace OHOS::Rosen
#endif // RENDER_SERVICE_BASE_PARAMS_RS_SURFACE_RENDER_PARAMS_H
