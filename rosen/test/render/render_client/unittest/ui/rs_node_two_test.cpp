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

class RSNodeTwoTest : public testing::Test {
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

void RSNodeTwoTest::SetUpTestCase() {}
void RSNodeTwoTest::TearDownTestCase() {}
void RSNodeTwoTest::SetUp() {}
void RSNodeTwoTest::TearDown() {}

/**
 * @tc.name: SetandGetBorderWidth01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderWidth01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBorderWidth(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBorderWidth().x_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetBorderWidth02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderWidth02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBorderWidth(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBorderWidth().x_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetBorderWidth03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderWidth03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBorderWidth(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBorderWidth().x_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetBorderWidth04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderWidth04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBorderWidth(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBorderWidth().x_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetBorderWidth05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderWidth05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBorderWidth(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetBorderWidth().x_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetBorderDashParams01
 * @tc.desc: Check for zero values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderDashParams01, TestSize.Level1)
{
    SetBorderDashParamsAndTest(FLOAT_DATA_ZERO);
}

/**
 * @tc.name: SetandGetBorderDashParams02
 * @tc.desc: Check for positive values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderDashParams02, TestSize.Level1)
{
    SetBorderDashParamsAndTest(FLOAT_DATA_POSITIVE);
}

/**
 * @tc.name: SetandGetBorderDashParams03
 * @tc.desc: Check for negative values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderDashParams03, TestSize.Level1)
{
    SetBorderDashParamsAndTest(FLOAT_DATA_NEGATIVE);
}

/**
 * @tc.name: SetandGetBorderDashParams04
 * @tc.desc: Check for max values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderDashParams04, TestSize.Level1)
{
    SetBorderDashParamsAndTest(FLOAT_DATA_MAX);
}

/**
 * @tc.name: SetandGetBorderDashParams05
 * @tc.desc: Check for min values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetBorderDashParams05, TestSize.Level1)
{
    SetBorderDashParamsAndTest(FLOAT_DATA_MIN);
}

/**
 * @tc.name: SetandGetOutlineWidth01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineWidth01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineWidth(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineWidth().x_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetOutlineWidth02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineWidth02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineWidth(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineWidth().x_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetOutlineWidth03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineWidth03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineWidth(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineWidth().x_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetOutlineWidth04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineWidth04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineWidth(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineWidth().x_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetOutlineWidth05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineWidth05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetOutlineWidth(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetOutlineWidth().x_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetOutlineDashParams01
 * @tc.desc: Check for zero values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineDashParams01, TestSize.Level1)
{
    SetOutlineDashParamsAndTest(FLOAT_DATA_ZERO);
}

/**
 * @tc.name: SetandGetOutlineDashParams02
 * @tc.desc: Check for positive values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineDashParams02, TestSize.Level1)
{
    SetOutlineDashParamsAndTest(FLOAT_DATA_POSITIVE);
}

/**
 * @tc.name: SetandGetOutlineDashParams03
 * @tc.desc: Check for negative values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineDashParams03, TestSize.Level1)
{
    SetOutlineDashParamsAndTest(FLOAT_DATA_NEGATIVE);
}

/**
 * @tc.name: SetandGetOutlineDashParams04
 * @tc.desc: Check for max values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineDashParams04, TestSize.Level1)
{
    SetOutlineDashParamsAndTest(FLOAT_DATA_MAX);
}

/**
 * @tc.name: SetandGetOutlineDashParams05
 * @tc.desc: Check for min values
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetOutlineDashParams05, TestSize.Level1)
{
    SetOutlineDashParamsAndTest(FLOAT_DATA_MIN);
}

/**
 * @tc.name: SetandGetPivot01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivot01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivot(floatDatas[0], floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[0]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetPivot02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivot02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivot(floatDatas[3], floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[3]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetPivot03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivot03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivot(floatDatas[1], floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetPivotX01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotX01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotX(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetPivotX02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotX02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotX(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetPivotX03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotX03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotX(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetPivotX04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotX04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotX(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetPivotX05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotX05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotX(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().x_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetPivotY01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotY01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotY(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[1]));
}

/**
 * @tc.name: SetandGetPivotY02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotY02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotY(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[2]));
}

/**
 * @tc.name: SetandGetPivotY03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotY03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotY(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[3]));
}

/**
 * @tc.name: SetandGetPivotY04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotY04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotY(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[4]));
}

/**
 * @tc.name: SetandGetPivotY05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetPivotY05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetPivotY(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetPivot().y_, floatDatas[0]));
}

/**
 * @tc.name: SetandGetShadowOffset01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffset01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffset(floatDatas[2], floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetShadowOffset02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffset02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffset(floatDatas[2], floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[0]));
}

/**
 * @tc.name: SetandGetShadowOffset03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffset03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffset(floatDatas[1], floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[3]));
}
/**
 * @tc.name: SetandGetShadowOffsetX01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetX01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetX(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[1]));
}

/**
 * @tc.name: SetandGetShadowOffsetX02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetX02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetX(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[2]));
}

/**
 * @tc.name: SetandGetShadowOffsetX03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetX03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetX(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetShadowOffsetX04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetX04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetX(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[4]));
}

/**
 * @tc.name: SetandGetShadowOffsetX05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetX05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetX(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetX(), floatDatas[0]));
}

/**
 * @tc.name: SetandGetShadowOffsetY01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetY01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetY(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[1]));
}

/**
 * @tc.name: SetandGetShadowOffsetY02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetY02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetY(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[2]));
}

/**
 * @tc.name: SetandGetShadowOffsetY03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetY03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetY(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetShadowOffsetY04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetY04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetY(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[4]));
}

/**
 * @tc.name: SetandGetShadowOffsetY05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowOffsetY05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowOffsetY(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowOffsetY(), floatDatas[0]));
}

/**
 * @tc.name: SetandGetShadowAlpha01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowAlpha01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowAlpha(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowAlpha(), floatDatas[1], 0.02f));
}

/**
 * @tc.name: SetandGetShadowAlpha02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowAlpha02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowAlpha(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowAlpha(), floatDatas[2], 0.02f));
}

/**
 * @tc.name: SetandGetShadowAlpha03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowAlpha03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowAlpha(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowAlpha(), floatDatas[3], 0.02f));
}

/**
 * @tc.name: SetandGetShadowAlpha04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowAlpha04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowAlpha(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowAlpha(), floatDatas[4], 0.02f));
}

/**
 * @tc.name: SetandGetShadowAlpha05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowAlpha05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowAlpha(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowAlpha(),
        std::clamp(floatDatas[0], 0.0f, 1.0f), 0.02f));
}

/**
 * @tc.name: SetandGetShadowElevation01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowElevation01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowElevation(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowElevation(), floatDatas[1]));
}

/**
 * @tc.name: SetandGetShadowElevation02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowElevation02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowElevation(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowElevation(), floatDatas[2]));
}

/**
 * @tc.name: SetandGetShadowElevation03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowElevation03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowElevation(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowElevation(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetShadowElevation04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowElevation04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowElevation(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowElevation(), floatDatas[4]));
}

/**
 * @tc.name: SetandGetShadowElevation05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowElevation05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowElevation(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowElevation(), floatDatas[0]));
}

/**
 * @tc.name: SetandGetShadowRadius01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowRadius01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowRadius(floatDatas[1]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowRadius(), floatDatas[1]));
}

/**
 * @tc.name: SetandGetShadowRadius02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowRadius02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowRadius(floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowRadius(), floatDatas[2]));
}

/**
 * @tc.name: SetandGetShadowRadius03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowRadius03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowRadius(floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowRadius(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetShadowRadius04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowRadius04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowRadius(floatDatas[4]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowRadius(), floatDatas[4]));
}

/**
 * @tc.name: SetandGetShadowRadius05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowRadius05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetShadowRadius(floatDatas[0]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowRadius(), floatDatas[0]));
}

/**
 * @tc.name: SetandGetShadowColor01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColor01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    constexpr uint32_t colorValue = 0x034123;
    rsnode->SetShadowColor(colorValue);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetShadowColor() == Color::FromArgbInt(colorValue));
}

/**
 * @tc.name: SetandGetShadowColor02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColor02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    constexpr uint32_t colorValue = 0x45ba87;
    rsnode->SetShadowColor(colorValue);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetShadowColor() == Color::FromArgbInt(colorValue));
}

/**
 * @tc.name: SetandGetShadowColor03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColor03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    constexpr uint32_t colorValue = 0x32aadd;
    rsnode->SetShadowColor(colorValue);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetShadowColor() == Color::FromArgbInt(colorValue));
}

/**
 * @tc.name: SetandGetShadowColor04
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColor04, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    constexpr uint32_t colorValue = std::numeric_limits<uint32_t>::max();
    rsnode->SetShadowColor(colorValue);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetShadowColor() == Color::FromArgbInt(colorValue));
}

/**
 * @tc.name: SetandGetShadowColor05
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColor05, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    constexpr uint32_t colorValue = std::numeric_limits<uint32_t>::min();
    rsnode->SetShadowColor(colorValue);
    EXPECT_TRUE(rsnode->GetStagingProperties().GetShadowColor() == Color::FromArgbInt(colorValue));
}

/**
 * @tc.name: SetandGetShadowColorStrategy01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColorStrategy01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    int shadowColorStrategy = SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_NONE;
    rsnode->SetShadowColorStrategy(shadowColorStrategy);
    ASSERT_EQ(rsnode->GetStagingProperties().GetShadowColorStrategy(), shadowColorStrategy);
}

/**
 * @tc.name: SetandGetShadowColorStrategy02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColorStrategy02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    int shadowColorStrategy = SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_AVERAGE;
    rsnode->SetShadowColorStrategy(shadowColorStrategy);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowColorStrategy(), shadowColorStrategy));
}

/**
 * @tc.name: SetandGetShadowColorStrategy03
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetShadowColorStrategy03, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    int shadowColorStrategy = SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_MAIN;
    rsnode->SetShadowColorStrategy(shadowColorStrategy);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetShadowColorStrategy(), shadowColorStrategy));
}

/**
 * @tc.name: SetandGetTranslateThree01
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetTranslateThree01, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetTranslate(floatDatas[1], floatDatas[2], floatDatas[3]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetTranslate().x_, floatDatas[1]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetTranslate().y_, floatDatas[2]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetTranslateZ(), floatDatas[3]));
}

/**
 * @tc.name: SetandGetTranslateThree02
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSNodeTwoTest, SetandGetTranslateThree02, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetTranslate(floatDatas[0], floatDatas[0], floatDatas[2]);
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetTranslate().x_, floatDatas[0]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetTranslate().y_, floatDatas[0]));
    EXPECT_TRUE(ROSEN_EQ(rsnode->GetStagingProperties().GetTranslateZ(), floatDatas[2]));
}

} // namespace OHOS::Rosen
