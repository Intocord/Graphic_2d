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
#include "modifier_ng/rs_render_modifier_ng.h"
#include "pipeline/rs_canvas_drawing_render_node.h"
#include "property/rs_properties.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::ModifierNG;
namespace OHOS::Rosen {
class RSRenderModifierNGTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSRenderModifierNGTest::SetUpTestCase() {}
void RSRenderModifierNGTest::TearDownTestCase() {}
void RSRenderModifierNGTest::SetUp() {}
void RSRenderModifierNGTest::TearDown() {}

/**
 * @tc.name: RSModifierContextTest
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderModifierNGTest, RSModifierContextTest, TestSize.Level1)
{
    RSClipBoundsParams clipBoundsParams;
    clipBoundsParams.borderRadius_ = Vector4f(1.f, 1.f, 1.f, 1.f);

    ModifierNG::RSModifierContext rsModifierContext;
    rsModifierContext.frame_ = { 1, 1, 1, 1 };
    rsModifierContext.bounds_ = { 2, 2, 2, 2 };
    rsModifierContext.clipBoundsParams_ = clipBoundsParams;
    bool isEqual = rsModifierContext.GetBoundsRect() == RectF { 0, 0, 1, 1 };
    ASSERT_TRUE(isEqual);
    isEqual = rsModifierContext.GetRRect() == RRect(RectF {0, 0, 1, 1}, 1);
    ASSERT_TRUE(isEqual);

    rsModifierContext.frame_ = {1, 1, 0, 1};
    isEqual = rsModifierContext.GetBoundsRect() == RectF {0, 0, 2, 2};
    ASSERT_TRUE(isEqual);
    isEqual = rsModifierContext.GetRRect() == RRect(RectF {0, 0, 2, 2}, 1);
    ASSERT_TRUE(isEqual);

    rsModifierContext.frame_ = {1, 1, 1, 0};
    isEqual = rsModifierContext.GetBoundsRect() == RectF {0, 0, 2, 2};
    ASSERT_TRUE(isEqual);
    isEqual = rsModifierContext.GetRRect() == RRect(RectF {0, 0, 2, 2}, 1);
    ASSERT_TRUE(isEqual);
}

/**
 * @tc.name: RSDrawableTest
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderModifierNGTest, RSDrawableTest, TestSize.Level1)
{
    ModifierNG::RSDrawable rsDrawable;
    EXPECT_EQ(rsDrawable.needSync_, true);
    rsDrawable.Sync();
    EXPECT_EQ(rsDrawable.needSync_, false);
    rsDrawable.Sync();
    rsDrawable.Purge();
    EXPECT_EQ(rsDrawable.needSync_, true);
    Drawing::Canvas canvas;
    RSPaintFilterCanvas filterCanvas(&canvas);
    Drawing::RectF rectf;
    rsDrawable.Draw(filterCanvas, rectf);
    rsDrawable.OnSync();
}

/**
 * @tc.name: StyleTypeConvertorTest
 * @tc.desc:
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderModifierNGTest, StyleTypeConvertorTest, TestSize.Level1)
{
    EXPECT_EQ(StyleTypeConvertor::GetPropertyType(ModifierNG::RSModifierType::TRANSITION),
        ModifierNG::RSPropertyType::TRANSITION);
    EXPECT_EQ(StyleTypeConvertor::GetPropertyType(ModifierNG::RSModifierType::BACKGROUND_STYLE),
        ModifierNG::RSPropertyType::BACKGROUND_STYLE);
    EXPECT_EQ(StyleTypeConvertor::GetPropertyType(ModifierNG::RSModifierType::CONTENT_STYLE),
        ModifierNG::RSPropertyType::CONTENT_STYLE);
    EXPECT_EQ(StyleTypeConvertor::GetPropertyType(ModifierNG::RSModifierType::FOREGROUND_STYLE),
        ModifierNG::RSPropertyType::FOREGROUND_STYLE);
    EXPECT_EQ(StyleTypeConvertor::GetPropertyType(ModifierNG::RSModifierType::OVERLAY_STYLE),
        ModifierNG::RSPropertyType::OVERLAY_STYLE);
    EXPECT_EQ(StyleTypeConvertor::GetPropertyType(ModifierNG::RSModifierType::FRAME),
        ModifierNG::RSPropertyType::INVALID);
}

/**
 * @tc.name: RSCustomRenderModifierTest
 * @tc.desc:OnApply & Apply
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderModifierNGTest, RSCustomRenderModifierTest, TestSize.Level1)
{
    ModifierNG::RSModifierContext context;
    RSCanvasRenderNode canvasNode(0);

    ModifierNG::RSCustomRenderModifier<ModifierNG::RSModifierType::TRANSITION> rsCustomRenderModifier;

    rsCustomRenderModifier.OnAttachModifier(canvasNode);
    EXPECT_EQ(rsCustomRenderModifier.stagingIsCanvasNode_, false);
    rsCustomRenderModifier.OnApply(context);
    EXPECT_EQ(rsCustomRenderModifier.stagingIsCanvasNode_, true);
    EXPECT_EQ(rsCustomRenderModifier.stagingGravity_, context.frameGravity_);

    EXPECT_EQ(rsCustomRenderModifier.needClearOp_, false);
    NodeId nodeId = 1;
    std::weak_ptr<RSContext> rsContext;
    RSCanvasDrawingRenderNode rsCanvasDrawingRenderNode(nodeId, rsContext);
    rsCustomRenderModifier.OnAttachModifier(rsCanvasDrawingRenderNode);
    EXPECT_EQ(rsCustomRenderModifier.needClearOp_, true);

    rsCustomRenderModifier.dirty_ = false;
    EXPECT_EQ(rsCustomRenderModifier.Apply(context), false);
    EXPECT_EQ(rsCustomRenderModifier.OnApply(context), false);
    rsCustomRenderModifier.dirty_ = true;
    EXPECT_EQ(rsCustomRenderModifier.Apply(context), false);

    std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>> propertyTest =
        std::make_shared<RSRenderProperty<Drawing::DrawCmdListPtr>>();
    EXPECT_NE(propertyTest, nullptr);
    rsCustomRenderModifier.AttachProperty(ModifierNG::RSPropertyType::TRANSITION, propertyTest);
    EXPECT_EQ(rsCustomRenderModifier.OnApply(context), true);
    rsCustomRenderModifier.dirty_ = true;
    rsCustomRenderModifier.needSync_ = false;
    EXPECT_EQ(rsCustomRenderModifier.Apply(context), true);
    EXPECT_EQ(rsCustomRenderModifier.dirty_, false);
    EXPECT_EQ(rsCustomRenderModifier.needSync_, true);

    rsCustomRenderModifier.dirty_ = false;
    rsCustomRenderModifier.needSync_ = false;
    rsCustomRenderModifier.Purge();
    EXPECT_EQ(rsCustomRenderModifier.dirty_, true);
    EXPECT_EQ(rsCustomRenderModifier.needSync_, true);
}

/**
 * @tc.name: RSCustomRenderModifierTest001
 * @tc.desc:OnSync & Draw
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderModifierNGTest, RSCustomRenderModifierTest, TestSize.Level1)
{
    ModifierNG::RSModifierContext context;
    Drawing::Canvas canvas;
    RSPaintFilterCanvas filterCanvas(&canvas);
    Drawing::RectF rect {1,1,1,1};
    ModifierNG::RSCustomRenderModifier<ModifierNG::RSModifierType::CONTENT_STYLE> rsCustomRenderModifier;

    rsCustomRenderModifier.Draw(filterCanvas, rect);
    
    std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>> propertyTest =
        std::make_shared<RSRenderProperty<Drawing::DrawCmdListPtr>>();
    EXPECT_NE(propertyTest, nullptr);
    rsCustomRenderModifier.AttachProperty(ModifierNG::RSPropertyType::CONTENT_STYLE, propertyTest);
    rsCustomRenderModifier.OnApply(context);
    rsCustomRenderModifier.OnSync();
    rsCustomRenderModifier.needClearOp_ = true;
    rsCustomRenderModifier.Draw(filterCanvas, rect);
}
} // namespace OHOS::Rosen