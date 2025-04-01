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

const uint16_t VECTOR_SIZE = 1000;

void RSOccluderHandler::NodeOffTree(const std::unordered_set<NodeId>& ids)
{
    if (!isOccluderStart_ || occluderNodeMap_.size() == 0) {
        return;
    }
    for (auto &id : ids) {
        if (keyOccluerNodeId_ == id) {
            OcclusionEnd();
        }
        auto it = occluderNodeMap_.find(id);
        if (it == occluderNodeMap_.end()) {
            continue;
        }
        auto parentShared = (it->second)->GetParentOcNode().lock();
        if (parentShared) {
            parentShared->RemoveChild(it->second);
        }
        occluderNodeMap_.erase(it);
        if (occluderNodeMap_.size() == 0) {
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
    occluderFrameNums_ = 0;
    keyOccluerNodeId_ = INVALID_NODEID;
    occlusionScene_ = static_cast<int32_t>(OcclusionSceneType::SCENE_EXIT);
    subTreeSkipPrepareNode_.clear();
    occluderNodeMap_ = std::unordered_map<NodeId, std::shared_ptr<OccluderNode>>();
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

void RSOccluderHandler::CollectNodeForOcclusion(const RSRenderNode& node)
{
    if (!isOccluderStart_) {
        return;
    }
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
    auto it = occluderNodeMap_.find(node.GetId());
    if (it == occluderNodeMap_.end()) {
        return;
    }
    auto ocNode = it->second;
    if (!ocNode) {
        return;
    }
    ocNode->UpdateChildrenOutOfRectInfo(node.HasChildrenOutOfRect());
}

void RSOccluderHandler::UpdateFocusNode(const std::shared_ptr<RSRenderNode> FocusNode)
{
    if (FocusNode->GetId() != focusNodeId_) {
        OcclusionEnd();
    }
    focusNodeId_ = FocusNode->GetId();
    rootNode_ = FocusNode;
}

void RSOccluderHandler::UpdateSkipNodeProp()
{
    if (!isOccluderStart_ || subTreeSkipPrepareNode_.empty()) {
        return;
    }
    RS_TRACE_NAME_FMT("RSOccluderHandler::UpdateSkipNodeProp.");
    for (auto nodeId : subTreeSkipPrepareNode_) {
        auto it = occluderNodeMap_.find(nodeId);
        if (it == occluderNodeMap_.end()) {
            continue;
        }
        if (it->second) {
            it->second->UpdateSkipNodeProp();
        }
    }
    subTreeSkipPrepareNode_.clear();
}

void RSOccluderHandler::NodeOccluderCalculate()
{
    if (!isOccluderStart_) {
        return;
    }
    dropNodes_.clear();
    treeDropNodes_.clear();
    dropNodes_.reserve(occluderNodeMap_.size());
    {
        RS_TRACE_NAME_FMT("RSOccluderHandler::NodeOccluderCalculate.");
        if (rootOcNode_) {
            rootOcNode_->OccluderDetect(dropNodes_, treeDropNodes_);
        }
        RS_TRACE_NAME_FMT(
            "Finish occluder calculation new new, the size of occluderNodeVec size is %d, dropNodes size is %d "
            "treeDropNodes size is %d, frameNums is %d",
            occluderNodeMap_.size(), dropNodes_.size(), treeDropNodes_.size(), occluderFrameNums_);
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
    occluderFrameNums_ = 0;
    keyOccluerNodeId_ = keyNodeId;
    occlusionScene_ = occlusionSceneNew;
}

void RSOccluderHandler::DoCollectChildren(const std::vector<std::shared_ptr<RSRenderNode>>& sortChildren)
{
    std::for_each(sortChildren.begin(),sortChildren.end(),[&](std::shared_ptr<RSRenderNode> node) {
        CollectOneNode(*node);
        DoCollectChildren(*(node->GetSortedChildren()));
    });
}

void RSOccluderHandler::CollectRootNode(const RSRenderNode& node)
{
    RS_TRACE_NAME_FMT(__func__);
    auto itNode = occluderNodeMap_.find(node.GetId());
    auto ocNode = itNode != occluderNodeMap_.end() ?
        itNode->second : std::make_shared<OccluderNode>(node.GetId(), node.GetType());
    rootOcNode_ = ocNode;
    ocNode->SetRootOcNode(ocNode);
    ocNode->SetClipRect(node);
    occluderNodeMap_[ocNode->GetId()] = ocNode;
    subTreeSkipPrepareNode_.clear();
}

void RSOccluderHandler::CollectOneNode(const RSRenderNode& node)
{
    auto nodeId = node.GetId();
    auto parent = node.GetParent().lock();
    if (!parent) {
        return;
    }
    auto itParent = occluderNodeMap_.find(parent->GetId());
    if (itParent == occluderNodeMap_.end()) {
        return;
    }
    auto parentOcNode = itParent->second;

    auto itNode = occluderNodeMap_.find(node.GetId());
    auto ocNode = itNode != occluderNodeMap_.end() ?
        itNode->second : std::make_shared<OccluderNode>(nodeId, node.GetType());

    parentOcNode->ForwardOrderInsert(ocNode);
    ocNode->CollectNodeProperties(node);
    ocNode->CalculateNodeAllBounds();
    occluderNodeMap_[nodeId] = ocNode;
}

void RSOccluderHandler::DumpSubTree(std::shared_ptr<RSRenderNode> node)
{
    if (!isOccluderStart_) {
        if (!node) {
            RS_TRACE_NAME_FMT("DumpSubTree error nullptr");
            return;
        }
        RS_TRACE_NAME_FMT("DumpSubTree when oc off node id: %lld ", node->GetId());
        for (auto& child : *node->GetSortedChildren()) {
            DumpSubTree(child);
        }
        return;
    }
    auto it = occluderNodeMap_.find(node->GetId());
    if (it == occluderNodeMap_.end()) {
        RS_TRACE_NAME_FMT("ERROR node id: %lld not collect", node->GetId());
        for (auto& child : *node->GetSortedChildren()) {
            DumpSubTree(child);
        }
        return;
    }
    auto ocNode = it->second;
    bool isNodeDropped =  dropNodes_.find(ocNode->GetId()) != dropNodes_.end();
    RS_TRACE_NAME_FMT("%s isNodeDropped %d", ocNode->GetOcNodeInfoString().c_str(), isNodeDropped);
    for (auto& child : *node->GetSortedChildren()) {
        DumpSubTree(child);
    }
}

void RSOccluderHandler::DebugTraceAfterHidden()
{
    RS_TRACE_NAME_FMT(__func__);
    std::vector<std::shared_ptr<OccluderNode>> occluderNodeVec;
    if (OccluderNode::debugLevel_ > 0 && rootOcNode_) {
        rootOcNode_->PreorderTraversal(occluderNodeVec);
    }

    if (OccluderNode::debugLevel_ >= 2) {
        DumpSubTree(rootNode_.lock());
    }
}

} // namespace OHOS::Rosen