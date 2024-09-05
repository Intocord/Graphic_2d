/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "rs_rcd_render_manager.h"

#include <unordered_set>
#include "common/rs_optional_trace.h"
#include "common/rs_singleton.h"
#include "platform/common/rs_log.h"
#include "rs_rcd_render_visitor.h"
#include "rs_round_corner_display_manager.h"

namespace OHOS {
namespace Rosen {
static std::unique_ptr<RSRcdRenderManager> g_rcdRenderManagerInstance =
    std::make_unique<RSRcdRenderManager>();

RSRcdRenderManager& RSRcdRenderManager::GetInstance()
{
    return *g_rcdRenderManagerInstance;
}

void RSRcdRenderManager::InitInstance()
{
    g_rcdRenderManagerInstance->rcdRenderEnabled_ = true;
}

bool RSRcdRenderManager::GetRcdRenderEnabled() const
{
    return rcdRenderEnabled_;
}

bool RSRcdRenderManager::IsRcdProcessInfoValid(const RcdProcessInfo& info)
{
    if (info.uniProcessor == nullptr) {
        RS_LOGE("info uniProcessor is nullptr");
        return false;
    } else if (info.topLayer == nullptr || info.bottomLayer == nullptr) {
        RS_LOGE("info toplayer or bottomlayer resource is nullptr");
        return false;
    }
    return true;
}

bool RSRcdRenderManager::CheckExist(NodeId id, const RSRenderNodeMap& map)
{
    const auto& node = map.GetRenderNode<RSDisplayRenderNode>(id);
    if (node == nullptr) {
        return false;
    }
    return true;
}

void RSRcdRenderManager::CheckRenderTargetNode(const RSContext& context)
{
    const auto& nodeMap = context.GetNodeMap();
    std::unordered_set<NodeId> idSets;
    for (auto& p : topSurfaceNodeMap_) {
        idSets.insert(p.first);
    }
    for (auto& p : bottomSurfaceNodeMap_) {
        idSets.insert(p.first);
    }
    for (auto it = idSets.begin(); it != idSets.end(); it++) {
        if (!CheckExist(*it, nodeMap)) {
            // to remove the resource which rendertarget display node not exist
            topSurfaceNodeMap_.erase(*it);
            bottomSurfaceNodeMap_.erase(*it);
            RSSingleton<RoundCornerDisplayManager>::GetInstance().RemoveRoundCornerDisplay(*it);
            RSSingleton<RoundCornerDisplayManager>::GetInstance().RemoveRCDLayerInfo(*it);
            RS_LOGI("[%{public}s] nodeId:%{public}lu not exist in nodeMap remove the rcd module \n", __func__, *it);
        } else {
            RS_LOGD("[%{public}s] nodeId:%{public}lu detected in nodeMap \n", __func__, *it);
        }
    }
}

RSRcdSurfaceRenderNodePtrVec RSRcdRenderManager::GetContentSurfaceNodes() const
{
    RSRcdSurfaceRenderNodePtrVec topSurfaceNodeList;
    for (auto& pair : topSurfaceNodeMap_) {
        topSurfaceNodeList.push_back(pair.second);
    }
    return topSurfaceNodeList;
}

RSRcdSurfaceRenderNodePtrVec RSRcdRenderManager::GetBackgroundSurfaceNodes() const
{
    RSRcdSurfaceRenderNodePtrVec bottomSurfaceNodeList;
    for (auto& pair : bottomSurfaceNodeMap_) {
        bottomSurfaceNodeList.push_back(pair.second);
    }
    return bottomSurfaceNodeList;
}

RSRcdSurfaceRenderNode::SharedPtr RSRcdRenderManager::GetTopRenderNode(NodeId id)
{
    std::lock_guard<std::mutex> lock(nodeMapMut_);
    auto it = topSurfaceNodeMap_.find(id);
    if (it != topSurfaceNodeMap_.end() && it->second != nullptr) {
        return it->second;
    }
    // create and insert
    auto topRcdNode = std::make_shared<RSRcdSurfaceRenderNode>(TOP_RCD_NODE_ID, RCDSurfaceType::TOP);
    topSurfaceNodeMap_[id] = topRcdNode;
    RS_LOGI("RCD: insert a top rendernode");
    return topSurfaceNodeMap_[id];
}

RSRcdSurfaceRenderNode::SharedPtr RSRcdRenderManager::GetBottomRenderNode(NodeId id)
{
    std::lock_guard<std::mutex> lock(nodeMapMut_);
    auto it = bottomSurfaceNodeMap_.find(id);
    if (it != bottomSurfaceNodeMap_.end() && it->second != nullptr) {
        return it->second;
    }
    // create and insert
    auto bottomRcdNode = std::make_shared<RSRcdSurfaceRenderNode>(BACKGROUND_RCD_NODE_ID, RCDSurfaceType::BOTTOM);
    bottomSurfaceNodeMap_[id] = bottomRcdNode;
    RS_LOGI("RCD: insert a bottom rendernode");
    return bottomSurfaceNodeMap_[id];
}

void RSRcdRenderManager::DoProcessRenderTask(NodeId id, const RcdProcessInfo& info)
{
    RS_TRACE_BEGIN("RSUniRender:DoRCDProcessTask");
    if (!IsRcdProcessInfoValid(info)) {
        RS_LOGE("RCD: RcdProcessInfo is incorrect");
        RS_TRACE_END();
        return;
    }
    auto visitor = std::make_shared<RSRcdRenderVisitor>();
    visitor->SetUniProcessor(info.uniProcessor);
    visitor->ProcessRcdSurfaceRenderNode(*GetBottomRenderNode(id), info.bottomLayer, info.resourceChanged);
    visitor->ProcessRcdSurfaceRenderNode(*GetTopRenderNode(id), info.topLayer, info.resourceChanged);
    RS_TRACE_END();
}

void RSRcdRenderManager::DoProcessRenderMainThreadTask(NodeId id, const RcdProcessInfo& info)
{
    RS_TRACE_BEGIN("RSUniRender:DoRCDProcessMainThreadTask");
    if (!IsRcdProcessInfoValid(info)) {
        RS_LOGE("RCD: RcdProcessInfo in MainThread is incorrect");
        RS_TRACE_END();
        return;
    }
    auto visitor = std::make_shared<RSRcdRenderVisitor>();
    visitor->SetUniProcessor(info.uniProcessor);
    visitor->ProcessRcdSurfaceRenderNode(*GetBottomRenderNode(id), info.bottomLayer, info.resourceChanged);
    visitor->ProcessRcdSurfaceRenderNode(*GetTopRenderNode(id), info.topLayer, info.resourceChanged);
    RS_TRACE_END();
}

void RSRcdRenderManager::SetHardWareInfoChanged(NodeId id)
{
    GetBottomRenderNode(id)->SetHardWareInfoChanged(true);
    GetTopRenderNode(id)->SetHardWareInfoChanged(true);
}
} // namespace Rosen
} // namespace OHOS