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
#include "rs_uni_hwc_visitor.h"
#include "feature/hwc/rs_uni_hwc_compute_util.h"

namespace OHOS {
namespace Rosen {
const std::map<HWCDisabledSrcType, std::string> RSUniHwcVisitor::disenabledSrcToStringMap = {
    { HWCDisabledSrcType::FILTER_RECT, "filter rect" },
    { HWCDisabledSrcType::TRANSPARENT_CLEAN_FILTER, "transparentCleanFilter" },
    { HWCDisabledSrcType::TRANSPARENT_DIRTY_FILTER, "transparentDirtyFilter" },
    { HWCDisabledSrcType::ACCUMULATED_ALPHA, "accumulated alpha" },
    { HWCDisabledSrcType::ROTATION, "rotation" },
    { HWCDisabledSrcType::HWC_NODE_ABOVE, "corner radius + hwc node below" },
    { HWCDisabledSrcType::BACKGROUND_ALPHA, "background color alpha < 1" },
    { HWCDisabledSrcType::INVALID_PARAM, "anco has gpu" },
    { HWCDisabledSrcType::PREVALIDATE, "prevalidate" },
    { HWCDisabledSrcType::SRC_PIXEL, "isYUVBufferFormat and localClip not match bounds" },
    { HWCDisabledSrcType::BUFFER_NONMATCH, "param/invisible/no buffer" },
    { HWCDisabledSrcType::RENDER_HDR_SURFACE, "having UniRenderHdrSurface/DRM nodes" },
    { HWCDisabledSrcType::SOLID_BACKGROUND_ALPHA, "solid background color" },
    { HWCDisabledSrcType::HARD_CURSOR, "pointWindow and pointSurfaceHandler" },
    { HWCDisabledSrcType::ANCO, "anco has gpu" },
};

RSUniHwcVisitor::RSUniHwcVisitor(RSUniRenderVisitor& visitor) : uniRenderVisitor_(visitor) {}

RSUniHwcVisitor::~RSUniHwcVisitor() {}

void RSUniHwcVisitor::UpdateSrcRect(RSSurfaceRenderNode& node, const Drawing::Matrix& absMatrix, const RectI& absRect)
{
    auto canvas = std::make_unique<Rosen::Drawing::Canvas>(uniRenderVisitor_.screenInfo_.phyWidth,
        uniRenderVisitor_.screenInfo_.phyHeight);
    canvas->ConcatMatrix(absMatrix);

    const auto& dstRect = node.GetDstRect();
    Drawing::RectI dst = { std::round(dstRect.GetLeft()), std::round(dstRect.GetTop()), std::round(dstRect.GetRight()),
                           std::round(dstRect.GetBottom()) };
    node.UpdateSrcRect(*canvas.get(), dst);
    if (node.GetRSSurfaceHandler() && node.GetRSSurfaceHandler()->GetBuffer()) {
        RSUniRenderUtil::UpdateRealSrcRect(node, absRect);
    }
}

void RSUniHwcVisitor::UpdateDstRect(RSSurfaceRenderNode& node, const RectI& absRect, const RectI& clipRect)
{
    auto dstRect = absRect;
    if (!node.IsHardwareEnabledTopSurface()) {
        // If the screen is expanded, intersect the destination rectangle with the screen rectangle
        dstRect = dstRect.IntersectRect(RectI(0, 0, uniRenderVisitor_.screenInfo_.width,
            uniRenderVisitor_.screenInfo_.height));
        // global positon has been transformd to screen position in absRect
    }
    // If the node is a hardware-enabled type, intersect its destination rectangle with the prepare clip rectangle
    if (node.IsHardwareEnabledType() || node.IsHardwareEnabledTopSurface()) {
        dstRect = dstRect.IntersectRect(clipRect);
        if (uniRenderVisitor_.curSurfaceNode_ && (node.GetId() != uniRenderVisitor_.curSurfaceNode_->GetId())) {
            dstRect = dstRect.IntersectRect(uniRenderVisitor_.curSurfaceNode_->GetDstRect());
        }
    }
    dstRect.left_ = static_cast<int>(std::round(dstRect.left_ * uniRenderVisitor_.screenInfo_.GetRogWidthRatio()));
    dstRect.top_ = static_cast<int>(std::round(dstRect.top_ * uniRenderVisitor_.screenInfo_.GetRogHeightRatio()));
    dstRect.width_ = static_cast<int>(std::round(dstRect.width_ * uniRenderVisitor_.screenInfo_.GetRogWidthRatio()));
    dstRect.height_ = static_cast<int>(std::round(dstRect.height_ * uniRenderVisitor_.screenInfo_.GetRogHeightRatio()));
    // Set the destination rectangle of the node
    node.SetDstRect(dstRect);
    node.SetDstRectWithoutRenderFit(dstRect);
}

void RSUniHwcVisitor::UpdateHwcNodeByTransform(RSSurfaceRenderNode& node, const Drawing::Matrix& totalMatrix)
{
    if (!node.GetRSSurfaceHandler() || !node.GetRSSurfaceHandler()->GetBuffer()) {
        return;
    }
    node.SetInFixedRotation(uniRenderVisitor_.displayNodeRotationChanged_ ||
        uniRenderVisitor_.isScreenRotationAnimating_);
    const uint32_t apiCompatibleVersion = node.GetApiCompatibleVersion();
    (apiCompatibleVersion != INVALID_API_COMPATIBLE_VERSION && apiCompatibleVersion < API18) ?
        RSUniRenderUtil::DealWithNodeGravityOldVersion(node, screenInfo_) :
        RSUniRenderUtil::DealWithNodeGravity(node, totalMatrix);
    RSUniRenderUtil::DealWithScalingMode(node, totalMatrix);
    RSUniRenderUtil::LayerRotate(node, screenInfo_);
    RSUniRenderUtil::LayerCrop(node, screenInfo_);
    RSUniRenderUtil::CalcSrcRectByBufferFlip(node, screenInfo_);
    node.SetCalcRectInPrepare(true);
}
} // namespace Rosen
} // namespace OHOS