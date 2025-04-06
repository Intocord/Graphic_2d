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

#ifndef ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUSION_NODE_H
#define ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUSION_NODE_H
#include <cstdint>
#include <vector>
#include <string>

#include "property/rs_properties.h"

namespace OHOS {
namespace Rosen {
typedef RectT<int16_t> RectI16;

struct OcclusionCoverageInfo {
    uint64_t id_ = 0;
    RectI16 rect_ = RectI16();
    int area_ = 0;
};

class RSB_EXPORT OcclusionNode : public std::enable_shared_from_this<OcclusionNode> {
public:
    OcclusionNode(NodeId id, RSRenderNodeType type) : id_(id), type_(type){};
    OcclusionNode() = delete;
    NodeId GetId() const {
        return id_;
    }
    std::weak_ptr<OcclusionNode> GetParentOcNode() const {
        return parentOcNode_;
    }
    void UpdateChildrenOutOfRectInfo(bool hasChildrenOutOfRect) {
        hasChildrenOutOfRect_ = hasChildrenOutOfRect;
    }
    void MarkAsRootOcclusionNode(const std::shared_ptr<OcclusionNode>& ocNode) {
        rootOcclusionNode_ = ocNode;
    }
    void ForwardOrderInsert(std::shared_ptr<OcclusionNode> newNode);
    bool RemoveChild(const std::shared_ptr<OcclusionNode>& child);
    void CollectNodeProperties(const RSRenderNode& node);
    void CalculateNodeAllBounds();
    void UpdateClipRect(const RSRenderNode& node);
    void UpdateSubTreeProp();
    void DetectOcclusion(std::unordered_set<NodeId>& culledNodes);
    void PreorderTraversal(std::vector<std::shared_ptr<OcclusionNode>>& result);
    std::string GetOcclusionNodeInfoString();
private:
    void InsertBefore(std::shared_ptr<OcclusionNode> current, std::shared_ptr<OcclusionNode> newNode);
    void InsertAsLastChild(std::shared_ptr<OcclusionNode> newNode);
    void SetNodeInfoByModifierOrCommand(const RSRenderNode& node);
    void SetOcNodeOpaqueInfo(const RSRenderNode& node);
    void CalculateDrawRect(const RSRenderNode& node, const RSProperties& renderProperties);
    bool IsOutOfRootRect(const RectI16 &rect);
    OcclusionCoverageInfo DetectOcclusionInner(OcclusionCoverageInfo& globalCoverInfo,
        std::unordered_set<NodeId>& culledNodes);

    uint64_t id_ = INVALID_NODEID;
    uint64_t occludedById_ = INVALID_NODEID;
    RSRenderNodeType type_ = RSRenderNodeType::UNKNOW;
    bool isSubTreeIgnored_ = false;
    bool hasChildrenOutOfRect_ = false;
    bool isNeedClip_ = false;
    bool isOutOfRootRect_ = false;
    bool isAlphaNeed_ = false;
    bool isOpaque_ = false;

    // Spatial information
    Vector2f localPosition_;
    Vector2f absPositions_;
    Vector2f localScale_ = {1.0f, 1.0f};
    Vector2f accumulatedScale_ = {1.0f, 1.0f};
    float localAlpha_ = 1.0f;
    float accumulatedAlpha_ = 1.0f;
    Vector4f cornerRadius_;
    RectF drawRect_;
    RectI16 clipOuterRect_;
    RectI16 clipInnerRect_;
    RectI16 outerRect_;
    RectI16 innerRect_;

    // Node relationship
    std::weak_ptr<OcclusionNode> rootOcclusionNode_;
    std::weak_ptr<OcclusionNode> parentOcNode_;
    std::shared_ptr<OcclusionNode> firstChild_ = nullptr;
    std::shared_ptr<OcclusionNode> lastChild_ = nullptr;
    std::weak_ptr<OcclusionNode> leftNode_;
    std::weak_ptr<OcclusionNode> rightNode_;
    std::weak_ptr<OcclusionNode> predictForwardInsertNode_;
    bool isInsertionPredictEnable_ = false;
};

} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUSION_NODE_H