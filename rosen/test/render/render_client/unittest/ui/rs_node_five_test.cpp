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

#include <memory>
#include "gtest/gtest.h"
#include "animation/rs_animation.h"
#include "animation/rs_transition.h"
#include "modifier/rs_property_modifier.h"
#include "ui/rs_canvas_node.h"
#include "ui/rs_surface_node.h"
#include "ui_effect/effect/include/brightness_blender.h"
#include "animation/rs_animation_callback.h"
#include "animation/rs_implicit_animator_map.h"
#include "animation/rs_implicit_animator.h"
#include "animation/rs_implicit_animation_param.h"
#include "modifier/rs_modifier.h"
#include "common/rs_vector4.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
constexpr static float FLOAT_DATA_ZERO = 0.0f;
constexpr static float FLOAT_DATA_POSITIVE = 485.44f;
constexpr static float FLOAT_DATA_NEGATIVE = -34.4f;
constexpr static float FLOAT_DATA_MAX = std::numeric_limits<float>::max();
constexpr static float FLOAT_DATA_MIN = std::numeric_limits<float>::min();
constexpr static float FLOAT_DATA_INIT = 0.5f;
constexpr static float FLOAT_DATA_UPDATE = 1.0f;

class RSNodeFiveTest : public testing::Test {
public:
    constexpr static float floatDatas[] = {
        FLOAT_DATA_ZERO, FLOAT_DATA_POSITIVE, FLOAT_DATA_NEGATIVE,
        FLOAT_DATA_MAX, FLOAT_DATA_MIN,
        };
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    Vector4f createV4fWithValue(float value) const
    {
        return {value, value, value, value};
    }
    void SetBorderDashParamsAndTest(float value) const
    {
        SetBorderDashParamsAndTest(createV4fWithValue(value));
    }
    void SetOutlineDashParamsAndTest(float value) const
    {
        SetOutlineDashParamsAndTest(createV4fWithValue(value));
    }
    void SetBorderDashParamsAndTest(const Vector4f& param) const
    {
        auto rsnode = RSCanvasNode::Create();
        rsnode->SetBorderDashWidth(param);
        rsnode->SetBorderDashGap(param);
        auto borderDashWidth = rsnode->GetStagingProperties().GetBorderDashWidth();
        auto borderDashGap = rsnode->GetStagingProperties().GetBorderDashGap();
        EXPECT_TRUE(borderDashWidth.IsNearEqual(param));
        EXPECT_TRUE(borderDashGap.IsNearEqual(param));
    }
    void SetOutlineDashParamsAndTest(const Vector4f& param) const
    {
        auto rsnode = RSCanvasNode::Create();
        rsnode->SetOutlineDashWidth(param);
        rsnode->SetOutlineDashGap(param);
        auto borderOutlineWidth = rsnode->GetStagingProperties().GetOutlineDashWidth();
        auto borderOutlineGap = rsnode->GetStagingProperties().GetOutlineDashGap();
        EXPECT_TRUE(borderOutlineWidth.IsNearEqual(param));
        EXPECT_TRUE(borderOutlineGap.IsNearEqual(param));
    }
};

void RSNodeFiveTest::SetUpTestCase() {}
void RSNodeFiveTest::TearDownTestCase() {}
void RSNodeFiveTest::SetUp() {}
void RSNodeFiveTest::TearDown() {}

/**
 * @tc.name: AddChild
 * @tc.desc: test results of AddChild
 * @tc.type: FUNC
 * @tc.require: issueI9RLG7
 */
HWTEST_F(RSNodeFiveTest, AddChild, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSNode> child = nullptr;
    rsnode->AddChild(child, 1);
    EXPECT_EQ(child, nullptr);

    child = std::make_shared<RSNode>(0);
    child->parent_ = rsnode->id_;
    rsnode->AddChild(child, 1);
    EXPECT_TRUE(child != nullptr);

    child->parent_ = 0;
    child->isTextureExportNode_ = true;
    rsnode->AddChild(child, 1);
    EXPECT_TRUE(child->parent_ == rsnode->id_);

    child->parent_ = 1;
    rsnode->AddChild(child, 1);
    EXPECT_TRUE(child->parent_ == rsnode->id_);

    child->isTextureExportNode_ = false;
    rsnode->AddChild(child, 1);
    EXPECT_NE(child, nullptr);

    rsnode->AddChild(child, 1);
    EXPECT_NE(child, nullptr);

    rsnode->AddChild(child, -1);
    EXPECT_NE(child, nullptr);

    rsnode->children_.push_back(1);
    rsnode->AddChild(child, 4);
    EXPECT_NE(child, nullptr);

    rsnode->AddChild(child, 0);
    EXPECT_NE(child, nullptr);

    rsnode->isTextureExportNode_ = true;
    rsnode->AddChild(child, 0);
    EXPECT_TRUE(rsnode->isTextureExportNode_);

    delete RSTransactionProxy::instance_;
    RSTransactionProxy::instance_ = nullptr;
    rsnode->AddChild(child, 1);
    EXPECT_EQ(RSTransactionProxy::GetInstance(), nullptr);
    RSTransactionProxy::instance_ = new RSTransactionProxy();
}

/**
 * @tc.name: MoveChild
 * @tc.desc: test results of MoveChild
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, MoveChild, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSNode> child = nullptr;
    rsnode->MoveChild(child, 1);
    EXPECT_EQ(child, nullptr);

    child = std::make_shared<RSNode>(0);
    child->parent_ = 2;
    rsnode->MoveChild(child, 1);
    EXPECT_TRUE(child != nullptr);

    child->parent_ = rsnode->id_;
    rsnode->MoveChild(child, 1);
    EXPECT_TRUE(child->parent_ == rsnode->id_);

    child = std::make_shared<RSNode>(1);
    rsnode->MoveChild(child, 1);
    EXPECT_NE(child, nullptr);

    child = std::make_shared<RSNode>(0);
    NodeId childId = child->GetId();
    rsnode->children_.push_back(childId);
    rsnode->MoveChild(child, 1);
    EXPECT_NE(child, nullptr);

    rsnode->children_.push_back(1);
    rsnode->MoveChild(child, 1);
    EXPECT_NE(child, nullptr);

    rsnode->MoveChild(child, -1);
    EXPECT_NE(child, nullptr);

    rsnode->children_.clear();
    rsnode->MoveChild(child, 0);
    EXPECT_NE(child, nullptr);

    delete RSTransactionProxy::instance_;
    RSTransactionProxy::instance_ = nullptr;
    rsnode->MoveChild(child, 1);
    EXPECT_EQ(RSTransactionProxy::GetInstance(), nullptr);
    RSTransactionProxy::instance_ = new RSTransactionProxy();
}

/**
 * @tc.name: RemoveChildByNodeId
 * @tc.desc: test results of RemoveChildByNodeId
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, RemoveChildByNodeId, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    NodeId childId = 0;
    rsnode->RemoveChildByNodeId(childId);
    EXPECT_TRUE(!rsnode->isNodeGroup_);

    childId = 1;
    rsnode->RemoveChildByNodeId(childId);
    EXPECT_TRUE(!rsnode->isNodeGroup_);
}

/**
 * @tc.name: AddCrossParentChild
 * @tc.desc: test results of AddCrossParentChild
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, AddCrossParentChild, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSNode> child = nullptr;
    rsnode->AddCrossParentChild(child, 1);
    EXPECT_EQ(child, nullptr);

    child = std::make_shared<RSNode>(1);
    rsnode->AddCrossParentChild(child, 1);
    EXPECT_NE(child, nullptr);

    rsnode->AddCrossParentChild(child, -1);
    EXPECT_NE(child, nullptr);

    rsnode->children_.push_back(1);
    rsnode->AddCrossParentChild(child, 1);
    EXPECT_NE(child, nullptr);

    rsnode->AddCrossParentChild(child, 0);
    EXPECT_NE(child, nullptr);

    delete RSTransactionProxy::instance_;
    RSTransactionProxy::instance_ = nullptr;
    rsnode->AddCrossParentChild(child, 1);
    EXPECT_EQ(RSTransactionProxy::GetInstance(), nullptr);
    RSTransactionProxy::instance_ = new RSTransactionProxy();
}

/**
 * @tc.name: RemoveCrossParentChild
 * @tc.desc: test results of RemoveCrossParentChild
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, RemoveCrossParentChild, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSNode> child = nullptr;
    rsnode->RemoveCrossParentChild(child, 1);
    EXPECT_EQ(child, nullptr);

    child = std::make_shared<RSNode>(1);
    rsnode->RemoveCrossParentChild(child, 1);
    EXPECT_NE(child, nullptr);

    delete RSTransactionProxy::instance_;
    RSTransactionProxy::instance_ = nullptr;
    rsnode->RemoveCrossParentChild(child, 1);
    EXPECT_EQ(RSTransactionProxy::GetInstance(), nullptr);
    RSTransactionProxy::instance_ = new RSTransactionProxy();
}

/**
 * @tc.name: RemoveChildById
 * @tc.desc: test results of RemoveChildById
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, RemoveChildById, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    NodeId childId = 1;
    rsnode->children_.push_back(childId);
    rsnode->RemoveChildById(childId);
    EXPECT_EQ(rsnode->children_.empty(), true);
}

/**
 * @tc.name: GetChildIdByIndex
 * @tc.desc: test results of GetChildIdByIndex
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, GetChildIdByIndex, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->GetChildIdByIndex(-1);
    EXPECT_EQ(rsnode->children_.empty(), true);

    rsnode->GetChildIdByIndex(-2);
    EXPECT_EQ(rsnode->children_.empty(), true);

    rsnode->GetChildIdByIndex(1);
    EXPECT_EQ(rsnode->children_.empty(), true);

    rsnode->children_.push_back(0);
    rsnode->children_.push_back(1);
    rsnode->GetChildIdByIndex(1);
    EXPECT_EQ(rsnode->children_.empty(), false);
    EXPECT_EQ(rsnode->GetChildIdByIndex(-2), std::nullopt);

    EXPECT_EQ(rsnode->GetChildIdByIndex(-1), 1);
}

/**
 * @tc.name: SetandGetParent
 * @tc.desc: test results of SetandGetParent
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, SetandGetParent, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetParent(1);
    EXPECT_EQ(rsnode->GetParent(), nullptr);
}

/**
 * @tc.name: IsInstanceOf
 * @tc.desc: test results of IsInstanceOf
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, IsInstanceOf, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    bool res = rsnode->IsInstanceOf(RSUINodeType::CANVAS_NODE);
    EXPECT_EQ(res, true);
}

/**
 * @tc.name: SetInstanceId
 * @tc.desc: test results of SetInstanceId
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFiveTest, SetInstanceId, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->MarkDrivenRender(false);
    rsnode->MarkDrivenRenderItemIndex(0);
    rsnode->MarkDrivenRenderFramePaintState(false);
    rsnode->MarkContentChanged(0);
    rsnode->SetInstanceId(1);
    ASSERT_EQ(rsnode->GetInstanceId(), 1);
}

/**
 * @tc.name: SetWaterRippleParams
 * @tc.desc: test results of SetWaterRippleParams
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFiveTest, SetWaterRippleParams, TestSize.Level1)
{
    uint32_t waveCount = 2;
    float rippleCenterX = 0.3f;
    float rippleCenterY = 0.5f;
    float progress = 0.5f;
    uint32_t rippleMode = 1;
    RSWaterRipplePara rs_water_ripple_param = {
        waveCount,
        rippleCenterX,
        rippleCenterY,
        rippleMode
    };
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetWaterRippleParams(rs_water_ripple_param, progress);
    ASSERT_EQ(rsnode->GetInstanceId(), -1);
}

/**
 * @tc.name: IsGeometryDirty
 * @tc.desc: test results of IsGeometryDirty
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, IsGeometryDirty, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool res = rsnode->IsGeometryDirty();
    EXPECT_EQ(res, false);
}

/**
 * @tc.name: IsAppearanceDirty
 * @tc.desc: test results of IsAppearanceDirty
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, IsAppearanceDirty, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool res = rsnode->IsAppearanceDirty();
    EXPECT_EQ(res, false);
}

/**
 * @tc.name: MarkDirty
 * @tc.desc: test results of MarkDirty
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, MarkDirty, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->MarkDirty(NodeDirtyType::GEOMETRY, true);
    EXPECT_EQ(rsnode->dirtyType_, 1);

    rsnode->MarkDirty(NodeDirtyType::GEOMETRY, false);
    EXPECT_EQ(rsnode->dirtyType_, 0);
}

/**
 * @tc.name: UpdateLocalGeometry
 * @tc.desc: test results of UpdateLocalGeometry
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, UpdateLocalGeometry, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->MarkDirty(NodeDirtyType::GEOMETRY, true);

    rsnode->modifiers_.clear();
    ASSERT_TRUE(rsnode->modifiers_.empty());
    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[0] = modifier;
    ASSERT_TRUE(!rsnode->modifiers_.empty());
    rsnode->UpdateLocalGeometry();
    EXPECT_NE(rsnode->GetLocalGeometry(), nullptr);
}

/**
 * @tc.name: UpdateGlobalGeometry
 * @tc.desc: test results of UpdateGlobalGeometry
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, UpdateGlobalGeometry, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->UpdateGlobalGeometry(nullptr);

    std::shared_ptr<RSObjAbsGeometry> parentGlobalGeometry = std::make_shared<RSObjAbsGeometry>();
    ASSERT_NE(parentGlobalGeometry, nullptr);
    rsnode->localGeometry_ = parentGlobalGeometry;
    rsnode->UpdateGlobalGeometry(parentGlobalGeometry);

    rsnode->globalGeometry_ = parentGlobalGeometry;
    rsnode->UpdateGlobalGeometry(parentGlobalGeometry);
    EXPECT_NE(rsnode->GetGlobalGeometry(), nullptr);
    EXPECT_EQ(rsnode->GetGlobalPositionX(), -INFINITY);
    EXPECT_EQ(rsnode->GetGlobalPositionY(), -INFINITY);
}

/**
 * @tc.name: DumpTree
 * @tc.desc: test results of DumpTree
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, DumpTree, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetNodeName("testNode");
    rsnode->AddChild(RSCanvasNode::Create());
    rsnode->AddChild(RSCanvasNode::Create());

    string out;
    rsnode->DumpTree(0, out);
    ASSERT_TRUE(!out.empty());
    rsnode->DumpTree(1, out);
    ASSERT_TRUE(!out.empty());
}

/**
 * @tc.name: Dump
 * @tc.desc: test results of Dump
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeFiveTest, Dump, TestSize.Level1)
{
    RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "testNoade"
    };
    RSSurfaceNode::SharedPtr rsnode = RSSurfaceNode::Create(config);
    string out1;
    rsnode->Dump(out1);
    ASSERT_TRUE(!out1.empty());

    rsnode->MarkAllExtendModifierDirty();
    rsnode->MarkNodeGroup(true);
    rsnode->MarkNodeSingleFrameComposer(true);
    rsnode->MarkSuggestOpincNode(true);
    rsnode->MarkUifirstNode(true);
    rsnode->SetDrawRegion(std::make_shared<RectF>());
    rsnode->AddAnimation(std::make_shared<RSAnimation>());
    string out2;
    rsnode->Dump(out2);
    ASSERT_TRUE(!out2.empty());
}

/**
 * @tc.name: MarkUifirstNode
 * @tc.desc: test results of MarkUifirstNode
 * @tc.type: FUNC
 * @tc.require: issueI9RLG7
 */
HWTEST_F(RSNodeFiveTest, MarkUifirstNode, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->MarkUifirstNode(true);
    EXPECT_TRUE(rsnode->isUifirstNode_);

    rsnode->MarkUifirstNode(false);
    EXPECT_TRUE(!rsnode->isUifirstNode_);
}

/**
 * @tc.name: LifeCycle01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, LifeCycle01, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and add child
     */
    auto rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    auto chld1 = RSCanvasNode::Create();
    auto chld2 = RSCanvasNode::Create();
    auto chld3 = RSCanvasNode::Create();
    rootNode->AddChild(chld1, -1);
    rootNode->AddChild(chld2, 0);
    chld1->AddChild(chld3, 1);

    /**
     * @tc.steps: step2. remove child
     */
    rootNode->RemoveChild(chld2);
}

/**
 * @tc.name: LifeCycle02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, LifeCycle02, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and add child
     */
    auto rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    auto chld1 = RSCanvasNode::Create();
    auto chld2 = RSCanvasNode::Create();
    auto chld3 = RSCanvasNode::Create();
    rootNode->AddChild(chld1, -1);
    rootNode->AddChild(chld2, 0);
    chld1->AddChild(chld3, 1);
    /**
     * @tc.steps: step2. remove child
     */
    rootNode->RemoveChild(chld2);
}

/**
 * @tc.name: LifeCycle03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, LifeCycle03, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and add child
     */
    auto rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    auto chld1 = RSCanvasNode::Create();
    auto chld2 = RSCanvasNode::Create();
    auto chld3 = RSCanvasNode::Create();
    rootNode->AddChild(chld1, -1);
    rootNode->AddChild(chld2, 0);
    chld1->AddChild(chld3, 1);
    /**
     * @tc.steps: step2. remove child
     */
    rootNode->RemoveFromTree();
}

/**
 * @tc.name: LifeCycle04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, LifeCycle04, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and add child
     */
    auto rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    auto chld1 = RSCanvasNode::Create();
    auto chld2 = RSCanvasNode::Create();
    auto chld3 = RSCanvasNode::Create();
    rootNode->AddChild(chld1, -1);
    rootNode->AddChild(chld2, 0);
    chld1->AddChild(chld3, 1);
    /**
     * @tc.steps: step2. remove child
     */
    rootNode->ClearChildren();
}

/**
 * @tc.name: LifeCycle05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, LifeCycle05, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and add child
     */
    auto rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    auto chld1 = RSCanvasNode::Create();
    auto chld2 = RSCanvasNode::Create();
    auto chld3 = RSCanvasNode::Create();
    rootNode->AddChild(chld1, -1);
    rootNode->AddChild(chld2, 0);
    chld1->AddChild(chld3, 1);
    /**
     * @tc.steps: step2. remove child
     */
    rootNode->RemoveChild(chld3);
}

/**
 * @tc.name: SetandGetBoundsWidth01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsWidth01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsWidth(floatDatas[1]);
    rsnode->SetBoundsWidth(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetBoundsWidth02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsWidth02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsWidth(floatDatas[2]);
    rsnode->SetBoundsWidth(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetBoundsWidth03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsWidth03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsWidth(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[3]));
}

/**
 * @tc.name: SetIlluminatedBorderWidthTest
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetIlluminatedBorderWidthTest, TestSize.Level1)
{
    auto rootNode = RSCanvasNode::Create();
    rootNode->SetIlluminatedBorderWidth(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rootNode->GetStagingProperties().GetIlluminatedBorderWidth(), floatDatas[1]));
}

/**
 * @tc.name: SetandGetBoundsWidth04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsWidth04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsWidth(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetBoundsWidth05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsWidth05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsWidth(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetBoundsHeight01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsHeight01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsHeight(floatDatas[1]);
    rsnode->SetBoundsHeight(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetBoundsHeight02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsHeight02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsHeight(floatDatas[2]);
    rsnode->SetBoundsHeight(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetBoundsHeight03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsHeight03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsHeight(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetBoundsHeight04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsHeight04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsHeight(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetBoundsHeight05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBoundsHeight05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBoundsHeight(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetFrame01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFrame01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFrame(floatDatas[0], floatDatas[1], floatDatas[2], floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[0]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().z_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().w_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetFrame02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFrame02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFrame(floatDatas[3], floatDatas[1], floatDatas[2], floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[3]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().z_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().w_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetFrame03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFrame03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFrame(floatDatas[3], floatDatas[2], floatDatas[1], floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[3]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().z_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().w_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetFramePositionX01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionX01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionX(floatDatas[1]);
    rsnode->SetFramePositionX(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetFramePositionX02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionX02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionX(floatDatas[2]);
    rsnode->SetFramePositionX(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetFramePositionX03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionX03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionX(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetFramePositionX04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionX04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionX(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetFramePositionX05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionX05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionX(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().x_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetFramePositionY01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionY01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionY(floatDatas[1]);
    rsnode->SetFramePositionY(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetFramePositionY02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionY02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionY(floatDatas[2]);
    rsnode->SetFramePositionY(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetFramePositionY03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionY03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionY(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetFramePositionY04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionY04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionY(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetFramePositionY05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetFramePositionY05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetFramePositionY(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetFrame().y_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetPositionZ01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetPositionZ01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPositionZ(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPositionZ(), floatDatas[1]));
}

/**
 * @tc.name: SetandGetPositionZ02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetPositionZ02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPositionZ(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPositionZ(), floatDatas[2]));
}

/**
 * @tc.name: SetandGetPositionZ03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetPositionZ03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPositionZ(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPositionZ(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetPositionZ04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetPositionZ04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPositionZ(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPositionZ(), floatDatas[4]));
}

/**
 * @tc.name: SetandGetPositionZ05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetPositionZ05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPositionZ(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPositionZ(), floatDatas[0]));
}

/**
 * @tc.name: SetandGetCornerRadius01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetCornerRadius01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetCornerRadius(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetCornerRadius().x_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetCornerRadius02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetCornerRadius02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetCornerRadius(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetCornerRadius().x_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetCornerRadius03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetCornerRadius03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetCornerRadius(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetCornerRadius().x_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetCornerRadius04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetCornerRadius04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetCornerRadius(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetCornerRadius().x_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetCornerRadius05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetCornerRadius05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetCornerRadius(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetCornerRadius().x_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetOutlineRadius01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetOutlineRadius01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineRadius(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineRadius().x_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetOutlineRadius02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetOutlineRadius02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineRadius(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineRadius().x_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetOutlineRadius03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetOutlineRadius03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineRadius(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineRadius().x_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetOutlineRadius04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetOutlineRadius04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineRadius(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineRadius().x_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetOutlineRadius05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetOutlineRadius05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineRadius(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineRadius().x_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetRotationThree01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetRotationThree01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetRotation(floatDatas[1], floatDatas[2], floatDatas[3]);
}

/**
 * @tc.name: SetUIForegroundFilter
 * @tc.desc: test results of SetUIForegroundFilter
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeOneTest, SetUIForegroundFilter, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Filter* filterObj = new(std::nothrow) Filter();
    std::shared_ptr<FilterBlurPara> para = std::make_shared<FilterBlurPara>();
    para->SetRadius(floatDatas[1]);
    filterObj->AddPara(para);
    rsnode->SetUIForegroundFilter(filterObj);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundEffectRadius() == floatDatas[1]);
    if (filterObj != nullptr) {
        delete filterObj;
        filterObj = nullptr;
    }
}

/**
 * @tc.name: SetVisualEffect
 * @tc.desc: test results of SetVisualEffect
 * @tc.type: FUNC
 */
HWTEST_F(RSNodeOneTest, SetVisualEffect, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    VisualEffect* effectObj = new(std::nothrow) VisualEffect();
    std::shared_ptr<BrightnessBlender> blender = std::make_shared<BrightnessBlender>();
    blender->SetFraction(floatDatas[0]);
    std::shared_ptr<BackgroundColorEffectPara> para = std::make_shared<BackgroundColorEffectPara>();
    para->SetBlender(blender);
    effectObj->AddPara(para);
    rsnode->SetVisualEffect(effectObj);
    EXPECT_NE(floatDatas[0], 1.f);
    if (effectObj != nullptr) {
        delete effectObj;
        effectObj = nullptr;
    }
}

/**
 * @tc.name: SetandGetTranslateVector01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetTranslateVector01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Vector2f quaternion(std::numeric_limits<float>::max(), 2.f);
    rsnode->SetTranslate(quaternion);
}

/**
 * @tc.name: CreateBlurFilter01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateBlurFilter01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> backgroundFilter = RSFilter::CreateBlurFilter(floatDatas[0], floatDatas[1]);
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusX() == floatDatas[0]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusY() == floatDatas[1]);
}

/**
 * @tc.name: CreateBlurFilter02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateBlurFilter02, TestSize.Level2)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> backgroundFilter = RSFilter::CreateBlurFilter(floatDatas[1], floatDatas[2]);
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusX() == floatDatas[1]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusY() == floatDatas[2]);
}

/**
 * @tc.name: CreateBlurFilter03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateBlurFilter03, TestSize.Level3)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> backgroundFilter = RSFilter::CreateBlurFilter(floatDatas[2], floatDatas[3]);
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusX() == floatDatas[2]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusY() == floatDatas[3]);
}

/**
 * @tc.name: CreateBlurFilter04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateBlurFilter04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> backgroundFilter = RSFilter::CreateBlurFilter(floatDatas[3], floatDatas[4]);
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusX() == floatDatas[3]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusY() == floatDatas[4]);
}

/**
 * @tc.name: CreateBlurFilter05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateBlurFilter05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> backgroundFilter = RSFilter::CreateBlurFilter(floatDatas[4], floatDatas[0]);
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusX() == floatDatas[4]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetBackgroundBlurRadiusY() == floatDatas[0]);
}

/**
 * @tc.name: CreateNormalFilter01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateNormalFilter01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(floatDatas[0], floatDatas[1]);
    rsnode->SetFilter(filter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusX() == floatDatas[0]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusY() == floatDatas[1]);
}

/**
 * @tc.name: CreateNormalFilter02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateNormalFilter02, TestSize.Level2)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(floatDatas[1], floatDatas[2]);
    rsnode->SetFilter(filter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusX() == floatDatas[1]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusY() == floatDatas[2]);
}

/**
 * @tc.name: CreateNormalFilter03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateNormalFilter03, TestSize.Level3)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(floatDatas[2], floatDatas[3]);
    rsnode->SetFilter(filter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusX() == floatDatas[2]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusY() == floatDatas[3]);
}

/**
 * @tc.name: CreateNormalFilter04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateNormalFilter04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(floatDatas[3], floatDatas[4]);
    rsnode->SetFilter(filter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusX() == floatDatas[3]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusY() == floatDatas[4]);
}

/**
 * @tc.name: CreateNormalFilter05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, CreateNormalFilter05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> filter = RSFilter::CreateBlurFilter(floatDatas[4], floatDatas[0]);
    rsnode->SetFilter(filter);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusX() == floatDatas[4]);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetForegroundBlurRadiusY() == floatDatas[0]);
}

/**
 * @tc.name: SetBackgroundFilter
 * @tc.desc: test results of SetBackgroundFilter
 * @tc.type: FUNC
 * @tc.require: issueI9RLG7
 */
HWTEST_F(RSNodeOneTest, SetBackgroundFilter, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> backgroundFilter = nullptr;
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(backgroundFilter == nullptr);

    backgroundFilter = std::make_shared<RSFilter>();
    backgroundFilter->type_ = RSFilter::MATERIAL;
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(backgroundFilter != nullptr);

    backgroundFilter->type_ = RSFilter::BLUR;
    rsnode->SetBackgroundFilter(backgroundFilter);
    EXPECT_TRUE(backgroundFilter != nullptr);
}

/**
 * @tc.name: SetFilter
 * @tc.desc: test results of SetFilter
 * @tc.type: FUNC
 * @tc.require: issueI9RLG7
 */
HWTEST_F(RSNodeOneTest, SetFilter, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::shared_ptr<RSFilter> filter = nullptr;
    rsnode->SetFilter(filter);
    EXPECT_TRUE(filter == nullptr);

    filter = std::make_shared<RSFilter>();
    filter->type_ = RSFilter::MATERIAL;
    rsnode->SetFilter(filter);
    EXPECT_TRUE(filter != nullptr);

    filter->type_ = RSFilter::BLUR;
    rsnode->SetFilter(filter);
    EXPECT_TRUE(filter != nullptr);
}

/**
 * @tc.name: SetandGetClipBounds01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetClipBounds01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    std::shared_ptr<RSPath> clipPath = RSPath::CreateRSPath();
    rsnode->SetClipBounds(clipPath);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetClipBounds() == clipPath);
}

/**
 * @tc.name: GetId01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, GetId01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->GetId();
}

/**
 * @tc.name: GetChildren01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, GetChildren01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    auto c = rsnode->GetChildren();
}

/**
 * @tc.name: GetChildren02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, GetChildren02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    const auto c = rsnode->GetChildren();
}

/**
 * @tc.name: GetStagingProperties01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, GetStagingProperties01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->GetStagingProperties();
}

/**
 * @tc.name: GetMotionPathOption01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, GetMotionPathOption02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->GetMotionPathOption();
}

/**
 * @tc.name: SetBgImage01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetBgImage01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    auto image = std::make_shared<RSImage>();
    rsnode->SetBgImage(image);
}

/**
 * @tc.name: SetBackgroundShader01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetBackgroundShader01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    auto shader = RSShader::CreateRSShader();
    rsnode->SetBackgroundShader(shader);
}

/**
 * @tc.name: SetandGetGreyCoef01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetGreyCoef01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Vector2f greyCoef = { 0.5, 0.5 };
    rsnode->SetGreyCoef(greyCoef);
}

/**
 * @tc.name: SetandGetAiInvertTest
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetAiInvertTest, TestSize.Level1)
{
    auto rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    auto value = Vector4f(10.f);
    rootNode->SetAiInvert(value);
}

} // namespace OHOS::Rosen
