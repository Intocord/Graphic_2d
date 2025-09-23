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

#include "draw/canvas.h"
#include "image/image.h"
#include "utils/rect.h"

#include "effect/rs_render_mask_base.h"
#include "render/rs_sdf_effect_filter.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace Rosen {

class RSSDFEffectFilterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSSDFEffectFilterTest::SetUpTestCase() {}
void RSSDFEffectFilterTest::TearDownTestCase() {}
void RSSDFEffectFilterTest::SetUp() {}
void RSSDFEffectFilterTest::TearDown() {}

/**
 * @tc.name: GetDescriptionTest1
 * @tc.desc: Verify function GetDescription()
 * @tc.type:FUNC
 * @tc.require: issues20043
 */
HWTEST_F(RSSDFEffectFilterTest, GetDescriptionTest1, TestSize.Level1)
{
    std::shared_ptr<RSNGRenderMaskBase> SDFMask = std::make_shared<RSNGRenderMaskBase>();
    auto rsSDFEffectFilter = std::make_shared<RSSDFEffectFilter>(SDFMask);
    std::string description = rsSDFEffectFilter->GetDescription();
    EXPECT_EQ(description, "RSSDFEffect");
}

/**
 * @tc.name: GetDescriptionTest2
 * @tc.desc: Verify function GetDescription()
 * @tc.type:FUNC
 * @tc.require: issues20043
 */
HWTEST_F(RSSDFEffectFilterTest, GetDescriptionTest2, TestSize.Level1)
{
    std::shared_ptr<RSNGRenderMaskBase> SDFMask = nullptr;
    auto rsSDFEffectFilter = std::make_shared<RSSDFEffectFilter>(SDFMask);
    std::string description = rsSDFEffectFilter->GetDescription();
    EXPECT_EQ(description, "RSSDFEffect");
}

/**
 * @tc.name: DrawImageRectTest1
 * @tc.desc: Verify function DrawImageRect
 * @tc.type:FUNC
 * @tc.require: issues20043
 */
HWTEST_F(RSSDFEffectFilterTest, DrawImageRectTest1, TestSize.Level1)
{
    std::shared_ptr<RSNGRenderMaskBase> SDFMask = std::make_shared<RSNGRenderMaskBase>();
    auto rsSDFEffectFilter = std::make_shared<RSSDFEffectFilter>(SDFMask);
    std::shared_ptr<Drawing::Image> image = std::make_shared<Drawing::Image>();
    Drawing::Canvas canvas;
    Drawing::Rect src;
    Drawing::Rect dst;
    rsSDFEffectFilter->DrawImageRect(canvas, image, src, dst);
    EXPECT_NE(rsForegroundEffectFilter->SDFMask_, nullptr);
}

/**
 * @tc.name: DrawImageRectTest2
 * @tc.desc: Verify function DrawImageRect
 * @tc.type:FUNC
 * @tc.require: issues20043
 */
HWTEST_F(RSSDFEffectFilterTest, DrawImageRectTest2, TestSize.Level1)
{
    std::shared_ptr<RSNGRenderMaskBase> SDFMask = std::make_shared<RSNGRenderMaskBase>();
    auto rsSDFEffectFilter = std::make_shared<RSSDFEffectFilter>(SDFMask);
    std::shared_ptr<Drawing::Image> image = nullptr;
    Drawing::Canvas canvas;
    Drawing::Rect src;
    Drawing::Rect dst;
    rsSDFEffectFilter->DrawImageRect(canvas, image, src, dst);
    EXPECT_NE(rsForegroundEffectFilter->SDFMask_, nullptr);
}
} // namespace Rosen
} // namespace OHOS