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
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, Equal001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara1 = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsUIRadialGradientMaskPara2 = std::make_shared<RSUIRadialGradientMaskPara>();

    auto rsUIFilterParaBase = static_cast<std::shared_ptr<RSUIFilterParaBase>>(rsUIRadialGradientMaskPara2);
    EXPECT_TRUE(rsUIRadialGradientMaskPara1->Equals(rsUIFilterParaBase));
}

/**
 * @tc.name: SetProperty001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetProperty001, TestSize.Level1)
{
    auto radialGradientMaskPara = std::make_shared<RadialGradientMaskPara>();
    Vector2f center = Vector2f(0.0f, 0.0f); // 0.0f is the coordinate origin
    radialGradientMaskPara->SetCenter(center);
    float radius = 1.0f;
    radialGradientMaskPara->SetRadius(radius);
    float width = 0.5f;
    radialGradientMaskPara->SetWidth(width);

    float widthCenterOffset = 0.8f;
    radialGradientMaskPara->SetWidthCenterOffset(widthCenterOffset);

    auto maskPara = std::static_pointer_cast<MaskPara>(radialGradientMaskPara);

    auto rsUIRadialGradientMaskPara1 = std::make_shared<RSUIRadialGradientMaskPara>();
    auto rsUIRadialGradientMaskPara2 = std::make_shared<RSUIRadialGradientMaskPara>();
    rsUIRadialGradientMaskPara2->SetPara(maskPara);

    auto rsUIFilterParaBase = static_cast<std::shared_ptr<RSUIFilterParaBase>>(rsUIRadialGradientMaskPara2);
    rsUIRadialGradientMaskPara1->SetProperty(rsUIFilterParaBase);

    auto iter = rsUIRadialGradientMaskPara1->properties_.find(RSUIFilterType::RIPPLE_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara1->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetPara001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetPara001, TestSize.Level1)
{
    auto radialGradientMaskPara = std::make_shared<RadialGradientMaskPara>();
    Vector2f center = Vector2f(0.0f, 0.0f);
    radialGradientMaskPara->SetCenter(center);
    float radius = 1.0f;
    radialGradientMaskPara->SetRadius(radius);
    float width = 0.5f;
    radialGradientMaskPara->SetWidth(width);

    float widthCenterOffset = 0.8f;
    radialGradientMaskPara->SetWidthCenterOffset(widthCenterOffset);

    auto maskPara = std::static_pointer_cast<MaskPara>(radialGradientMaskPara);

    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();

    rsUIRadialGradientMaskPara->SetPara(maskPara);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RIPPLE_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetRadius001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetRadius001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radius = 1.0f;
    rsUIRadialGradientMaskPara->SetRadius(radius);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RIPPLE_MASK_RADIUS);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<float>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), radius);
}

/**
 * @tc.name: SetWidth001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetWidth001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float width = 0.5f;
    rsUIRadialGradientMaskPara->SetWidth(width);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RIPPLE_MASK_WIDTH);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<float>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), width);
}

/**
 * @tc.name: SetCenter001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetCenter001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    Vector2f center = Vector2f(0.0f, 0.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RIPPLE_MASK_CENTER);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), center);
}

/**
 * @tc.name: SetWidthCenterOffset001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, SetWidthCenterOffset001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float widthCenterOffset = 0.8f;
    rsUIRadialGradientMaskPara->SetWidthCenterOffset(widthCenterOffset);

    auto iter = rsUIRadialGradientMaskPara->properties_.find(RSUIFilterType::RIPPLE_MASK_WIDTH_CENTER_OFFSET);
    ASSERT_NE(iter, rsUIRadialGradientMaskPara->properties_.end());

    auto property = std::static_pointer_cast<RSAnimatableProperty<float>>(iter->second);
    ASSERT_NE(property, nullptr);
    EXPECT_EQ(property->Get(), widthCenterOffset);
}

/**
 * @tc.name: CreateRSRenderFilter001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, CreateRSRenderFilter001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radius = 1.0f;
    rsUIRadialGradientMaskPara->SetRadius(radius);
    float width = 0.5f;
    rsUIRadialGradientMaskPara->SetWidth(width);
    Vector2f center = Vector2f(0.0f, 0.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);

    float widthCenterOffset = 0.8f;
    rsUIRadialGradientMaskPara->SetWidthCenterOffset(widthCenterOffset);

    auto rsRenderFilterParaBase = rsUIRadialGradientMaskPara->CreateRSRenderFilter();
    EXPECT_NE(rsRenderFilterParaBase, nullptr);
}

/**
 * @tc.name: GetLeafProperties001
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSUIRadialGradientMaskTest, GetLeafProperties001, TestSize.Level1)
{
    auto rsUIRadialGradientMaskPara = std::make_shared<RSUIRadialGradientMaskPara>();
    float radius = 1.0f;
    rsUIRadialGradientMaskPara->SetRadius(radius);
    float width = 0.5f;
    rsUIRadialGradientMaskPara->SetWidth(width);
    Vector2f center = Vector2f(0.0f, 0.0f);
    rsUIRadialGradientMaskPara->SetCenter(center);

    auto rsPropertyBaseVector = rsUIRadialGradientMaskPara->GetLeafProperties();
    EXPECT_NE(rsPropertyBaseVector.size(), 0);
}
} // namespace OHOS::Rosen