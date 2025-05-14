/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <gtest/gtest.h>

#include "common/rs_obj_abs_geometry.h"
#include "drawable/rs_property_drawable_foreground.h"
#include "offscreen_render/rs_offscreen_render_thread.h"
#include "params/rs_render_params.h"
#include "pipeline/rs_context.h"
#include "pipeline/rs_canvas_render_node.h"
#include "pipeline/rs_dirty_region_manager.h"
#include "pipeline/rs_display_render_node.h"
#include "pipeline/rs_render_node.h"
#include "render_thread/rs_render_thread_visitor.h"
#include "pipeline/rs_root_render_node.h"
#include "pipeline/rs_surface_render_node.h"
#include "skia_adapter/skia_canvas.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class SharedTransitionParamTest : public testing::Test {
public:
    constexpr static float floatData[] = {
        0.0f,
        486.44f,
        -33.4f,
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::min(),
    };
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    static inline NodeId id;
    static inline std::weak_ptr<RSContext> context = {};
};

void SharedTransitionParamTest::SetUpTestCase() {}
void SharedTransitionParamTest::TearDownTestCase() {}
void SharedTransitionParamTest::SetUp() {}
void SharedTransitionParamTest::TearDown() {}

/**
 * @tc.name: SharedTransitionTest1
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueIAM93Q
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest1, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> parent = std::make_shared<RSBaseRenderNode>(id, context);
    std::shared_ptr<RSRenderNode> node1 = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> node2 = std::make_shared<RSBaseRenderNode>(id + 2, context);
    auto sharedTransitionParam = std::make_shared<SharedTransitionParam>(inNode, node2, true);
    parent->GetRenderProperties().GetBoundsGeometry()->absMatrix_ = Drawing::Matrix();
    node1->parent_ = parent;
    node1->shouldPaint_ = true;
    node1->GetMutableRenderProperties().sandbox_ = std::make_unique<Sandbox>();
    Vector2f vec2f(1.0f, 1.0f);
    node1->GetMutableRenderProperties().sandbox_->position_ = vec2f;
    node1->SetSharedTransitionParam(sharedTransitionParam);
    node1->selfDrawRect_ = {0, 0, 1000, 1000};
    node1->MapAndUpdateChildrenRect();
    ASSERT_TRUE(true);
}

/**
 * @tc.name: SharedTransitionTest2
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9US6V
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest2, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> testRsNode = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(testRsNode, nullptr);

    std::string outTest1 = "";
    testRsNode->DumpNodeType(RSRenderNodeType::DISPLAY_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::RS_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::SURFACE_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::CANVAS_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::ROOT_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::PROXY_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::CANVAS_DRAWING_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::EFFECT_NODE, outTest1);
    testRsNode->DumpNodeType(RSRenderNodeType::UNKNOW, outTest1);

    std::string outStr = "";
    std::shared_ptr<RSRenderNode> node1 = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(node1, nullptr);
    std::shared_ptr<RSRenderNode> node2 = std::make_shared<RSRenderNode>(1);
    EXPECT_NE(node2, nullptr);
    testRsNode->sharedTransitionParam_ = std::make_shared<SharedTransitionParam>(node1, node2, true);
    EXPECT_NE(testRsNode->sharedTransitionParam_, nullptr);
    testRsNode->nodeGroupType_ = RSRenderNode::GROUPED_BY_ANIM;
    testRsNode->uifirstRootNodeId_ = 1;
    testRsNode->SetBootAnimation(true);
    testRsNode->SetContainBootAnimation(true);
    testRsNode->dirtyStatus_ = RSRenderNode::NodeDirty::DIRTY;
    testRsNode->renderContent_->renderProperties_.isDirty_ = true;
    testRsNode->isSubTreeDirty_ = true;
    testRsNode->renderContent_->renderProperties_.isDrawn_ = false;
    testRsNode->renderContent_->renderProperties_.alphaNeedApply_ = false;
    testRsNode->renderContent_->drawCmdModifiers_.clear();
    testRsNode->isFullChildrenListValid_ = false;
    testRsNode->disappearingChildren_.emplace_back(std::make_shared<RSRenderNode>(0), 0);
    testRsNode->DumpTree(257, outStr);
    EXPECT_EQ(outStr, "===== WARNING: exceed max depth for dumping render node tree =====\n");
}

/**
 * @tc.name: SharedTransitionTest3
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9US6V
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest3, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> test3RsNode = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(test3RsNode, nullptr);

    std::string outTest = "";
    std::shared_ptr<RSRenderNode> node1 = std::make_shared<RSRenderNode>(1);
    EXPECT_NE(node1, nullptr);
    std::shared_ptr<RSRenderNode> node2 = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(node2, nullptr);
    test3RsNode->sharedTransitionParam_ = std::make_shared<SharedTransitionParam>(node1, node2, true);
    EXPECT_NE(test3RsNode->sharedTransitionParam_, nullptr);
    test3RsNode->nodeGroupType_ = RSRenderNode::GROUPED_BY_ANIM;
    test3RsNode->uifirstRootNodeId_ = 1;
    test3RsNode->SetBootAnimation(false);
    test3RsNode->SetContainBootAnimation(false);
    test3RsNode->dirtyStatus_ = RSRenderNode::NodeDirty::DIRTY;
    test3RsNode->renderContent_->renderProperties_.isDirty_ = false;
    test3RsNode->isSubTreeDirty_ = false;
    test3RsNode->renderContent_->renderProperties_.isDrawn_ = false;
    test3RsNode->renderContent_->renderProperties_.alphaNeedApply_ = false;
    test3RsNode->renderContent_->drawCmdModifiers_.clear();
    test3RsNode->isFullChildrenListValid_ = false;
    test3RsNode->disappearingChildren_.emplace_back(std::make_shared<RSRenderNode>(0), 0);
    test3RsNode->DumpTree(257, outTest);
}

/**
 * @tc.name: SharedTransitionTest4
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest4, TestSize.Level1)
{
    auto rsNode = RSCanvasNode::Create();
    NodeId inNodeId = 1;
    NodeId outNodeId = 0;
    rsNode->RegisterTransitionPair(inNodeId, outNodeId, true);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: SharedTransitionTest5
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest5, TestSize.Level1)
{
    auto rsNode = RSCanvasNode::Create();
    NodeId inNodeId = 0;
    NodeId outNodeId = 1;
    rsNode->UnregisterTransitionPair(inNodeId, outNodeId);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: SharedTransitionTest6
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9P2KH
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest6, TestSize.Level1)
{
    RSContext context;
    NodeId inNodeId = 0;
    NodeId outNodeId = 1;

    auto inNode = context.GetNodeMap().GetRenderNode<RSRenderNode>(inNodeId);
    auto outNode = std::make_shared<RSRenderNode>(outNodeId);
    context.GetMutableNodeMap().RegisterRenderNode(outNode);
    ASSERT_NE(inNode, nullptr);
    ASSERT_NE(inNode, outNode);
    ASSERT_EQ(inNode->sharedTransitionParam_, nullptr);
    ASSERT_EQ(outNode->sharedTransitionParam_, nullptr);

    RSNodeCommandHelper::RegisterGeometryTransitionPair(context, inNodeId, outNodeId);
    ASSERT_NE(inNode->sharedTransitionParam_, nullptr);
    ASSERT_NE(outNode->sharedTransitionParam_, nullptr);

    inNode->instanceRootNodeId_ = 1;
    outNode->instanceRootNodeId_ = 0;
    RSNodeCommandHelper::RegisterGeometryTransitionPair(context, inNodeId, outNodeId);
    ASSERT_NE(inNode->sharedTransitionParam_, nullptr);
    ASSERT_NE(outNode->sharedTransitionParam_, nullptr);

    inNode->instanceRootNodeId_ = 0;
    outNode->instanceRootNodeId_ = 1;
    RSNodeCommandHelper::RegisterGeometryTransitionPair(context, inNodeId, outNodeId);
    ASSERT_NE(inNode->sharedTransitionParam_, nullptr);
    ASSERT_NE(outNode->sharedTransitionParam_, nullptr);

    inNode->instanceRootNodeId_ = 1;
    RSNodeCommandHelper::RegisterGeometryTransitionPair(context, inNodeId, outNodeId);
    ASSERT_NE(inNode->sharedTransitionParam_, nullptr);
    ASSERT_NE(outNode->sharedTransitionParam_, nullptr);
}

/**
 * @tc.name: SharedTransitionTest7
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest7, TestSize.Level1)
{
    RSRenderNode testNode(id, context); // isOnTheTree_ false
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(floatData[0], floatData[1]);
    testNode.renderContent_->renderProperties_.SetFilter(filter);
    testNode.OnTreeStateChanged();
    EXPECT_FALSE(testNode.isOnTheTree_);
    EXPECT_TRUE(testNode.HasBlurFilter());

    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id, context);
    auto sharedTransitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    testNode.SetSharedTransitionParam(sharedTransitionParam);
    testNode.OnTreeStateChanged();
    EXPECT_FALSE(testNode.sharedTransitionParam_->paired_);

    testNode.isOnTheTree_ = true;
    testNode.OnTreeStateChanged();
    EXPECT_TRUE(testNode.IsDirty());
}

/**
 * @tc.name: SharedTransitionTest8
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest8, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id + 2, context);
    auto sharedTransitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    auto pairedNode = sharedTransitionParam->GetPairedNode(id + 1);
    EXPECT_TRUE(pairedNode == outNode);
    pairedNode = sharedTransitionParam->GetPairedNode(id + 2);
    EXPECT_TRUE(pairedNode == inNode);
    pairedNode = sharedTransitionParam->GetPairedNode(id);
    EXPECT_FALSE(pairedNode);
}

/**
 * @tc.name: SharedTransitionTest9
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest9, TestSize.Level1)
{
    auto nodeId1 = id + 1;
    auto nodeId2 = id + 2;
    auto nodeId3 = id + 3;
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(nodeId1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(nodeId2, context);
    auto sharedTransitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    sharedTransitionParam->relation_ = SharedTransitionParam::NodeHierarchyRelation::IN_NODE_BELOW_OUT_NODE;
    auto ret = sharedTransitionParam->IsLower(nodeId1);
    EXPECT_TRUE(ret);
    sharedTransitionParam->relation_ = SharedTransitionParam::NodeHierarchyRelation::IN_NODE_ABOVE_OUT_NODE;
    ret = sharedTransitionParam->IsLower(nodeId2);
    EXPECT_TRUE(ret);
    sharedTransitionParam->relation_ = SharedTransitionParam::NodeHierarchyRelation::UNKNOWN;
    ret = sharedTransitionParam->IsLower(nodeId3);
    EXPECT_FALSE(ret);
    EXPECT_EQ(sharedTransitionParam->relation_, SharedTransitionParam::NodeHierarchyRelation::UNKNOWN);

    sharedTransitionParam->UpdateHierarchy(nodeId2);
    EXPECT_EQ(sharedTransitionParam->relation_, SharedTransitionParam::NodeHierarchyRelation::IN_NODE_ABOVE_OUT_NODE);

    sharedTransitionParam->relation_ = SharedTransitionParam::NodeHierarchyRelation::UNKNOWN;
    sharedTransitionParam->UpdateHierarchy(nodeId1);
    EXPECT_EQ(sharedTransitionParam->relation_, SharedTransitionParam::NodeHierarchyRelation::IN_NODE_BELOW_OUT_NODE);
}

/**
 * @tc.name: SharedTransitionTest10
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest10, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    auto transitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    EXPECT_FALSE(transitionParam->HasRelation());

    transitionParam->UpdateHierarchy(inNode->GetId());
    EXPECT_TRUE(transitionParam->HasRelation());
}

/**
 * @tc.name: SharedTransitionTest11
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest11, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> node1 = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> node2 = std::make_shared<RSBaseRenderNode>(id + 2, context);
    auto transitionParam = std::make_shared<SharedTransitionParam>(node1, node2, true);

    transitionParam->SetNeedGenerateDrawable(true);
    EXPECT_TRUE(transitionParam->needGenerateDrawable_);

    transitionParam->SetNeedGenerateDrawable(false);
    EXPECT_FALSE(transitionParam->needGenerateDrawable_);
}

/**
 * @tc.name: SharedTransitionTest12
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest12, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> parentNode = std::make_shared<RSRenderNode>(0);
    parentNode->stagingRenderParams_ = std::make_unique<RSRenderParams>(0);
    parentNode->childHasSharedTransition_ = true;
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id + 2, context);
    inNode->parent_ = parentNode;
    outNode->parent_ = parentNode;

    auto transitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    inNode->SetSharedTransitionParam(transitionParam);
    outNode->SetSharedTransitionParam(transitionParam);

    transitionParam->GenerateDrawable(*outNode);
    EXPECT_FALSE(transitionParam->needGenerateDrawable_);

    transitionParam->needGenerateDrawable_ = true;
    transitionParam->UpdateHierarchy(inNode->GetId());
    EXPECT_TRUE(transitionParam->IsLower(inNode->GetId()));
    transitionParam->GenerateDrawable(*inNode);
    EXPECT_TRUE(transitionParam->needGenerateDrawable_);

    EXPECT_FALSE(transitionParam->IsLower(outNode->GetId()));
    transitionParam->GenerateDrawable(*outNode);
    EXPECT_FALSE(transitionParam->needGenerateDrawable_);
}

/**
 * @tc.name: SharedTransitionTest13
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest13, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id, context);
    auto transitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    EXPECT_TRUE(SharedTransitionParam::unpairedShareTransitions_.empty());

    SharedTransitionParam::UpdateUnpairedSharedTransitionMap(transitionParam);
    EXPECT_FALSE(SharedTransitionParam::unpairedShareTransitions_.empty());

    SharedTransitionParam::UpdateUnpairedSharedTransitionMap(transitionParam);
    EXPECT_TRUE(SharedTransitionParam::unpairedShareTransitions_.empty());
}

/**
 * @tc.name: SharedTransitionTest14
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest14, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id + 2, context);
    auto transitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);

    transitionParam->UpdateHierarchy(inNode->GetId());
    EXPECT_NE(transitionParam->relation_, SharedTransitionParam::NodeHierarchyRelation::UNKNOWN);

    transitionParam->ResetRelation();
    EXPECT_EQ(transitionParam->relation_, SharedTransitionParam::NodeHierarchyRelation::UNKNOWN);
}

/**
 * @tc.name: SharedTransitionTest15
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest15, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id + 2, context);
    auto transitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    auto dumpStr = transitionParam->Dump();

    EXPECT_FALSE(dumpStr.empty());
}

/**
 * @tc.name: SharedTransitionTest16
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9T3XY
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest16, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSBaseRenderNode>(id + 1, context);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSBaseRenderNode>(id + 2, context);
    auto transitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    transitionParam->InternalUnregisterSelf();

    ASSERT_FALSE(inNode->sharedTransitionParam_);
    ASSERT_FALSE(outNode->sharedTransitionParam_);
}

/**
 * @tc.name: SharedTransitionTest17
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9US6V
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest17, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> test17Node = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(nodeTest, nullptr);

    std::string outTest1 = "";
    test17Node->DumpNodeType(RSRenderNodeType::DISPLAY_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::RS_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::SURFACE_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::CANVAS_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::ROOT_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::PROXY_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::CANVAS_DRAWING_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::EFFECT_NODE, outTest1);
    test17Node->DumpNodeType(RSRenderNodeType::UNKNOW, outTest1);
    EXPECT_EQ(outTest1, OUT_STR1);

    std::string outTest2 = "";
    std::shared_ptr<RSRenderNode> inNode = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(inNode, nullptr);
    std::shared_ptr<RSRenderNode> outNode = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(outNode, nullptr);
    test17Node->sharedTransitionParam_ = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    EXPECT_NE(test17Node->sharedTransitionParam_, nullptr);
    test17Node->nodeGroupType_ = RSRenderNode::GROUPED_BY_ANIM;
    test17Node->uifirstRootNodeId_ = 1;
    test17Node->SetBootAnimation(true);
    test17Node->SetContainBootAnimation(true);
    test17Node->dirtyStatus_ = RSRenderNode::NodeDirty::DIRTY;
    test17Node->renderContent_->renderProperties_.isDirty_ = true;
    test17Node->isSubTreeDirty_ = true;
    test17Node->renderContent_->renderProperties_.isDrawn_ = false;
    test17Node->renderContent_->renderProperties_.alphaNeedApply_ = false;
    test17Node->renderContent_->drawCmdModifiers_.clear();
    test17Node->isFullChildrenListValid_ = false;
    test17Node->disappearingChildren_.emplace_back(std::make_shared<RSRenderNode>(0), 0);
    test17Node->DumpTree(0, outTest2);
    EXPECT_EQ(outTest2, OUT_STR2);

    std::string outTest3 = "";
    test17Node->DumpSubClassNode(outTest3);
    EXPECT_EQ(outTest3, "");
}

/**
 * @tc.name: SharedTransitionTest18
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9US6V
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest18, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> test18Node = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(test18Node, nullptr);
    std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>> propertyTest1 =
        std::make_shared<RSRenderProperty<Drawing::DrawCmdListPtr>>();
    EXPECT_NE(propertyTest1, nullptr);
    std::shared_ptr<RSDrawCmdListRenderModifier> mdf =
        std::make_shared<RSDrawCmdListRenderModifier>(propertyTest1);
    EXPECT_NE(mdf, nullptr);
    modifier1->SetType(RSModifierType::POSITION_Z);
    test18Node->dirtyTypes_.set(static_cast<size_t>(RSModifierType::POSITION_Z), false);
    test18Node->dirtyTypes_.set(static_cast<size_t>(RSModifierType::SANDBOX), true);
    test18Node->modifiers_.emplace(0, mdf);
    test18Node->isFullChildrenListValid_ = false;
    test18Node->renderContent_->renderProperties_.alpha_ = 0.0f;
    RSRenderNode::SharedPtr inNode = std::make_shared<RSRenderNode>(0);
    RSRenderNode::SharedPtr outNode = std::make_shared<RSRenderNode>(0);
    std::shared_ptr<SharedTransitionParam> sharedTransitionParam =
        std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    test18Node->sharedTransitionParam_ = sharedTransitionParam;
    test18Node->GenerateFullChildrenList();
    EXPECT_TRUE(test18Node->isFullChildrenListValid_);

    test18Node->modifiers_.clear();
    test18Node->isChildrenSorted_ = false;
    test18Node->GenerateFullChildrenList();

    test18Node->isChildrenSorted_ = true;
    test18Node->childrenHasSharedTransition_ = true;
    test18Node->GenerateFullChildrenList();

    test18Node->dirtyTypes_.reset();
    EXPECT_TRUE(test18Node->dirtyTypes_.none());
    test18Node->childrenHasSharedTransition_ = false;
    test18Node->GenerateFullChildrenList();
}

/**
 * @tc.name: SharedTransitionTest19
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require: issueI9V3BK
 */
HWTEST_F(SharedTransitionParamTest, SharedTransitionTest19, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> test19Node = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(nodeTest, nullptr);

    // UpdateEffectRegion test
    std::optional<Drawing::RectI> region = std::nullopt;
    test19Node->UpdateEffectRegion(region, false);
    Drawing::RectI rectI;
    region = rectI;
    test19Node->UpdateEffectRegion(region, false);
    test19Node->renderContent_->renderProperties_.useEffect_ = true;
    std::shared_ptr<RSObjAbsGeometry> boundsGeo = std::make_shared<RSObjAbsGeometry>();
    test19Node->renderContent_->renderProperties_.boundsGeo_ = boundsGeo;
    test19Node->UpdateEffectRegion(region, true);

    // GetModifier test
    std::shared_ptr<RSDrawCmdListRenderModifier> modifier = nullptr;
    test19Node->modifiers_.emplace(0, modifier);
    EXPECT_EQ(test19Node->GetModifier(0), nullptr);
    EXPECT_EQ(test19Node->GetModifier(1), nullptr);
    std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>> propertyTest =
        std::make_shared<RSRenderProperty<Drawing::DrawCmdListPtr>>();
    EXPECT_NE(propertyTest, nullptr);
    std::shared_ptr<RSDrawCmdListRenderModifier> drawCmdModifier =
        std::make_shared<RSDrawCmdListRenderModifier>(propertyTest);
    EXPECT_NE(drawCmdModifier, nullptr);
    drawCmdModifier->property_->id_ = 1;
    test19Node->renderContent_->drawCmdModifiers_[RSModifierType::BOUNDS].emplace_back(drawCmdModifier);
    EXPECT_NE(test19Node->GetModifier(1), nullptr);

    // FilterModifiersByPid test
    test19Node->FilterModifiersByPid(1);

    // UpdateShouldPaint test
    test19Node->renderContent_->renderProperties_.alpha_ = -1.0f;
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(0.0f, 0.1f);
    test19Node->renderContent_->renderProperties_.filter_ = filter;
    test19Node->sharedTransitionParam_ = nullptr;
    test19Node->UpdateShouldPaint();

    // SetSharedTransitionParam test
    std::shared_ptr<SharedTransitionParam> sharedTransitionParam = nullptr;
    test19Node->sharedTransitionParam_ = nullptr;
    test19Node->SetSharedTransitionParam(sharedTransitionParam);
    RSRenderNode::SharedPtr inNode = std::make_shared<RSRenderNode>(0);
    EXPECT_NE(inNode, nullptr);
    RSRenderNode::SharedPtr outNode = std::make_shared<RSRenderNode>(1);
    EXPECT_NE(outNode, nullptr);
    sharedTransitionParam = std::make_shared<SharedTransitionParam>(inNode, outNode, true);
    EXPECT_NE(sharedTransitionParam, nullptr);
    test19Node->parent_ = std::make_shared<RSRenderNode>(0);
    test19Node->SetSharedTransitionParam(sharedTransitionParam);
    EXPECT_NE(test19Node->sharedTransitionParam_, nullptr);
}
} // namespace Rosen
} // namespace OHOS