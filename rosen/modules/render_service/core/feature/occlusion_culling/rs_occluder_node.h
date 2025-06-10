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
#include <cstdint>
#include <vector>
#include <string>
#include <unordered_map>

#include "property/rs_properties.h"

namespace OHOS {
namespace Rosen {
typedef RectT<int16_t> RectI16;

class RSB_EXPORT OccluderNode : public std::enable_shared_from_this<OccluderNode> {
public:
    OccluderNode(NodeId id, RSRenderNodeType type) : id_(id), type_(type){};
    OccluderNode() = delete;
    void ForwardOrderInsert(std::shared_ptr<OccluderNode> newNode);
    void ReverseOrderInsert(std::shared_ptr<OccluderNode> newNode);
    bool RemoveChild(const std::shared_ptr<OccluderNode>& child);
    static void PreorderTraversal(const std::shared_ptr<OccluderNode>& root,
        std::vector<std::shared_ptr<OccluderNode>>& result);
    static void UpdateSkipNodeProp(const std::shared_ptr<OccluderNode>& ocNode);
    static void OccluderDetect(const std::shared_ptr<OccluderNode>& root,
        std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes);
    static void OccluderDetectInner(const std::shared_ptr<OccluderNode>& root,
        std::unordered_set<NodeId>& dropNodes, std::unordered_set<NodeId>& treeDropNodes);
    void CollectNodeProperties(const RSRenderNode& node);
    void CalculateNodeAllBounds();
    void SetClipRectByScreen();
    std::string PrintRsTreeString(bool isNodeDropped);
    NodeId GetId() const {
        return id_;
    }
    std::weak_ptr<OccluderNode> GetParentOcNode() const {
        return parentOcNode_;
    }
    void UpdateChildrenOutOfRectInfo(bool hasChildrenOutOfRect) {
        hasChildrenOutOfRect_ = hasChildrenOutOfRect;
    }
    static uint16_t screenWidth_;
    static uint16_t screenHeight_;
    static int32_t debugLevel_;
private:
    void InsertBefore(std::shared_ptr<OccluderNode> current, std::shared_ptr<OccluderNode> newNode);
    void InsertAfter(std::shared_ptr<OccluderNode> current, std::shared_ptr<OccluderNode> newNode);
    void InsertAsLastChild(std::shared_ptr<OccluderNode> newNode);
    void InsertAsFirstChild(std::shared_ptr<OccluderNode> newNode);
    bool IsOutOfScreen(const RectI16 &rect);
    bool IsOpaque() const {
        return opaque_ && !isAlphaNeed_;
    }
    bool IsNeedUpdate();
    void SetNodeInfoByModify(const RSRenderNode& node);
    void SetNodeInfoByModifyOrCommand(const RSRenderNode& node);
    void CalculateDrawRect(const RSRenderNode& node, const RSProperties& renderProperties);
    void SetOcNodeOpaqueInfo(const RSRenderNode& node);
    static void PrintNodeInfo(std::shared_ptr<OccluderNode> newNode);

    uint64_t id_;
    uint64_t occludedById_ = 0;
    std::weak_ptr<OccluderNode> parentOcNode_;
    std::shared_ptr<OccluderNode> firstChild_ = nullptr;
    std::shared_ptr<OccluderNode> lastChild_ = nullptr;
    std::weak_ptr<OccluderNode> leftNode_;
    std::weak_ptr<OccluderNode> rightNode_;
    std::weak_ptr<OccluderNode> predictForwardInsertNode_;
    std::weak_ptr<OccluderNode> predictReverseInsertNode_;
    bool isPredictEnable_ = false;
    RSRenderNodeType type_ = RSRenderNodeType::UNKNOW;
    bool isSubTreeIgnored_ = false;
    bool hasChildrenOutOfRect_ = false;
    bool isNeedRRect_ = false;
    bool isNeedClip_ = false;
    bool outOfScreen_ = false;
    bool isAlphaNeed_ = false;
    bool opaque_ = false;
    float alpha_ = 1.0f;
    float parentAlpha_ = 1.0f;
    float radius_ = 0;
    Vector2f positions_;
    Vector2f absPositions_;
    Vector2f scale_ = Vector2f(1.0f, 1.0f);
    Vector2f parentScale_ = Vector2f(1.0f, 1.0f);
    RectF drawRect_;
    RectF drawRectBeforeClip_;
    RectI16 outerRectClip_;
    RectI16 innerRectClip_;
    RectI16 outerRectI;
    RectI16 innerRectI;
    static RectI16 globalCoverRect_;
    static int globalCoverArea_;
    static uint64_t globalCoverId_;
    RectI16 coverRect_;
    int coverArea_ = 0;
};

} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_OCCLUDER_NODE_H
