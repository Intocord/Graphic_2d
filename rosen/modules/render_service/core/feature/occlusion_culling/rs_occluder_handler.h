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

#ifndef ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_HANDLER_H
#define ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_HANDLER_H
#include <vector>
#include <unordered_map>
#include <screen_manager/rs_screen_info.h>

#include "property/rs_properties.h"

namespace OHOS {
namespace Rosen {

enum class OcclusionSceneType : int32_t {
    SCENE_EXIT = 0,
    NAVIGATION_START = 1,
    OVERLAY_START = 2,
};
class OccluderNode;
class RSB_EXPORT RSOccluderHandler : public std::enable_shared_from_this<RSOccluderHandler> {
public:
    RSOccluderHandler() = default;
    ~RSOccluderHandler() = default;
    void NodeOffTree(const std::unordered_set<NodeId>& ids);
    void OcclusionEnd();
    void SetOcclusionScene(const std::shared_ptr<RSRenderNode> node, int occlusionScene, NodeId keyNodeId);
    void SetScreen(const ScreenInfo& screenInfo, bool rotationChange);
    void CollectNodeForOcclusion(const RSRenderNode& node);
    void CollectChildrenForOcclusion(const RSRenderNode& node, bool isSubTreeNeedPrepare);
    void SetIsReverseOrder(bool isReverseOrder);
    void UpdateFocusNodeId(NodeId focusNodeId, const std::shared_ptr<RSRenderNode> rootNode);
    void UpdateChildrenOutOfRectInfo(const RSRenderNode& node);
    void UpdateSkipNodeProp();
    void NodeOccluderCalculate();
    std::unordered_set<NodeId> SyncDropNode();
    std::unordered_set<NodeId> SyncTreeDropNode();
private:
    RSOccluderHandler(const RSOccluderHandler&) = delete;
    RSOccluderHandler(const RSOccluderHandler&&) = delete;
    RSOccluderHandler& operator=(const RSOccluderHandler&) = delete;
    RSOccluderHandler& operator=(const RSOccluderHandler&&) = delete;

    void RemoveNodeFromTree(const NodeId& id);
    void CollectRootNode(const RSRenderNode& node);
    void CollectSurfaceNode(const RSRenderNode& node);
    void CollectOneNode(const RSRenderNode& node);
    void CollectOneNodeNew(const RSRenderNode& node);
    void CollectAllParentNodeOfFocusNode(const RSRenderNode& node);
    void DoCollectChildren(const std::vector<std::shared_ptr<RSRenderNode>>& sortChildren);
    void InsertQueue(std::shared_ptr<OccluderNode> ocNode);
    void UpdateOneSkipNodeProp(OccluderNode& ocNode);
    void printRsTree(std::shared_ptr<RSRenderNode> node);
    void DebugTraceAfterHidden();

    bool isOccluderStart_ = false;
    bool isReverseOrder_ = false;
    bool isFocusSurface_ = false;
    bool isCollectNode_ = false;

    int32_t sceneCount_ = 0;
    int32_t occluderFrameNums_ = 0;
    int32_t occluderFrameNumMaxForDebug_ = 0;
    int32_t occlusionScene_ = static_cast<int32_t>(OcclusionSceneType::SCENE_EXIT);
    NodeId keyOccluerNodeId_ = INVALID_NODEID;
    NodeId focusNodeId_ = INVALID_NODEID;
    std::shared_ptr<RSRenderNode> rootNode_;
    std::shared_ptr<OccluderNode> rootOcNode_ = nullptr;
    std::unordered_map<NodeId, std::shared_ptr<OccluderNode>> occluderNodeMapNew_;
    std::unordered_set<uint64_t> subTreeSkipPrepareNode_; // Used to store changed nodes
    std::unordered_set<NodeId> dropNodes_; // Used to store nodes that need to be removed and their info
    std::unordered_set<NodeId> treeDropNodes_; // Used to store nodes that need to be removed and their info
};
} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_HANDLER_H
