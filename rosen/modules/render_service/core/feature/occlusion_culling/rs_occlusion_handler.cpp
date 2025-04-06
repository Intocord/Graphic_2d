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

#include "feature/occlusion_culling/rs_occlusion_handler.h"

#include "feature/occlusion_culling/rs_occlusion_node.h"
#include "rs_trace.h"
#include "platform/common/rs_log.h"
#include "pipeline/rs_render_node.h"

namespace OHOS::Rosen {
void RSOcclusionHandler::SetOcclusionScene(const std::shared_ptr<RSRenderNode> rootNode,
    int occlusionSceneNew, NodeId keyNodeId)
{
    RS_TRACE_NAME_FMT("RSOcclusionHandler::SetOcclusionScene occlusionSceneNew:%d", occlusionSceneNew);
    if (occlusionSceneNew != static_cast<int32_t>(OcclusionSceneType::SCENE_EXIT)) {
        activeSceneCount_ += 1;
    } else if (activeSceneCount_ > 0) {
        activeSceneCount_ -= 1;
    }
    if (activeSceneCount_ == 0) {
        TerminateOcclusionProcessing();
        return;
    }
    RS_TRACE_NAME_FMT("RSOcclusionHandler::SetOcclusionScene Start");
    isOcclusionActive_ = RSSystemProperties::IsOcclusionCullingEnable();
    debugLevel_ = RSSystemProperties::GetOcDebugLevel();
    processedFramesCount_ = 0;
    keyOcclusionNodeId_ = keyNodeId;
    occlusionScene_ = occlusionSceneNew;
}

void RSOcclusionHandler::TerminateOcclusionProcessing()
{
    if (!isOcclusionActive_) {
        return;
    }
    RS_TRACE_NAME_FMT("RSOcclusionHandler::TerminateOcclusionProcessing!");
    RS_LOGE("RSOcclusionHandler::TerminateOcclusionProcessing!");
    isOcclusionActive_ = false;
    processedFramesCount_ = 0;
    keyOcclusionNodeId_ = INVALID_NODEID;
    occlusionScene_ = static_cast<int32_t>(OcclusionSceneType::SCENE_EXIT);
    subTreeSkipPrepareNodes_.clear();
    occlusionNodes_ = std::unordered_map<NodeId, std::shared_ptr<OcclusionNode>>();
    rootOcclusionNode_ = nullptr;
    activeSceneCount_ = 0;
}

void RSOcclusionHandler::ProcessOffTreeNodes(const std::unordered_set<NodeId>& ids)
{
    if (!isOcclusionActive_ || occlusionNodes_.size() == 0) {
        return;
    }
    for (auto &id : ids) {
        if (keyOcclusionNodeId_ == id) {
            TerminateOcclusionProcessing();
        }
        auto it = occlusionNodes_.find(id);
        if (it == occlusionNodes_.end()) {
            continue;
        }
        auto parentShared = (it->second)->GetParentOcNode().lock();
        if (parentShared) {
            parentShared->RemoveChild(it->second);
        }
        occlusionNodes_.erase(it);
        if (occlusionNodes_.size() == 0) {
            return;
        }
    }
}

void RSOcclusionHandler::CollectNode(const RSRenderNode& node)
{
    if (!isOcclusionActive_ || focusNodeId_ != node.GetInstanceRootNodeId()) {
        return;
    }
    if (node.GetId() == focusNodeId_) {
        CollectRootNode(node);
    } else {
        CollectNodeInner(node);
    }
}

void RSOcclusionHandler::CollectRootNode(const RSRenderNode& node)
{
    RS_TRACE_NAME_FMT(__func__);
    auto itNode = occlusionNodes_.find(node.GetId());
    auto ocNode = itNode != occlusionNodes_.end() ?
        itNode->second : std::make_shared<OcclusionNode>(node.GetId(), node.GetType());
    rootOcclusionNode_ = ocNode;
    ocNode->MarkAsRootOcclusionNode(ocNode);
    ocNode->UpdateClipRect(node);
    occlusionNodes_[ocNode->GetId()] = ocNode;
    subTreeSkipPrepareNodes_.clear();
}

void RSOcclusionHandler::CollectNodeInner(const RSRenderNode& node)
{
    auto nodeId = node.GetId();
    auto parent = node.GetParent().lock();
    if (!parent) {
        return;
    }
    auto itParent = occlusionNodes_.find(parent->GetId());
    if (itParent == occlusionNodes_.end()) {
        return;
    }
    auto parentOcNode = itParent->second;

    auto itNode = occlusionNodes_.find(node.GetId());
    auto ocNode = itNode != occlusionNodes_.end() ?
        itNode->second : std::make_shared<OcclusionNode>(nodeId, node.GetType());

    parentOcNode->ForwardOrderInsert(ocNode);
    ocNode->CollectNodeProperties(node);
    ocNode->CalculateNodeAllBounds();
    occlusionNodes_[nodeId] = ocNode;
}

void RSOcclusionHandler::CollectSubTree(const RSRenderNode& node,
    bool isSubTreeNeedPrepare)
{
    if (isSubTreeNeedPrepare || !isOcclusionActive_ ||
        focusNodeId_ != node.GetInstanceRootNodeId()) {
        return;
    }
    if (processedFramesCount_ != 0) {
        subTreeSkipPrepareNodes_.insert(node.GetId());
        return;
    }
    RS_TRACE_NAME_FMT("RSOcclusionHandler::CollectSubTree node id = %llu", node.GetId());
    auto sortChildren = *(node.GetSortedChildren());
    CollectSubTreeInner(sortChildren);
}

void RSOcclusionHandler::CollectSubTreeInner(const std::vector<std::shared_ptr<RSRenderNode>>& sortChildren)
{
    std::for_each(sortChildren.begin(),sortChildren.end(),[&](std::shared_ptr<RSRenderNode> node) {
        CollectNodeInner(*node);
        CollectSubTreeInner(*(node->GetSortedChildren()));
    });
}

void RSOcclusionHandler::UpdateChildrenOutOfRectInfo(const RSRenderNode& node)
{
    if (!isOcclusionActive_ || focusNodeId_ != node.GetInstanceRootNodeId()) {
        return;
    }
    auto it = occlusionNodes_.find(node.GetId());
    if (it == occlusionNodes_.end()) {
        return;
    }
    auto ocNode = it->second;
    if (!ocNode) {
        return;
    }
    ocNode->UpdateChildrenOutOfRectInfo(node.HasChildrenOutOfRect());
}

void RSOcclusionHandler::UpdateFocusNode(const std::shared_ptr<RSRenderNode> FocusNode)
{
    if (FocusNode->GetId() != focusNodeId_) {
        TerminateOcclusionProcessing();
    }
    focusNodeId_ = FocusNode->GetId();
    focusNode_ = FocusNode;
}

void RSOcclusionHandler::UpdateSkippedSubTreeProp()
{
    if (!isOcclusionActive_ || subTreeSkipPrepareNodes_.empty()) {
        return;
    }
    RS_TRACE_NAME_FMT("RSOcclusionHandler::UpdateSubTreeProp.");
    for (auto nodeId : subTreeSkipPrepareNodes_) {
        auto it = occlusionNodes_.find(nodeId);
        if (it == occlusionNodes_.end()) {
            continue;
        }
        if (it->second) {
            it->second->UpdateSubTreeProp();
        }
    }
    subTreeSkipPrepareNodes_.clear();
}

void RSOcclusionHandler::CalculateFrameOcclusion()
{
    if (!isOcclusionActive_) {
        return;
    }
    culledNodes_.clear();
    culledNodes_.reserve(occlusionNodes_.size());
    {
        RS_TRACE_NAME_FMT("RSOcclusionHandler::CalculateFrameOcclusion.");
        if (rootOcclusionNode_) {
            rootOcclusionNode_->DetectOcclusion(culledNodes_);
        }
        RS_TRACE_NAME_FMT(
            "Finish occluder calculation new new, the size of occluderNodeVec size is %d, culledNodes_ size is %d, "
            "frameNums is %d",
            occlusionNodes_.size(), culledNodes_.size(), processedFramesCount_);
    }
    DebugPostOcclusionProcessing();
    processedFramesCount_++;
}

std::unordered_set<NodeId> RSOcclusionHandler::AcquireCulledNodes()
{
    return std::move(culledNodes_);
}



void RSOcclusionHandler::DumpSubTreeOcclusionInfo(std::shared_ptr<RSRenderNode> node)
{
    if (!isOcclusionActive_ || node == nullptr) {
        return;
    }
    auto it = occlusionNodes_.find(node->GetId());
    if (it == occlusionNodes_.end()) {
        RS_TRACE_NAME_FMT("DumpSubTreeOcclusionInfo: ERROR, node id: %lld not collect", node->GetId());
        for (auto& child : *node->GetSortedChildren()) {
            DumpSubTreeOcclusionInfo(child);
        }
        return;
    }
    auto ocNode = it->second;
    bool isNodeculled =  culledNodes_.find(ocNode->GetId()) != culledNodes_.end();
    RS_TRACE_NAME_FMT("%s isNodeculled %d", ocNode->GetOcclusionNodeInfoString().c_str(), isNodeculled);
    for (auto& child : *node->GetSortedChildren()) {
        DumpSubTreeOcclusionInfo(child);
    }
}

void RSOcclusionHandler::DebugPostOcclusionProcessing()
{
    RS_TRACE_NAME_FMT(__func__);
    std::vector<std::shared_ptr<OcclusionNode>> occluderNodeVec;
    if (debugLevel_ > 0 && rootOcclusionNode_) {
        rootOcclusionNode_->PreorderTraversal(occluderNodeVec);
    }

    if (debugLevel_ >= 2) {
        DumpSubTreeOcclusionInfo(focusNode_.lock());
    }
}

} // namespace OHOS::Rosen