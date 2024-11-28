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

} // namespace OHOS::Rosen
