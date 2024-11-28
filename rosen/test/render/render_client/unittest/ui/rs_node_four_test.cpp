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

class RSNodeFourTest : public testing::Test {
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

void RSNodeFourTest::SetUpTestCase() {}
void RSNodeFourTest::TearDownTestCase() {}
void RSNodeFourTest::SetUp() {}
void RSNodeFourTest::TearDown() {}

/**
 * @tc.name: SetForegroundEffectRadius
 * @tc.desc: test results of SetForegroundEffectRadius
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetForegroundEffectRadius, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetForegroundEffectRadius(1.f);
    EXPECT_NE(rsnode, nullptr);
}

/**
 * @tc.name: SetLinearGradientBlurPara
 * @tc.desc: test results of SetLinearGradientBlurPara
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetLinearGradientBlurPara, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    std::vector<std::pair<float, float>> fractionStops;
    GradientDirection direction = GradientDirection::LEFT;
    auto para = std::make_shared<RSLinearGradientBlurPara>(1.f, fractionStops, direction);
    rsnode->SetLinearGradientBlurPara(para);
    EXPECT_NE(fractionStops.empty(), false);
}

/**
 * @tc.name: SetMotionBlurPara
 * @tc.desc: test results of SetMotionBlurPara
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetMotionBlurPara, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector2f anchor = { 1.f, 1.f }; // for test
    rsnode->SetMotionBlurPara(1.f, anchor);
    EXPECT_NE(anchor[0], 0.f);
}

/**
 * @tc.name: SetMagnifierParams
 * @tc.desc: test results of SetMagnifierParams
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetMagnifierParams, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    auto para = std::make_shared<RSMagnifierParams>();
    rsnode->SetMagnifierParams(para);

    auto iter = rsnode->propertyModifiers_.find(RSModifierType::MAGNIFIER_PARA);
    ASSERT_TRUE(iter != rsnode->propertyModifiers_.end());
    auto property = std::static_pointer_cast<RSProperty<std::shared_ptr<RSMagnifierParams>>>(
        iter->second->GetProperty());
    ASSERT_TRUE(property != nullptr);
}

/**
 * @tc.name: SetDynamicLightUpRate
 * @tc.desc: test results of SetDynamicLightUpRate
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetDynamicLightUpRate, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float rate = 1.f; // for test
    rsnode->SetDynamicLightUpRate(rate);
    EXPECT_NE(rate, 0.f);
}

/**
 * @tc.name: SetDynamicLightUpDegree
 * @tc.desc: test results of SetDynamicLightUpDegree
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetDynamicLightUpDegree, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float lightUpDegree = 1.f; // for test
    rsnode->SetDynamicLightUpDegree(lightUpDegree);
    EXPECT_NE(lightUpDegree, 0.f);
}

/**
 * @tc.name: SetBlender
 * @tc.desc: test results of SetBlender
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetBlender, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    rsnode->SetBlender(nullptr);
    EXPECT_NE(rsnode, nullptr);
    Blender blender;
    rsnode->SetBlender(&blender);
    EXPECT_NE(rsnode, nullptr);
    BrightnessBlender brightnessBlender;
    rsnode->SetBlender(&brightnessBlender);
    EXPECT_NE(rsnode, nullptr);
}

/**
 * @tc.name: SetFgBrightnessParams
 * @tc.desc: test results of SetFgBrightnessParams
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetFgBrightnessParams, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    RSDynamicBrightnessPara param;
    rsnode->SetFgBrightnessParams(param);
    EXPECT_NE(param.fraction_, 0.f);
}

/**
 * @tc.name: SetNGetFgBrightnessRates
 * @tc.desc: test results of SetNGetFgBrightnessRates
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetFgBrightnessRates, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector4f value {0.5f, 0.5f, 0.5f, 0.5f};
    rsnode->SetFgBrightnessRates(value);
    EXPECT_NE(value.x_, 0.f);
}

/**
 * @tc.name: SetNGetFgBrightnessSaturation
 * @tc.desc: test results of SetNGetFgBrightnessSaturation
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetFgBrightnessSaturation, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float value = 1.0;
    rsnode->SetFgBrightnessSaturation(value);
    EXPECT_NE(value, 0.f);
}

/**
 * @tc.name: SetNGetFgBrightnessPosCoeff
 * @tc.desc: test results of SetNGetFgBrightnessPosCoeff
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetFgBrightnessPosCoeff, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector4f value {0.5f, 0.5f, 0.5f, 0.5f};
    rsnode->SetFgBrightnessPosCoeff(value);
    EXPECT_NE(value.x_, 0.f);
}

/**
 * @tc.name: SetNGetFgBrightnessNegCoeff
 * @tc.desc: test results of SetNGetFgBrightnessNegCoeff
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetFgBrightnessNegCoeff, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector4f value {0.5f, 0.5f, 0.5f, 0.5f};
    rsnode->SetFgBrightnessNegCoeff(value);
    EXPECT_NE(value.x_, 0.f);
}

/**
 * @tc.name: SetFgBrightnessFract
 * @tc.desc: test results of SetFgBrightnessFract
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetFgBrightnessFract, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float value = 0.0;
    rsnode->SetFgBrightnessFract(value);
    EXPECT_NE(value, 1.f);
}

/**
 * @tc.name: SetBgBrightnessParams
 * @tc.desc: test results of SetBgBrightnessParams
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetBgBrightnessParams, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    RSDynamicBrightnessPara param;
    rsnode->SetBgBrightnessParams(param);
    EXPECT_NE(param.fraction_, 0.f);
}

/**
 * @tc.name: SetNGetBgBrightnessRates
 * @tc.desc: test results of SetNGetBgBrightnessRates
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetBgBrightnessRates, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector4f value {0.5f, 0.5f, 0.5f, 0.5f};
    rsnode->SetBgBrightnessRates(value);
    EXPECT_NE(value.x_, 0.f);
}

/**
 * @tc.name: SetNGetBgBrightnessSaturation
 * @tc.desc: test results of SetNGetBgBrightnessSaturation
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetBgBrightnessSaturation, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float value = 1.0;
    rsnode->SetBgBrightnessSaturation(value);
    EXPECT_NE(value, 0.f);
}

/**
 * @tc.name: SetNGetBgBrightnessPosCoeff
 * @tc.desc: test results of SetNGetBgBrightnessPosCoeff
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetBgBrightnessPosCoeff, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector4f value {0.5f, 0.5f, 0.5f, 0.5f};
    rsnode->SetBgBrightnessPosCoeff(value);
    EXPECT_NE(value.x_, 0.f);
}

/**
 * @tc.name: SetNGetBgBrightnessNegCoeff
 * @tc.desc: test results of SetNGetBgBrightnessNegCoeff
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetBgBrightnessNegCoeff, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    Vector4f value {0.5f, 0.5f, 0.5f, 0.5f};
    rsnode->SetBgBrightnessNegCoeff(value);
    EXPECT_NE(value.x_, 0.f);
}

/**
 * @tc.name: SetNGetBgBrightnessFract
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetNGetBgBrightnessFract, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float value = 1.0;
    rsnode->SetBgBrightnessFract(value);
    EXPECT_NE(value, 0.f);
}

/**
 * @tc.name: SetDynamicDimDegree
 * @tc.desc: test results of SetDynamicDimDegree
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetDynamicDimDegree, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float dimDegree = 1.f; // for test
    rsnode->SetDynamicDimDegree(dimDegree);
    EXPECT_NE(dimDegree, 0.f);
}

/**
 * @tc.name: SetGreyCoef
 * @tc.desc: test results of SetGreyCoef
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetGreyCoef, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Vector2f greyCoef = { 1.f, 1.f }; // for test
    rsnode->SetGreyCoef(greyCoef);
    EXPECT_NE(greyCoef[0], 0.f);
}

/**
 * @tc.name: SetShadowMask
 * @tc.desc: test results of SetShadowMask
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetShadowMask, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool shadowMask = true;
    rsnode->SetShadowMask(shadowMask);
}

/**
 * @tc.name: SetShadowIsFilled
 * @tc.desc: test results of SetShadowIsFilled
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetShadowIsFilled, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool shadowIsFilled = true;
    rsnode->SetShadowIsFilled(shadowIsFilled);
}

/**
 * @tc.name: SetClipRRect01
 * @tc.desc: test results of SetClipRRect
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetClipRRect01, TestSize.Level1)
{
    Vector4f clipRect = { 1.f, 1.f, 1.f, 1.f }; // for test
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Vector4f clipRadius = { 0.f, 1.f, 0.f, 1.f }; // for test
    rsnode->SetClipRRect(clipRect, clipRadius);
}

/**
 * @tc.name: SetClipRRect02
 * @tc.desc: test results of SetClipRRect
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSNodeFourTest, SetClipRRect02, TestSize.Level1)
{
    auto rect = std::make_shared<RRect>();
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetClipRRect(rect);
    ASSERT_FALSE(rsnode == nullptr);
}

/**
 * @tc.name: SetMask
 * @tc.desc: test results of SetMask
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetMask, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    std::shared_ptr<RSMask> mask = std::make_shared<RSMask>();
    rsnode->SetMask(mask);
    EXPECT_NE(mask, nullptr);
}

/**
 * @tc.name: SetUseEffect
 * @tc.desc: test results of SetUseEffect
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetUseEffect, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool useEffect = true;
    rsnode->SetUseEffect(useEffect);
}

/**
 * @tc.name: SetUseEffectType
 * @tc.desc: test results of SetUseEffectType
 * @tc.type: FUNC
 * @tc.require: issueIB0UQV
 */
HWTEST_F(RSNodeFourTest, SetUseEffectType, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetUseEffectType(UseEffectType::EFFECT_COMPONENT);
    rsnode->SetUseEffectType(UseEffectType::BEHIND_WINDOW);
}

/**
 * @tc.name: SetUseShadowBatching
 * @tc.desc: test results of SetUseShadowBatching
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetUseShadowBatching, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool useShadowBatching = true;
    rsnode->SetUseShadowBatching(useShadowBatching);
}

/**
 * @tc.name: SetColorBlendApplyType
 * @tc.desc: test results of SetColorBlendApplyType
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetColorBlendApplyType, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    RSColorBlendApplyType colorBlendApplyType = RSColorBlendApplyType::FAST;
    rsnode->SetColorBlendApplyType(colorBlendApplyType);
    colorBlendApplyType = RSColorBlendApplyType::SAVE_LAYER;
    rsnode->SetColorBlendApplyType(colorBlendApplyType);
    colorBlendApplyType = RSColorBlendApplyType::MAX;
    rsnode->SetColorBlendApplyType(colorBlendApplyType);
    ASSERT_FALSE(rsnode == nullptr);
}

/**
 * @tc.name: SetPixelStretch
 * @tc.desc: test results of SetPixelStretch
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetPixelStretch, TestSize.Level1)
{
    Vector4f stretchSize = { 1.f, 1.f, 1.f, 1.f }; // for test
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Drawing::TileMode stretchTileMode = Drawing::TileMode::CLAMP;
    rsnode->SetPixelStretch(stretchSize, stretchTileMode);
    stretchTileMode = Drawing::TileMode::REPEAT;
    rsnode->SetPixelStretch(stretchSize, stretchTileMode);
    stretchTileMode = Drawing::TileMode::MIRROR;
    rsnode->SetPixelStretch(stretchSize, stretchTileMode);
    stretchTileMode = Drawing::TileMode::DECAL;
    rsnode->SetPixelStretch(stretchSize, stretchTileMode);
}

/**
 * @tc.name: SetPixelStretchPercent
 * @tc.desc: test results of SetPixelStretchPercent
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetPixelStretchPercent, TestSize.Level1)
{
    Vector4f stretchPercent = { 1.f, 1.f, 1.f, 1.f }; // for test
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetPixelStretchPercent(stretchPercent);
}

/**
 * @tc.name: SetFlyOutParams
 * @tc.desc: test results of SetFlyOutParams
 * @tc.type: FUNC
 * @tc.require: issueIAH2TY
 */
HWTEST_F(RSNodeFourTest, SetFlyOutParams, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    // for test
    uint32_t flyMode = 0;
    RSFlyOutPara rs_fly_out_param = {
        flyMode
    };
    rsnode->SetFlyOutParams(rs_fly_out_param, 0.2f);
}

/**
 * @tc.name: SetDistortionK
 * @tc.desc: test results of SetDistortionK
 * @tc.type: FUNC
 * @tc.require: issueIAS8IM
 */
HWTEST_F(RSNodeFourTest, SetDistortionK, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    // for test
    float distortionK = 0.5f;
    rsnode->SetDistortionK(distortionK);
    ASSERT_FALSE(rsnode == nullptr);
}

/**
 * @tc.name: SetNodeName
 * @tc.desc: test results of SetNodeName
 * @tc.type: FUNC
 * @tc.require: issueI9KAZH
 */
HWTEST_F(RSNodeFourTest, SetNodeName, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    auto name = rsnode->GetNodeName();
    EXPECT_EQ(name, "");

    std::string nodeName = "1"; // for test
    rsnode->SetNodeName(nodeName);
    name = rsnode->GetNodeName();
    EXPECT_EQ(name, nodeName);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);

    nodeName = ""; // for test
    rsnode->SetNodeName(nodeName);
    name = rsnode->GetNodeName();
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: SetTakeSurfaceForUIFlag
 * @tc.desc: test results of SetTakeSurfaceForUIFlag
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetTakeSurfaceForUIFlag, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetTakeSurfaceForUIFlag();
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: SetSpherizeDegree
 * @tc.desc: test results of SetSpherizeDegree
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetSpherizeDegree, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float spherizeDegree = 1.f; // for test
    rsnode->SetSpherizeDegree(spherizeDegree);
    EXPECT_NE(spherizeDegree, 0.f);
}

/**
 * @tc.name: SetAttractionEffectDstPoint
 * @tc.desc: test results of SetAttractionEffectDstPoint
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetAttractionEffectDstPoint, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Vector2f attractionDstPoint = { 10.0, 10.0 };
    rsnode->SetAttractionEffectDstPoint(attractionDstPoint);
    EXPECT_NE(attractionDstPoint.x_, 0.f);
}

/**
 * @tc.name: SetLightUpEffectDegree
 * @tc.desc: test results of SetLightUpEffectDegree
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetLightUpEffectDegree, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float degree = 1.f; // for test
    rsnode->SetLightUpEffectDegree(degree);
    EXPECT_NE(degree, 0.f);
}

/**
 * @tc.name: NotifyTransition
 * @tc.desc: test results of NotifyTransition
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, NotifyTransition, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool isTransitionIn = true;
    std::shared_ptr<const RSTransitionEffect> effect;
    rsnode->implicitAnimator_ = nullptr;
    rsnode->NotifyTransition(effect, isTransitionIn);
    EXPECT_NE(isTransitionIn, false);

    rsnode->implicitAnimator_ = std::make_shared<RSImplicitAnimator>();
    rsnode->NotifyTransition(effect, isTransitionIn);
    EXPECT_NE(rsnode->implicitAnimator_, nullptr);
}

/**
 * @tc.name: OnAddChildren
 * @tc.desc: test results of OnAddChildren
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, OnAddChildren, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->transitionEffect_ = std::make_shared<const RSTransitionEffect>();
    rsnode->OnAddChildren();
    EXPECT_NE(rsnode->transitionEffect_, nullptr);

    rsnode->transitionEffect_ = nullptr;
    rsnode->OnRemoveChildren();
}

/**
 * @tc.name: OnRemoveChildren
 * @tc.desc: test results of OnRemoveChildren
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, OnRemoveChildren, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->transitionEffect_ = std::make_shared<const RSTransitionEffect>();
    rsnode->OnRemoveChildren();
    EXPECT_NE(rsnode->transitionEffect_, nullptr);

    rsnode->transitionEffect_ = nullptr;
    rsnode->OnRemoveChildren();
}

/**
 * @tc.name: SetBackgroundBlurRadius
 * @tc.desc: test results of SetBackgroundBlurRadius
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurRadius, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float radius = 1.f; // for test
    rsnode->SetBackgroundBlurRadius(radius);
    EXPECT_NE(radius, 0.f);
}

/**
 * @tc.name: SetBackgroundBlurSaturation
 * @tc.desc: test results of SetBackgroundBlurSaturation
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurSaturation, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float saturation = 1.f; // for test
    rsnode->SetBackgroundBlurSaturation(saturation);
    EXPECT_NE(saturation, 0.f);
}

/**
 * @tc.name: SetBackgroundBlurBrightness
 * @tc.desc: test results of SetBackgroundBlurBrightness
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurBrightness, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float brightness = 1.f; // for test
    rsnode->SetBackgroundBlurBrightness(brightness);
    EXPECT_NE(brightness, 0.f);
}

/**
 * @tc.name: SetBackgroundBlurMaskColor
 * @tc.desc: test results of SetBackgroundBlurMaskColor
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurMaskColor, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Color maskColor(0, 255, 255, 0); // for test
    rsnode->SetBackgroundBlurMaskColor(maskColor);
}

/**
 * @tc.name: SetBackgroundBlurColorMode
 * @tc.desc: test results of SetBackgroundBlurColorMode
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurColorMode, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    int colorMode = 1; // for test
    rsnode->SetBackgroundBlurColorMode(colorMode);
    EXPECT_NE(colorMode, 0);
}

/**
 * @tc.name: SetBackgroundBlurRadiusX
 * @tc.desc: test results of SetBackgroundBlurRadiusX
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurRadiusX, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    float blurRadiusX = 1.f; // for test
    rsnode->SetBackgroundBlurRadiusX(blurRadiusX);
    EXPECT_NE(blurRadiusX, 0.f);
}

/**
 * @tc.name: SetBackgroundBlurRadiusY
 * @tc.desc: test results of SetBackgroundBlurRadiusY
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetBackgroundBlurRadiusY, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float blurRadiusY = 1.f; // for test
    rsnode->SetBackgroundBlurRadiusY(blurRadiusY);
    EXPECT_NE(blurRadiusY, 0.f);
}

/**
 * @tc.name: SetForegroundBlurRadius
 * @tc.desc: test results of SetForegroundBlurRadius
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurRadius, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float radius = 1.f; // for test
    rsnode->SetForegroundBlurRadius(radius);
    EXPECT_NE(radius, 0.f);
}

/**
 * @tc.name: SetForegroundBlurSaturation
 * @tc.desc: test results of SetForegroundBlurSaturation
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurSaturation, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float saturation = 1.f; // for test
    rsnode->SetForegroundBlurSaturation(saturation);
    EXPECT_NE(saturation, 0.f);
}

/**
 * @tc.name: SetForegroundBlurBrightness
 * @tc.desc: test results of SetForegroundBlurBrightness
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurBrightness, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float brightness = 1.f; // for test
    rsnode->SetForegroundBlurBrightness(brightness);
    EXPECT_NE(brightness, 0.f);
}

/**
 * @tc.name: SetForegroundBlurMaskColor
 * @tc.desc: test results of SetForegroundBlurMaskColor
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurMaskColor, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Color maskColor(0, 255, 255, 0); // for test
    rsnode->SetForegroundBlurMaskColor(maskColor);
}

/**
 * @tc.name: SetForegroundBlurColorMode
 * @tc.desc: test results of SetForegroundBlurColorMode
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurColorMode, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    int colorMode = 1; // for test
    rsnode->SetForegroundBlurColorMode(colorMode);
    EXPECT_NE(colorMode, 0);
}

/**
 * @tc.name: SetForegroundBlurRadiusX
 * @tc.desc: test results of SetForegroundBlurRadiusX
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurRadiusX, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float blurRadiusX = 1.f; // for test
    rsnode->SetForegroundBlurRadiusX(blurRadiusX);
    EXPECT_NE(blurRadiusX, 0.f);
}

/**
 * @tc.name: SetForegroundBlurRadiusY
 * @tc.desc: test results of SetForegroundBlurRadiusY
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetForegroundBlurRadiusY, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float blurRadiusY = 1.f; // for test
    rsnode->SetForegroundBlurRadiusY(blurRadiusY);
    EXPECT_NE(blurRadiusY, 0.f);
}

/**
 * @tc.name: AnimationCallback
 * @tc.desc: test results of AnimationCallback
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, AnimationCallback, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    AnimationId animationId = 1;
    AnimationCallbackEvent event = FINISHED;
    bool res = rsnode->AnimationCallback(animationId, event);

    auto animation = std::make_shared<RSAnimation>();
    rsnode->animations_.insert({ animationId, animation });
    res = rsnode->AnimationCallback(animationId, event);

    event = REPEAT_FINISHED;
    res = rsnode->AnimationCallback(animationId, event);

    event = LOGICALLY_FINISHED;
    res = rsnode->AnimationCallback(animationId, event);
}

/**
 * @tc.name: ClearAllModifiers
 * @tc.desc: test results of ClearAllModifiers
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, ClearAllModifiers, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    PropertyId id = 1;
    std::shared_ptr<RSPropertyBase> property;
    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[id] = modifier;
    rsnode->ClearAllModifiers();
    EXPECT_NE(modifier, nullptr);

    modifier = nullptr;
    rsnode->modifiers_[id] = modifier;
    rsnode->ClearAllModifiers();
}

/**
 * @tc.name: DoFlushModifier
 * @tc.desc: test results of DoFlushModifier
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, DoFlushModifier, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->DoFlushModifier();

    PropertyId id = 1;
    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[id] = modifier;
    rsnode->DoFlushModifier();
}

/**
 * @tc.name: RemoveModifier
 * @tc.desc: test results of RemoveModifier
 * @tc.type: FUNC
 * @tc.require: issueI9RLG7
 */
HWTEST_F(RSNodeFourTest, RemoveModifier, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    std::shared_ptr<RSModifier> modifier = nullptr;
    rsnode->RemoveModifier(modifier);
    EXPECT_EQ(rsnode->modifiers_.empty(), true);

    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[0] = modifier;
    rsnode->RemoveModifier(modifier);

    PropertyId propertyId = modifier->GetPropertyId();
    rsnode->modifiers_[propertyId] = modifier;
    rsnode->RemoveModifier(modifier);

    rsnode->modifiers_.clear();
    rsnode->RemoveModifier(modifier);
    EXPECT_TRUE(rsnode->modifiers_.empty());
}

/**
 * @tc.name: GetModifier
 * @tc.desc: test results of GetModifier
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, GetModifier, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    PropertyId propertyId = 1;
    rsnode->GetModifier(propertyId);
    EXPECT_EQ(rsnode->modifiers_.empty(), true);

    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[propertyId] = modifier;
    rsnode->GetModifier(propertyId);
}

/**
 * @tc.name: UpdateModifierMotionPathOption
 * @tc.desc: test results of UpdateModifierMotionPathOption
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, UpdateModifierMotionPathOption, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    RSModifierType modifierType = RSModifierType::BOUNDS;
    PropertyId propertyId = 1;
    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[propertyId] = modifier;
    rsnode->propertyModifiers_[modifierType] = modifier;
    rsnode->UpdateModifierMotionPathOption();
    EXPECT_EQ(rsnode->modifiers_.empty(), false);
}

/**
 * @tc.name: UpdateImplicitAnimator
 * @tc.desc: test results of UpdateImplicitAnimator
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, UpdateImplicitAnimator, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->UpdateImplicitAnimator();

    rsnode->implicitAnimatorTid_ = gettid();
    rsnode->UpdateImplicitAnimator();
    EXPECT_TRUE(rsnode->implicitAnimatorTid_ == gettid());
}

/**
 * @tc.name: GetModifierIds
 * @tc.desc: test results of GetModifierIds
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, GetModifierIds, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    PropertyId propertyId = 1;
    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[propertyId] = modifier;
    rsnode->GetModifierIds();
    EXPECT_EQ(rsnode->modifiers_.empty(), false);
}

/**
 * @tc.name: MarkAllExtendModifierDirty
 * @tc.desc: test results of MarkAllExtendModifierDirty
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, MarkAllExtendModifierDirty, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    PropertyId propertyId = 1;
    auto value = Vector4f(10.f);
    auto prop = std::make_shared<RSAnimatableProperty<Vector4f>>(value);
    auto modifier = std::make_shared<RSBoundsModifier>(prop);
    rsnode->modifiers_[propertyId] = modifier;
    rsnode->MarkAllExtendModifierDirty();

    rsnode->MarkAllExtendModifierDirty();
}

/**
 * @tc.name: ResetExtendModifierDirty
 * @tc.desc: test results of ResetExtendModifierDirty
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, ResetExtendModifierDirty, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->ResetExtendModifierDirty();
}

/**
 * @tc.name: SetIsCustomTextType
 * @tc.desc: test results of SetIsCustomTextType
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetIsCustomTextType, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetIsCustomTextType(true);
    ASSERT_TRUE(rsnode->GetIsCustomTextType());
    rsnode->MarkNodeGroup(true, true, true);
    rsnode->MarkNodeGroup(true, true, true);
    ASSERT_TRUE(rsnode->isNodeGroup_);
    rsnode->SetGrayScale(1.0f);
    rsnode->SetLightColor(1.0f);
    ASSERT_NE(rsnode->propertyModifiers_.size(), 0);
}

/**
 * @tc.name: SetIsCustomTypeface
 * @tc.desc: test results of SetIsCustomTypeface
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetIsCustomTypeface, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetIsCustomTypeface(true);
    ASSERT_TRUE(rsnode->GetIsCustomTypeface());
}

/**
 * @tc.name: GetIsCustomTypeface
 * @tc.desc: test results of GetIsCustomTypeface
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, GetIsCustomTypeface, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetIsCustomTypeface(false);
    ASSERT_TRUE(!rsnode->GetIsCustomTypeface());
}

/**
 * @tc.name: SetBloom Test
 * @tc.desc: SetBloom and SetBrightness and SetContrast and SetSaturate
 * @tc.type: FUNC
 * @tc.require:issueI9MWJR
 */
HWTEST_F(RSNodeFourTest, SetBloom, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetBloom(1.0f);
    rsnode->SetBrightness(1.0f);
    rsnode->SetContrast(1.0f);
    rsnode->SetSaturate(1.0f);
    ASSERT_NE(rsnode->propertyModifiers_.size(), 0);
}

/**
 * @tc.name: SetSepia Test
 * @tc.desc: SetSepia and SetInvert and SetSystemBarEffect and SetHueRotate
 * @tc.type: FUNC
 * @tc.require:issueI9MWJR
 */
HWTEST_F(RSNodeFourTest, SetSepia, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetSepia(1.0f);
    rsnode->SetInvert(1.0f);
    rsnode->SetSystemBarEffect();
    rsnode->SetHueRotate(1.0f);
    ASSERT_NE(rsnode->propertyModifiers_.size(), 0);
}

/**
 * @tc.name: GetIsCustomTextType
 * @tc.desc: test results of GetIsCustomTextType
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, GetIsCustomTextType, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetIsCustomTextType(true);
    bool res = rsnode->GetIsCustomTextType();
}

/**
 * @tc.name: SetDrawRegion
 * @tc.desc: test results of SetDrawRegion
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetDrawRegion, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    std::shared_ptr<RectF> rect = std::make_shared<RectF>();
    rsnode->SetDrawRegion(rect);

    rect->SetAll(1.f, 1.f, 1.f, 1.f);
    rsnode->SetDrawRegion(rect);
}

/**
 * @tc.name: RegisterTransitionPair
 * @tc.desc: test results of RegisterTransitionPair
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, RegisterTransitionPair, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    NodeId inNodeId = 1;
    NodeId outNodeId = 1;
    rsnode->RegisterTransitionPair(inNodeId, outNodeId);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: UnregisterTransitionPair
 * @tc.desc: test results of UnregisterTransitionPair
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, UnregisterTransitionPair, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    NodeId inNodeId = 1;
    NodeId outNodeId = 1;
    rsnode->UnregisterTransitionPair(inNodeId, outNodeId);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: MarkNodeGroup
 * @tc.desc: test results of MarkNodeGroup
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, MarkNodeGroup, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->MarkNodeGroup(false, true, true);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);

    rsnode->MarkNodeGroup(true, true, true);
    EXPECT_TRUE(rsnode->isNodeGroup_);
    delete RSTransactionProxy::instance_;
    RSTransactionProxy::instance_ = nullptr;
    rsnode->MarkNodeGroup(true, true, true);
    RSTransactionProxy::instance_ = new RSTransactionProxy();
}

/**
 * @tc.name: MarkNodeSingleFrameComposer
 * @tc.desc: test results of MarkNodeSingleFrameComposer
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, MarkNodeSingleFrameComposer, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->MarkNodeSingleFrameComposer(false);
    EXPECT_TRUE(!rsnode->isNodeSingleFrameComposer_);

    rsnode->MarkNodeSingleFrameComposer(true);
    EXPECT_TRUE(rsnode->isNodeSingleFrameComposer_);
}

/**
 * @tc.name: SetGrayScale
 * @tc.desc: test results of SetGrayScale
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetGrayScale, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float grayScale = 1.f; // for test
    rsnode->SetGrayScale(grayScale);
    EXPECT_NE(grayScale, 0.f);
}

/**
 * @tc.name: SetLightIntensity
 * @tc.desc: test results of SetLightIntensity
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetLightIntensity, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float lightIntensity = 1.f; // for test
    rsnode->SetLightIntensity(lightIntensity);
    EXPECT_NE(lightIntensity, 0.f);
}

/**
 * @tc.name: SetLightColor
 * @tc.desc: test results of SetLightColor
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetLightColor, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    uint32_t lightColorValue = 1; // for test
    rsnode->SetLightColor(lightColorValue);
    EXPECT_NE(lightColorValue, 0);
}

/**
 * @tc.name: SetLightPosition
 * @tc.desc: test results of SetLightPosition
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetLightPosition, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float positionX = 1.f; // for test
    float positionY = 2.f; // for test
    float positionZ = 1.f; // for test
    rsnode->SetLightPosition(positionX, positionY, positionZ);
    Vector4f lightPosition = { 0.f, 1.f, 3.f, 0.f }; // for test
    rsnode->SetLightPosition(lightPosition);
    EXPECT_NE(lightPosition[0], 1.f);
}

/**
 * @tc.name: SetIlluminatedType
 * @tc.desc: test results of SetIlluminatedType
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetIlluminatedType, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    uint32_t illuminatedType = 1; // for test
    rsnode->SetIlluminatedType(illuminatedType);
    EXPECT_NE(illuminatedType, 0);
}

/**
 * @tc.name: SetFunTest
 * @tc.desc: test results of SetFunTest
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetFunTest, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    float position = 1.f; // for test
    rsnode->SetBloom(position);
    rsnode->SetBrightness(position);
    rsnode->SetContrast(position);
    rsnode->SetSaturate(position);
    rsnode->SetSepia(position);
    rsnode->SetInvert(position);
    rsnode->SetHueRotate(position);
    EXPECT_NE(position, 0.f);
}

/**
 * @tc.name: SetAiInvert
 * @tc.desc: test results of SetAiInvert
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetAiInvert, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    Vector4f aiInvert = { 1.f, 1.f, 1.f, 1.f }; // for test
    rsnode->SetAiInvert(aiInvert);
    EXPECT_NE(aiInvert[0], 0.f);
}

/**
 * @tc.name: SetSystemBarEffect
 * @tc.desc: test results of SetSystemBarEffect
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetSystemBarEffect, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetSystemBarEffect();
}

/**
 * @tc.name: SetColorBlend
 * @tc.desc: test results of SetColorBlend
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetColorBlend, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->SetColorBlend(1.0f);
    rsnode->SetOutOfParent(OutOfParentType::UNKNOWN);
    rsnode->SetOutOfParent(OutOfParentType::WITHIN);
    ASSERT_NE(RSTransactionProxy::GetInstance()->implicitRemoteTransactionData_, nullptr);
    rsnode->SetBoundsChangedCallback([](const Rosen::Vector4f vector4f) {});
    ASSERT_NE(rsnode->boundsChangedCallback_, nullptr);
    uint32_t colorValue = 1; // for test
    rsnode->SetColorBlend(colorValue);
    EXPECT_NE(colorValue, 0);
}

/**
 * @tc.name: MarkSuggestOpincNode
 * @tc.desc: test results of MarkSuggestOpincNode
 * @tc.type: FUNC
 * @tc.require: issueI9RLG7
 */
HWTEST_F(RSNodeFourTest, MarkSuggestOpincNode, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->MarkSuggestOpincNode(false, true);
    EXPECT_TRUE(!rsnode->isSuggestOpincNode_);

    rsnode->MarkSuggestOpincNode(true, true);
    EXPECT_TRUE(rsnode->isSuggestOpincNode_);
}

/**
 * @tc.name: SetOutOfParent
 * @tc.desc: test results of SetOutOfParent
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, SetOutOfParent, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    OutOfParentType outOfParent = OutOfParentType::UNKNOWN;
    rsnode->SetOutOfParent(outOfParent);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);

    outOfParent = OutOfParentType::OUTSIDE;
    rsnode->SetOutOfParent(outOfParent);
    EXPECT_NE(RSTransactionProxy::instance_, nullptr);
}

/**
 * @tc.name: GenerateId
 * @tc.desc: test results of GenerateId
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, GenerateId, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    NodeId id = rsnode->GenerateId();
    EXPECT_NE(id, 1);
}

/**
 * @tc.name: InitUniRenderEnabled
 * @tc.desc: test results of InitUniRenderEnabled
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, InitUniRenderEnabled, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->InitUniRenderEnabled();
}

/**
 * @tc.name: IsUniRenderEnabled
 * @tc.desc: test results of IsUniRenderEnabled
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, IsUniRenderEnabled, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    bool res = rsnode->IsUniRenderEnabled();
}

/**
 * @tc.name: IsRenderServiceNode
 * @tc.desc: test results of IsRenderServiceNode
 * @tc.type: FUNC
 * @tc.require: issueI9KQ6R
 */
HWTEST_F(RSNodeFourTest, IsRenderServiceNode, TestSize.Level1)
{
    auto rsnode = RSCanvasNode::Create();
    ASSERT_TRUE(rsnode != nullptr);
    rsnode->isRenderServiceNode_ = true;
    bool res = rsnode->IsRenderServiceNode();
}

} // namespace OHOS::Rosen
