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

#include "params/rs_surface_render_params.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS::Rosen {
RSSurfaceRenderParams::RSSurfaceRenderParams(NodeId id) : RSRenderParams(id) {}

void RSSurfaceRenderParams::SetOcclusionVisible(bool visible)
{
    if (partialRenderInfo_.occlusionVisible == visible) {
        return;
    }
    partialRenderInfo_.occlusionVisible = visible;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetOcclusionVisible() const
{
    return partialRenderInfo_.occlusionVisible;
}

void RSSurfaceRenderParams::SetOldDirtyInSurface(const RectI& oldDirtyInSurface)
{
    partialRenderInfo_.oldDirtyInSurface = oldDirtyInSurface;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

RectI RSSurfaceRenderParams::GetOldDirtyInSurface() const
{
    return partialRenderInfo_.oldDirtyInSurface;
}

void RSSurfaceRenderParams::SetIsParentScaling(bool isParentScaling)
{
    partialRenderInfo_.isParentScaling = isParentScaling;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

bool RSSurfaceRenderParams::IsParentScaling() const
{
    return partialRenderInfo_.isParentScaling;
}

void RSSurfaceRenderParams::SetTransparentRegion(const Occlusion::Region& transparentRegion)
{
    partialRenderInfo_.transparentRegion = transparentRegion;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

const Occlusion::Region& RSSurfaceRenderParams::GetTransparentRegion() const
{
    return partialRenderInfo_.transparentRegion;
}

Occlusion::Region RSSurfaceRenderParams::GetVisibleRegion() const
{
    return partialRenderInfo_.visibleRegion;
}

void RSSurfaceRenderParams::SetVisibleRegion(const Occlusion::Region& visibleRegion)
{
    partialRenderInfo_.visibleRegion = visibleRegion;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

Occlusion::Region RSSurfaceRenderParams::GetVisibleRegionInVirtual() const
{
    return partialRenderInfo_.visibleRegionInVirtual;
}

void RSSurfaceRenderParams::SetVisibleRegionInVirtual(const Occlusion::Region& visibleRegion)
{
    partialRenderInfo_.visibleRegionInVirtual = visibleRegion;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

void RSSurfaceRenderParams::SetOccludedByFilterCache(bool val)
{
    if (partialRenderInfo_.isOccludedByFilterCache == val) {
        return;
    }
    partialRenderInfo_.isOccludedByFilterCache = val;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetOccludedByFilterCache() const
{
    return partialRenderInfo_.isOccludedByFilterCache;
}

void RSSurfaceRenderParams::SetFilterCacheFullyCovered(bool val)
{
    partialRenderInfo_.isFilterCacheFullyCovered = val;
}

bool RSSurfaceRenderParams::GetFilterCacheFullyCovered() const
{
    return partialRenderInfo_.isFilterCacheFullyCovered;
}

const std::vector<NodeId>& RSSurfaceRenderParams::GetVisibleFilterChild() const
{
    return partialRenderInfo_.visibleFilterChild;
}

bool RSSurfaceRenderParams::IsTransparent() const
{
    return baseInfo_.isTransparent;
}

void RSSurfaceRenderParams::CheckValidFilterCacheFullyCoverTarget(
    bool isFilterCacheValidForOcclusion, const RectI& filterCachedRect, const RectI& targetRect)
{
    if (partialRenderInfo_.isFilterCacheFullyCovered || !isFilterCacheValidForOcclusion) {
        return;
    }
    // AbsRect may not update here, so use filterCachedRegion to occlude
    partialRenderInfo_.isFilterCacheFullyCovered = targetRect.IsInsideOf(filterCachedRect);
}

void RSSurfaceRenderParams::SetLayerInfo(const RSLayerInfo& layerInfo)
{
#ifndef ROSEN_CROSS_PLATFORM
    layerInfo_ = layerInfo;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::LAYER_INFO_DIRTY);
#endif
}

const RSLayerInfo& RSSurfaceRenderParams::GetLayerInfo() const
{
    return layerInfo_;
}

void RSSurfaceRenderParams::SetHidePrivacyContent(bool needHidePrivacyContent)
{
    if (needHidePrivacyContent_ == needHidePrivacyContent) {
        return;
    }
    needHidePrivacyContent_ = needHidePrivacyContent;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SPECIAL_LAYER_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetHidePrivacyContent() const
{
    return needHidePrivacyContent_;
}

void RSSurfaceRenderParams::SetHardwareEnabled(bool enabled)
{
    if (hwcInfo_.isHardwareEnabled == enabled) {
        return;
    }
    hwcInfo_.isHardwareEnabled = enabled;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetHardwareEnabled() const
{
    return hwcInfo_.isHardwareEnabled;
}

void RSSurfaceRenderParams::SetNeedMakeImage(bool enabled)
{
    if (hwcInfo_.needMakeImage == enabled) {
        return;
    }
    hwcInfo_.needMakeImage = enabled;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetNeedMakeImage() const
{
    return hwcInfo_.needMakeImage;
}

void RSSurfaceRenderParams::SetHardCursorStatus(bool status)
{
    if (hwcInfo_.isHardCursor == status) {
        return;
    }
    hwcInfo_.isHardCursor = status;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetHardCursorStatus() const
{
    return hwcInfo_.isHardCursor;
}

void RSSurfaceRenderParams::SetPreSubHighPriorityType(bool enabledType)
{
    if (uifirstInfo_.subHighPriorityType == enabledType) {
        return;
    }
    uifirstInfo_.subHighPriorityType = enabledType;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetPreSubHighPriorityType() const
{
    return uifirstInfo_.subHighPriorityType;
}

void RSSurfaceRenderParams::SetLastFrameHardwareEnabled(bool enabled)
{
    if (hwcInfo_.isLastFrameHardwareEnabled == enabled) {
        return;
    }
    hwcInfo_.isLastFrameHardwareEnabled = enabled;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
}
void RSSurfaceRenderParams::SetLayerSourceTuning(int32_t needSourceTuning)
{
    if (layerSource_ == needSourceTuning) {
        return;
    }
    layerSource_ = needSourceTuning;
    needSync_ = true;
}

int32_t RSSurfaceRenderParams::GetLayerSourceTuning() const
{
    return layerSource_;
}

void RSSurfaceRenderParams::SetTunnelLayerId(const uint64_t& tunnelLayerId)
{
    if (extendedInfo_.tunnelLayerId == tunnelLayerId) {
        return;
    }
    extendedInfo_.tunnelLayerId = tunnelLayerId;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

uint64_t RSSurfaceRenderParams::GetTunnelLayerId() const
{
    return extendedInfo_.tunnelLayerId;
}

bool RSSurfaceRenderParams::GetLastFrameHardwareEnabled() const
{
    return hwcInfo_.isLastFrameHardwareEnabled;
}

void RSSurfaceRenderParams::SetFixRotationByUser(bool flag)
{
    if (extendedInfo_.isFixRotationByUser == flag) {
        return;
    }
    extendedInfo_.isFixRotationByUser = flag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetFixRotationByUser() const
{
    return extendedInfo_.isFixRotationByUser;
}

void RSSurfaceRenderParams::SetInFixedRotation(bool flag)
{
    if (extendedInfo_.isInFixedRotation == flag) {
        return;
    }
    extendedInfo_.isInFixedRotation = flag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

bool RSSurfaceRenderParams::IsInFixedRotation() const
{
    return extendedInfo_.isInFixedRotation;
}

#ifndef ROSEN_CROSS_PLATFORM
void RSSurfaceRenderParams::SetBuffer(const sptr<SurfaceBuffer>& buffer, const Rect& damageRect)
{
    bufferInfo_.buffer = buffer;
    bufferInfo_.damageRect = damageRect;
    needSync_ = true;
    if (GetParamsType() == RSRenderParamsType::RS_PARAM_OWNED_BY_DRAWABLE) {
        return;
    }
    dirtyType_.set(RSRenderParamsDirtyType::BUFFER_INFO_DIRTY);
}

sptr<SurfaceBuffer> RSSurfaceRenderParams::GetBuffer() const
{
    return bufferInfo_.buffer;
}

const Rect& RSSurfaceRenderParams::GetBufferDamage() const
{
    return bufferInfo_.damageRect;
}

void RSSurfaceRenderParams::SetPreBuffer(const sptr<SurfaceBuffer>& preBuffer)
{
    bufferInfo_.preBuffer = preBuffer;
    needSync_ = true;
    if (GetParamsType() == RSRenderParamsType::RS_PARAM_OWNED_BY_DRAWABLE) {
        return;
    }
    dirtyType_.set(RSRenderParamsDirtyType::BUFFER_INFO_DIRTY);
}

sptr<SurfaceBuffer> RSSurfaceRenderParams::GetPreBuffer()
{
    return bufferInfo_.preBuffer;
}

void RSSurfaceRenderParams::SetAcquireFence(const sptr<SyncFence>& acquireFence)
{
    bufferInfo_.acquireFence = acquireFence;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BUFFER_INFO_DIRTY);
}

sptr<SyncFence> RSSurfaceRenderParams::GetAcquireFence() const
{
    return bufferInfo_.acquireFence;
}
#endif

bool RSSurfaceRenderParams::GetPreSurfaceCacheContentStatic() const
{
    return uifirstInfo_.preSurfaceCacheContentStatic;
}

void RSSurfaceRenderParams::SetSurfaceCacheContentStatic(bool contentStatic, bool lastFrameSynced)
{
    // 1. don't sync while contentStatic not change
    if (uifirstInfo_.surfaceCacheContentStatic == contentStatic) {
        return;
    }
    // 2. don't sync while last frame isn't static and skip sync
    if (!uifirstInfo_.surfaceCacheContentStatic && !lastFrameSynced) {
        return;
    }
    uifirstInfo_.preSurfaceCacheContentStatic = uifirstInfo_.surfaceCacheContentStatic;
    uifirstInfo_.surfaceCacheContentStatic = contentStatic;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetSurfaceCacheContentStatic() const
{
    return uifirstInfo_.surfaceCacheContentStatic;
}

float RSSurfaceRenderParams::GetPositionZ() const
{
    return geometryInfo_.positionZ;
}

void RSSurfaceRenderParams::SetSurfaceSubTreeDirty(bool isSubTreeDirty)
{
    if (partialRenderInfo_.isSubTreeDirty == isSubTreeDirty) {
        return;
    }
    partialRenderInfo_.isSubTreeDirty = isSubTreeDirty;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetSurfaceSubTreeDirty() const
{
    return partialRenderInfo_.isSubTreeDirty;
}

void RSSurfaceRenderParams::SetGpuOverDrawBufferOptimizeNode(bool overDrawNode)
{
    if (extendedInfo_.isGpuOverDrawBufferOptimizeNode == overDrawNode) {
        return;
    }
    extendedInfo_.isGpuOverDrawBufferOptimizeNode = overDrawNode;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

bool RSSurfaceRenderParams::IsGpuOverDrawBufferOptimizeNode() const
{
    return extendedInfo_.isGpuOverDrawBufferOptimizeNode;
}

void RSSurfaceRenderParams::SetOverDrawBufferNodeCornerRadius(const Vector4f& radius)
{
    if (extendedInfo_.overDrawBufferNodeCornerRadius == radius) {
        return;
    }
    extendedInfo_.overDrawBufferNodeCornerRadius = radius;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

const Vector4f& RSSurfaceRenderParams::GetOverDrawBufferNodeCornerRadius() const
{
    return extendedInfo_.overDrawBufferNodeCornerRadius;
}

void RSSurfaceRenderParams::SetIsSubSurfaceNode(bool isSubSurfaceNode)
{
    baseInfo_.isSubSurfaceNode = isSubSurfaceNode;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
}

bool RSSurfaceRenderParams::IsSubSurfaceNode() const
{
    return baseInfo_.isSubSurfaceNode;
}

void RSSurfaceRenderParams::SetGlobalPositionEnabled(bool isEnabled)
{
    baseInfo_.isGlobalPositionEnabled = isEnabled;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetGlobalPositionEnabled() const
{
    return baseInfo_.isGlobalPositionEnabled;
}

void RSSurfaceRenderParams::SetHwcGlobalPositionEnabled(bool isEnabled)
{
    if (drmInfo_.isHwcGlobalPositionEnabled == isEnabled) {
        return;
    }
    drmInfo_.isHwcGlobalPositionEnabled = isEnabled;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::DRM_INFO_DIRTY);
}
bool RSSurfaceRenderParams::GetHwcGlobalPositionEnabled() const
{
    return drmInfo_.isHwcGlobalPositionEnabled;
}

void RSSurfaceRenderParams::SetHwcCrossNode(bool isCrossNode)
{
    if (drmInfo_.isHwcCrossNode == isCrossNode) {
        return;
    }
    drmInfo_.isHwcCrossNode = isCrossNode;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::DRM_INFO_DIRTY);
}
bool RSSurfaceRenderParams::IsDRMCrossNode() const
{
    return drmInfo_.isHwcCrossNode;
}

void RSSurfaceRenderParams::SetSkipDraw(bool skip)
{
    baseInfo_.isSkipDraw = skip;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
}

DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSSurfaceRenderParams::GetClonedNodeRenderDrawable()
{
    return treeInfo_.clonedNodeRenderDrawable;
}

bool RSSurfaceRenderParams::IsCloneNode() const
{
    return treeInfo_.isCloneNode;
}

bool RSSurfaceRenderParams::GetSkipDraw() const
{
    return baseInfo_.isSkipDraw;
}

void RSSurfaceRenderParams::SetLayerTop(bool isTop)
{
    if (isLayerTop_ == isTop) {
        return;
    }
    isLayerTop_ = isTop;
    needSync_ = true;
}

bool RSSurfaceRenderParams::IsLayerTop() const
{
    return isLayerTop_;
}

void RSSurfaceRenderParams::SetForceRefresh(bool isForceRefresh)
{
    if (extendedInfo_.isForceRefresh == isForceRefresh) {
        return;
    }
    extendedInfo_.isForceRefresh = isForceRefresh;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

bool RSSurfaceRenderParams::IsForceRefresh() const
{
    return extendedInfo_.isForceRefresh;
}

void RSSurfaceRenderParams::SetWatermarkEnabled(const std::string& name, bool isEnabled)
{
    extendedInfo_.watermarkHandles[name] = isEnabled;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

const std::unordered_map<std::string, bool>& RSSurfaceRenderParams::GetWatermarksEnabled() const
{
    return extendedInfo_.watermarkHandles;
}

bool RSSurfaceRenderParams::IsWatermarkEmpty() const
{
    return extendedInfo_.watermarkHandles.empty();
}

RectI RSSurfaceRenderParams::GetScreenRect() const
{
    return uifirstInfo_.screenRect;
}

void RSSurfaceRenderParams::RecordScreenRect(RectI rect)
{
    uifirstInfo_.screenRect = rect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
}

void RSSurfaceRenderParams::RecordDirtyRegionMatrix(const Drawing::Matrix& matrix)
{
    partialRenderInfo_.dirtyRegionMatrix = matrix;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

const Drawing::Matrix& RSSurfaceRenderParams::GetDirtyRegionMatrix()
{
    return partialRenderInfo_.dirtyRegionMatrix;
}

void RSSurfaceRenderParams::OnSync(const std::unique_ptr<RSRenderParams>& target)
{
    auto targetSurfaceParams = static_cast<RSSurfaceRenderParams*>(target.get());
    if (targetSurfaceParams == nullptr) {
        RS_LOGE("RSSurfaceRenderParams::OnSync targetSurfaceParams is nullptr");
        return;
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY)) {
        targetSurfaceParams->baseInfo_ = baseInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::SURFACE_BASE_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::SURFACE_TREE_INFO_DIRTY)) {
        targetSurfaceParams->treeInfo_ = treeInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::SURFACE_TREE_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::SURFACE_GEOMETRY_INFO_DIRTY)) {
        targetSurfaceParams->geometryInfo_ = geometryInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::SURFACE_GEOMETRY_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY)) {
        targetSurfaceParams->extendedInfo_ = extendedInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::LAYER_INFO_DIRTY)) {
        targetSurfaceParams->layerInfo_ = layerInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::LAYER_INFO_DIRTY);
    }
#ifndef ROSEN_CROSS_PLATFORM
    if (dirtyType_.test(RSRenderParamsDirtyType::BUFFER_INFO_DIRTY)) {
        targetSurfaceParams->bufferInfo_.Sync(bufferInfo_);
        dirtyType_.reset(RSRenderParamsDirtyType::BUFFER_INFO_DIRTY);
    }
#endif
    if (dirtyType_.test(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY)) {
        targetSurfaceParams->uifirstInfo_.Sync(uifirstInfo_);
        dirtyType_.reset(RSRenderParamsDirtyType::UI_FIRST_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::HWC_INFO_DIRTY)) {
        targetSurfaceParams->hwcInfo_ = hwcInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::HWC_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::DRM_INFO_DIRTY)) {
        targetSurfaceParams->drmInfo_.Sync(drmInfo_);
        dirtyType_.reset(RSRenderParamsDirtyType::DRM_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::COLOR_INFO_DIRTY)) {
        targetSurfaceParams->colorInfo_ = colorInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::COLOR_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::HDR_INFO_DIRTY)) {
        targetSurfaceParams->hdrInfo_ = hdrInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::HDR_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY)) {
        targetSurfaceParams->partialRenderInfo_.Sync(partialRenderInfo_);
        dirtyType_.reset(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::SPECIAL_LAYER_INFO_DIRTY)) {
        targetSurfaceParams->specialLayerManager_ = specialLayerManager_;
        targetSurfaceParams->blackListIds_ = blackListIds_;
        targetSurfaceParams->privacyContentLayerIds_ = privacyContentLayerIds_;
        targetSurfaceParams->needHidePrivacyContent_ = needHidePrivacyContent_;
        dirtyType_.reset(RSRenderParamsDirtyType::SPECIAL_LAYER_INFO_DIRTY);
    }
    targetSurfaceParams->isLayerTop_ = isLayerTop_;
    targetSurfaceParams->layerSource_ = layerSource_;
    RSRenderParams::OnSync(target);
}

std::string RSSurfaceRenderParams::ToString() const
{
    std::string ret = RSRenderParams::ToString() + ", RSSurfaceRenderParams: {";
    ret += RENDER_BASIC_PARAM_TO_STRING(int(baseInfo_.rsSurfaceNodeType));
    ret += RENDER_BASIC_PARAM_TO_STRING(int(baseInfo_.selfDrawingType));
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.alpha);
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.isSpherizeValid);
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.isAttractionValid);
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.needBilinearInterpolation);
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.backgroundColor.GetAlpha());
    ret += RENDER_RECT_PARAM_TO_STRING(geometryInfo_.absDrawRect);
    ret += RENDER_BASIC_PARAM_TO_STRING(partialRenderInfo_.occlusionVisible);
    ret += RENDER_BASIC_PARAM_TO_STRING(partialRenderInfo_.isOccludedByFilterCache);
    ret += "}";
    return ret;
}

bool RSSurfaceRenderParams::IsVisibleDirtyRegionEmpty(const Drawing::Region curSurfaceDrawRegion) const
{
    if (IsMainWindowType()) {
        return curSurfaceDrawRegion.IsEmpty();
    }
    if (IsLeashWindow() && (!IsCrossNode() ||
        GetCrossNodeOffScreenStatus() == CrossNodeOffScreenRenderDebugType::DISABLED)) {
        return GetLeashWindowVisibleRegionEmptyParam();
    }
    return false;
}

void RSSurfaceRenderParams::SetOpaqueRegion(const Occlusion::Region& opaqueRegion)
{
    partialRenderInfo_.opaqueRegion = opaqueRegion;
    dirtyType_.set(RSRenderParamsDirtyType::PARTIAL_RENDER_INFO_DIRTY);
}

const Occlusion::Region& RSSurfaceRenderParams::GetOpaqueRegion() const
{
    return partialRenderInfo_.opaqueRegion;
}

void RSSurfaceRenderParams::SetNeedCacheSurface(bool needCacheSurface)
{
    if (extendedInfo_.needCacheSurface == needCacheSurface) {
        return;
    }
    extendedInfo_.needCacheSurface = needCacheSurface;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetNeedCacheSurface() const
{
    return extendedInfo_.needCacheSurface;
}

void RSSurfaceRenderParams::SetFrameGravityNewVersionEnabled(bool isEnabled)
{
    extendedInfo_.isFrameGravityNewVersionEnabled = isEnabled;
    dirtyType_.set(RSRenderParamsDirtyType::SURFACE_EXTENDED_INFO_DIRTY);
}

bool RSSurfaceRenderParams::GetFrameGravityNewVersionEnabled() const
{
    return extendedInfo_.isFrameGravityNewVersionEnabled;
}

} // namespace OHOS::Rosen
