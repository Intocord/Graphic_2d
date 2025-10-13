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

#include "draw/brush.h"
#include "draw/color.h"
#include "effect/rs_render_mask_base.h"
#include "gtest/gtest.h"
#include "image/image.h"
#include "image/image_info.h"
#include "render/rs_sdf_effect_filter.h"
#include "skia_image.h"
#include "skia_image_info.h"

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

    // border
    static const Drawing::Color BORDER_COLOR = Drawing::Color::COLOR_RED;
    static const float BORDER_WIDTH = 2.f;

    // shadow
    static const Drawing::Color SHADOW_COLOR = Drawing::Color::COLOR_GREEN;
    static const float SHADOW_OFFSET_X = 12.f;
    static const float SHADOW_OFFSET_Y = 22.f;
    static const float SHADOW_RADIUS = 50.f;
    static const Drawing::Path SHADOW_PATH = Drawing::Path();
    static const bool SHADOW_IS_FILLED = true;
};

void RSSDFEffectFilterTest::SetUpTestCase() {}
void RSSDFEffectFilterTest::TearDownTestCase() {}
void RSSDFEffectFilterTest::SetUp() {}
void RSSDFEffectFilterTest::TearDown() {}


static std::shared_ptr<Drawing::Image> CreateDrawingImage(int width, int height)
{
    std::shared_ptr<Drawing::Image> image = std::make_shared<Drawing::Image>();
    Drawing::ImageInfo imageInfo =
        Drawing::ImageInfo(1, 0, Drawing::ColorType::COLORTYPE_ALPHA_8, Drawing::AlphaType::ALPHATYPE_OPAQUE);
    auto skImageInfo = Drawing::SkiaImageInfo::ConvertToSkImageInfo(imageInfo);
    int addr1 = 1;
    int* addr = &addr1;
    auto skiaPixmap = SkPixmap(skImageInfo, addr, 1);
    Drawing::ReleaseContext releaseContext = nullptr;
    Drawing::RasterReleaseProc rasterReleaseProc = nullptr;
#ifdef USE_M133_SKIA
    sk_sp<SkImage> skImage = SkImages::RasterFromPixmap(skiaPixmap, rasterReleaseProc, releaseContext);
#else
    sk_sp<SkImage> skImage = SkImage::MakeFromRaster(skiaPixmap, rasterReleaseProc, releaseContext);
#endif
    auto skiaImage = std::make_shared<Drawing::SkiaImage>(skImage);
    image->imageImplPtr = skiaImage;
    return image;
}

/**
 * @tc.name: RSSDFEffectFilterTest001
 * @tc.desc: Verify function RSSDFEffectFilterTest constructor
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSDFEffectFilterTest, RSSDFEffectFilterTest001, TestSize.Level1)
{
    auto sdfMask = RSNGRenderMaskBase::Create(RSNGEffectType::SDF_UNION_OP_MASK);
    EXPECT_NE(sdfMask, nullptr);
    RSSDFEffectFilter filter(sdfMask);
    EXPECT_EQ(filter.type_, FilterType::SDF_EFFECT);
    EXPECT_EQ(filter.SDFMask_, sdfMask);
    EXPECT_NE(filter.geContainer_, nullptr);
    EXPECT_EQ(filter.GetDescription(), "RSSDFEffect");
}

/**
 * @tc.name: RSSDFEffectFilterTestBorderTest001
 * @tc.desc: Verify function with border set and get
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSDFEffectFilterTest, RSSDFEffectFilterTestBorderTest001, TestSize.Level1)
{
    RSSDFEffectFilter filter(nullptr);
    filter.SetBorder(BORDER_COLOR, BORDER_WIDTH);
    EXPECT_TRUE(filter.HasBorder());
    EXPECT_EQ(filter.GetBorderWidth(), BORDER_WIDTH);
    EXPECT_EQ(filter.GetBorderColor(), BORDER_COLOR);
}

/**
 * @tc.name: RSSDFEffectFilterTestShadowTest001
 * @tc.desc: Verify function with shadow set and get
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSDFEffectFilterTest, RSSDFEffectFilterTestShadowTest001, TestSize.Level1)
{
    RSSDFEffectFilter filter(nullptr);
    filter.SetShadow(SHADOW_COLOR, SHADOW_OFFSET_X, SHADOW_OFFSET_Y, SHADOW_RADIUS, SHADOW_PATH, SHADOW_IS_FILLED);
    EXPECT_TRUE(filter.HasShadow());
    EXPECT_EQ(filter.GetShadowColor(), SHADOW_COLOR);
    EXPECT_EQ(filter.GetShadowOffsetX(), SHADOW_OFFSET_X);
    EXPECT_EQ(filter.GetShadowOffsetY(), SHADOW_OFFSET_Y);
    EXPECT_EQ(filter.GetShadowRadius(), SHADOW_RADIUS);
    EXPECT_EQ(filter.GetShadowPath(), SHADOW_PATH);
    EXPECT_EQ(filter.GetShadowIsFill(), SHADOW_IS_FILLED);
}

/**
 * @tc.name: RSSDFEffectFilterTestDrawImageRect001
 * @tc.desc: Verify function DrawImageRect with failed
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSDFEffectFilterTest, RSSDFEffectFilterTestDrawImageRect001, TestSize.Level1)
{
    RSSDFEffectFilter filter(nullptr);
    EXPECT_EQ(filter.SDFMask_, nullptr);
    EXPECT_EQ(filter.geContainer_, nullptr);
    filter.geContainer_ = nullptr;

    Drawing::Canvas canvas;
    Drawing::Rect src(0, 0, 10, 10);
    Drawing::Rect dst(0, 0, 10, 10);
    filter.DrawImageRect(canvas, nullptr, src, dst);

    std::shared_ptr<Drawing::Image> image = std::make_shared<Drawing::Image>();
    filter.DrawImageRect(canvas, image, src, dst);

    Drawing::Bitmap bitmap;
    Drawing::BitmapFormat format { Drawing::COLORTYPE_BGRA_8888, Drawing::ALPHATYPE_UNPREMUL };
    bitmap.Build(10, 0, format);
    EXPECT_TRUE(image->BuildFromBitmap(bitmap));
    filter.DrawImageRect(canvas, image, src, dst);

    bitmap.Build(10, 10, format);
    EXPECT_TRUE(image->BuildFromBitmap(bitmap));
    filter.DrawImageRect(canvas, image, src, dst);

    filter.SDFMask_ = RSNGRenderMaskBase::Create(RSNGEffectType::SDF_UNION_OP_MASK);
    filter.DrawImageRect(canvas, image, src, dst);
}

/**
 * @tc.name: RSSDFEffectFilterTestDrawImageRect002
 * @tc.desc: Verify function DrawImageRect success
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSDFEffectFilterTest, RSSDFEffectFilterTestDrawImageRect001, TestSize.Level1)
{
    auto sdfMask = RSNGRenderMaskBase::Create(RSNGEffectType::SDF_UNION_OP_MASK);
    EXPECT_NE(sdfMask, nullptr);
    RSSDFEffectFilter filter(sdfMask);
    EXPECT_NQ(filter.SDFMask_, nullptr);

    Drawing::Canvas canvas;
    Drawing::Rect src(0, 0, 10, 10);
    Drawing::Rect dst(0, 0, 10, 10);

    std::shared_ptr<Drawing::Image> image = std::make_shared<Drawing::Image>();
    Drawing::Bitmap bitmap;
    Drawing::BitmapFormat format { Drawing::COLORTYPE_BGRA_8888, Drawing::ALPHATYPE_UNPREMUL };
    bitmap.Build(10, 0, format);
    EXPECT_TRUE(image->BuildFromBitmap(bitmap));

    filter.DrawImageRect(canvas, image, src, dst);
}

/**
 * @tc.name: RSSDFEffectFilterTestOnSync001
 * @tc.desc: Verify function OnSync
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSDFEffectFilterTest, RSSDFEffectFilterTestOnSync001, TestSize.Level1)
{
    auto sdfMask = RSNGRenderMaskBase::Create(RSNGEffectType::SDF_UNION_OP_MASK);
    EXPECT_NE(sdfMask, nullptr);
    RSSDFEffectFilter filter(sdfMask);
    ASSERT_NE(filter.geFilter_, nullptr);

    filter.OnSync();

    filter.SetBorder(BORDER_COLOR, BORDER_WIDTH);
    filter.SetShadow(SHADOW_COLOR, SHADOW_OFFSET_X, SHADOW_OFFSET_Y, SHADOW_RADIUS, SHADOW_PATH, SHADOW_IS_FILLED);
    filter.OnSync();

    EXPECT_NE(filter.geContainer_, nullptr);
}

} // namespace Rosen
} // namespace OHOS