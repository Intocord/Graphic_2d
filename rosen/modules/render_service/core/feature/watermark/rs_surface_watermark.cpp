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
#include "feature/watermark/rs_surface_watermark.h"
#include "pipeline/rs_screen_render_node.h"
namespace OHOS {
namespace Rosen {

uint32_t RSSurfaceWatermarkHelper::SetSurfaceWatermark(pid_t pid,
    const std::string& name, std::shared_ptr<Media::PixelMap> pixelMap, const std::vector<NodeId>& nodeIdList,
    SurfaceWatermarkType watermarkType,
    RSContext& mainContext, bool isSystemCalling)
{
    auto iter = surfaceWatermarks_.find(name);
    if (iter == surfaceWatermarks_.end() && pixelMap == nullptr) {
        return WATER_MARK_PIXELMAP_INVALID;
    }
    // When SCB is restored, the pixelMap is passed as a null pointer.
    std::shared_ptr<Media::PixelMap> tmpPixelMap = (pixelMap == nullptr) ? iter->second.first : pixelMap;
    auto func = [&tmpPixelMap, &watermarkType, &mainContext,
        &isSystemCalling, this](const std::string& name, std::shared_ptr<RSSurfaceRenderNode> node) {
        node->SetWatermarkEnabled(name, true, watermarkType);
        AddWatermarkNameMapNodeId(name, node->GetId(), watermarkType);
        // CUSTOM_WATER_MARK need limit screen size and surface size
        bool needCompareWindowSize = (watermarkType == CUSTOM_WATER_MARK);
        if (!hasNodeOperationSuccess_ && needCompareWindowSize) {
            auto imgHeight = tmpPixelMap->GetHeight();
            auto imgWidth = tmpPixelMap->GetWidth();
            auto screenInfo = GetScreenInfo(node, mainContext);
            auto pixelMapSize = imgHeight * imgWidth;

            bool upperNodeSize = (pixelMapSize > (node->GetRenderProperties().GetBoundsHeight() *
                node->GetRenderProperties().GetBoundsWidth()));
            bool upperscreenSize = (pixelMapSize > (static_cast<int32_t>(screenInfo.height) *
                static_cast<int32_t>(screenInfo.width)));
            if (upperNodeSize && upperscreenSize) {
                RS_LOGE("RSSurfaceWatermarkHelper::SetSurfaceWatermark watermark size error imgWidth:[%{public}d],"
                    "imgHeight:[%{public}d] nodeWidth:[%{public}d], nodeHeight:[%{public}d],"
                    "screenWidth:[%{public}d], scrrenHeight:[%{public}d], nodeId:[%{public}llu]",
                    imgWidth, imgHeight,
                    static_cast<int32_t>(node->GetRenderProperties().GetBoundsWidth()),
                    static_cast<int32_t>(node->GetRenderProperties().GetBoundsHeight()),
                    static_cast<int32_t>(screenInfo.width),
                    static_cast<int32_t>(screenInfo.height),
                    node->GetId()
                );
                return WATER_MARK_IMG_SIZE_ERROR;
            }
        }
        return WATER_MARK_SUCCESS;
    };
    TraverseAndOperateNodeList(pid, name, nodeIdList, mainContext, func, isSystemCalling);
    // As long as one watermark is successfully applied to the node, the watermark image can be stored.
    if (watermarkType == CUSTOM_WATER_MARK && !hasNodeOperationSuccess_) {
        return globalErrorCode_;
    }
    RS_LOGI("RSSurfaceWatermarkHelper::SetSurfaceWatermark sucees name:[%{public}s]", name.c_str());
    globalErrorCode_ &= ~(static_cast<uint32_t>(WATER_MARK_IMG_ASTC_ERROR));
    surfaceWatermarks_[name] = {tmpPixelMap, pid};
    return globalErrorCode_;
}

template<typename Container>
void RSSurfaceWatermarkHelper::TraverseAndOperateNodeList(const pid_t& pid, const std::string& name,
    const Container& nodeIdList, RSContext& mainContext,
    std::function<uint32_t(const std::string& name, std::shared_ptr<RSSurfaceRenderNode>)> func,
    const bool& isSystemCalling)
{
    globalErrorCode_ = 0;
    hasNodeOperationSuccess_ = false;
    for (const auto& nodeId : nodeIdList) {
        // Not System calls must have the same pid.
        bool isErrorPermission = (!isSystemCalling && pid != ExtractPid(nodeId));
        if (isErrorPermission) {
            globalErrorCode_ |= static_cast<uint32_t>(WATER_MARK_PERMISSION_ERROR);
            continue;
        }

        auto surfaceNode = mainContext.GetNodeMap().GetRenderNode<RSSurfaceRenderNode>(nodeId);
        if (!surfaceNode) {
            RemoveNodeIdForWatermarkNameMapNodeId(name, nodeId);
            RS_LOGE("RSSurfaceWatermarkHelper::TraverseAndOperateNodeList not find node"
                "nodeId:[%{public}llu]", nodeId);
            globalErrorCode_ |= WATER_MARK_NOT_SURFACE_NODE_ERROR;
            continue;
        }
        
        auto errorCode = func(name, surfaceNode);
        if (errorCode > 0) {
            globalErrorCode_ |= errorCode;
        } else {
            hasNodeOperationSuccess_ = true;
        }
    }
}

ScreenInfo RSSurfaceWatermarkHelper::GetScreenInfo(const std::shared_ptr<RSSurfaceRenderNode>& node,
    RSContext& mainContext)
{
    ScreenInfo info;
    auto screenNodeId = node->GetScreenNodeId();
    auto screenNode = mainContext.GetNodeMap().GetRenderNode<RSScreenRenderNode>(screenNodeId);
    if (!screenNode) {
        RS_LOGE("RSSurfaceWatermarkHelper::GetScreenInfo not find node"
            "nodeId:[%{public}llu]", node->GetId());
        return info;
    }
    info = screenNode->GetScreenInfo();
    return info;
}

void RSSurfaceWatermarkHelper::ClearSurfaceWatermarkForNodes(pid_t pid, const std::string& name,
    const std::vector<NodeId>& nodeIdList, RSContext& mainContext, bool isSystemCalling)
{
    auto watermarkType = GetWatermarkType(name);
    if (watermarkType == INVALID_WATER_MARK) {
        return;
    }
    auto func = [&watermarkType, this](const std::string& name, std::shared_ptr<RSSurfaceRenderNode> node) {
        node->ClearWatermarkEnabled(name, watermarkType);
        RemoveNodeIdForWatermarkNameMapNodeId(name, node->GetId());
        return WATER_MARK_SUCCESS;
    };
    TraverseAndOperateNodeList(pid, name, nodeIdList, mainContext, func, isSystemCalling);
    RS_LOGI("RSSurfaceWatermarkHelper::ClearSurfaceWatermarkForNodes success name:[%{public}s]", name.c_str());
}

void RSSurfaceWatermarkHelper::ClearSurfaceWatermark(pid_t pid, const std::string& name,
    RSContext& mainContext, bool isSystemCalling, bool isDeathMonitor)
{
    auto watermarkType = GetWatermarkType(name);
    if (watermarkType == INVALID_WATER_MARK) {
        return;
    }
    if (!CheckClearWatermarkPermission(pid, name, isSystemCalling)) {
        return;
    }

    auto nodeIdList = watermarkNameMapNodeId_[name].first; // the name has bee verified as existing.
    auto func = [&watermarkType](const std::string& name, std::shared_ptr<RSSurfaceRenderNode> node) {
        node->ClearWatermarkEnabled(name, watermarkType);
        return WATER_MARK_SUCCESS;
    };
    TraverseAndOperateNodeList(pid, name, nodeIdList, mainContext, func, isSystemCalling);
    if (!isDeathMonitor) {
        surfaceWatermarks_.erase(name);
    }
    RS_LOGI("RSSurfaceWatermarkHelper::ClearSurfaceWatermark success nam:[%{public}s], isDeathMonitor:[%{public}d]",
        name.c_str(), isDeathMonitor);
}

void RSSurfaceWatermarkHelper::ClearSurfaceWatermark(pid_t pid, RSContext& mainContext)
{
    EraseIf(surfaceWatermarks_, [pid, this, &mainContext](const auto& pair) {
        if (pair.second.second != pid) {
            return false;
        }
        auto name = pair.first;
        ClearSurfaceWatermark(pid, name, mainContext, true, true);
        return true;
    });
}
}
}