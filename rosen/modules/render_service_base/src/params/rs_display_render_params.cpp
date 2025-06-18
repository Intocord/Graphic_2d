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

#include "params/rs_screen_render_params.h"

#include "platform/common/rs_log.h"
namespace OHOS::Rosen {
using RSRenderNodeDrawableAdapterSharedPtr = DrawableV2::RSRenderNodeDrawableAdapter::SharedPtr;
RSScreenRenderParams::RSScreenRenderParams(NodeId id) : RSRenderParams(id) {}

std::vector<RSBaseRenderNode::SharedPtr>& RSScreenRenderParams::GetAllMainAndLeashSurfaces()
{
    return allMainAndLeashSurfaces_;
}

std::vector<RSRenderNodeDrawableAdapterSharedPtr>& RSScreenRenderParams::GetAllMainAndLeashSurfaceDrawables()
{
    return allMainAndLeashSurfaceDrawables_;
}

void RSScreenRenderParams::SetAllMainAndLeashSurfaces(
    std::vector<RSBaseRenderNode::SharedPtr>& allMainAndLeashSurfaces)
{
    std::swap(allMainAndLeashSurfaces_, allMainAndLeashSurfaces);
}

void RSScreenRenderParams::SetAllMainAndLeashSurfaceDrawables(
    std::vector<RSRenderNodeDrawableAdapterSharedPtr>& allMainAndLeashSurfaceDrawables)
{
    std::swap(allMainAndLeashSurfaceDrawables_, allMainAndLeashSurfaceDrawables);
}

void RSScreenRenderParams::SetMainAndLeashSurfaceDirty(bool isDirty)
{
    if (isMainAndLeashSurfaceDirty_ == isDirty) {
        return;
    }
    isMainAndLeashSurfaceDirty_ = isDirty;
    needSync_ = true;
}

const std::vector<Occlusion::Rect>& RSScreenRenderParams::GetTopSurfaceOpaqueRects() const
{
    return topSurfaceOpaqueRects_;
}

bool RSScreenRenderParams::GetMainAndLeashSurfaceDirty() const
{
    return isMainAndLeashSurfaceDirty_;
}

void RSScreenRenderParams::SetNeedForceUpdateHwcNodes(bool needForceUpdateHwcNodes)
{
    if (needForceUpdateHwcNodes_ == needForceUpdateHwcNodes) {
        return;
    }
    needForceUpdateHwcNodes_ = needForceUpdateHwcNodes;
    needSync_ = true;
}

bool RSScreenRenderParams::GetNeedForceUpdateHwcNodes() const
{
    return needForceUpdateHwcNodes_;
}

void RSScreenRenderParams::SetRotationChanged(bool changed)
{
    if (isRotationChanged_ == changed) {
        return;
    }
    isRotationChanged_ = changed;
    needSync_ = true;
}

void RSScreenRenderParams::SetGlobalZOrder(float zOrder)
{
    zOrder_ = zOrder;
    needSync_ = true;
}

float RSScreenRenderParams::GetGlobalZOrder() const
{
    return zOrder_;
}

bool RSScreenRenderParams::IsRotationChanged() const
{
    return isRotationChanged_;
}

void RSScreenRenderParams::SetFingerprint(bool hasFingerprint)
{
    if (hasFingerprint_ == hasFingerprint) {
        return;
    }
    hasFingerprint_ = hasFingerprint;
    needSync_ = true;
}

bool RSScreenRenderParams::GetFingerprint()
{
    return hasFingerprint_;
}

void RSScreenRenderParams::SetHDRPresent(bool hasHdrPresent)
{
    if (hasHdrPresent_ == hasHdrPresent) {
        return;
    }
    hasHdrPresent_ = hasHdrPresent;
    needSync_ = true;
}

bool RSScreenRenderParams::GetHDRPresent() const
{
    return hasHdrPresent_;
}

void RSScreenRenderParams::SetHDRStatusChanged(bool isHDRStatusChanged)
{
    if (isHDRStatusChanged_ == isHDRStatusChanged) {
        return;
    }
    isHDRStatusChanged_ = isHDRStatusChanged;
    needSync_ = true;
}

bool RSScreenRenderParams::IsHDRStatusChanged() const
{
    return isHDRStatusChanged_;
}

void RSScreenRenderParams::SetBrightnessRatio (float brightnessRatio)
{
    if (ROSEN_EQ(brightnessRatio_, brightnessRatio)) {
        return;
    }
    brightnessRatio_ = brightnessRatio;
    needSync_ = true;
}

float RSScreenRenderParams::GetBrightnessRatio() const
{
    return brightnessRatio_;
}

void RSScreenRenderParams::SetNewColorSpace(const GraphicColorGamut& newColorSpace)
{
    if (newColorSpace_ == newColorSpace) {
        return;
    }
    needSync_ = true;
    newColorSpace_ = newColorSpace;
}

GraphicColorGamut RSScreenRenderParams::GetNewColorSpace() const
{
    return newColorSpace_;
}

void RSScreenRenderParams::SetNewPixelFormat(const GraphicPixelFormat& newPixelFormat)
{
    if (newPixelFormat_ == newPixelFormat) {
        return;
    }
    needSync_ = true;
    newPixelFormat_ = newPixelFormat;
}

GraphicPixelFormat RSScreenRenderParams::GetNewPixelFormat() const
{
    return newPixelFormat_;
}

void RSScreenRenderParams::SetZoomed(bool isZoomed)
{
    if (isZoomed_ == isZoomed) {
        return;
    }
    needSync_ = true;
    isZoomed_ = isZoomed;
}

bool RSScreenRenderParams::GetZoomed() const
{
    return isZoomed_;
}

void RSScreenRenderParams::SetHasMirrorDisplay(bool hasMirrorDisplay)
{
    if (hasMirrorDisplay_ == hasMirrorDisplay) {
        return;
    }
    needSync_ = true;
    hasMirrorDisplay_ = hasMirrorDisplay;
}

bool RSScreenRenderParams::HasMirrorDisplay() const
{
    return hasMirrorDisplay_;
}

void RSScreenRenderParams::SetTargetSurfaceRenderNodeDrawable(
    DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr drawable)
{
    if (ROSEN_EQ(targetSurfaceRenderNodeDrawable_, drawable)) {
        return;
    }
    targetSurfaceRenderNodeDrawable_ = drawable;
    needSync_ = true;
}

DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSScreenRenderParams::GetTargetSurfaceRenderNodeDrawable() const
{
    return targetSurfaceRenderNodeDrawable_;
}

void RSScreenRenderParams::OnSync(const std::unique_ptr<RSRenderParams>& target)
{
    auto targetDisplayParams = static_cast<RSScreenRenderParams*>(target.get());
    if (targetDisplayParams == nullptr) {
        RS_LOGE("RSScreenRenderParams::OnSync targetDisplayParams is nullptr");
        return;
    }
    allMainAndLeashSurfaceDrawables_.clear();
    for (auto& surfaceNode : allMainAndLeashSurfaces_) {
        auto ptr = DrawableV2::RSRenderNodeDrawableAdapter::GetDrawableById(surfaceNode->GetId());
        if (ptr == nullptr || ptr->GetNodeType() != RSRenderNodeType::SURFACE_NODE) {
            continue;
        }
        allMainAndLeashSurfaceDrawables_.push_back(ptr);
    }
    targetDisplayParams->allMainAndLeashSurfaceDrawables_ = allMainAndLeashSurfaceDrawables_;
    targetDisplayParams->topSurfaceOpaqueRects_.clear();
    targetDisplayParams->topSurfaceOpaqueRects_.assign(topSurfaceOpaqueRects_.begin(), topSurfaceOpaqueRects_.end());
    targetDisplayParams->specialLayerManager_ = specialLayerManager_;
    targetDisplayParams->displaySpecailSurfaceChanged_ = displaySpecailSurfaceChanged_;
    targetDisplayParams->hasCaptureWindow_ = hasCaptureWindow_;
    targetDisplayParams->hasChildCrossNode_ = hasChildCrossNode_;
    targetDisplayParams->isMirrorScreen_ = isMirrorScreen_;
    targetDisplayParams->isFirstVisitCrossNodeDisplay_ = isFirstVisitCrossNodeDisplay_;
    targetDisplayParams->offsetX_ = offsetX_;
    targetDisplayParams->offsetY_ = offsetY_;
    targetDisplayParams->nodeRotation_ = nodeRotation_;
    targetDisplayParams->screenRotation_ = screenRotation_;
    targetDisplayParams->screenId_ = screenId_;
    targetDisplayParams->isSecurityDisplay_ = isSecurityDisplay_;
    targetDisplayParams->isSecurityExemption_ = isSecurityExemption_;
    targetDisplayParams->hasSecLayerInVisibleRect_ = hasSecLayerInVisibleRect_;
    targetDisplayParams->hasSecLayerInVisibleRectChanged_ = hasSecLayerInVisibleRectChanged_;
    targetDisplayParams->mirroredId_ = mirroredId_;
    targetDisplayParams->compositeType_ = compositeType_;
    targetDisplayParams->mirrorSourceDrawable_ = mirrorSourceDrawable_;
    targetDisplayParams->mirrorSourceId_ = mirrorSourceId_;
    targetDisplayParams->screenInfo_ = std::move(screenInfo_);
    targetDisplayParams->isMainAndLeashSurfaceDirty_ = isMainAndLeashSurfaceDirty_;
    targetDisplayParams->needOffscreen_ = needOffscreen_;
    targetDisplayParams->isRotationChanged_ = isRotationChanged_;
    targetDisplayParams->hasFingerprint_ = hasFingerprint_;
    targetDisplayParams->newColorSpace_ = newColorSpace_;
    targetDisplayParams->newPixelFormat_ = newPixelFormat_;
    targetDisplayParams->hasHdrPresent_ = hasHdrPresent_;
    targetDisplayParams->isHDRStatusChanged_ = isHDRStatusChanged_;
    targetDisplayParams->brightnessRatio_ = brightnessRatio_;
    targetDisplayParams->zOrder_ = zOrder_;
    targetDisplayParams->isZoomed_ = isZoomed_;
    targetDisplayParams->hasMirrorDisplay_ = hasMirrorDisplay_;
    targetDisplayParams->targetSurfaceRenderNodeDrawable_ = targetSurfaceRenderNodeDrawable_;
    targetDisplayParams->roundCornerSurfaceDrawables_ = roundCornerSurfaceDrawables_;
    targetDisplayParams->virtualScreenMuteStatus_ = virtualScreenMuteStatus_;
    targetDisplayParams->needForceUpdateHwcNodes_ = needForceUpdateHwcNodes_;
    RSRenderParams::OnSync(target);
}

std::string RSScreenRenderParams::ToString() const
{
    std::string ret = RSRenderParams::ToString() + ", RSScreenRenderParams: {";
    ret += RENDER_BASIC_PARAM_TO_STRING(offsetX_);
    ret += RENDER_BASIC_PARAM_TO_STRING(offsetY_);
    ret += RENDER_BASIC_PARAM_TO_STRING(int(nodeRotation_));
    ret += RENDER_BASIC_PARAM_TO_STRING(int(screenRotation_));
    ret += RENDER_BASIC_PARAM_TO_STRING(screenId_);
    ret += RENDER_BASIC_PARAM_TO_STRING(mirroredId_);
    ret += RENDER_BASIC_PARAM_TO_STRING(compositeType_);
    ret += RENDER_BASIC_PARAM_TO_STRING(allMainAndLeashSurfaces_.size());
    ret += RENDER_BASIC_PARAM_TO_STRING(allMainAndLeashSurfaceDrawables_.size());
    ret += RENDER_PARAM_TO_STRING(screenInfo_);
    ret += "}";
    return ret;
}

DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSScreenRenderParams::GetMirrorSourceDrawable()
{
    return mirrorSourceDrawable_;
}

bool RSScreenRenderParams::HasCaptureWindow() const
{
    bool hasCaptureWindow = false;
    auto iter = hasCaptureWindow_.find(screenId_);
    if (iter != hasCaptureWindow_.end()) {
        hasCaptureWindow = iter->second;
    }
    return hasCaptureWindow;
}

void RSScreenRenderParams::SetNeedOffscreen(bool needOffscreen)
{
    if (needOffscreen_ == needOffscreen) {
        return;
    }
    needOffscreen_ = needOffscreen;
    needSync_ = true;
}

bool RSScreenRenderParams::GetNeedOffscreen() const
{
    return needOffscreen_;
}

} // namespace OHOS::Rosen
