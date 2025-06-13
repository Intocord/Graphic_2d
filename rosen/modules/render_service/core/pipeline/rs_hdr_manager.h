/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef RS_HDR_MANAGER_H
#define RS_HDR_MANAGER_H

#include <condition_variable>
#include <unordered_map>
#include <set>
#include <vector>

#include "rs_processor.h" 
#include "drawable/rs_surface_render_node_drawable.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/rs_surface_render_node.h"
#include "transaction/rs_render_service_client.h" 
#include "ffrt_inner.h"
#include "ffrt.h"

constexpr int GRAPH_NUM = 4;
namespace OHOS::Rosen {
class RSHdrManager {
public:
    static RSHdrManager &Instance();
    void UpdateHdrNodes(RSSurfaceRenderNode &node, bool isCurrentFrameBufferConsumed);
    void PostHdrSubTasks();
    // void WaitTaskById(NodeId nodeId);
    bool isHeterogComputingHdrOn()
    {
        return isHeterogComputingHdrOn_;
    }
    void FindParentLeashWindowNode();

private:
    RSHdrManager();
    ~RSHdrManager() = default;
    RSHdrManager(const RSHdrManager &);
    RSHdrManager(const RSHdrManager &&);
    RSHdrManager & operator = (const RSHdrManager &);
    RSHdrManager & operator = (const RSHdrManager &&);
    void ReverseParentNode(std::shared_ptr<RSRenderNode> node);
    bool EquRect(RectI a, RectI b);
    RectI RectRound(RectI srcRect);

    void GetFixDstRectStatus(bool isUifistR, RSSurfaceRenderParams *surfaceParams, RectI &boundSize, bool &isFixDstRect);

    std::shared_ptr<RSSurfaceRenderNode> windowScenceNode_;
    std::unordered_map<NodeId, NodeId> ownedLeashWindowIdMap_;
    std::shared_ptr<RSSurfaceRenderNode> appWindowNode_;
    std::unordered_map<NodeId, NodeId> ownedAPPWindowIdMap_;
    std::unordered_map<NodeId, std::shared_ptr<RSSurfaceRenderNode>> pendingPostNodes_;
    bool IsHdrNodeCache(RSSurfaceRenderNode &node);
    bool isHeterogComputingHdrOn_ = false;
    std::unordered_map<NodeId, RectI> nodeSrcRect_;
    std::unordered_map<NodeId, bool> isCurrentFrameBufferConsumedMap_;
    void* taskPtr_ = nullptr;
    std::atomic<uint32_t> taskId_ = 0;
    // normal:0 abnormal:!=0
    uint32_t buildHDRTaskStatus = 0;
    int32_t queryTaskStatus = 0;
    std::mutex aaeMtx_;
    std::condition_variable cond_;
    std::atomic<bool> destroyedFlag_{true};
};
}
#endif // RS_HDR_MANAGER_H