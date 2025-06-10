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

#include "feature/occlusion_culling/rs_occluder_handler.h"

#include "feature/occlusion_culling/rs_occluder_node.h"
#include "rs_trace.h"
#include "platform/common/rs_log.h"
#include "pipeline/rs_render_node.h"

namespace OHOS::Rosen {

const uint16_t VECTOR_SIZE = 1000; // Reserve the size of the vector
const uint64_t MAIN_SCREEN_ID = 0;


void RSOccluderHandler::NodeOffTree(const std::unordered_set<NodeId>& ids)
{
    if (!isOccluderStart_ || occluderNodeMapNew_.size() == 0) {
        return;
    }
    for (auto &id : ids) {
        if (keyOccluerNodeId_ == id) {
            OcclusionEnd();
        }
        auto it = occluderNodeMapNew_.find(id);
        if (it == occluderNodeMapNew_.end()) {
            continue;
        }
        auto parentShared = (it->second)->GetParentOcNode().lock();
        if (parentShared) {
            parentShared->RemoveChild(it->second);
        }
        occluderNodeMapNew_.erase(it);
        if (occluderNodeMapNew_.size() == 0) {
            return;
        }
    }
}

void RSOccluderHandler::OcclusionEnd()
{
    if (!isOccluderStart_) {
        return;
    }
    RS_TRACE_NAME_FMT("RSOccluderHandler::OcclusionEnd!");
    RS_LOGE("RSOccluderHandler::OcclusionEnd!");
    isOccluderStart_ = false;
    isReverseOrder_ = false;
    occluderFrameNums_ = 0;
    keyOccluerNodeId_ = INVALID_NODEID;
    occlusionScene_ = static_cast<int32_t>(OcclusionSceneType::SCENE_EXIT);
    subTreeSkipPrepareNode_.clear();
    occluderNodeMapNew_ = std::unordered_map<NodeId, std::shared_ptr<OccluderNode>>();
    rootOcNode_ = nullptr;
    sceneCount_ = 0;
}

std::unordered_set<NodeId> RSOccluderHandler::SyncDropNode()
{
    return std::move(dropNodes_);
}

std::unordered_set<NodeId> RSOccluderHandler::SyncTreeDropNode()
{
    return std::move(treeDropNodes_);
}

void RSOccluderHandler::SetScreen(const ScreenInfo& screenInfo, bool rotationChange)
{
    if (!isOccluderStart_ ) {
        return;
    }
    if (rotationChange) {
        OcclusionEnd();
    }
    // only collect main display
    isCollectNode_ = (screenInfo.id == MAIN_SCREEN_ID);
    if (!isCollectNode_ || (screenInfo.width == OccluderNode::screenWidth_ &&
        screenInfo.height == OccluderNode::screenHeight_)) {
        return;
    }
    OccluderNode::screenWidth_ = screenInfo.width;
    OccluderNode::screenHeight_ = screenInfo.height;
}

void RSOccluderHandler::CollectAllParentNodeOfFocusNode(const RSRenderNode& node)
{
    std::list<std::shared_ptr<RSRenderNode>> focusNodeParentsList;
    auto parent = node.GetParent().lock();
    while (parent && parent->GetType() != RSRenderNodeType::DISPLAY_NODE) {
        focusNodeParentsList.push_front(parent);
        parent = parent->GetParent().lock();
    }
    for (auto iter = focusNodeParentsList.begin(); iter != focusNodeParentsList.end(); ++iter) {
        CollectOneNode(*(*iter));
    }
}

void RSOccluderHandler::CollectNodeForOcclusion(const RSRenderNode& node)
{
    if (!isOccluderStart_ || !isCollectNode_) {
        return;
    }
    //RS_TRACE_NAME_FMT("RSOccluderHandler::CollectNodeForOcclusion node id = %llu, isReverseOrder = %d", node.GetId(), isReverseOrder_);
    auto nodeType = node.GetType();
    if (focusNodeId_ != node.GetInstanceRootNodeId()) {
        return;
    }
    if (node.GetId() == focusNodeId_) {
        CollectRootNode(node);
    } else {
        CollectOneNode(node);
    }
}

void RSOccluderHandler::CollectChildrenForOcclusion(const RSRenderNode& node,
    bool isSubTreeNeedPrepare)
{
    if (isSubTreeNeedPrepare || !isOccluderStart_ ||
        focusNodeId_ != node.GetInstanceRootNodeId()) {
        return;
    }
    if (occluderFrameNums_ != 0) {
        subTreeSkipPrepareNode_.insert(node.GetId());
        return;
    }
    RS_TRACE_NAME_FMT("RSOccluderHandler::CollectChildrenForOcclusion node id = %llu", node.GetId());
    auto sortChildren = *(node.GetSortedChildren());
    DoCollectChildren(sortChildren);
}

void RSOccluderHandler::UpdateChildrenOutOfRectInfo(const RSRenderNode& node)
{
    if (!isOccluderStart_ || focusNodeId_ != node.GetInstanceRootNodeId()) {
        return;
    }
    auto it = occluderNodeMapNew_.find(node.GetId());
    if (it == occluderNodeMapNew_.end()) {
        return;
    }
    auto ocNode = it->second;
    if (!ocNode) {
        return;
    }
    ocNode->UpdateChildrenOutOfRectInfo(node.HasChildrenOutOfRect());
}

void RSOccluderHandler::SetIsReverseOrder(bool isReverseOrder)
{
    if (!isOccluderStart_) {
        return;
    }
    isReverseOrder_ = isReverseOrder;
}

void RSOccluderHandler::UpdateFocusNodeId(NodeId focusNodeId, const std::shared_ptr<RSRenderNode> rootNode)
{
    if (focusNodeId_ != focusNodeId) {
        OcclusionEnd();
    }
    focusNodeId_ = focusNodeId;
    rootNode_ = rootNode;
}

void RSOccluderHandler::UpdateSkipNodeProp()
{
    if (!isOccluderStart_ || subTreeSkipPrepareNode_.empty()) {
        return;
    }
    if (OccluderNode::debugLevel_ >= 2) {
        printRsTree(rootNode_);
    }
    RS_TRACE_NAME_FMT("RSOccluderHandler::UpdateSkipNodeProp.");
    // Traverse the last layer of prepare nodes, collecting from the bottom up
    for (auto nodeId : subTreeSkipPrepareNode_) {
        auto it = occluderNodeMapNew_.find(nodeId);
        if (it == occluderNodeMapNew_.end()) {
            continue;
        }
        OccluderNode::UpdateSkipNodeProp(it->second);
    }
    subTreeSkipPrepareNode_.clear();
}

void RSOccluderHandler::NodeOccluderCalculate()
{
    if (!isOccluderStart_) {
        if (OccluderNode::debugLevel_ >= 2) {
            printRsTree(rootNode_);
        }
        return;
    }
    dropNodes_.clear();
    treeDropNodes_.clear();
    dropNodes_.reserve(occluderNodeMapNew_.size());
    {
        RS_TRACE_NAME_FMT("RSOccluderHandler::NodeOccluderCalculate. new new");
        OccluderNode::OccluderDetect(rootOcNode_, dropNodes_, treeDropNodes_);
        RS_TRACE_NAME_FMT(
            "Finish occluder calculation new new, the size of occluderNodeVec size is %d, dropNodes size is %d "
            "treeDropNodes size is %d, frameNums is %d",
            occluderNodeMapNew_.size(), dropNodes_.size(), treeDropNodes_.size(), occluderFrameNums_);
    }
    DebugTraceAfterHidden();
    occluderFrameNums_++;
}

void RSOccluderHandler::SetOcclusionScene(const std::shared_ptr<RSRenderNode> rootNode,
    int occlusionSceneNew, NodeId keyNodeId)
{
    RS_TRACE_NAME_FMT("RSOccluderHandler::SetOcclusionScene occlusionSceneNew:%d", occlusionSceneNew);
    if (occlusionSceneNew != static_cast<int32_t>(OcclusionSceneType::SCENE_EXIT)) {
        sceneCount_ += 1;
    } else if (sceneCount_ > 0) {
        sceneCount_ -= 1;
    }
    if (sceneCount_ == 0) {
        OcclusionEnd();
        return;
    }
    RS_TRACE_NAME_FMT("RSOccluderHandler::SetOcclusionScene Start");
    isOccluderStart_ = RSSystemProperties::IsNodeHiddenEnable();
    OccluderNode::debugLevel_ = RSSystemProperties::GetOcDebugLevel();
    occluderFrameNumMaxForDebug_ = RSSystemProperties::GetOcDebugFrameNum();
    occluderFrameNums_ = 0;
    keyOccluerNodeId_ = keyNodeId;
    occlusionScene_ = occlusionSceneNew;
}

void RSOccluderHandler::DoCollectChildren(const std::vector<std::shared_ptr<RSRenderNode>>& sortChildren)
{
    std::for_each(sortChildren.begin(),sortChildren.end(),[&](std::shared_ptr<RSRenderNode> node) {
        isReverseOrder_ = false;
        CollectOneNode(*node);
        DoCollectChildren(*(node->GetSortedChildren()));
    });
}

void RSOccluderHandler::CollectRootNode(const RSRenderNode& node)
{
    RS_TRACE_NAME_FMT(__func__);
    if (node.GetId() != focusNodeId_) {
        return;
    }
    if (((static_cast<uint16_t>(node.GetRenderProperties().GetBoundsWidth()) != OccluderNode::screenWidth_ ||
         static_cast<uint16_t>(node.GetRenderProperties().GetBoundsHeight()) != OccluderNode::screenHeight_))
         || occluderFrameNums_ > occluderFrameNumMaxForDebug_) {
        OcclusionEnd();
        return;
    }
    std::shared_ptr<OccluderNode> ocNode = std::make_shared<OccluderNode>(node.GetId(), node.GetType());
    ocNode->SetClipRectByScreen();
    rootOcNode_ = ocNode;
    occluderNodeMapNew_[ocNode->GetId()] = ocNode;
    subTreeSkipPrepareNode_.clear();
}

void RSOccluderHandler::CollectSurfaceNode(const RSRenderNode& node)
{
    if (((static_cast<uint16_t>(node.GetRenderProperties().GetBoundsWidth()) != OccluderNode::screenWidth_ ||
         static_cast<uint16_t>(node.GetRenderProperties().GetBoundsHeight()) != OccluderNode::screenHeight_))
         || occluderFrameNums_ > occluderFrameNumMaxForDebug_) {
        OcclusionEnd();
        return;
    }
    CollectOneNode(node);
}

void RSOccluderHandler::CollectOneNode(const RSRenderNode& node)
{
    std::shared_ptr<OccluderNode> ocNode;
    auto nodeId = node.GetId();
    auto parent = node.GetParent().lock();
    if (!parent) {
        return;
    }
    auto itParent = occluderNodeMapNew_.find(parent->GetId());
    if (itParent == occluderNodeMapNew_.end()) {
        return;
    }
    auto parentOcNode = itParent->second;

    auto itNode = occluderNodeMapNew_.find(node.GetId());
    ocNode = itNode != occluderNodeMapNew_.end() ?
        itNode->second : std::make_shared<OccluderNode>(nodeId, node.GetType());

    if (isReverseOrder_) {
        parentOcNode->ReverseOrderInsert(ocNode);
    } else {
        parentOcNode->ForwardOrderInsert(ocNode);
    }
    //TODO 移到到节点内部
    ocNode->CollectNodeProperties(node);
    ocNode->CalculateNodeAllBounds();
    occluderNodeMapNew_[nodeId] = ocNode;
}

void RSOccluderHandler::printRsTree(std::shared_ptr<RSRenderNode> node)
{
    if (!isOccluderStart_) {
        if (!node) {
            RS_TRACE_NAME_FMT("printRsTree error nullptr");
            return;
        }
        RS_TRACE_NAME_FMT("printRsTree when oc off node id: %lld ", node->GetId());
    for (auto& child : *node->GetSortedChildren()) {
            printRsTree(child);
        }
        return;
    }
    auto it = occluderNodeMapNew_.find(node->GetId());
    if (it == occluderNodeMapNew_.end()) {
        RS_TRACE_NAME_FMT("ERROR node id: %lld not collect", node->GetId());
        for (auto& child : *node->GetSortedChildren()) {
            printRsTree(child);
        }
        return;
    }
    auto ocNode = it->second;
    bool isNodeDropped =  dropNodes_.find(ocNode->GetId()) != dropNodes_.end();
    bool isTreeDropped = treeDropNodes_.find(ocNode->GetId()) != treeDropNodes_.end();
    RS_TRACE_NAME_FMT("%s isTreeDropped %d", ocNode->PrintRsTreeString(isNodeDropped).c_str(), isTreeDropped);
    for (auto& child : *node->GetSortedChildren()) {
        printRsTree(child);
    }
}

void RSOccluderHandler::DebugTraceAfterHidden()
{
    std::vector<std::shared_ptr<OccluderNode>> occluderNodeVec;
    if (OccluderNode::debugLevel_ > 0) {
        OccluderNode::PreorderTraversal(rootOcNode_, occluderNodeVec);
    }

    if (OccluderNode::debugLevel_ >= 2) {
        printRsTree(rootNode_);
    }
}

} // namespace OHOS::Rosen
