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

#include "feature/occlusion_culling/rs_occluder_node.h"

#include <sstream>
#include "rs_trace.h"
#include "platform/common/rs_log.h"
#include "pipeline/rs_render_node.h"

namespace OHOS::Rosen {
const uint16_t NODE_BOUND_NUMBER = 4;
const std::unordered_set<RSModifierType> OPAQUE_MODIFIERS = {
    RSModifierType::BOUNDS,
    RSModifierType::FRAME,
    RSModifierType::POSITION_Z,
    RSModifierType::PIVOT,
    RSModifierType::PIVOT_Z,
    RSModifierType::SCALE,
    RSModifierType::SCALE_Z,
    RSModifierType::TRANSLATE,
    RSModifierType::TRANSLATE_Z,
    RSModifierType::CORNER_RADIUS,
    RSModifierType::FOREGROUND_COLOR,
    RSModifierType::BACKGROUND_COLOR,
    RSModifierType::CLIP_RRECT,
    RSModifierType::CLIP_BOUNDS,
    RSModifierType::CLIP_TO_BOUNDS,
    RSModifierType::CLIP_TO_FRAME,
    RSModifierType::VISIBLE,
    RSModifierType::ALPHA,
    RSModifierType::ALPHA_OFFSCREEN,
    RSModifierType::BORDER_COLOR,
};
const std::unordered_set<RSModifierType> OCCLUDER_MODIFIERS = {
    RSModifierType::BG_IMAGE,
    RSModifierType::BG_IMAGE_INNER_RECT,
    RSModifierType::BG_IMAGE_WIDTH,
    RSModifierType::BG_IMAGE_HEIGHT,
    RSModifierType::BG_IMAGE_POSITION_X,
    RSModifierType::BG_IMAGE_POSITION_Y,
    RSModifierType::BRIGHTNESS,
    RSModifierType::BORDER_WIDTH,
    RSModifierType::BORDER_STYLE,
    RSModifierType::BORDER_DASH_WIDTH,
    RSModifierType::BORDER_DASH_GAP,
};

int32_t OccluderNode::debugLevel_ = 0;

void OccluderNode::ForwardOrderInsert(std::shared_ptr<OccluderNode> newNode)
{
    if (!newNode) {
        return;
    }
    if (!isPredictEnable_) {
        predictForwardInsertNode_ = firstChild_;
        isPredictEnable_ = true;
    }
    auto current = predictForwardInsertNode_.lock();
    if (current == newNode) {
        predictForwardInsertNode_ = newNode->rightNode_;
        return;
    }
    if (auto oldParent = newNode->parentOcNode_.lock()) {
        oldParent->RemoveChild(newNode);
    }
    newNode->parentOcNode_ = weak_from_this();
    if (current) {
        InsertBefore(current, newNode);
    } else {
        InsertAsLastChild(newNode);
    }
    predictForwardInsertNode_ = newNode->rightNode_;
}

void OccluderNode::InsertBefore(std::shared_ptr<OccluderNode> current, std::shared_ptr<OccluderNode> newNode)
{
    auto left = current->leftNode_.lock();
    newNode->leftNode_ = left;
    newNode->rightNode_ = current;
    current->leftNode_ = newNode;
    if (left) {
        left->rightNode_ = newNode;
    } else {
        firstChild_ = newNode;
    }
}

void OccluderNode::InsertAsLastChild(std::shared_ptr<OccluderNode> newNode)
{
    if (!lastChild_) {
        firstChild_ = lastChild_ = newNode;
    } else {
        lastChild_->rightNode_ = newNode;
        newNode->leftNode_ = lastChild_;
        lastChild_ = newNode;
    }
}

bool OccluderNode::RemoveChild(const std::shared_ptr<OccluderNode>& child)
{
    if (!child || !child->parentOcNode_.lock() || child->parentOcNode_.lock().get() != this) {
        return false;
    }
    auto left = child->leftNode_.lock();
    auto right = child->rightNode_.lock();
    if (left) {
        left->rightNode_ = child->rightNode_;
    }
    if (right) {
        right->leftNode_ = child->leftNode_;
    }
    if (child == firstChild_) {
        firstChild_ = right;
    }
    if (child == lastChild_) {
        lastChild_ = left;
    }
    if (child == predictForwardInsertNode_.lock()) {
        predictForwardInsertNode_ = child->rightNode_;
    }
    child->parentOcNode_.reset();
    child->leftNode_.reset();
    child->rightNode_.reset();
    return true;
}

void OccluderNode::PreorderTraversal(std::vector<std::shared_ptr<OccluderNode>>& result)
{
    if (isSubTreeIgnored_) {
        return;
    }
    RS_TRACE_NAME_FMT("%s print node id %llu", __func__, id_);
    result.push_back(shared_from_this());
    std::shared_ptr<OccluderNode> child = firstChild_;
    while (child) {
        child->PreorderTraversal(result);
        child = child->rightNode_.lock();
    }
}

void OccluderNode::UpdateSkipNodeProp()
{
    if (isSubTreeIgnored_) {
        return;
    }
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr) {
        return;
    }
    CalculateNodeAllBounds();
    std::shared_ptr<OccluderNode> child = lastChild_;
    while (child) {
        child->UpdateSkipNodeProp();
        child = child->leftNode_.lock();
    }
}

void OccluderNode::CollectNodeProperties(const RSRenderNode& node)
{
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr || node.GetNodeGroupType() != RSRenderNode::NodeGroupType::NONE || node.GetIsTextureExportNode()) {
        isSubTreeIgnored_ = true;
        return;
    }

    SetNodeInfoByModifyOrCommand(node);
    if (isSubTreeIgnored_) {
        return;
    }
    auto& renderProperties = node.GetRenderProperties();
    auto skew = renderProperties.GetSkew();
    auto perspective = renderProperties.GetPersp();
    auto degree = renderProperties.GetRotation();

    if (!ROSEN_EQ(degree, 0.f) || !ROSEN_EQ(skew[0], 0.f) || !ROSEN_EQ(skew[1], 0.f) ||
        (node.GetSharedTransitionParam() != nullptr) ||
        !ROSEN_EQ(perspective[0], 0.f) || !ROSEN_EQ(perspective[1], 0.f) || renderProperties.GetClipBounds()) {
        isSubTreeIgnored_ = true;
        return;
    }

    isSubTreeIgnored_ = false;
    rootOcNode_ = parentShared->rootOcNode_;
    scale_ = renderProperties.GetScale();
    alpha_ = renderProperties.GetAlpha();

    if (renderProperties.GetClipToBounds() || renderProperties.GetClipToFrame() || renderProperties.GetClipToRRect()) {
        isNeedClip_ = true;
    } else {
        isNeedClip_ = false;
    }
    cornerRadius_ = renderProperties.GetCornerRadius();
    SetOcNodeOpaqueInfo(node);
    CalculateDrawRect(node, renderProperties);
}

void OccluderNode::CalculateDrawRect(const RSRenderNode& node, const RSProperties& renderProperties)
{
    auto originBounds = renderProperties.GetBounds();
    auto translate = renderProperties.GetTranslate();
    auto center = renderProperties.GetPivot();
    auto clipRRect = renderProperties.GetClipRRect().rect_;

    // calculate new pos.
    auto centOffset = center * Vector2f(originBounds.z_, originBounds.w_);
    positions_ = Vector2f(originBounds.x_, originBounds.y_);
    positions_ += centOffset;
    positions_ -= centOffset * scale_;
    positions_ += translate;

    // calculate drawRect.
    drawRect_ = RectF(positions_.x_, positions_.y_,
        originBounds.z_ * scale_.x_, originBounds.w_ * scale_.y_);
    if (isNeedClip_ && !clipRRect.IsEmpty()) {
        clipRRect.Move(translate.x_, translate.y_);
        drawRect_ = drawRect_.IntersectRect(clipRRect);
    }
}

std::string OccluderNode::GetOcNodeInfoString()
{
    std::stringstream ss;
    ss << "printRsTree id: " << std::to_string(id_)
       << ", occludedBy id: " << std::to_string(occludedById_)
       << ", outerRectCoords left: " << outerRectI_.GetLeft()
       << ", right: " << outerRectI_.GetRight()
       << ", top: " << outerRectI_.GetTop()
       << ", bottom: " << outerRectI_.GetBottom()
       << ", innerRectCoords left: " << innerRectI_.GetLeft()
       << ", right: " << innerRectI_.GetRight()
       << ", top: " << innerRectI_.GetTop()
       << ", bottom: " << innerRectI_.GetBottom()
       << ", subTreeIgnore: " << isSubTreeIgnored_
       << ", outOfScreen: " << outOfScreen_
       << ", opaque: " << opaque_
       << ", alpha_: " << alpha_ * parentAlpha_
       << ", isNeedClip_: " << isNeedClip_
       << ", hasChildrenOutOfRect_: " << hasChildrenOutOfRect_;
    return ss.str();
}

void OccluderNode::SetOcNodeOpaqueInfo(const RSRenderNode& node)
{
    auto& renderProperties = node.GetRenderProperties();
    if (node.IsPureContainer()
        || !(ROSEN_EQ(renderProperties.GetAlpha(), 1.0f))
        || renderProperties.NeedFilter()
        || !(static_cast<uint8_t>(renderProperties.GetBackgroundColor().GetAlpha())
             >= UINT8_MAX && !renderProperties.IsBgBrightnessValid())
        || node.GetDrawCmdModifiers().size() != 0) {
        opaque_ &= false;
    } else {
        opaque_ |= true;
    }
}

static int16_t inline safe_cast(float value)
{
    return static_cast<int16_t>(std::clamp(value, static_cast<float>(INT16_MIN), static_cast<float>(INT16_MAX)));
}

static RectI16 inline compute_outer(RectF drawRect)
{
    if (drawRect.IsEmpty()) {
        return RectI16();
    }
    auto left = safe_cast(std::floor(drawRect.GetLeft()));
    auto right = safe_cast(std::ceil(drawRect.GetRight()));
    auto top = safe_cast(std::floor(drawRect.GetTop()));
    auto bottom = safe_cast(std::ceil(drawRect.GetBottom()));
    if (left >= right || top >= bottom) {
        return RectI16();
    }
    return RectI16(left, top, right - left, bottom - top);
}

static RectI16 inline compute_inner(RectF drawRect, Vector4f cornerRadius)
{
    if (drawRect.IsEmpty()) {
        return RectI16();
    }
    auto left = safe_cast(std::ceil(drawRect.GetLeft()));
    auto right = safe_cast(std::floor(drawRect.GetRight()));
    auto top = safe_cast(std::ceil(drawRect.GetTop() + std::max(cornerRadius.x_, cornerRadius.y_)));
    auto bottom = safe_cast(std::floor(drawRect.GetBottom() - std::max(cornerRadius.w_, cornerRadius.z_)));
    if (left >= right || top >= bottom) {
        return RectI16();
    }
    return RectI16(left, top, right - left, bottom - top);
}

void OccluderNode::CalculateNodeAllBounds()
{
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr || isSubTreeIgnored_) {
        return;
    }

    parentScale_ = parentShared->scale_ * parentShared->parentScale_;
    parentAlpha_ = parentShared->alpha_ * parentShared->parentAlpha_;
    auto alpha = alpha_ * parentAlpha_;
    isAlphaNeed_ = alpha < 1.f;
    absPositions_ = parentShared->absPositions_ + positions_ * parentScale_;
    auto scaleDrawRect = RectF(drawRect_.GetLeft() * parentScale_.x_,
        drawRect_.GetTop() * parentScale_.y_,
        drawRect_.GetWidth() * parentScale_.x_,
        drawRect_.GetHeight() * parentScale_.y_);
    auto absDrawRect = scaleDrawRect.Offset(parentShared->absPositions_.x_, parentShared->absPositions_.y_);
    outerRectI_ = compute_outer(absDrawRect);
    innerRectI_ = compute_inner(absDrawRect, cornerRadius_);
    outerRectClip_ = parentShared->outerRectClip_;
    innerRectClip_ = parentShared->innerRectClip_;
    outerRectI_ = outerRectI_.IntersectRect(outerRectClip_);
    innerRectI_ = innerRectI_.IntersectRect(innerRectClip_);


    if (isNeedClip_) {
        outerRectClip_ = outerRectI_;
        innerRectClip_ = innerRectI_;
    }

    if (innerRectI_.IsEmpty()) {
        opaque_ = false;
    }
    outOfScreen_ = IsOutOfScreen(outerRectI_);
}

void OccluderNode::SetNodeInfoByModifyOrCommand(const RSRenderNode& node)
{
    if (isSubTreeIgnored_) {
        return;
    }
    opaque_ = true;
    for (const auto& pair : node.GetModifiers()) {
        auto modifyType = pair.second->GetType();
        if (OPAQUE_MODIFIERS.find(modifyType) == OPAQUE_MODIFIERS.end()) {
            opaque_ = false;
            if (OCCLUDER_MODIFIERS.find(modifyType) == OCCLUDER_MODIFIERS.end()) {
                isSubTreeIgnored_ = true;
                return;
            }
        }
    }
}

void OccluderNode::SetClipRect(const RSRenderNode& node)
{
    int16_t boundsWidth = node.GetRenderProperties().GetBoundsWidth();
    int16_t boundsHeight = node.GetRenderProperties().GetBoundsHeight();
    outerRectClip_.SetAll(0, 0, boundsWidth, boundsHeight);
    innerRectClip_.SetAll(0, 0, boundsWidth, boundsHeight);
}

bool OccluderNode::IsOutOfScreen(const RectI16 &absDrawRect)
{
    auto shared_root = rootOcNode_.lock();
    if (!shared_root) {
        return false;
    }
    return absDrawRect.GetLeft() >= shared_root->outerRectClip_.GetRight() ||
        absDrawRect.GetRight() < 0 ||
        absDrawRect.GetTop() >= shared_root->outerRectClip_.GetBottom() ||
        absDrawRect.GetBottom() < 0 ||
        absDrawRect.IsEmpty();
}

void OccluderNode::OccluderDetect(std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes)
{
    RS_TRACE_NAME_FMT(__func__);
    OccluderCoverInfo globalCoverInfo;
    OccluderDetectInner(globalCoverInfo, dropNodes, treeDropNodes);
}

OccluderCoverInfo OccluderNode::OccluderDetectInner(OccluderCoverInfo& globalCoverInfo,
    std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes)
{
    isPredictEnable_ = false;
    occludedById_ = 0;
    std::shared_ptr<OccluderNode> child = lastChild_;
    OccluderCoverInfo selfCoverInfo;
    OccluderCoverInfo maxChildCoverInfo;
    if (type_ == RSRenderNodeType::CANVAS_NODE && !isNeedClip_) {
        if (outOfScreen_ || outerRectI_.IsInsideOf(globalCoverInfo.rect_)) {
            dropNodes.insert(id_);
            occludedById_ = globalCoverInfo.id_;
        }
    }
    while (child) {
        if (!child->isSubTreeIgnored_) {
            auto childCoverInfo = child->OccluderDetectInner(globalCoverInfo, dropNodes, treeDropNodes);
            if (childCoverInfo.area_ > maxChildCoverInfo.area_) {
                maxChildCoverInfo = childCoverInfo;
            }
        }
        child = child->leftNode_.lock();
    }
    if (type_ == RSRenderNodeType::CANVAS_NODE && !isNeedClip_) {
        if (outerRectI_.IsInsideOf(maxChildCoverInfo.rect_)) {
            dropNodes.insert(id_);
            occludedById_ = 1;
        }
    }
    if (IsOpaque()) {
        selfCoverInfo.area_ = innerRectI_.GetWidth() * innerRectI_.GetHeight();
        selfCoverInfo.rect_ = innerRectI_;
    }
    if (selfCoverInfo.area_ > globalCoverInfo.area_) {
        globalCoverInfo = selfCoverInfo;
    }
    if (maxChildCoverInfo.area_ > selfCoverInfo.area_) {
        return maxChildCoverInfo;
    }
    return selfCoverInfo;
}
} // namespace OHOS::Rosen