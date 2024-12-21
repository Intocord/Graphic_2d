/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "gtest/gtest.h"
#include "drawing_bitmap.h"
#include "drawing_error_code.h"
#include "drawing_image_filter.h"
#include "drawing_rect.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
constexpr uint32_t RIGHT = 200;
constexpr uint32_t BOTTOM = 200;
class NativeImageFilterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
protected:
    OH_Drawing_Bitmap* bitmap_ = nullptr;
};

void NativeImageFilterTest::SetUpTestCase() {}
void NativeImageFilterTest::TearDownTestCase() {}
void NativeImageFilterTest::SetUp()
{
    bitmap_ = OH_Drawing_BitmapCreate();
    ASSERT_NE(bitmap_, nullptr);
    const unsigned int width = 500;
    const unsigned int height = 500;
    OH_Drawing_BitmapFormat bitmapFormat { COLOR_FORMAT_ALPHA_8, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bitmap_, width, height, &bitmapFormat);
    EXPECT_EQ(width, OH_Drawing_BitmapGetWidth(bitmap_));
    EXPECT_EQ(height, OH_Drawing_BitmapGetHeight(bitmap_));
}

void NativeImageFilterTest::TearDown()
{
    if (bitmap_ != nullptr) {
        OH_Drawing_BitmapDestroy(bitmap_);
        bitmap_ = nullptr;
    }
}

/*
 * @tc.name: NativeImageFilterTest_CreateFromBitmap001
 * @tc.desc: test CreateFromBitmap
 * @tc.type: FUNC
 * @tc.require: IB0HZ6
 */
HWTEST_F(NativeImageFilterTest, NativeImageFilterTest_CreateFromBitmap001, TestSize.Level1)
{
    OH_Drawing_Bitmap* bitmap = nullptr;
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    EXPECT_TRUE(imageFilter == nullptr);

    bitmap = OH_Drawing_BitmapCreate();
    EXPECT_TRUE(bitmap != nullptr);
    // for bitmap->MakeImage() is nullptr
    imageFilter = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    EXPECT_TRUE(imageFilter == nullptr);

    // for bitmap_->MakeImage() isn't nullptr
    imageFilter = OH_Drawing_ImageFilterCreateFromBitmap(bitmap_);
    EXPECT_TRUE(imageFilter != nullptr);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    bitmap = nullptr;
    imageFilter = nullptr;
}

/*
 * @tc.name: NativeImageFilterTest_CreateFromBitmap002
 * @tc.desc: test CreateFromBitmap with rect
 * @tc.type: FUNC
 * @tc.require: IB0HZ6
 */
HWTEST_F(NativeImageFilterTest, NativeImageFilterTest_CreateFromBitmap002, TestSize.Level1)
{
    OH_Drawing_Bitmap* bitmap = nullptr;
    OH_Drawing_Rect* srcRect = nullptr;
    OH_Drawing_Rect* dstRect = nullptr;
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);
    EXPECT_TRUE(imageFilter == nullptr);

    bitmap = OH_Drawing_BitmapCreate();
    EXPECT_TRUE(bitmap != nullptr);
    imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);
    EXPECT_TRUE(imageFilter == nullptr);

    dstRect = OH_Drawing_RectCreate(0, 0, RIGHT, BOTTOM);
    EXPECT_TRUE(dstRect != nullptr);
    // for bitmap->MakeImage() is nullptr
    imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);
    EXPECT_TRUE(imageFilter == nullptr);

    // for bitmap_->MakeImage() isn't nullptr
    imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap_, srcRect, dstRect);
    EXPECT_TRUE(imageFilter != nullptr);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    imageFilter = nullptr;

    srcRect = OH_Drawing_RectCreate(0, 0, RIGHT, BOTTOM);
    EXPECT_TRUE(srcRect != nullptr);
    imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap_, srcRect, dstRect);
    EXPECT_TRUE(imageFilter != nullptr);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_RectDestroy(srcRect);
    OH_Drawing_RectDestroy(dstRect);
    OH_Drawing_BitmapDestroy(bitmap);
    imageFilter = nullptr;
    srcRect = nullptr;
    dstRect = nullptr;
    bitmap = nullptr;
}

/*
 * @tc.name: NativeImageFilterTest_CreateFromBlend001
 * @tc.desc: test CreateFromBlend
 * @tc.type: FUNC
 * @tc.require: IB0HZ6
 */
HWTEST_F(NativeImageFilterTest, NativeImageFilterTest_CreateFromBlend001, TestSize.Level1)
{
    OH_Drawing_BlendMode blendMode = OH_Drawing_BlendMode::BLEND_MODE_SCREEN;
    OH_Drawing_ImageFilter* background = nullptr;
    OH_Drawing_ImageFilter* foreground = nullptr;
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromBlend(blendMode, background, foreground);
    EXPECT_TRUE(imageFilter == nullptr);

    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(0, 0, RIGHT, BOTTOM);
    EXPECT_TRUE(rect1 != nullptr);
    background = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap_, rect1, rect1);
    EXPECT_TRUE(background != nullptr);
    imageFilter = OH_Drawing_ImageFilterCreateFromBlend(blendMode, background, foreground);
    EXPECT_TRUE(imageFilter == nullptr);

    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(0, 0, 2 * RIGHT, 2 * BOTTOM);
    EXPECT_TRUE(rect2 != nullptr);
    foreground = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap_, rect2, rect2);
    EXPECT_TRUE(foreground != nullptr);
    imageFilter = OH_Drawing_ImageFilterCreateFromBlend(blendMode, background, foreground);
    EXPECT_TRUE(imageFilter != nullptr);

    OH_Drawing_ImageFilterDestroy(background);
    OH_Drawing_ImageFilterDestroy(foreground);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    background = nullptr;
    foreground = nullptr;
    rect1 = nullptr;
    rect2 = nullptr;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS