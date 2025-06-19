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

#include "gtest/gtest.h"

#include "ge_ripple_shader_mask.h"
#include "platform/common/rs_log.h"
#include "render/rs_shader_mask.h"
#include "render/rs_render_pixel_map_mask.h"
#include "render/rs_render_ripple_mask.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSShaderMaskTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSShaderMaskTest::SetUpTestCase() {}
void RSShaderMaskTest::TearDownTestCase() {}
void RSShaderMaskTest::SetUp() {}
void RSShaderMaskTest::TearDown() {}

/**
* @tc.name: CalHashTest001
* @tc.desc: Verify function CalHash
* @tc.type: FUNC
*/
HWTEST_F(RSShaderMaskTest, CalHashTest001, TestSize.Level1)
{
    auto rsRenderMaskPara = std::make_shared<RSRenderMaskPara>(RSUIFilterType::RIPPLE_MASK);
    auto rsShaderMask = std::make_shared<RSShaderMask>(rsRenderMaskPara);
    rsShaderMask->CalHash();
    EXPECT_EQ(rsShaderMask->hash_, 0);
}

/**
* @tc.name: PixelMapMaskTest001
* @tc.desc: Verify pixel map mask
* @tc.type: FUNC
*/
HWTEST_F(RSShaderMaskTest, PixelMapMaskTest001, TestSize.Level1)
{
    auto rsRenderPixelMapMaskPara = std::make_shared<RSRenderPixelMapMaskPara>(0);
    auto rsShaderMask = std::make_shared<RSShaderMask>(rsRenderPixelMapMaskPara);
    EXPECT_EQ(rsShaderMask->hash_, 0);
    EXPECT_EQ(rsShaderMask->GenerateGEShaderMask(), nullptr);
    ASSERT_NE(rsShaderMask->renderMask_, nullptr);
    rsRenderPixelMapMaskPara = std::static_pointer_cast<RSRenderPixelMapMaskPara>(rsShaderMask->renderMask_);

    // pixel map
    auto renderProperty = RSRenderPixelMapMaskPara::CreateRenderProperty(RSUIFilterType::PIXEL_MAP_MASK_PIXEL_MAP);
    ASSERT_NE(renderProperty, nullptr);
    rsRenderPixelMapMaskPara->properties_[RSUIFilterType::PIXEL_MAP_MASK_PIXEL_MAP] = renderProperty;
    rsRenderPixelMapMaskPara->cacheImage_ = std::make_shared<Drawing::Image>();
    rsShaderMask->CalHash();
    EXPECT_EQ(rsShaderMask->hash_, 0);
    EXPECT_EQ(rsShaderMask->GenerateGEShaderMask(), nullptr);

    // src
    renderProperty = RSRenderPixelMapMaskPara::CreateRenderProperty(RSUIFilterType::PIXEL_MAP_MASK_SRC);
    ASSERT_NE(renderProperty, nullptr);
    auto prop = std::static_pointer_cast<RSRenderAnimatableProperty<Vector4f>>(renderProperty);
    prop->Set(Vector4f(0.5, 0.1, 0.3, 0.5));
    rsRenderPixelMapMaskPara->properties_[RSUIFilterType::PIXEL_MAP_MASK_SRC] = renderProperty;
    rsShaderMask->CalHash();
    EXPECT_EQ(rsShaderMask->hash_, 0);
    EXPECT_EQ(rsShaderMask->GenerateGEShaderMask(), nullptr);

    // dst
    renderProperty = RSRenderPixelMapMaskPara::CreateRenderProperty(RSUIFilterType::PIXEL_MAP_MASK_DST);
    ASSERT_NE(renderProperty, nullptr);
    rsRenderPixelMapMaskPara->properties_[RSUIFilterType::PIXEL_MAP_MASK_DST] = renderProperty;
    rsShaderMask->CalHash();
    EXPECT_EQ(rsShaderMask->hash_, 0);
    EXPECT_EQ(rsShaderMask->GenerateGEShaderMask(), nullptr);

    // fill color
    renderProperty = RSRenderPixelMapMaskPara::CreateRenderProperty(RSUIFilterType::PIXEL_MAP_MASK_FILL_COLOR);
    ASSERT_NE(renderProperty, nullptr);
    prop = std::static_pointer_cast<RSRenderAnimatableProperty<Vector4f>>(renderProperty);
    prop->Set(Vector4f(0.1, 0.3, 0.7, 0.5));
    rsRenderPixelMapMaskPara->properties_[RSUIFilterType::PIXEL_MAP_MASK_FILL_COLOR] = renderProperty;

    rsShaderMask->CalHash();
    EXPECT_NE(rsShaderMask->hash_, 0);
    EXPECT_NE(rsShaderMask->GenerateGEShaderMask(), nullptr);
}

/**
* @tc.name: RadialGradient001
* @tc.desc: Verify radial gradient mask
* @tc.type: FUNC
*/
HWTEST_F(RSShaderMaskTest, RadialGradientMaskTest001, TestSize.Level1)
{
    auto rsRenderRadialGradientMaskPara = std::make_shared<RSRenderRadialGradientMaskPara>(0);
    auto rsShaderMask = std::make_shared<RSShaderMask>(rsRenderRadialGradientMaskPara);
    EXPECT_EQ(rsShaderMask->hash_, 0);
    EXPECT_EQ(rsShaderMask->GenerateGEShaderMask(), nullptr);
    ASSERT_NE(rsShaderMask->renderMask_, nullptr);
    rsRenderRadialGradientMaskPara = std::static_pointer_cast<RSRenderRadialGradientMaskPara>(rsShaderMask->renderMask_);

    // center
    auto centerProperty = RSRenderRadialGradientMaskPara::CreateRenderProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER);
    ASSERT_NE(centerProperty, nullptr);
    auto centerProp = std::static_pointer_cast<RSRenderAnimatableProperty<Vector2f>>(centerProperty);
    centerProp->Set(Vector2f(150.0f, 150.0f));
    rsRenderRadialGradientMaskPara->properties_[RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER] = centerProperty;


    // radiusX
    auto radiusXProperty = RSRenderRadialGradientMaskPara::CreateRenderProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSX);
    ASSERT_NE(radiusXProperty, nullptr);
    auto radiusXProp = std::static_pointer_cast<RSRenderAnimatableProperty<float>>(radiusXProperty);
    radiusXProp->Set(100.0f);
    rsRenderRadialGradientMaskPara->properties_[RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSX] = radiusXProperty;
    

    // radiusY
    auto radiusYProperty = RSRenderRadialGradientMaskPara::CreateRenderProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSY);
    ASSERT_NE(radiusYProperty, nullptr);
    auto radiusYProp = std::static_pointer_cast<RSRenderAnimatableProperty<float>>(radiusYProperty);
    radiusYProp->Set(50.0f);
    rsRenderRadialGradientMaskPara->properties_[RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSY] = radiusYProperty;

    // colors
    auto colorsProperty = RSRenderRadialGradientMaskPara::CreateRenderProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_COLORS);
    ASSERT_NE(colorsProperty, nullptr);
    auto colorsProp = std::static_pointer_cast<RSRenderAnimatableProperty<Vector2f>>(colorsProperty);
    std::vector<float> colors = {0.0f, 1.0f};
    colorsProp->Set(colors);
    rsRenderRadialGradientMaskPara->properties_[RSUIFilterType::RADIAL_GRADIENT_MASK_COLORS] = colorsProperty;
    
    // positions
    auto positionsProperty = RSRenderRadialGradientMaskPara::CreateRenderProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_POSITIONS);
    ASSERT_NE(positionsProperty, nullptr);
    auto positionsProp = std::static_pointer_cast<RSRenderAnimatableProperty<Vector2f>>(positionsProperty);
    std::vector<float> positions = {0.0f, 1.0f};
    positionsProp->Set(positions);
    rsRenderRadialGradientMaskPara->properties_[RSUIFilterType::RADIAL_GRADIENT_MASK_POSITIONS] = positionsProperty;

    rsShaderMask->CalHash();
    EXPECT_NE(rsShaderMask->hash_, 0);
    auto geShaderMask = rsShaderMask->GenerateGEShaderMask();
    EXPECT_NE(geShaderMask, nullptr);

    auto geradialGradientShaderMask = std::dynamic_pointer_cast<Drawing::GERadialGradientShaderMask>(geShaderMask);
    ASSERT_NE(geradialGradientShaderMask, nullptr);
    EXPECT_EQ(geradialGradientShaderMask->GetCenter().x, 150.0f);
    EXPECT_EQ(geradialGradientShaderMask->GetCenter().y, 150.0f);
    EXPECT_EQ(geradialGradientShaderMask->GetRadiusX(), 100.0f);
    EXPECT_EQ(geradialGradientShaderMask->GetRadiusY(), 50.0f);
    EXPECT_EQ(geradialGradientShaderMask->GetColors(), colors);
    EXPECT_EQ(geradialGradientShaderMask->GetPositions(), positions);
}


/**
* @tc.name: RSShaderMaskInputNullTest
* @tc.desc: Verify RSShaderMask construct with nullptr
* @tc.type: FUNC
*/
HWTEST_F(RSShaderMaskTest, RSShaderMaskInputNullTest, TestSize.Level1)
{
    auto rsShaderMask = std::make_shared<RSShaderMask>(nullptr);
    EXPECT_EQ(rsShaderMask->renderMask_, nullptr);
    EXPECT_EQ(rsShaderMask->GenerateGEShaderMask(), nullptr);
    EXPECT_EQ(rsShaderMask->Hash(), 0);
}
} // namespace OHOS::Rosen