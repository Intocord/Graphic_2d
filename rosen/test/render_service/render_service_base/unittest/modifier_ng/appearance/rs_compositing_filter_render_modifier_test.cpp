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

#include <cstdlib>
#include <cstring>
#include <memory>
#include <securec.h>
#include <string.h>

#include "gtest/gtest.h"
#include "gtest/hwext/gtest-tag.h"
#include "message_parcel.h"

#include "common/rs_vector4.h"
#include "modifier_ng/rs_modifier_ng_type.h"
#include "pipeline/rs_canvas_drawing_render_node.h"
#include "property/rs_properties.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::ModifierNG;
namespace OHOS::Rosen {
class RSCompositingFilterRenderModifierNGTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSCompositingFilterRenderModifierNGTest::SetUpTestCase() {}
void RSCompositingFilterRenderModifierNGTest::TearDownTestCase() {}
void RSCompositingFilterRenderModifierNGTest::SetUp() {}
void RSCompositingFilterRenderModifierNGTest::TearDown() {}

/**
 * @tc.name: RSCompositingFilterRenderModifierTest
 * @tc.desc:GetType & ResetProperties & IsForeground
 * @tc.type:FUNC
 */
HWTEST_F(RSCompositingFilterRenderModifierNGTest, RSCompositingFilterRenderModifierTest, TestSize.Level1)
{
    RSCompositingFilterRenderModifier modifier;
    RSProperties properties;
    EXPECT_EQ(modifier.GetType(), ModifierNG::RSModifierType::COMPOSITING_FILTER);
    EXPECT_EQ(modifier.IsForeground(), true);
    modifier.ResetProperties(properties);
    EXPECT_EQ(modifier.GetAiInvert(), std::nullopt);
    EXPECT_EQ(modifier.GetGrayScale(), std::nullopt);
    EXPECT_EQ(modifier.GetBrightness(), std::nullopt);
    EXPECT_EQ(modifier.GetContrast(), std::nullopt);
    EXPECT_EQ(modifier.GetSaturate(), std::nullopt);
    EXPECT_EQ(modifier.GetSepia(), std::nullopt);
    EXPECT_EQ(modifier.GetInvert(), std::nullopt);
    EXPECT_EQ(modifier.GetHueRotate(), std::nullopt);
    EXPECT_EQ(modifier.GetColorBlend(), std::nullopt);
    EXPECT_EQ(modifier.GetLightUpEffect(), 1.f);
    EXPECT_EQ(modifier.GetDynamicDimDegree(), std::nullopt);
    EXPECT_EQ(modifier.GetFilter(), nullptr);
    EXPECT_EQ(modifier.GetLinearGradientBlurPara(), nullptr);
    EXPECT_EQ(modifier.GetForegroundBlurRadius(), 0.0f);
    EXPECT_EQ(modifier.GetForegroundBlurSaturation(), 1.f);
    EXPECT_EQ(modifier.GetForegroundBlurBrightness(), 1.f);
    EXPECT_EQ(modifier.GetForegroundBlurMaskColor(), Color());
    EXPECT_EQ(modifier.GetForegroundBlurColorMode(), 0);
    EXPECT_EQ(modifier.GetForegroundBlurRadiusX(), 0.0f);
    EXPECT_EQ(modifier.GetForegroundBlurRadiusY(), 0.0f);
    EXPECT_EQ(modifier.GetFgBlurDisableSystemAdaptation(), true);
}
} // namespace OHOS::Rosen