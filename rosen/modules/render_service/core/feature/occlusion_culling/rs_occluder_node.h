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

#ifndef ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_NODE_H
#define ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_NODE_H
#include <array>
#include <cstdint>
#include <mutex>
#include <vector>
#include <string>
#include <unordered_map>

#include "property/rs_properties.h"

namespace OHOS {
namespace Rosen {
typedef RectT<int16_t> RectI16;

struct OccluderCoverInfo {
    uint64_t id_ = 0;
    RectI16 rect_ = RectI16();
    int area_ = 0;
};

class RSB_EXPORT OccluderNode : public std::enable_shared_from_this<OccluderNode> {
public:
    OccluderNode(NodeId id, RSRenderNodeType type) : id_(id), type_(type){};
    OccluderNode() = delete;
    void ForwardOrderInsert(std::shared_ptr<OccluderNode> newNode);
    bool RemoveChild(const std::shared_ptr<OccluderNode>& child);
    void PreorderTraversal(std::vector<std::shared_ptr<OccluderNode>>& result);
    void UpdateSkipNodeProp();
    void OccluderDetect(std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes);
    void CollectNodeProperties(const RSRenderNode& node);
    void CalculateNodeAllBounds();
    void SetRootOcNode(const std::shared_ptr<OccluderNode>& ocNode) {
        rootOcNode_ = ocNode;
    }
    void SetClipRect(const RSRenderNode& node);
    std::string GetOcNodeInfoString();
    NodeId GetId() const {
        return id_;
    }
    std::weak_ptr<OccluderNode> GetParentOcNode() const {
        return parentOcNode_;
    }
    void UpdateChildrenOutOfRectInfo(bool hasChildrenOutOfRect) {
        hasChildrenOutOfRect_ = hasChildrenOutOfRect;
    }
    static int32_t debugLevel_;
private:
    void InsertBefore(std::shared_ptr<OccluderNode> current, std::shared_ptr<OccluderNode> newNode);
    void InsertAsLastChild(std::shared_ptr<OccluderNode> newNode);
    bool IsOutOfScreen(const RectI16 &rect);
    bool IsOpaque() const {
        return opaque_ && !isAlphaNeed_ && type_ == RSRenderNodeType::CANVAS_NODE;
    }
    void SetNodeInfoByModify(const RSRenderNode& node);
    void SetNodeInfoByModifyOrCommand(const RSRenderNode& node);
    void CalculateDrawRect(const RSRenderNode& node, const RSProperties& renderProperties);
    void SetOcNodeOpaqueInfo(const RSRenderNode& node);
    OccluderCoverInfo OccluderDetectInner(OccluderCoverInfo& globalCoverInfo,
        std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes);

    uint64_t id_;
    uint64_t occludedById_ = 0;
    std::weak_ptr<OccluderNode> parentOcNode_;
    std::shared_ptr<OccluderNode> firstChild_ = nullptr;
    std::shared_ptr<OccluderNode> lastChild_ = nullptr;
    std::weak_ptr<OccluderNode> leftNode_;
    std::weak_ptr<OccluderNode> rightNode_;
    std::weak_ptr<OccluderNode> predictForwardInsertNode_;
    std::weak_ptr<OccluderNode> rootOcNode_;
    bool isPredictEnable_ = false;
    RSRenderNodeType type_ = RSRenderNodeType::UNKNOW;
    bool isSubTreeIgnored_ = false;
    bool hasChildrenOutOfRect_ = false;
    bool isNeedClip_ = false;
    bool outOfScreen_ = false;
    bool isAlphaNeed_ = false;
    bool opaque_ = false;
    float alpha_ = 1.0f;
    float parentAlpha_ = 1.0f;
    Vector4f cornerRadius_;
    Vector2f positions_;
    Vector2f absPositions_;
    Vector2f scale_ = Vector2f(1.0f, 1.0f);
    Vector2f parentScale_ = Vector2f(1.0f, 1.0f);
    RectF drawRect_;
    RectI16 outerRectClip_;
    RectI16 innerRectClip_;
    RectI16 outerRectI_;
    RectI16 innerRectI_;
};

} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_NODE_H