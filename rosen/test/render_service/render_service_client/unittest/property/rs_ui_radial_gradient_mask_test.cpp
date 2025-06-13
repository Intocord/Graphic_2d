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
#include "render/rs_render_radial_gradient_mask.h"
#include "ui_effect/property/include/rs_ui_radial_gradient_mask.h"
#include "ui_effect/mask/include/radial_gradient_mask_para.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSUIRadialGradientMaskTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSUIRadialGradientMaskTest::SetUpTestCase() {}
void RSUIRadialGradientMaskTest::TearDownTestCase() {}
void RSUIRadialGradientMaskTest::SetUp() {}
void RSUIRadialGradientMaskTest::TearDown() {}

/**
 * @tc.name: Equal001
 * @tc.desc: Test the Equals function with valid radial gradient mask parameters.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, Equal001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara1 = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsUIRadialGradientMaskPara2 = std::make_shared<RSUIRadialGradientMaskPara>();

    auto rsUIFilterParaBase = static_cast<std::shared_ptr<RSUIFilterParaBase>>(rsUIRadialGradientMaskPara2);
    EXPECT_TRUE(rsUIRadialGradientMaskPara1->Equals(rsUIFilterParaBase));
}

/**
 * @tc.name: Equal002
 * @tc.desc: Test the Equals function with invalid type.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, Equal002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara1 = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsUIFilterParaBase = std::make_shared<RSUIFilterParaBase>();

    EXPECT_FALSE(rsUIRadialGradientMaskPara1->Equals(rsUIFilterParaBase));
}

/**
 * @tc.name: SetProperty001
 * @tc.desc: Test the SetProperty function with valid radial gradient mask parameters.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetProperty001, TestSize.Level1)
{
    auto radialGradientMaskPara = std::make_shared<RadialGradientMaskPara>();
    Vector2f center = Vector2f(0.0f, 0.0f); // 0.0f is the coordinate origin
    radialGradientMaskPara->SetCenter(center);
    float radiusX = 1.0f;
    float radiusY = 1.0f;
    radialGradientMaskPara->SetRadius(radiusX, radiusY);
    std::vector<float> colors = {1.0f, 0.0f, 0.0f, 1.0f};
    std::vector<float> positions = {0.0f, 1.0f};
    radialGradientMaskPara->SetValues(colors, positions);

    auto maskPara = std::static_pointer_cast<MaskPara>(radialGradientMaskPara);

    auto rsUIRadialGradientMaskPara1 = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsUIRadialGradientMaskPara2 = std::make_shared<RSUIRadialGradientMaskPara>();

    rsUIRadialGradientMaskPara2->SetPara(maskPara);

    auto rsUIFilterParaBase = static_cast<std::shared_ptr<RSUIFilterParaBase>>(rsUIRadialGradientMaskPara2);
    rsUIRadialGradientMaskPara1->SetProperty(rsUIFilterParaBase);

    auto iter = rsUIRadialGradientMaskPara1->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara1->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetProperty002
 * @tc.desc: Test the SetProperty function with invalid type.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetProperty002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara1 = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsUIFilterParaBase = std::make_shared<RSUIFilterParaBase>();

    rsUIRadialGradientMaskPara1->SetProperty(rsUIFilterParaBase);
    EXPECT_TRUE(rsUIRadialGradientMaskPara1->properties_.empty());
}

/**
 * @tc.name: SetPara001
 * @tc.desc: Test the SetPara function with valid radial gradient mask parameters.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetPara001, TestSize.Level1)
{
    auto radialGradientMaskPara = std::make_shared<RadialGradientMaskPara>();
    Vector2f center = Vector2f(0.0f, 0.0f);
    radialGradientMaskPara->SetCenter(center);
    float radiusX = 1.0f;
    float radiusY = 1.0f;
    radialGradientMaskPara->SetRadius(radiusX, radiusY);
    std::vector<float> colors = {1.0f, 0.0f, 0.0f, 1.0f};
    std::vector<float> positions = {0.0f, 1.0f};
    radialGradientMaskPara->SetValues(colors, positions);

    auto maskPara = std::static_pointer_cast<MaskPara>(radialGradientMaskPara);

    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();

    rsUIRadialGradientMaskPara->SetPara(maskPara);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetPara002
 * @tc.desc: Test the SetPara function with invalid type.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetPara002, TestSize.Level1)
{
    auto maskPara = std::make_shared<MaskPara>();
    maskPara->SetMaskParaType(MaskPara::Type::RIPPLE_MASK);

    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    rsUIRadialGradientMaskPara->SetPara(maskPara);

    EXPECT_TRUE(rsUIRadialGradientMaskPara->properties_.empty());
}

/**
 * @tc.name: SetRadius001
 * @tc.desc: Test the SetRadius function with valid radius values.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetRadius001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radiusX = 1.0f;
    float radiusY = 1.0f;
    rsUIRadialGradientMaskPara->SetRadius(radiusX, radiusY);

    auto iterX = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSX);
    ASSERT_NE(iterX, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyX = std::static_pointer_cast<RSAnimatableProperty<float>>(iterX->second);
    ASSERT_NE(propertyX, nullptr);
    EXPECT_EQ(propertyX->Get(), radiusX);

    auto iterY = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSY);
    ASSERT_NE(iterY, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyY = std::static_pointer_cast<RSAnimatableProperty<float>>(iterY->second);
    ASSERT_NE(propertyY, nullptr);
    EXPECT_EQ(propertyY->Get(), radiusY);
}

/**
 * @tc.name: SetRadius002
 * @tc.desc: Test the SetRadius function with zero radius values.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetRadius002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radiusX = 0.0f;
    float radiusY = 0.0f;
    rsUIRadialGradientMaskPara->SetRadius(radiusX, radiusY);

    auto iterX = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSX);
    ASSERT_NE(iterX, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyX = std::static_pointer_cast<RSAnimatableProperty<float>>(iterX->second);
    ASSERT_NE(propertyX, nullptr);
    EXPECT_EQ(propertyX->Get(), radiusX);

    auto iterY = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_RADIUSY);
    ASSERT_NE(iterY, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyY = std::static_pointer_cast<RSAnimatableProperty<float>>(iterY->second);
    ASSERT_NE(propertyY, nullptr);
    EXPECT_EQ(propertyY->Get(), radiusY);
}

/**
 * @tc.name: SetCenter001
 * @tc.desc: Test the SetCenter function with valid center coordinates.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetCenter001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    Vector2f center = Vector2f(0.0f, 0.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetCenter002
 * @tc.desc: Test the SetCenter function with negative center coordinates.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetCenter002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    Vector2f center = Vector2f(-1.0f, -1.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetValues001
 * @tc.desc: Test the SetValues function with valid colors and positions.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetValues001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    std::vector<float> colors = {1.0f, 0.0f, 0.0f, 1.0f};
    std::vector<float> positions = {0.0f, 1.0f};
    rsUIRadialGradientMaskPara->SetValues(colors, positions);

    auto iterColors = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_COLORS);
    ASSERT_NE(iterColors, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyColors = std::static_pointer_cast<RSAnimatableProperty<std::vector<float>>>(iterColors->second);
    ASSERT_NE(propertyColors, nullptr);
    EXPECT_EQ(propertyColors->Get(), colors);

    auto iterPositions = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_POSITIONS);
    ASSERT_NE(iterPositions, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyPositions = std::static_pointer_cast<RSAnimatableProperty<std::vector<float>>>(iterPositions->second);
    ASSERT_NE(propertyPositions, nullptr);
    EXPECT_EQ(propertyPositions->Get(), positions);
}

/**
 * @tc.name: SetValues002
 * @tc.desc: Test the SetValues function with empty colors and positions.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetValues002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    std::vector<float> colors = {};
    std::vector<float> positions = {};
    rsUIRadialGradientMaskPara->SetValues(colors, positions);

    auto iterColors = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_COLORS);
    ASSERT_NE(iterColors, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyColors = std::static_pointer_cast<RSAnimatableProperty<std::vector<float>>>(iterColors->second);
    ASSERT_NE(propertyColors, nullptr);
    EXPECT_TRUE(propertyColors->Get().empty());

    auto iterPositions = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RADIAL_GRADIENT_MASK_POSITIONS);
    ASSERT_NE(iterPositions, rsUIRadialGradientMaskPara->properties_.end());

    auto propertyPositions = std::static_pointer_cast<RSAnimatableProperty<std::vector<float>>>(iterPositions->second);
    ASSERT_NE(propertyPositions, nullptr);
    EXPECT_TRUE(propertyPositions->Get().empty());
}

/**
 * @tc.name: CreateRSRenderFilter001
 * @tc.desc: Test the CreateRSRenderFilter function with valid radial gradient mask parameters.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, CreateRSRenderFilter001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radiusX = 1.0f;
    float radiusY = 1.0f;
    rsUIRadialGradientMaskPara->SetRadius(radiusX, radiusY);
    Vector2f center = Vector2f(0.0f, 0.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);
    std::vector<float> colors = {1.0f, 0.0f, 0.0f, 1.0f};
    std::vector<float> positions = {0.0f, 1.0f};
    rsUIRadialGradientMaskPara->SetValues(colors, positions);

    auto rsRenderFilterParaBase = rsUIRadialGradientMaskPara->CreateRSRenderFilter();
    EXPECT_NE(rsRenderFilterParaBase, nullptr);
}

/**
 * @tc.name: CreateRSRenderFilter002
 * @tc.desc: Test the CreateRSRenderFilter function with no properties set.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, CreateRSRenderFilter002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsRenderFilterParaBase = rsUIRadialGradientMaskPara->CreateRSRenderFilter();
    EXPECT_NE(rsRenderFilterParaBase, nullptr);
}

/**
 * @tc.name: GetLeafProperties001
 * @tc.desc: Test the GetLeafProperties function with valid radial gradient mask parameters.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, GetLeafProperties001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radiusX = 1.0f;
    float radiusY = 1.0f;
    rsUIRadialGradientMaskPara->SetRadius(radiusX, radiusY);
    Vector2f center = Vector2f(0.0f, 0.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);
    std::vector<float> colors = {1.0f, 0.0f, 0.0f, 1.0f};
    std::vector<float> positions = {0.0f, 1.0f};
    rsUIRadialGradientMaskPara->SetValues(colors, positions);

    auto rsPropertyBaseVector = rsUIRadialGradientMaskPara->GetLeafProperties();
    EXPECT_NE(rsPropertyBaseVector.size(), 0);
}

/**
 * @tc.name: GetLeafProperties002
 * @tc.desc: Test the GetLeafProperties function with no properties set.
 * @tc.type: FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, GetLeafProperties002, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsPropertyBaseVector = rsUIRadialGradientMaskPara->GetLeafProperties();
    EXPECT_TRUE(rsPropertyBaseVector.empty());
}
} // namespace OHOS::Rosen