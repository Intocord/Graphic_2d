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

#include "common/rs_optional_trace.h"

namespace OHOS {
namespace Rosen {
constexpr uint32_t API18 = 18;
constexpr uint32_t INVALID_API_COMPATIBLE_VERSION = 0;

const std::map<HWCDisabledSrcType, std::string> RSUniHwcVisitor::disabledSrcToStringMap = {
    { HWCDisabledSrcType::HWC_FILTER_RECT, "filter rect" },
    { HWCDisabledSrcType::TRANSPARENT_CLEAN_FILTER, "transparentCleanFilter" },
    { HWCDisabledSrcType::TRANSPARENT_DIRTY_FILTER, "transparentDirtyFilter" },
    { HWCDisabledSrcType::ACCUMULATED_ALPHA, "accumulated alpha" },
    { HWCDisabledSrcType::ROTATION, "rotation" },
    { HWCDisabledSrcType::HWC_NODE_ABOVE, "corner radius + hwc node below" },
    { HWCDisabledSrcType::BACKGROUND_ALPHA, "background color alpha < 1" },
    { HWCDisabledSrcType::INVALID_PARAM, "anco has gpu" },
    { HWCDisabledSrcType::HWC_PREVALIDATE, "prevalidate" },
    { HWCDisabledSrcType::SRC_PIXEL, "isYUVBufferFormat and localClip not match bounds" },
    { HWCDisabledSrcType::BUFFER_NONMATCH, "param/invisible/no buffer" },
    { HWCDisabledSrcType::RENDER_HDR_SURFACE, "having UniRenderHdrSurface/DRM nodes" },
    { HWCDisabledSrcType::SOLID_BACKGROUND_ALPHA, "solid background color" },
    { HWCDisabledSrcType::HARD_CURSOR, "pointWindow and pointSurfaceHandler" },
    { HWCDisabledSrcType::ANCO, "anco has gpu" },
};

RSUniHwcVisitor::RSUniHwcVisitor(RSUniRenderVisitor& visitor) : uniRenderVisitor_(visitor) {}
RSUniHwcVisitor::~RSUniHwcVisitor() {}

void RSUniHwcVisitor::DFXForHWC(std::shared_ptr<RSSurfaceRenderNode>& hwcNodePtr, HWCDisabledSrcType disabledReason,
    std::string metaData)
{
    std::string disabledString = "INVALID_SRC";
    if (auto iter = disabledSrcToStringMap.find(disabledReason); iter != disabledSrcToStringMap.end()) {
        disabledString = iter->second;
    }
    RS_OPTIONAL_TRACE_NAME_FMT("hwc debug: name:%s id:%" PRIu64 "disabled by %s %s",
        hwcNodePtr->GetName().c_str(), hwcNodePtr->GetId(), disabledString.c_str(), metaData.c_str());
    HWCHiperfLog(hwcNodePtr, disabledString);
    hwcDisabledReasonCollection_.UpdateHwcDisabledReasonForDFX(hwcNodePtr->GetId(),
        disabledReason, hwcNodePtr->GetName());
}

void RSUniHwcVisitor::HWCHiperfLog(std::shared_ptr<RSSurfaceRenderNode>& node,
    std::string disabledContext, std::string metaData)
{
#ifdef HIPERF_TRACE_ENABLE
    RS_LOGW("hiperf_surface: name:%{public}s disabled by %{public}s, "
        "surfaceRect: [%{public}d, %{public}d, %{public}d, %{public}d]->"
        "[%{public}d, %{public}d, %{public}d, %{public}d], meta: %{public}s",
        node->GetName().c_str(), disabledContext.c_str(),
        node->GetSrcRect().GetLeft(), node->GetSrcRect().GetTop(),
        node->GetSrcRect().GetRight(), node->GetSrcRect().GetBottom(),
        node->GetDstRect().GetLeft(), node->GetDstRect().GetTop(),
        node->GetDstRect().GetRight(), node->GetDstRect().GetBottom(), metaData.c_str());
#endif
}

void RSUniHwcVisitor::UpdateSrcRect(RSSurfaceRenderNode& node,
    const Drawing::Matrix& absMatrix, const RectI& absRect)
{
    auto canvas = std::make_unique<Rosen::Drawing::Canvas>(uniRenderVisitor_.screenInfo_.phyWidth,
        uniRenderVisitor_.screenInfo_.phyHeight);
    canvas->ConcatMatrix(absMatrix);

    const auto& dstRect = node.GetDstRect();
    Drawing::RectI dst = { std::round(dstRect.GetLeft()), std::round(dstRect.GetTop()), std::round(dstRect.GetRight()),
                           std::round(dstRect.GetBottom()) };
    node.UpdateSrcRect(*canvas.get(), dst);
    if (node.GetRSSurfaceHandler() && node.GetRSSurfaceHandler()->GetBuffer()) {
        RSUniHwcComputeUtil::UpdateRealSrcRect(node, absRect);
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
        RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, uniRenderVisitor_.screenInfo_) :
        RSUniHwcComputeUtil::DealWithNodeGravity(node, totalMatrix);
    RSUniHwcComputeUtil::DealWithScalingMode(node, totalMatrix);
    RSUniHwcComputeUtil::LayerRotate(node, uniRenderVisitor_.screenInfo_);
    RSUniHwcComputeUtil::LayerCrop(node, uniRenderVisitor_.screenInfo_);
    RSUniHwcComputeUtil::CalcSrcRectByBufferFlip(node, uniRenderVisitor_.screenInfo_);
    node.SetCalcRectInPrepare(true);
}
} // namespace Rosen
} // namespace OHOS