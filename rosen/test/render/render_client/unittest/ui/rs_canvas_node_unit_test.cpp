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

#include "gtest/gtest.h"
#include "animation/rs_animation.h"
#include "core/transaction/rs_interfaces.h"
#include "ui/rs_canvas_node.h"
#include "ui/rs_ui_director.h"
#include "draw/paint.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
constexpr static float FLOAT_DATA_ZERO = 0.0f;
constexpr static float FLOAT_DATA_POSITIVE = 485.44f;
constexpr static float FLOAT_DATA_NEGATIVE = -34.4f;
constexpr static float FLOAT_DATA_MAX = std::numeric_limits<float>::max();
constexpr static float FLOAT_DATA_MIN = std::numeric_limits<float>::min();

class RsCanvasNodesTest : public testing::Test {
public:
    constexpr static float floatData[] = {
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
    void SetBorderDashParamsAndTest(const Vector4f& params) const
    {
        auto rsNode = RSCanvasNode::Create();
        rsNode->SetBorderDashWidth(params);
        rsNode->SetBorderDashGap(params);
        auto borderDashWidth = rsNode->GetStagingProperties().GetBorderDashWidth();
        auto borderDashGap = rsNode->GetStagingProperties().GetBorderDashGap();
        EXPECT_TRUE(borderDashWidth.IsNearEqual(params));
        EXPECT_TRUE(borderDashGap.IsNearEqual(params));
    }
    void SetOutlineDashParamsAndTest(const Vector4f& params) const
    {
        auto rsNode = RSCanvasNode::Create();
        rsNode->SetOutlineDashWidth(params);
        rsNode->SetOutlineDashGap(params);
        auto borderOutlineWidth = rsNode->GetStagingProperties().GetOutlineDashWidth();
        auto borderOutlineGap = rsNode->GetStagingProperties().GetOutlineDashGap();
        EXPECT_TRUE(borderOutlineWidth.IsNearEqual(params));
        EXPECT_TRUE(borderOutlineGap.IsNearEqual(params));
    }
};

void RsCanvasNodesTest::SetUpTestCase() {}
void RsCanvasNodesTest::TearDownTestCase() {}
void RsCanvasNodesTest::SetUp() {}
void RsCanvasNodesTest::TearDown() {}

/**
 * @tc.name: Create01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, Create01, TestSize.Level2)
{
	// return shared_ptr
    RSCanvasNode::SharedPtr rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);
}

/**
 * @tc.name: Create02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, Create02, TestSize.Level2)
{
	// return shared_ptr
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create(true);
    ASSERT_TRUE(canvasnode != nullptr);
}

/**
 * @tc.name: Create03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, Create03, TestSize.Level2)
{
	// return shared_ptr
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create(false);
    ASSERT_TRUE(canvasnode != nullptr);
}

/**
 * @tc.name: LifeCycle01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, LifeCycle01, TestSize.Level2)
{
    /**
     * @tc.steps: step1. create canvasnode and add child
     */
    RSCanvasNode::SharedPtr rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    RSCanvasNode::SharedPtr child1 = RSCanvasNode::Create();
    RSCanvasNode::SharedPtr child2 = RSCanvasNode::Create();
    RSCanvasNode::SharedPtr child3 = RSCanvasNode::Create();
    rootNode->AddChild(child1, -1);
    rootNode->AddChild(child2, 0);
    child1->AddChild(child3, 1);

    /**
     * @tc.steps: step2. remove child
     */
    rootNode->RemoveChild(child2);
}

/**
 * @tc.name: Recording01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, Recording01, TestSize.Level2)
{
    /**
     * @tc.steps: step1. create canvasnode and RSUIDirector
     */
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create();

    /**
     * @tc.steps: step2. begin recording
     */
    EXPECT_FALSE(canvasnode->IsRecording());
    canvasnode->BeginRecording(50, 40);
    EXPECT_TRUE(canvasnode->IsRecording());
}

/**
 * @tc.name: Recording02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, Recording02, TestSize.Level2)
{
    /**
     * @tc.steps: step1. create canvasnode and RSUIDirector
     */
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create();

    /**
     * @tc.steps: step2. begin recording
     */
    EXPECT_FALSE(canvasnode->IsRecording());
    canvasnode->FinishRecording();
    canvasnode->BeginRecording(50, 40);
    EXPECT_TRUE(canvasnode->IsRecording());
    canvasnode->FinishRecording();
}

/**
 * @tc.name: SetPaintOrder01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, SetPaintOrder01, TestSize.Level2)
{
    /**
     * @tc.steps: step1. create canvasnode and RSUIDirector
     */
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create();
    canvasnode->SetPaintOrder(true);
}

/**
 * @tc.name: SetandGetBounds01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, SetandGetBounds01, TestSize.Level2)
{
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create();
    canvasnode->SetBounds(floatData[0], floatData[1], floatData[2], floatData[3]);
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[0], floatData[0]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[1], floatData[1]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[2], floatData[2]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[3], floatData[3]));
}

/**
 * @tc.name: SetandGetBounds02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, SetandGetBounds02, TestSize.Level2)
{
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create();
    canvasnode->SetBounds(floatData[3], floatData[1], floatData[2], floatData[0]);
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[0], floatData[3]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[1], floatData[1]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[2], floatData[2]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[3], floatData[0]));
}

/**
 * @tc.name: SetandGetBounds03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, SetandGetBounds03, TestSize.Level2)
{
    RSCanvasNode::SharedPtr canvasnode = RSCanvasNode::Create();
    canvasnode->SetBounds(floatData[3], floatData[2], floatData[1], floatData[0]);
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[0], floatData[3]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[1], floatData[2]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[2], floatData[1]));
    EXPECT_TRUE(ROSEN_EQ(canvasnode->GetStagingProperties().GetBounds()[3], floatData[0]));
}

/**
 * @tc.name: LifeCycle02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RsCanvasNodesTest, LifeCycle02, TestSize.Level2)
{
    /**
     * @tc.steps: step1. create canvasnode and add child
     */
    RSCanvasNode::SharedPtr rootNode = RSCanvasNode::Create();
    ASSERT_TRUE(rootNode != nullptr);

    RSCanvasNode::SharedPtr child1 = RSCanvasNode::Create();
    RSCanvasNode::SharedPtr child2 = RSCanvasNode::Create();
    RSCanvasNode::SharedPtr child3 = RSCanvasNode::Create();
    rootNode->AddChild(child1, -1);
    rootNode->AddChild(child2, 0);
    child1->AddChild(child3, 1);
    /**
     * @tc.steps: step2. remove child
     */
    rootNode->RemoveFromTree();
}

} // namespace OHOS::Rosen
