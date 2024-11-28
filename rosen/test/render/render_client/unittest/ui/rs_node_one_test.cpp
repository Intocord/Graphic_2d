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

class RSNodeOneTest : public testing::Test {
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

void RSNodeOneTest::SetUpTestCase() {}
void RSNodeOneTest::TearDownTestCase() {}
void RSNodeOneTest::SetUp() {}
void RSNodeOneTest::TearDown() {}

/**
 * @tc.name: Recording01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, Recording01, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and RSUIDirector
     */
    auto rsnode = RSCanvasNode::Create();

    /**
     * @tc.steps: step2. begin recording
     */
    EXPECT_FALSE(rsnode->IsRecording());
    rsnode->BeginRecording(50, 40);
    EXPECT_TRUE(rsnode->IsRecording());
}

/**
 * @tc.name: SetPaintOrder01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetPaintOrder01, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSNode and RSUIDirector
     */
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPaintOrder(true);
}

/**
 * @tc.name: SetandGetBounds01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBounds01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBounds(floatDatas[0], floatDatas[1], floatDatas[2], floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().x_, floatDatas[0]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().y_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetBounds02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBounds02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBounds(floatDatas[3], floatDatas[1], floatDatas[2], floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().x_, floatDatas[3]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().y_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetBounds03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeOneTest, SetandGetBounds03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBounds(floatDatas[3], floatDatas[2], floatDatas[1], floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().x_, floatDatas[3]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().y_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().z_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBounds().w_, floatDatas[0]));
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

} // namespace OHOS::Rosen
