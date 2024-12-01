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

#include "render/rs_wave_gradient_color_shader_filter.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSWaveGradientColorShaderFilterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    static inline std::shared_ptr<RSWaveGradientColorPara> waveGradientColorPara_;
    static inline std::shared_ptr<RSWaveGradientColorShaderFilter> rsWaveGradientColorShaderFilter_;
};

void RSWaveGradientColorShaderFilterTest::SetUpTestCase() {
    float radius = 0.f;
    float translateX = 0.f;
    float translateY = 0.f;
    std::vector<std::pair<uint32, float>>colorFractionStops = {{0x000000, 1.f}};
    float geoWidth = 0.f;
    float geoHeight = 0.f;
    waveGradientColorPara_ = std::make_shared<RSWaveGradientColorPara>(colorFractionStops,
        GradientDirection::LEFT);
    rsWaveGradientColorShaderFilter_ = std::make_shared<RSWaveGradientColorShaderFilter>(radius,
        translateX, translateY, waveGradientColorPara, geoWidth, geoHeight);
}
void RSWaveGradientColorShaderFilterTest::TearDownTestCase() {}
void RSWaveGradientColorShaderFilterTest::SetUp() {}
void RSWaveGradientColorShaderFilterTest::TearDown() {}

/**
 * @tc.name: GenerateGEVisualEffectTest001
 * @tc.desc: Verify function GenerateGEVisualEffect
 * @tc.type:FUNC
 */
HWTEST_F(RSWaveGradientColorShaderFilterTest, GenerateGEVisualEffectTest001, TestSize.Level1)
{
    auto visualEffectContainer = std::make_shared<Drawing::GEVisualEffectContainer>();
    rsWaveGradientColorShaderFilter_->GenerateGEVisualEffect(visualEffectContainer);
    EXPECT_FALSE(visualEffectContainer->filterVec_.empty());
}

/**
 * @tc.name: SetGeometry001
 * @tc.desc: Verify function GetWaveGradientColorRadius
 * @tc.type:FUNC
 */
HWTEST_F(RSWaveGradientColorShaderFilterTest, SetGeometry001, TestSize.Level1)
{
    Drawing::Canvas canvas(30, 30);
    float geoWidth = 10.2f;
    float geoHeight = 10.3f;
    rsLinearGradientBlurShaderFilter_->setGeometry(canvas, geoWidth, geoHeight);
    auto dst = canvas.GetDeviceClipBounds(); 
    EXPECT_EQ(rsLinearGradientBlurShaderFilter_->tranX_, dst.GetLeft());
    EXPECT_EQ(rsLinearGradientBlurShaderFilter_->tranY_, dst.GetTop());
    EXPECT_EQ(rsLinearGradientBlurShaderFilter_->mat_, canvas.GetTotalMatrix(););
    EXPECT_EQ(rsLinearGradientBlurShaderFilter_->geoWidth_, 10.f);
    EXPECT_EQ(rsLinearGradientBlurShaderFilter_->geoHeight_, 10.f);
}

/**
 * @tc.name: IsOffscreenCanvas001
 * @tc.desc: Verify function IsOffscreenCanvas
 * @tc.type:FUNC
 */
HWTEST_F(RSWaveGradientColorShaderFilterTest, IsOffscreenCanvas001, TestSize.Level1)
{
    // initially true
    EXPECT_TRUE(rsLinearGradientBlurShaderFilter_->isOffscreenCanvas_);
    rsLinearGradientBlurShaderFilter_->IsOffscreenCanvas(false);
    EXPECT_FALSE(rsLinearGradientBlurShaderFilter_->isOffscreenCanvas_);
    rsLinearGradientBlurShaderFilter_->IsOffscreenCanvas(true);
    EXPECT_TRUE(rsLinearGradientBlurShaderFilter_->isOffscreenCanvas_);
}
} // namespace Rosen
} // namespace OHOS