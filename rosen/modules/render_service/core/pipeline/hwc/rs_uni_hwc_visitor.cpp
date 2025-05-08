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
#include "feature/hdr/rs_hdr_util.h"
#include "hwc_param.h"
#include "pipeline/rs_canvas_render_node.h"

#include "common/rs_common_hook.h"
#include "common/rs_optional_trace.h"
#include "rs_profiler.h"

#undef LOG_TAG
#define LOG_TAG "RSUniHwcVisitor"

namespace OHOS {
namespace Rosen {
RSUniHwcVisitor::RSUniHwcVisitor(RSUniRenderVisitor& visitor) : uniRenderVisitor_(visitor) {}
RSUniHwcVisitor::~RSUniHwcVisitor() {}

bool RSUniHwcVisitor::FindRootAndUpdateMatrix(std::shared_ptr<RSRenderNode>& parent, Drawing::Matrix& matrix,
    const RSRenderNode& rootNode)
{
    bool findInRoot = parent ? parent->GetId() == rootNode.GetId() : false;
    while (parent && parent->GetType() != RSRenderNodeType::DISPLAY_NODE) {
        if (auto opt = RSUniHwcComputeUtil::GetMatrix(parent)) {
            matrix.PostConcat(opt.value());
        } else {
            break;
        }
        auto cloneNodeParent = parent->GetCurCloneNodeParent().lock();
        parent = cloneNodeParent ? cloneNodeParent : parent->GetParent().lock();
        if (!parent) {
            break;
        }
        findInRoot = parent->GetId() == rootNode.GetId() ? true : findInRoot;
    }
    return findInRoot;
}

void RSUniHwcVisitor::UpdateHwcNodeClipRect(std::shared_ptr<RSSurfaceRenderNode>& hwcNodePtr, RectI& clipRect,
    const RSRenderNode& rootNode)
{
    // The value here represents an imaginary plane of infinite width and infinite height,
    // using values summarized empirically.
    constexpr float MAX_FLOAT = std::numeric_limits<float>::max() * 1e-30;
    Drawing::Rect childRectMapped(0.0f, 0.0f, MAX_FLOAT, MAX_FLOAT);
    RSRenderNode::SharedPtr hwcNodeParent = hwcNodePtr;
    while (hwcNodeParent && hwcNodeParent->GetType() != RSRenderNodeType::DISPLAY_NODE &&
           hwcNodeParent->GetId() != rootNode.GetId()) {
        if (hwcNodeParent->GetType() == RSRenderNodeType::CANVAS_NODE) {
            const auto& parentProperties = hwcNodeParent->GetRenderProperties();
            const auto& parentGeoPtr = parentProperties.GetBoundsGeometry();
            parentGeoPtr->GetMatrix().MapRect(childRectMapped, childRectMapped);
            if (parentProperties.GetClipToBounds()) {
                auto selfDrawRectF = hwcNodeParent->GetSelfDrawRect();
                Drawing::Rect clipSelfDrawRect(selfDrawRectF.left_, selfDrawRectF.top_,
                    selfDrawRectF.GetRight(), selfDrawRectF.GetBottom());
                Drawing::Rect clipBoundRectMapped;
                parentGeoPtr->GetMatrix().MapRect(clipBoundRectMapped, clipSelfDrawRect);
                childRectMapped.IntersectRect(clipBoundRectMapped);
            }
            if (parentProperties.GetClipToFrame()) {
                auto left = parentProperties.GetFrameOffsetX() *
                    parentGeoPtr->GetMatrix().Get(Drawing::Matrix::SCALE_X);
                auto top = parentProperties.GetFrameOffsetY() * parentGeoPtr->GetMatrix().Get(Drawing::Matrix::SCALE_Y);
                Drawing::Rect clipFrameRect(
                    left, top, left + parentProperties.GetFrameWidth(), top + parentProperties.GetFrameHeight());
                Drawing::Rect clipFrameRectMapped;
                parentGeoPtr->GetMatrix().MapRect(clipFrameRectMapped, clipFrameRect);
                childRectMapped.IntersectRect(clipFrameRectMapped);
            }
            if (parentProperties.GetClipToRRect()) {
                RectF rectF = parentProperties.GetClipRRect().rect_;
                Drawing::Rect clipRect(rectF.left_, rectF.top_, rectF.GetRight(), rectF.GetBottom());
                Drawing::Rect clipRectMapped;
                parentGeoPtr->GetMatrix().MapRect(clipRectMapped, clipRect);
                childRectMapped.IntersectRect(clipRectMapped);
            }
        }
        hwcNodeParent = hwcNodeParent->GetParent().lock();
    }
    Drawing::Matrix rootNodeAbsMatrix = rootNode.GetRenderProperties().GetBoundsGeometry()->GetAbsMatrix();
    Drawing::Rect absClipRect;
    rootNodeAbsMatrix.MapRect(absClipRect, childRectMapped);
    Drawing::Rect prepareClipRect(uniRenderVisitor_.prepareClipRect_.left_,
                                  uniRenderVisitor_.prepareClipRect_.top_,
                                  uniRenderVisitor_.prepareClipRect_.GetRight(),
                                  uniRenderVisitor_.prepareClipRect_.GetBottom());
    absClipRect.IntersectRect(prepareClipRect);
    clipRect.left_ = static_cast<int>(std::floor(absClipRect.GetLeft()));
    clipRect.top_ = static_cast<int>(std::floor(absClipRect.GetTop()));
    clipRect.width_ = static_cast<int>(std::ceil(absClipRect.GetRight() - clipRect.left_));
    clipRect.height_ = static_cast<int>(std::ceil(absClipRect.GetBottom() - clipRect.top_));
}

bool RSUniHwcVisitor::UpdateIsOffscreen(RSCanvasRenderNode& node)
{
    const auto& property = node.GetRenderProperties();
    bool isCurrOffscreen = isOffscreen_;
    isOffscreen |= property.IsColorBlendApplyTypeOffscreen() && !property.IsColorBlendModeNone();
    // The meaning of first prepared offscreen node is either its colorBlendApplyType is not FAST or
    // its colorBlendMode is NONE.
    // Node will classified as blendWithBackground if it is the first prepared offscreen node and
    // its colorBlendMode is neither NONE nor SRC_OVER
    node.GetHwcRecorder().SetBlendWithBackground(!isCurrOffscreen && isOffscreen_ && property.IsColorBlendModeValid());
    return isCurrOffscreen;
}

bool RSUniHwcVisitor::IsDisableHwcOnExpandScreen() const
{
    if (uniRenderVisitor_.curDisplayNode_ == nullptr) {
        RS_LOGE("curDisplayNode is null");
        return false;
    }

    // screenId > 0 means non-primary screen normally.
    return HWCParam::IsDisableHwcOnExpandScreen() &&
        uniRenderVisitor_.curDisplayNode_->GetScreenId() > 0;
}
} // namespace Rosen
} // namespace OHOS