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

#include "feature/occlusion_culling/rs_occlusion_node.h"

#include <sstream>
#include "platform/common/rs_log.h"
#include "pipeline/rs_render_node.h"
#include "rs_trace.h"

namespace OHOS::Rosen {
// When a node has a modifier that is not in the OPAQUE_MODIFIERS, it is judged as a non opaque node.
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
// When a node has a modifier that is not in the OPAQUE_MODIFIERS and OCCLUDER_MODIFIERS,
// it is determined that the subtree should not participate in occlusion culling.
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

void OcclusionNode::ForwardOrderInsert(std::shared_ptr<OcclusionNode> newNode)
{
    if (!newNode) {
        return;
    }
    if (!isInsertionPredictEnable_) {
        predictForwardInsertNode_ = firstChild_;
        isInsertionPredictEnable_ = true;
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

void OcclusionNode::InsertBefore(std::shared_ptr<OcclusionNode> current, std::shared_ptr<OcclusionNode> newNode)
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

void OcclusionNode::InsertAsLastChild(std::shared_ptr<OcclusionNode> newNode)
{
    if (!lastChild_) {
        firstChild_ = newNode;
        lastChild_ = newNode;
    } else {
        lastChild_->rightNode_ = newNode;
        newNode->leftNode_ = lastChild_;
        lastChild_ = newNode;
    }
}

bool OcclusionNode::RemoveChild(const std::shared_ptr<OcclusionNode>& child)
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

void OcclusionNode::CollectNodeProperties(const RSRenderNode& node)
{
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr || node.GetNodeGroupType() != RSRenderNode::NodeGroupType::NONE || node.GetIsTextureExportNode()) {
        isSubTreeIgnored_ = true;
        return;
    }

    SetNodeInfoByModifierOrCommand(node);
    SetOcNodeOpaqueInfo(node);
    if (isSubTreeIgnored_) {
        return;
    }
    const auto& renderProperties = node.GetRenderProperties();
    const auto& skew = renderProperties.GetSkew();
    const auto& perspective = renderProperties.GetPersp();
    const auto& degree = renderProperties.GetRotation();

    if (!ROSEN_EQ(degree, 0.f) || !ROSEN_EQ(skew[0], 0.f) || !ROSEN_EQ(skew[1], 0.f) ||
        (node.GetSharedTransitionParam() != nullptr) ||
        !ROSEN_EQ(perspective[0], 0.f) || !ROSEN_EQ(perspective[1], 0.f) || renderProperties.GetClipBounds()) {
        isSubTreeIgnored_ = true;
        return;
    }

    isSubTreeIgnored_ = false;
    rootOcclusionNode_ = parentShared->rootOcclusionNode_;
    localScale_ = renderProperties.GetScale();
    localAlpha_ = renderProperties.GetAlpha();

    if (renderProperties.GetClipToBounds() || renderProperties.GetClipToFrame() || renderProperties.GetClipToRRect()) {
        isNeedClip_ = true;
    } else {
        isNeedClip_ = false;
    }
    cornerRadius_ = renderProperties.GetCornerRadius();

    CalculateDrawRect(node, renderProperties);
}

void OcclusionNode::SetNodeInfoByModifierOrCommand(const RSRenderNode& node)
{
    if (isSubTreeIgnored_) {
        return;
    }
    isOpaque_ = true;
    for (const auto& pair : node.GetModifiers()) {
        auto modifierType = pair.second->GetType();
        // When a node has a modifier that is not in the OPAQUE_MODIFIERS, it is judged as a non opaque node.
        if (OPAQUE_MODIFIERS.find(modifierType) == OPAQUE_MODIFIERS.end()) {
            isOpaque_ = false;
            // When a node has a modifier that is not in the OPAQUE_MODIFIERS and OCCLUDER_MODIFIERS,
            // it is determined that the subtree should not participate in occlusion culling.
            if (OCCLUDER_MODIFIERS.find(modifierType) == OCCLUDER_MODIFIERS.end()) {
                isSubTreeIgnored_ = true;
                return;
            }
        }
    }
}

void OcclusionNode::SetOcNodeOpaqueInfo(const RSRenderNode& node)
{
    auto& renderProperties = node.GetRenderProperties();
    if (node.IsPureContainer() // Pure container node, no drawing content
        || !(ROSEN_EQ(renderProperties.GetAlpha(), 1.0f)) // Node has alpha attribute
        || renderProperties.NeedFilter() // Node has filter attribute
        // Node's background color has alpha attribute and brightness is not valid
        || !(static_cast<uint8_t>(renderProperties.GetBackgroundColor().GetAlpha()) 
             >= UINT8_MAX && !renderProperties.IsBgBrightnessValid())
        || node.GetDrawCmdModifiers().size() != 0) { // Node has commands to draw
        isOpaque_ &= false;
    }
}

void OcclusionNode::CalculateDrawRect(const RSRenderNode& node, const RSProperties& renderProperties)
{
    const auto& originBounds = renderProperties.GetBounds();
    const auto& translate = renderProperties.GetTranslate();
    const auto& center = renderProperties.GetPivot();
    auto clipRRect = renderProperties.GetClipRRect().rect_;

    // calculate new pos.
    auto centOffset = center * Vector2f(originBounds.z_, originBounds.w_);
    localPosition_ = Vector2f(originBounds.x_, originBounds.y_);
    localPosition_ += centOffset;
    localPosition_ -= centOffset * localScale_;
    localPosition_ += translate;

    // calculate drawRect.
    drawRect_ = RectF(localPosition_.x_, localPosition_.y_,
        originBounds.z_ * localScale_.x_, originBounds.w_ * localScale_.y_);
    if (isNeedClip_ && !clipRRect.IsEmpty()) {
        clipRRect.Move(translate.x_, translate.y_);
        drawRect_ = drawRect_.IntersectRect(clipRRect);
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

void OcclusionNode::CalculateNodeAllBounds()
{
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr || isSubTreeIgnored_) {
        return;
    }

    accumulatedScale_ = parentShared->localScale_ * parentShared->accumulatedScale_;
    accumulatedAlpha_ = parentShared->localAlpha_ * parentShared->accumulatedAlpha_;
    auto alpha = localAlpha_ * accumulatedAlpha_;
    isAlphaNeed_ = alpha < 1.f;
    isOpaque_ &= !isAlphaNeed_;
    absPositions_ = parentShared->absPositions_ + localPosition_ * accumulatedScale_;
    auto scaleDrawRect = RectF(drawRect_.GetLeft() * accumulatedScale_.x_,
        drawRect_.GetTop() * accumulatedScale_.y_,
        drawRect_.GetWidth() * accumulatedScale_.x_,
        drawRect_.GetHeight() * accumulatedScale_.y_);
    auto absDrawRect = scaleDrawRect.Offset(parentShared->absPositions_.x_, parentShared->absPositions_.y_);
    outerRect_ = compute_outer(absDrawRect);
    innerRect_ = compute_inner(absDrawRect, cornerRadius_);
    clipOuterRect_ = parentShared->clipOuterRect_;
    clipInnerRect_ = parentShared->clipInnerRect_;
    outerRect_ = outerRect_.IntersectRect(clipOuterRect_);
    innerRect_ = innerRect_.IntersectRect(clipInnerRect_);

    if (isNeedClip_) {
        clipOuterRect_ = outerRect_;
        clipInnerRect_ = innerRect_;
    }

    if (innerRect_.IsEmpty()) {
        isOpaque_ = false;
    }
    isOutOfRootRect_ = IsOutOfRootRect(outerRect_);
}

bool OcclusionNode::IsOutOfRootRect(const RectI16 &absDrawRect)
{
    auto shared_root = rootOcclusionNode_.lock();
    if (!shared_root) {
        return false;
    }
    return absDrawRect.GetLeft() >= shared_root->clipOuterRect_.GetRight() ||
        absDrawRect.GetRight() < 0 ||
        absDrawRect.GetTop() >= shared_root->clipOuterRect_.GetBottom() ||
        absDrawRect.GetBottom() < 0 ||
        absDrawRect.IsEmpty();
}

void OcclusionNode::UpdateClipRect(const RSRenderNode& node)
{
    auto& renderProperties = node.GetRenderProperties();
    int16_t boundsWidth = renderProperties.GetBoundsWidth();
    int16_t boundsHeight = renderProperties.GetBoundsHeight();
    clipOuterRect_.SetAll(0, 0, boundsWidth, boundsHeight);
    clipInnerRect_.SetAll(0, 0, boundsWidth, boundsHeight);
}

void OcclusionNode::UpdateSubTreeProp()
{
    if (isSubTreeIgnored_) {
        return;
    }
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr) {
        return;
    }
    CalculateNodeAllBounds();
    std::shared_ptr<OcclusionNode> child = lastChild_;
    while (child) {
        child->UpdateSubTreeProp();
        child = child->leftNode_.lock();
    }
}

void OcclusionNode::DetectOcclusion(std::unordered_set<NodeId>& culledNodes)
{
    RS_TRACE_NAME_FMT(__func__);
    OcclusionCoverageInfo globalCoverage;
    DetectOcclusionInner(globalCoverage, culledNodes);
}

OcclusionCoverageInfo OcclusionNode::DetectOcclusionInner(OcclusionCoverageInfo& globalCoverage,
    std::unordered_set<NodeId>& culledNodes)
{
    isInsertionPredictEnable_ = false;
    occludedById_ = 0;
    // Process nodes with high z-order first
    std::shared_ptr<OcclusionNode> child = lastChild_;
    OcclusionCoverageInfo selfCoverage;
    OcclusionCoverageInfo maxChildCoverage;
    // Currently, only canvas nodes without clipping attributes can be culled
    if (type_ == RSRenderNodeType::CANVAS_NODE && !isNeedClip_) {
        // Before traversing child nodes, check if this node is already fully covered by the global occlusion region.
        // This check can be optimized to cull the entire subtree in the future.
        if (isOutOfRootRect_ || outerRect_.IsInsideOf(globalCoverage.rect_)) {
            culledNodes.insert(id_);
            occludedById_ = globalCoverage.id_;
        }
    }
    while (child) {
        if (!child->isSubTreeIgnored_) {
            auto childCoverInfo = child->DetectOcclusionInner(globalCoverage, culledNodes);
            if (childCoverInfo.area_ > maxChildCoverage.area_) {
                maxChildCoverage = childCoverInfo;
            }
        }
        child = child->leftNode_.lock();
    }
    if (type_ == RSRenderNodeType::CANVAS_NODE && !isNeedClip_) {
        // Check if the node can be occluded by the max child node
        if (outerRect_.IsInsideOf(maxChildCoverage.rect_)) {
            culledNodes.insert(id_);
            occludedById_ = maxChildCoverage.id_;
        }
    }
    // When the node is a opaque node, update the global coverage info
    if (isOpaque_) {
        selfCoverage.area_ = innerRect_.GetWidth() * innerRect_.GetHeight();
        selfCoverage.rect_ = innerRect_;
        selfCoverage.id_ = id_;
        if (selfCoverage.area_ > globalCoverage.area_) {
            globalCoverage = selfCoverage;
        }
    }
    //Return the maximum coverage info of the subtree
    if (maxChildCoverage.area_ > selfCoverage.area_) {
        return maxChildCoverage;
    }
    return selfCoverage;
}

//Used for debugging, comparing rs node tree and occlusion node tree
void OcclusionNode::PreorderTraversal(std::vector<std::shared_ptr<OcclusionNode>>& result)
{
    if (isSubTreeIgnored_) {
        return;
    }
    RS_TRACE_NAME_FMT("%s node id %llu", __func__, id_);
    result.push_back(shared_from_this());
    std::shared_ptr<OcclusionNode> child = firstChild_;
    while (child) {
        child->PreorderTraversal(result);
        child = child->rightNode_.lock();
    }
}

std::string OcclusionNode::GetOcclusionNodeInfoString()
{
    std::stringstream ss;
    ss << "OcclusionNode id: " << std::to_string(id_)
       << ", occludedBy id: " << std::to_string(occludedById_)
       << ", outerRectCoords left: " << outerRect_.GetLeft()
       << ", right: " << outerRect_.GetRight()
       << ", top: " << outerRect_.GetTop()
       << ", bottom: " << outerRect_.GetBottom()
       << ", innerRectCoords left: " << innerRect_.GetLeft()
       << ", right: " << innerRect_.GetRight()
       << ", top: " << innerRect_.GetTop()
       << ", bottom: " << innerRect_.GetBottom()
       << ", subTreeIgnore: " << isSubTreeIgnored_
       << ", outOfScreen: " << isOutOfRootRect_
       << ", opaque: " << isOpaque_
       << ", alpha_: " << localAlpha_ * accumulatedAlpha_
       << ", isNeedClip_: " << isNeedClip_
       << ", hasChildrenOutOfRect_: " << hasChildrenOutOfRect_;
    return ss.str();
}
} // namespace OHOS::Rosen
