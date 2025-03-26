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
    // RSModifierType::SCALE_Z,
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

    // TODO:后续梳理完成
};

uint16_t OccluderNode::screenWidth_ = 0;
uint16_t OccluderNode::screenHeight_ = 0;
int32_t OccluderNode::debugLevel_ = 0;

void OccluderNode::PrintNodeInfo(std::shared_ptr<OccluderNode> newNode)
{
    NodeId leftId = newNode->leftNode_.lock() ? newNode->leftNode_.lock()->id_ : 0;
    NodeId rightId = newNode->rightNode_.lock() ? newNode->rightNode_.lock()->id_ : 0;
    NodeId parentId = newNode->parentOcNode_.lock() ? newNode->parentOcNode_.lock()->id_ : 0;
    NodeId firstChild = newNode->firstChild_ ? newNode->firstChild_->id_ : 0;
    NodeId lastChild = newNode->lastChild_ ? newNode->lastChild_->id_ : 0;
    RS_TRACE_NAME_FMT("%s node id %llu, parent %llu left node %llu, right node %llu,  first child %llu, last child %llu,",
        __func__, newNode->id_, parentId, leftId, rightId, firstChild, lastChild);
}

void OccluderNode::ForwardOrderInsert(std::shared_ptr<OccluderNode> newNode)
{
    //RS_TRACE_NAME_FMT("%s parent id %llu, node id %llu", __func__, id_, newNode->id_);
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

void OccluderNode::ReverseOrderInsert(std::shared_ptr<OccluderNode> newNode)
{
    //RS_TRACE_NAME_FMT("%s parent id %llu, node id %llu", __func__, id_, newNode->id_);
    if (!newNode) {
        return;
    }
    if (!isPredictEnable_) {
        predictReverseInsertNode_ = lastChild_;
        isPredictEnable_ = true;
    }
    auto current = predictReverseInsertNode_.lock();
    if (current == newNode) {
        predictReverseInsertNode_ = newNode->leftNode_;
        return;
    }
    if (auto oldParent = newNode->parentOcNode_.lock()) {
        oldParent->RemoveChild(newNode);
    }
    newNode->parentOcNode_ = weak_from_this();
    if (current) {
        InsertAfter(current, newNode);
    } else {
        InsertAsFirstChild(newNode);
    }
    predictReverseInsertNode_ = newNode->leftNode_;
}

void OccluderNode::InsertBefore(std::shared_ptr<OccluderNode> current, std::shared_ptr<OccluderNode> newNode)
{
    //RS_TRACE_NAME_FMT("%s cur id %llu, node id %llu", __func__, current->id_, newNode->id_);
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

void OccluderNode::InsertAfter(std::shared_ptr<OccluderNode> current, std::shared_ptr<OccluderNode> newNode)
{
    //RS_TRACE_NAME_FMT("%s cur id %llu, node id %llu", __func__, current->id_, newNode->id_);
    auto right = current->rightNode_.lock();
    newNode->leftNode_ = current;
    newNode->rightNode_ = right;
    current->rightNode_ = newNode;
    if (right) {
        right->leftNode_ = newNode;
    } else {
        lastChild_ = newNode;
    }
}

void OccluderNode::InsertAsLastChild(std::shared_ptr<OccluderNode> newNode)
{
    //RS_TRACE_NAME_FMT("%s node id %llu", __func__, newNode->id_);
    if (!lastChild_) {
        firstChild_ = lastChild_ = newNode;
    } else {
        lastChild_->rightNode_ = newNode;
        newNode->leftNode_ = lastChild_;
        lastChild_ = newNode;
    }
}

void OccluderNode::InsertAsFirstChild(std::shared_ptr<OccluderNode> newNode)
{
    //RS_TRACE_NAME_FMT("%s node id %llu", __func__, newNode->id_);
    if (!firstChild_) {
        firstChild_ = lastChild_ = newNode;
    } else {
        firstChild_->leftNode_ = newNode;
        newNode->rightNode_ = firstChild_;
        firstChild_ = newNode;
    }
}

bool OccluderNode::RemoveChild(const std::shared_ptr<OccluderNode>& child)
{
    if (!child || !child->parentOcNode_.lock() || child->parentOcNode_.lock().get() != this) {
        return false;
    }
    //RS_TRACE_NAME_FMT("%s parentid %llu, node id %llu", __func__, child->parentOcNode_.lock()->id_, child->id_);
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
    if (child == predictReverseInsertNode_.lock()) {
        predictReverseInsertNode_ = child->leftNode_;
    }
    child->parentOcNode_.reset();
    child->leftNode_.reset();
    child->rightNode_.reset();
    return true;
}

void OccluderNode::PreorderTraversal(
    const std::shared_ptr<OccluderNode>& root, std::vector<std::shared_ptr<OccluderNode>>& result)
{
    if (!root || root->isSubTreeIgnored_)
        return;
    RS_TRACE_NAME_FMT("%s print node id %llu", __func__, root->id_);
    result.push_back(root);
    std::shared_ptr<OccluderNode> child = root->firstChild_;
    while (child) {
        PreorderTraversal(child, result);
        child = child->rightNode_.lock();
    }
}

void OccluderNode::UpdateSkipNodeProp(const std::shared_ptr<OccluderNode>& ocNode)
{
    if (!ocNode || ocNode->isSubTreeIgnored_) {
        return;
    }
    auto parentShared = ocNode->parentOcNode_.lock();
    if (parentShared == nullptr) {
        return;
    }
    // if (!ocNode->IsNeedUpdate()) {
    //     return;
    // }
    ocNode->CalculateNodeAllBounds();
    std::shared_ptr<OccluderNode> child = ocNode->firstChild_;
    while (child) {
        UpdateSkipNodeProp(child);
        child = child->rightNode_.lock();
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
    type_ = node.GetType();
    scale_ = renderProperties.GetScale();
    alpha_ = renderProperties.GetAlpha();

    if (renderProperties.GetClipToBounds() || renderProperties.GetClipToFrame() || renderProperties.GetClipToRRect()) {
        isNeedClip_ = true;
    } else {
        isNeedClip_ = false;
    }
    radius_ = std::max({0.0f, renderProperties.GetCornerRadius().x_, renderProperties.GetCornerRadius().y_,
        renderProperties.GetCornerRadius().z_, renderProperties.GetCornerRadius().w_ });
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
        isNeedRRect_ = true;
        clipRRect.Move(translate.x_, translate.y_);
        drawRectBeforeClip_ = drawRect_;
        drawRect_ = drawRect_.IntersectRect(clipRRect);
    }
}

std::string OccluderNode::PrintRsTreeString(bool isNodeDropped)
{
    std::stringstream ss;
    ss << "printRsTree id: " << std::to_string(id_)
       << ", occludedBy id: " << std::to_string(occludedById_)
       << ", outerRectCoords left: " << outerRectI.GetLeft()
       << ", right: " << outerRectI.GetRight()
       << ", top: " << outerRectI.GetTop()
       << ", bottom: " << outerRectI.GetBottom()
       << ", innerRectCoords left: " << innerRectI.GetLeft()
       << ", right: " << innerRectI.GetRight()
       << ", top: " << innerRectI.GetTop()
       << ", bottom: " << innerRectI.GetBottom()
       << ", subTreeIgnore: " << isSubTreeIgnored_
       << ", outOfScreen: " << outOfScreen_
       << ", opaque: " << opaque_
       << ", alpha_: " << alpha_ * parentAlpha_
       << ", isNeedClip_: " << isNeedClip_
       << ", hasChildrenOutOfRect_: " << hasChildrenOutOfRect_
       << ", IsNodeDropped: " << isNodeDropped;
    return ss.str();
}

void OccluderNode::SetOcNodeOpaqueInfo(const RSRenderNode& node)
{
    auto& renderProperties = node.GetRenderProperties();
    if (node.IsPureContainer()
        || !(ROSEN_EQ(renderProperties.GetAlpha(), 1.0f))
        || renderProperties.NeedFilter()
        || !(static_cast<uint8_t>(renderProperties.GetBackgroundColor().GetAlpha())
             >= UINT8_MAX && !renderProperties.IsBgBrightnessValid())//){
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

static RectI16 inline compute_inner(RectF drawRect, float radius)
{
    if (drawRect.IsEmpty()) {
        return RectI16();
    }
    auto left = safe_cast(std::ceil(drawRect.GetLeft()));
    auto right = safe_cast(std::floor(drawRect.GetRight()));
    auto top = safe_cast(std::ceil(drawRect.GetTop() + radius));
    auto bottom = safe_cast(std::floor(drawRect.GetBottom() - radius));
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
    isAlphaNeed_ = alpha < 0.99f;
    absPositions_ = parentShared->absPositions_ + positions_ * parentScale_;
    auto scaleDrawRect = RectF(drawRect_.GetLeft() * parentScale_.x_,
        drawRect_.GetTop() * parentScale_.y_,
        drawRect_.GetWidth() * parentScale_.x_,
        drawRect_.GetHeight() * parentScale_.y_);
    auto absDrawRect = scaleDrawRect.Offset(parentShared->absPositions_.x_, parentShared->absPositions_.y_);
    outerRectI = compute_outer(absDrawRect);
    innerRectI = compute_inner(absDrawRect, radius_);
    outerRectClip_ = parentShared->outerRectClip_;
    innerRectClip_ = parentShared->innerRectClip_;
    outerRectI = outerRectI.IntersectRect(outerRectClip_);
    innerRectI = innerRectI.IntersectRect(innerRectClip_);
    if (innerRectI.IsEmpty()) {
        opaque_ = false;
    }

    if (isNeedClip_) {
        outerRectClip_ = outerRectI;
        innerRectClip_ = innerRectI;
        if (isNeedRRect_) {
            auto scaleDrawRect = RectF(drawRectBeforeClip_.GetLeft() * parentScale_.x_,
                drawRectBeforeClip_.GetTop() * parentScale_.y_,
                drawRectBeforeClip_.GetWidth() * parentScale_.x_,
                drawRectBeforeClip_.GetHeight() * parentScale_.y_);
            auto absDrawRect = scaleDrawRect.Offset(parentShared->absPositions_.x_, parentShared->absPositions_.y_);
            outerRectI = compute_outer(absDrawRect);
            outerRectI = outerRectI.IntersectRect(parentShared->outerRectClip_);
        }
    }
    outOfScreen_ = IsOutOfScreen(outerRectI);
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
    auto drawRegion = node.GetDrawRegion();
    if (drawRegion != nullptr) {
        isSubTreeIgnored_ = true;
        return;
    }
}

bool OccluderNode::IsNeedUpdate()
{
    auto parentShared = parentOcNode_.lock();
    if (parentShared == nullptr || isSubTreeIgnored_) {
        return false;
    }
    if (parentScale_ == parentShared->scale_ * parentShared->parentScale_ &&
        absPositions_ == parentShared->absPositions_ + positions_ * parentScale_ &&
        outerRectClip_ == parentShared->outerRectClip_ && innerRectClip_ == parentShared->innerRectClip_) {
        return false;
    }
    return true;
}

void OccluderNode::SetClipRectByScreen()
{
    outerRectClip_.SetAll(0, 0, screenWidth_, screenHeight_);
    innerRectClip_.SetAll(0, 0, screenWidth_, screenHeight_);
}

bool OccluderNode::IsOutOfScreen(const RectI16 &absDrawRect)
{
    return absDrawRect.GetLeft() >= screenWidth_ ||
        absDrawRect.GetRight() < 0 ||
        absDrawRect.GetTop() >= screenHeight_ ||
        absDrawRect.GetBottom() < 0 ||
        absDrawRect.IsEmpty();
}

RectI16 OccluderNode::globalCoverRect_ = RectI16();
int OccluderNode::globalCoverArea_ = 0;
uint64_t OccluderNode::globalCoverId_ = 0;

void OccluderNode::OccluderDetect(const std::shared_ptr<OccluderNode>& root,
    std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes)
{
    RS_TRACE_NAME_FMT(__func__);
    globalCoverRect_.Clear();
    globalCoverArea_ = 0;
    globalCoverId_ = 0;
    OccluderDetectInner(root, dropNodes, treeDropNodes);
}

void OccluderNode::OccluderDetectInner(const std::shared_ptr<OccluderNode>& root,
    std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes)
{
    if (root == nullptr || root->isSubTreeIgnored_) {
        return;
    }
    root->isPredictEnable_ = false;
    root->occludedById_ = 0;
    std::shared_ptr<OccluderNode> child = root->lastChild_;
    auto maxChildCoverRect = RectI16();
    int maxChildCoverArea = 0;
    while (child) {
        OccluderDetectInner(child, dropNodes, treeDropNodes);
        if (!child->isSubTreeIgnored_ && child->coverArea_ > maxChildCoverArea) {
            maxChildCoverRect = child->coverRect_;
            maxChildCoverArea = child->coverArea_;
        }
        child = child->leftNode_.lock();
    }
    if (root->type_ == RSRenderNodeType::CANVAS_NODE) {
        if (root->outOfScreen_ || root->outerRectI.IsInsideOf(globalCoverRect_)) {
            dropNodes.insert(root->id_);
            root->occludedById_ = globalCoverId_;
        } else if (root->outerRectI.IsInsideOf(maxChildCoverRect)) {
            dropNodes.insert(root->id_);
            root->occludedById_ = 1;
        }
    }
    if (root->IsOpaque()) {
        root->coverArea_ = root->innerRectI.GetWidth() * root->innerRectI.GetHeight();
        root->coverRect_ = root->innerRectI;
    } else {
        root->coverArea_ = 0;
        root->coverRect_ = RectI16();
    }
    if (root->coverArea_ > globalCoverArea_) {
        globalCoverRect_ = root->coverRect_;
        globalCoverArea_ = root->coverArea_;
        globalCoverId_ = root->id_;
    }
    if (maxChildCoverArea > root->coverArea_) {
        root->coverRect_ = maxChildCoverRect;
        root->coverArea_ = maxChildCoverArea;
    }
}
} // namespace OHOS::Rosen
