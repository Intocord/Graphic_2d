/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "command/rs_display_node_command.h"

#include "pipeline/rs_display_render_node.h"
#include "pipeline/rs_logical_display_render_node.h"
#include "pipeline/rs_render_node_gc.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {

/**
 * @brief This function is used to set the display node by screen id.
 * @param context The context of the render service.
 * @param id The screen id of the display node.
 * @param lambda The lambda function to set the display node.
 * @return Returns true if the display node is set successfully, otherwise returns false.
 */
template <class Lambda>
bool TrySetDisplayNodeByScreenId(RSContext& context, ScreenId id, Lambda&& lambda)
{
    auto& nodeMap = context.GetMutableNodeMap();
    bool flag = false;
    nodeMap.TraverseDisplayNodes([&lambda, &flag, id](auto& node) {
        if (!node || node->GetScreenId() != id) {
            return;
        }
        flag = true;
        lambda(node);
    });
    return flag;
}

void DisplayNodeCommandHelper::Create(RSContext& context, NodeId id, const RSDisplayNodeConfig& config)
{
    auto node = std::shared_ptr<RSDisplayRenderNode>(new RSDisplayRenderNode(id,
        config, context.weak_from_this()), RSRenderNodeGC::NodeDestructor);
    auto& nodeMap = context.GetMutableNodeMap();
//     nodeMap.RegisterDisplayRenderNode(node);
//     context.GetGlobalRootRenderNode()->AddChild(node);
//     if (config.isMirrored) {
//         auto mirrorSourceNode = nodeMap.GetRenderNode<RSDisplayRenderNode>(config.mirrorNodeId);
//         if (mirrorSourceNode == nullptr) {
//             return;
//         }
//         auto displayNode = RSBaseRenderNode::ReinterpretCast<RSDisplayRenderNode>(node);
//         if (displayNode == nullptr) {
//             RS_LOGE("DisplayNodeCommandHelper::Create displayNode is nullptr");
//             return;
//         }
//         displayNode->SetMirrorSource(mirrorSourceNode);
//     }
}

std::shared_ptr<RSDisplayRenderNode> DisplayNodeCommandHelper::CreateWithConfigInRS(
    RSContext& context, NodeId id, const RSDisplayNodeConfig& config)
{
    auto node = std::shared_ptr<RSDisplayRenderNode>(new RSDisplayRenderNode(id, config,
        context.weak_from_this()), RSRenderNodeGC::NodeDestructor);
    return node;
}

void DisplayNodeCommandHelper::SetScreenId(RSContext& context, NodeId id, uint64_t screenId)
{
    const auto& nodeMap = context.GetNodeMap();
    auto logicalDisplayNode = nodeMap.GetRenderNode<RSLogicalDisplayRenderNode>(nodeId);
    if (logicalDisplayNode == nullptr) {
        RS_LOGE("%{public}s Invalid NodeId ScreenNode Id: %{public}" PRIu64
            ", curNodeId: %{public}" PRIu64, __func__, screenId, id);
        return;
    }
    auto lambda = [&logicalDisplayNode, screenId, id](const std::shared_ptr<RSDisplayRenderNode>& displayRenderNode) {
        displayRenderNode->AddChild(logicalDisplayNode);
        logicalDisplayNode->SetScreenId(screenId);
        RS_LOGI("%{public}s Append To NodeId: %{public}" PRIu64
            ", curNodeId: %{public}" PRIu64, __func__, screenId, id);
    };
    if (!TrySetDisplayNodeByScreenId(context, screenId, lambda)) {
        RS_LOGE("%{public}s Invalid ScreenId NodeId: %{public}" PRIu64
            ", curNodeId: %{public}" PRIu64, __func__, screenId, id);
    }
}

void DisplayNodeCommandHelper::SetRogSize(RSContext& context, NodeId id, uint32_t rogWidth, uint32_t rogHeight)
{
    if (auto node = context.GetNodeMap().GetRenderNode<RSLogicalDisplayRenderNode>(id)) {
        auto screenId = node->GetScreenId();
        auto lambda = [rogWidth, rogHeight] (auto& node) {
            node->SetRogSize(rogWidth, rogHeight);
        };
        if (!TrySetDisplayNodeByScreenId(context, screenId, lambda)) {
            RS_LOGE("%{public}s Invalid ScreenId NodeId: %{public}" PRIu64
            ", curNodeId: %{public}" PRIu64, __func__, screenId, id);
        }
    } else {
        RS_LOGE("%{public}s Invalid NodeId curNodeId: %{public}" PRIu64, __func__, id);
    }
}

void DisplayNodeCommandHelper::SetForceCloseHdr(RSContext& context, NodeId id, bool isForceCloseHdr)
{
    if (auto node = context.GetNodeMap().GetRenderNode<RSLogicalDisplayRenderNode>(id)) {
        auto screenId = node->GetScreenId();
        auto lambda = [isForceCloseHdr] (auto& node) {;
            node->SetForceCloseHdr(isForceCloseHdr);
        };
        if (!TrySetDisplayNodeByScreenId(context, screenId, lambda)) {
            RS_LOGE("%{public}s Invalid ScreenId NodeId: %{public}" PRIu64
            ", curNodeId: %{public}" PRIu64, __func__, screenId, id);
        }
    } else {
        RS_LOGE("%{public}s Invalid NodeId curNodeId: %{public}" PRIu64, __func__, id)
    }
}

void DisplayNodeCommandHelper::SetScreenRotation(RSContext& context, NodeId id, const ScreenRotation& screenRotation)
{
    if (auto node = context.GetNodeMap().GetRenderNode<RSLogicalDisplayRenderNode>(id)) {
        auto screenId = node->GetScreenId();
        auto lambda = [screenRotation] (auto& node) {
            node->SetScreenRotation(screenRotation);
        };
        if (!TrySetDisplayNodeByScreenId(context, screenId, lambda)) {
            RS_LOGE("%{public}s Invalid ScreenId NodeId: %{public}" PRIu64
            ", curNodeId: %{public}" PRIu64, __func__, screenId, id);
        }
    } else {
        RS_LOGE("%{public}s Invalid NodeId curNodeId: %{public}" PRIu64, __func__, id);
    }
}


void DisplayNodeCommandHelper::SetBootAnimation(RSContext& context, NodeId nodeId, bool isBootAnimation)
{
    if (auto node = context.GetNodeMap().GetRenderNode<RSLogicalDisplayRenderNode>(nodeId)) {
        node->SetBootAnimation(isBootAnimation);
    }
}

void DisplayNodeCommandHelper::SetScbNodePid(RSContext& context, NodeId nodeId,
    const std::vector<int32_t>& oldScbPids, int32_t currentScbPid)
{
    if (auto node = context.GetNodeMap().GetRenderNode<RSLogicalDisplayRenderNode>(nodeId)) {
        ROSEN_LOGI("SetScbNodePid NodeId:[%{public}" PRIu64 "] currentPid:[%{public}d]", nodeId, currentScbPid);
        node->SetScbNodePid(oldScbPids, currentScbPid);
    }
}

} // namespace Rosen
} // namespace OHOS
