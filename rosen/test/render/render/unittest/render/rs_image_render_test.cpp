/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include "message_parcel.h"
#include "pixel_map.h"
#include "skia_canvas.h"

#include "draw/surface.h"
#include "render/rs_image.h"
#include "render/rs_image_cache.h"
#include "transaction/rs_marshalling_helper.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSImageRenderTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSImageRenderTest::SetUpTestCase() {}
void RSImageRenderTest::TearDownTestCase() {}
void RSImageRenderTest::SetUp() {}
void RSImageRenderTest::TearDown() {}

/**
 * @tc.name: TestIsEqual001
 * @tc.desc: Verify function TestIsEqual001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestIsEqual001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    int res = rsImage.IsEqual(rsImage);
    ASSERT_TRUE(res);
    RSImage other;
    other.SetScale(2.f);
    res = rsImage.IsEqual(other);
    ASSERT_FALSE(res);
}

static std::shared_ptr<Media::PixelMap> CreatePixelMap(int width, int height)
{
    Media::InitializationOptions opts;
    opts.size.width = width;
    opts.size.height = height;
    auto pixelmap = Media::PixelMap::Create(opts);
    auto address = const_cast<uint32_t*>(pixelmap->GetPixel32(0, 0));
    if (address == nullptr) {
        return nullptr;
    }
    Drawing::ImageInfo info = Drawing::ImageInfo(
        pixelmap->GetWidth(), pixelmap->GetHeight(), Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_PREMUL);
    auto surface = Drawing::Surface::MakeRasterDirect(info, address, pixelmap->GetRowBytes());
    auto canvas = surface->GetCanvas();
    canvas->Clear(Drawing::Color::COLOR_YELLOW);
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color::COLOR_RED);
    canvas->AttachBrush(brush);
    canvas->DrawRect(Drawing::Rect(width / 4, height / 4, width / 2, height / 2));
    canvas->DetachBrush();
    return pixelmap;
}

/**
 * @tc.name: LifeCycle001
 * @tc.desc: Verify function TestLifeCycle001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    ASSERT_FALSE(rsImage.HasRadius());
    ASSERT_FALSE(canvas.GetOffscreen());
    ASSERT_FALSE(canvas.recordingState_);

    float fLeft = 1.0f;
    float ftop = 1.0f;
    float fRight = 1.0f;
    float fBottom = 1.0f;
    rsImage.SetImageFit(0);
    Drawing::Rect rect { fLeft, ftop, fRight, fBottom };
    Drawing::Brush brush;
    std::shared_ptr<Media::PixelMap> pixelmap;
    rsImage.SetPixelMap(pixelmap);
    int width = 200;
    int height = 300;
    pixelmap = CreatePixelMap(width, height);
    rsImage.SetPixelMap(pixelmap);
    canvas.AttachBrush(brush);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), false);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(1);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(2);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(3);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(4);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(5);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(6);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(0);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(8);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    canvas.DetachBrush();
    EXPECT_EQ(rsImage.GetImageFit(), ImageFit::TOP);
}

/**
 * @tc.name: TestCanvasDrawImage
 * @tc.desc: test results of TestCanvasDrawImage
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestCanvasDrawImage, TestSize.Level1)
{
    RSImage rsImage;
    Drawing::Canvas canvas;
    ASSERT_FALSE(rsImage.HasRadius());
    ASSERT_FALSE(canvas.GetOffscreen());
    ASSERT_FALSE(canvas.recordingState_);

    canvas.recordingState_ = true;
    Drawing::Rect rect { 1.0f, 1.0f, 1.0f, 1.0f };
    Drawing::Brush brush;
    // for test
    std::shared_ptr<Media::PixelMap> pixelmap = CreatePixelMap(200, 300);
    Drawing::SamplingOptions samplingOptions;
    rsImage.pixelMap_ = pixelmap;
    rsImage.pixelMap_->SetAstc(true);
    rsImage.image_ = std::make_shared<Drawing::Image>();
    rsImage.CanvasDrawImage(canvas, rect, samplingOptions, false);
    // for test
    rsImage.innerRect_ = Drawing::RectI { 0, 0, 10, 10 };
    rsImage.CanvasDrawImage(canvas, rect, samplingOptions, false);
    EXPECT_NE(&rsImage, nullptr);
}

/**
 * @tc.name: TestApplyImageFit001
 * @tc.desc: Verify function TestApplyImageFit001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestApplyImageFit001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    RectF srcRf(0.f, 0.f, 0.f, 0.f);
    image->srcRect_ = srcRf;
    image->imageFit_ = ImageFit::TOP_LEFT;
    image->ApplyImageFit();
    EXPECT_EQ(image->srcRect_.width_, 0);
    RectF srcRs(1.f, 1.f, 1.f, 1.f);
    image->srcRect_ = srcRs;
    image->ApplyImageFit();
    EXPECT_EQ(image->srcRect_.width_, 1);
    image->scale_ = 0;
    image->imageFit_ = ImageFit::NONE;
    image->ApplyImageFit();
    image->imageFit_ = ImageFit::FIT_WIDTH;
    image->ApplyImageFit();
    image->imageFit_ = ImageFit::FIT_HEIGHT;
    image->ApplyImageFit();
    image->imageFit_ = ImageFit::SCALE_DOWN;
    image->ApplyImageFit();
    EXPECT_EQ(image->srcRect_.width_, 1);
}

/**
 * @tc.name: TestGetDstRect001
 * @tc.desc: Verify function TestGetDstRect001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestGetDstRect001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    RectF srcRf(0.f, 0.f, 0.f, 0.f);
    image->dstRect_ = srcRf;
    ASSERT_EQ(image->GetDstRect(), srcRf);
}

/**
 * @tc.name: TestGetAdaptiveImageInfoWithFrameRect001
 * @tc.desc: Verify function TestGetAdaptiveImageInfoWithFrameRect001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestGetAdaptiveImageInfoWithFrameRect001, TestSize.Level1)
{
    Drawing::Rect frameRect;
    auto image = std::make_shared<RSImage>();
    image->imageFit_ = ImageFit::COVER;
    EXPECT_EQ(
        image->GetAdaptiveImageInfoWithCustomizedFrameRect(frameRect).fitNum, static_cast<int32_t>(ImageFit::COVER));
}

/**
 * @tc.name: TestGetImageFitTest001
 * @tc.desc: Verify function TestGetImageFitTest001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestGetImageFitTest001, TestSize.Level1)
{
    Drawing::Rect frameRect;
    auto image = std::make_shared<RSImage>();
    image->imageFit_ = ImageFit::COVER;
    EXPECT_EQ(image->GetImageFit(), ImageFit::COVER);
}

/**
 * @tc.name: TestSetFrameRect001
 * @tc.desc: Verify function TestSetFrameRect001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetFrameRect001, TestSize.Level1)
{
    float left = 0.f;
    float top = 0.f;
    float width = 1.0f;
    float height = 1.0f;
    RectF destRect(left, top, width, height);
    auto image = std::make_shared<RSImage>();
    image->SetFrameRect(destRect);
    EXPECT_EQ(image->frameRect_, destRect);
}

/**
 * @tc.name: TestApplyCanvasClip001
 * @tc.desc: Verify function TestApplyCanvasClip001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestApplyCanvasClip001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    Drawing::Canvas canvas;
    image->ApplyCanvasClip(canvas);
    EXPECT_FALSE(image->hasRadius_);
    image->hasRadius_ = true;
    image->ApplyCanvasClip(canvas);
    EXPECT_TRUE(image->hasRadius_);
}

/**
 * @tc.name: TestUploadGpu001
 * @tc.desc: Verify function TestUploadGpu001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestUploadGpu001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    Drawing::Canvas canvas = RSPaintFilterCanvas(std::make_shared<Drawing::Canvas>().get());
    canvas.gpuContext_ = std::make_shared<Drawing::GPUContext>();
    image->UploadGpu(canvas);
    image->isYUVImage_ = true;
    image->UploadGpu(canvas);
    image->compressData_ = std::make_shared<Drawing::Data>();
    image->pixelMap_ = CreatePixelMap(200, 300);
    image->UploadGpu(canvas);
    EXPECT_EQ(image->compressData_, nullptr);
}

/**
 * @tc.name: TestDrawImageRepeatRect001
 * @tc.desc: Verify function TestDrawImageRepeatRect001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestDrawImageRepeatRect001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    Drawing::SamplingOptions samplingOptions;
    Drawing::Canvas canvas;
    image->DrawImageRepeatRect(samplingOptions, canvas);
    image->pixelMap_ = std::make_shared<Media::PixelMap>();
    image->pixelMap_->SetAstc(true);
    image->imageRepeat_ = ImageRepeat::REPEAT_X;
    image->image_ = std::make_shared<Drawing::Image>();
    image->DrawImageRepeatRect(samplingOptions, canvas);
    image->innerRect_ = Drawing::RectI { 0, 0, 10, 10 };
    image->DrawImageRepeatRect(samplingOptions, canvas);
    EXPECT_EQ(image->frameRect_.left_, 0);
}

/**
 * @tc.name: TestSetCompressData001
 * @tc.desc: Verify function TestSetCompressData001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetCompressData001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    auto data = std::make_shared<Drawing::Data>();
    image->SetCompressData(data, 1, 1, 1);
    EXPECT_NE(image, nullptr);
}

/**
 * @tc.name: TestSetCompressData002
 * @tc.desc: Verify function TestSetCompressData002
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetCompressData002, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    auto data = std::make_shared<Drawing::Data>();
    image->SetCompressData(data);
    EXPECT_NE(image->compressData_, nullptr);
}

/**
 * @tc.name: TestSetRadius001
 * @tc.desc: Verify function TestSetRadius001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetRadius001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    std::vector<Drawing::Point> radius = { Drawing::Point { 1.f, 1.f }, Drawing::Point { 1.f, 1.f },
        Drawing::Point { 1.f, 1.f }, Drawing::Point { 1.f, 1.f } };
    image->SetRadius(radius);
    EXPECT_TRUE(image->hasRadius_);
}

/**
 * @tc.name: TestSetScale001
 * @tc.desc: Verify function TestSetScale001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetScale001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    image->SetScale(-1.0);
    image->SetScale(1.0);
    EXPECT_EQ(image->scale_, 1.0);
}

/**
 * @tc.name: TestSetNodeId001
 * @tc.desc: Verify function TestSetNodeId001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetNodeId001, TestSize.Level1)
{
    auto image = std::make_shared<RSImage>();
    image->SetNodeId(1);
    EXPECT_EQ(image->nodeId_, 1);
}

/**
 * @tc.name: TestLifeCycle002
 * @tc.desc: Verify function TestLifeCycle002
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    Parcel parcel;
    ASSERT_TRUE(RSImage::Unmarshalling(parcel) == nullptr);
    parcel.WriteInt32(1);
    ASSERT_TRUE(RSImage::Unmarshalling(parcel) == nullptr);
}

/**
 * @tc.name: TestRSImage001
 * @tc.desc: IsEqual test TestRSImage001.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestRSImage001, TestSize.Level1)
{
    RSImage image;
    RSImage other;
    ASSERT_TRUE(image.IsEqual(other));
}

/**
 * @tc.name: TestRSImage002
 * @tc.desc: CanvasDrawImage test TestRSImage002.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestRSImage002, TestSize.Level1)
{
    RSImage image;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    Drawing::Rect rect;
    Drawing::Brush brush;
    bool isBackground = false;
    ASSERT_FALSE(image.HasRadius());
    ASSERT_FALSE(canvas.GetOffscreen());
    ASSERT_FALSE(canvas.recordingState_);

    canvas.AttachBrush(brush);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    isBackground = true;
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    canvas.DetachBrush();
    EXPECT_NE(&canvas, nullptr);
}

/**
 * @tc.name: TestRSImage003
 * @tc.desc: ApplyImageFit test TestRSImage003.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestRSImage003, TestSize.Level1)
{
    RSImage image;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    Drawing::Rect rect;
    Drawing::Brush brush;
    bool isBackground = false;
    image.SetImageFit(0);
    ASSERT_FALSE(image.HasRadius());
    ASSERT_FALSE(canvas.GetOffscreen());
    ASSERT_FALSE(canvas.recordingState_);

    canvas.AttachBrush(brush);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(5);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(2);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(3);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(4);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(6);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(1);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(7);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    image.SetImageFit(8);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    canvas.DetachBrush();
    EXPECT_EQ(image.GetImageFit(), ImageFit::TOP);
}

/**
 * @tc.name: TestRSImage004
 * @tc.desc: SetImageRepeat test TestRSImage004.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestRSImage004, TestSize.Level1)
{
    RSImage image;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    Drawing::Rect rect = Drawing::Rect(0, 0, 100, 100);
    RectF dstRect(10, 10, 80, 80);
    Drawing::Brush brush;
    image.SetDstRect(dstRect);
    image.SetImageRepeat(1);
    ASSERT_FALSE(image.HasRadius());
    ASSERT_FALSE(canvas.GetOffscreen());
    ASSERT_FALSE(canvas.recordingState_);

    canvas.AttachBrush(brush);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions());
    image.SetImageRepeat(2);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions());
    image.SetImageRepeat(3);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions());
    canvas.DetachBrush();
    EXPECT_NE(&image, nullptr);
}

/**
 * @tc.name: TestRSImageBase001
 * @tc.desc: RSImageBase test TestRSImageBase001.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestRSImageBase001, TestSize.Level1)
{
    RSImageBase imageBase;
    RectF rect(0, 0, 100, 100);
    imageBase.SetSrcRect(rect);
    imageBase.SetDstRect(rect);
    imageBase.GetUniqueId();
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    Drawing::Brush brush;
    canvas.AttachBrush(brush);
    imageBase.DrawImage(canvas, Drawing::SamplingOptions());
    canvas.DetachBrush();
#if defined(ROSEN_OHOS) && (defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK))
    auto img = std::make_shared<Drawing::Image>();
    imageBase.SetDmaImage(img);
#endif

#ifdef ROSEN_OHOS
    Parcel parcel;
    EXPECT_FALSE(imageBase.Marshalling(parcel));
    EXPECT_EQ(imageBase.Unmarshalling(parcel), nullptr);
#endif
}

/**
 * @tc.name: TestRSImageCache001
 * @tc.desc: RSImageBase test TestRSImageCache001.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestRSImageCache001, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    std::shared_ptr<Media::PixelMap> pixelMap;
    int width = 200;
    int height = 300;
    pixelMap = CreatePixelMap(width, height);
    rsImage->SetPixelMap(pixelMap);

    MessageParcel parcel;
    EXPECT_EQ(RSMarshallingHelper::Marshalling(parcel, rsImage), true);
    std::shared_ptr<RSImage> newImage;
    EXPECT_EQ(RSMarshallingHelper::Unmarshalling(parcel, newImage), true);

    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    Drawing::Brush brush;
    Drawing::Rect rect = Drawing::Rect(0, 0, 100, 100);
    canvas.AttachBrush(brush);
    newImage->CanvasDrawImage(canvas, rect, Drawing::SamplingOptions());
    newImage->CanvasDrawImage(canvas, rect, Drawing::SamplingOptions());
    canvas.DetachBrush();

    MessageParcel parcel2;
    EXPECT_EQ(RSMarshallingHelper::Marshalling(parcel2, rsImage), true);
    std::shared_ptr<RSImage> newImage2;
    EXPECT_EQ(RSMarshallingHelper::Unmarshalling(parcel2, newImage2), true);

    RSImageCache::Instance().CachePixelMap(1, nullptr);
    RSImageCache::Instance().CachePixelMap(0, pixelMap);
    RSImageCache::Instance().CacheRenderDrawingImageByPixelMapId(1, nullptr);
    RSImageCache::Instance().CacheRenderDrawingImageByPixelMapId(0, nullptr);

    auto img = std::make_shared<Drawing::Image>();
    RSImageCache::Instance().CacheDrawingImage(0, img);

    EXPECT_EQ(RSImageCache::Instance().GetDrawingImageCache(0), nullptr);

    RSImageCache::Instance().IncreaseDrawingImageCacheRefCount(0);
    RSImageCache::Instance().pixelMapCache_.clear();
    RSImageCache::Instance().pixelMapIdRelatedDrawingImageCache_.clear();
}

/**
 * @tc.name: TestSetInnerRect
 * @tc.desc: Verify function TestSetInnerRect
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetInnerRect, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    auto innerRect = std::make_optional<Drawing::RectI>();
    rsImage->SetInnerRect(innerRect);
    EXPECT_NE(rsImage, nullptr);
}

/**
 * @tc.name: TestSetPaint
 * @tc.desc: Verify function TestSetPaint
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetPaint, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    ASSERT_NE(rsImage, nullptr);
    Drawing::Paint paint;
    rsImage->SetPaint(paint);
    EXPECT_EQ(rsImage->paint_, paint);
}

/**
 * @tc.name: Testdump
 * @tc.desc: Verify function Testdump
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, Testdump, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    auto innerRect = std::make_optional<Drawing::RectI>();
    ASSERT_NE(rsImage, nullptr);
    std::string desc = "dump ";
    rsImage->dump(desc, 0);
    EXPECT_NE(desc, "dump ");
}

/**
 * @tc.name: TestSetDynamicRangeMode
 * @tc.desc: Test RSImageRenderTest.SetDynamicRangeMode while dynamicRangeMode = 1
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetDynamicRangeMode, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    ASSERT_NE(rsImage, nullptr);
    constexpr uint32_t dynamicRangeMode = 1;
    rsImage->SetDynamicRangeMode(dynamicRangeMode);
    EXPECT_EQ(rsImage->dynamicRangeMode_, dynamicRangeMode);
}

/**
 * @tc.name: TestSetFitMatrix
 * @tc.desc: Test RSImageRenderTest.SetFitMatrix
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestSetFitMatrix, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    ASSERT_NE(rsImage, nullptr);
    Drawing::Matrix matrix;
    matrix.SetScaleTranslate(0.1, 0.1, 100, 100);
    rsImage->SetFitMatrix(matrix);
    EXPECT_EQ(rsImage->fitMatrix_.value(), matrix);
}

/**
 * @tc.name: TestGetFitMatrix
 * @tc.desc: Test RSImageRenderTest.GetFitMatrix
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestGetFitMatrix, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    ASSERT_NE(rsImage, nullptr);
    Drawing::Matrix matrix;
    matrix.SetScaleTranslate(0.1, 0.1, 100, 100);
    rsImage->fitMatrix_ = matrix;
    EXPECT_EQ(rsImage->GetFitMatrix(), matrix);
}

/**
 * @tc.name: TestaddImageMatrix001
 * @tc.desc: Test TestaddImageMatrix001.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestaddImageMatrix001, TestSize.Level1)
{
    RSImage image;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    Drawing::Rect rect;
    Drawing::Brush brush;
    image.SetImageFit(17);
    EXPECT_EQ(image.GetImageFit(), ImageFit::MATRIX);
}

/**
 * @tc.name: TestaddImageMatrix002
 * @tc.desc: Test TestaddImageMatrix002.
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestaddImageMatrix002, TestSize.Level1)
{
    RSImage image;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    bool isBackground = false;
    Drawing::Rect rect;
    Drawing::Brush brush;
    image.SetImageFit(17);
    Drawing::Matrix matrix;
    matrix.SetScaleTranslate(0.1, 0.1, 100, 100);
    image.SetFitMatrix(matrix);
    canvas.AttachBrush(brush);
    image.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), isBackground);
    canvas.DetachBrush();
    EXPECT_EQ(image.GetFitMatrix(), matrix);
}

/**
 * @tc.name: TestaddImageMatrixMarshalling
 * @tc.desc: Test TestaddImageMatrixMarshalling .
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestaddImageMatrixMarshalling, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    Drawing::Matrix matrix;
    matrix.SetScaleTranslate(0.1, 0.1, 100, 100);
    rsImage->SetFitMatrix(matrix);

    MessageParcel parcel;
    EXPECT_EQ(RSMarshallingHelper::Marshalling(parcel, rsImage), true);
    std::shared_ptr<RSImage> newImage;
    EXPECT_EQ(RSMarshallingHelper::Unmarshalling(parcel, newImage), true);
}

/**
 * @tc.name: TestGetAdaptiveImageInfoWithFrameRect002
 * @tc.desc: Verify function TestGetAdaptiveImageInfoWithFrameRect002
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestGetAdaptiveImageInfoWithFrameRect002, TestSize.Level1)
{
    Drawing::Rect frameRect;
    auto image = std::make_shared<RSImage>();
    image->imageFit_ = ImageFit::MATRIX;
    Drawing::Matrix matrix;
    matrix.SetScaleTranslate(0.1, 0.1, 100, 100);
    image->SetFitMatrix(matrix);
    EXPECT_EQ(
        image->GetAdaptiveImageInfoWithCustomizedFrameRect(frameRect).fitMatrix, matrix);
}

/**
 * @tc.name: TestLifeCycle003
 * @tc.desc: fLeft is invalid in TestLifeCycle003
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    float fLeft = -1.0f;
    float ftop = 1.0f;
    float fRight = 1.0f;
    float fBottom = 1.0f;
    rsImage.SetImageFit(0);
    Drawing::Rect rect { fLeft, ftop, fRight, fBottom };
    Drawing::Brush brush;
    std::shared_ptr<Media::PixelMap> pixelmap;
    rsImage.SetPixelMap(pixelmap);
    int width = 200;
    int height = 300;
    pixelmap = CreatePixelMap(width, height);
    EXPECT_NE(pixelmap, nullptr);
    rsImage.SetPixelMap(pixelmap);
    canvas.AttachBrush(brush);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), false);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(1);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(2);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(3);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(4);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(5);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(6);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(0);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(8);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    canvas.DetachBrush();
}

/**
 * @tc.name: TestLifeCycle004
 * @tc.desc: ftop is invalid in TestLifeCycle004
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    float fLeft = 1.0f;
    float ftop = -1.0f;
    float fRight = 1.0f;
    float fBottom = 1.0f;
    rsImage.SetImageFit(0);
    Drawing::Rect rect { fLeft, ftop, fRight, fBottom };
    Drawing::Brush brush;
    std::shared_ptr<Media::PixelMap> pixelmap;
    rsImage.SetPixelMap(pixelmap);
    int width = 200;
    int height = 300;
    pixelmap = CreatePixelMap(width, height);
    EXPECT_NE(pixelmap, nullptr);
    rsImage.SetPixelMap(pixelmap);
    canvas.AttachBrush(brush);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), false);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(1);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(2);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(3);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(4);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(5);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(6);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(0);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(8);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    canvas.DetachBrush();
}

/**
 * @tc.name: TestLifeCycle005
 * @tc.desc: fRight is invalid TestLifeCycle005
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    float fLeft = 1.0f;
    float ftop = 1.0f;
    float fRight = -1.0f;
    float fBottom = 1.0f;
    rsImage.SetImageFit(0);
    Drawing::Rect rect { fLeft, ftop, fRight, fBottom };
    Drawing::Brush brush;
    std::shared_ptr<Media::PixelMap> pixelmap;
    rsImage.SetPixelMap(pixelmap);
    int width = 200;
    int height = 300;
    pixelmap = CreatePixelMap(width, height);
    EXPECT_NE(pixelmap, nullptr);
    rsImage.SetPixelMap(pixelmap);
    canvas.AttachBrush(brush);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), false);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(1);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(2);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(3);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(4);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(5);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(6);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(0);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(8);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    canvas.DetachBrush();
}

/**
 * @tc.name: TestLifeCycle006
 * @tc.desc: fBottom is invalid in TestLifeCycle006
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    float fLeft = 1.0f;
    float ftop = 1.0f;
    float fRight = 1.0f;
    float fBottom = -1.0f;
    rsImage.SetImageFit(0);
    Drawing::Rect rect { fLeft, ftop, fRight, fBottom };
    Drawing::Brush brush;
    std::shared_ptr<Media::PixelMap> pixelmap;
    rsImage.SetPixelMap(pixelmap);
    int width = 200;
    int height = 300;
    pixelmap = CreatePixelMap(width, height);
    EXPECT_NE(pixelmap, nullptr);
    rsImage.SetPixelMap(pixelmap);
    canvas.AttachBrush(brush);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), false);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(1);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(2);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(3);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(4);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(5);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(6);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(0);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(8);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    canvas.DetachBrush();
}

/**
 * @tc.name: TestLifeCycle010
 * @tc.desc: canvas's rect is invalid in TestLifeCycle010
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestLifeCycle010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create RSMask by Gradient
     */
    RSImage rsImage;
    Drawing::Canvas drawingCanvas;
    RSPaintFilterCanvas canvas(&drawingCanvas);
    float fLeft = -2.0f;
    float ftop = -2.0f;
    float fRight = -1.0f;
    float fBottom = -1.0f;
    rsImage.SetImageFit(0);
    Drawing::Rect rect { fLeft, ftop, fRight, fBottom };
    Drawing::Brush brush;
    std::shared_ptr<Media::PixelMap> pixelmap;
    rsImage.SetPixelMap(pixelmap);
    int width = 200;
    int height = 300;
    pixelmap = CreatePixelMap(width, height);
    EXPECT_NE(pixelmap, nullptr);
    rsImage.SetPixelMap(pixelmap);
    canvas.AttachBrush(brush);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), false);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(1);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(2);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(3);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(4);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(5);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(6);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(0);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    rsImage.SetImageFit(8);
    rsImage.CanvasDrawImage(canvas, rect, Drawing::SamplingOptions(), true);
    canvas.DetachBrush();
}

/**
 * @tc.name: TestPurge001
 * @tc.desc: Verify function TestPurge001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestPurge001, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    int width = 200;
    int height = 300;
    uint64_t uniqueId = 10242048;
    auto pixelmap = CreatePixelMap(width, height);
    RSImageCache::Instance().CachePixelMap(uniqueId, pixelmap);
    rsImage->SetPixelMap(pixelmap);
    rsImage->uniqueId_ = uniqueId;
    rsImage->MarkRenderServiceImage();
    rsImage->MarkPurgeable();
    RSImageCache::Instance().IncreasePixelMapCacheRefCount(uniqueId);
    pixelmap.reset();
    rsImage->Purge();
    EXPECT_TRUE(rsImage->pixelMap_->IsUnMap());
    rsImage->DePurge();
    EXPECT_FALSE(rsImage->pixelMap_->IsUnMap());
    rsImage = nullptr;
    RSImageCache::Instance().ReleaseUniqueIdList();
}

/**
 * @tc.name: TestPurge002
 * @tc.desc: Verify function TestPurge002
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestPurge002, TestSize.Level1)
{
    auto rsImage1 = std::make_shared<RSImage>();
    auto rsImage2 = std::make_shared<RSImage>();
    int width = 200;
    int height = 300;
    uint64_t uniqueId = 10242047;
    auto pixelmap = CreatePixelMap(width, height);
    RSImageCache::Instance().CachePixelMap(uniqueId, pixelmap);

    rsImage1->SetPixelMap(pixelmap);
    rsImage1->uniqueId_ = uniqueId;
    rsImage1->MarkRenderServiceImage();
    rsImage1->MarkPurgeable();
    RSImageCache::Instance().IncreasePixelMapCacheRefCount(uniqueId);

    rsImage2->SetPixelMap(pixelmap);
    rsImage2->uniqueId_ = uniqueId;
    rsImage2->MarkRenderServiceImage();
    rsImage2->MarkPurgeable();
    RSImageCache::Instance().IncreasePixelMapCacheRefCount(uniqueId);
    pixelmap.reset();

    rsImage1->Purge();
    EXPECT_FALSE(rsImage1->pixelMap_->IsUnMap());

    rsImage1 = nullptr;
    rsImage2 = nullptr;
    RSImageCache::Instance().ReleaseUniqueIdList();
}

/**
 * @tc.name: TestPurge003
 * @tc.desc: Verify function TestPurge003
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestPurge003, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    int width = 200;
    int height = 300;
    uint64_t uniqueId = 10242046;
    auto pixelmap = CreatePixelMap(width, height);
    RSImageCache::Instance().CachePixelMap(uniqueId, pixelmap);
    rsImage->SetPixelMap(pixelmap);
    rsImage->uniqueId_ = uniqueId;
    rsImage->MarkRenderServiceImage();
    rsImage->MarkPurgeable();
    RSImageCache::Instance().IncreasePixelMapCacheRefCount(uniqueId);
    pixelmap.reset();
    rsImage->ConvertPixelMapToDrawingImage();
    rsImage->Purge();
    EXPECT_TRUE(rsImage->pixelMap_->IsUnMap());
    rsImage->DePurge();
    EXPECT_FALSE(rsImage->pixelMap_->IsUnMap());
    rsImage = nullptr;
    RSImageCache::Instance().ReleaseUniqueIdList();
}

/**
 * @tc.name: TestPurge004
 * @tc.desc: Verify function TestPurge004
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSImageRenderTest, TestPurge004, TestSize.Level1)
{
    auto rsImage = std::make_shared<RSImage>();
    int width = 200;
    int height = 300;
    uint64_t uniqueId = 10242045;
    auto pixelmap = CreatePixelMap(width, height);
    RSImageCache::Instance().CachePixelMap(uniqueId, pixelmap);
    rsImage->SetPixelMap(pixelmap);
    rsImage->uniqueId_ = uniqueId;
    rsImage->MarkRenderServiceImage();
    RSImageCache::Instance().IncreasePixelMapCacheRefCount(uniqueId);
    pixelmap.reset();
    rsImage->Purge();
    EXPECT_FALSE(rsImage->pixelMap_->IsUnMap());
    rsImage = nullptr;
    RSImageCache::Instance().ReleaseUniqueIdList();
}
} // namespace OHOS::Rosen
