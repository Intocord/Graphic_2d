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

#include <gtest/gtest.h>

#include "render/rs_image_cache.h"
#include "platform/common/rs_log.h"
#include "image/image.h"
#include "pixel_map.h"
#include "render/rs_pixel_map_util.h"
#include "render/rs_image.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSImageCacheTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSImageCacheTest::SetUpTestCase() {}
void RSImageCacheTest::TearDownTestCase() {}

void RSImageCacheTest::SetUp() {}
void RSImageCacheTest::TearDown() {}

HWTEST_F(RSImageCacheTest, Singleton001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest Singleton001 start";

    auto& instance1 = RSImageCache::Instance();
    auto& instance2 = RSImageCache::Instance();
    EXPECT_EQ(&instance1, &instance2);

    GTEST_LOG_(INFO) << "RSImageCacheTest Singleton001 start";
}

/**
 * @tc.name: DrawingImageCache001
 * @tc.desc: Verify the GetDrawingImageCache
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, DrawingImageCache001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest DrawingImageCache001 start";

    auto& instance = RSImageCache::Instance();
    const uint64_t UNADDED_ID = 100;
    EXPECT_EQ(instance.GetDrawingImageCache(UNADDED_ID), nullptr);

    GTEST_LOG_(INFO) << "RSImageCacheTest DrawingImageCache001 start";
}

/**
 * @tc.name: DrawingImageCache002
 * @tc.desc: Verify the CacheDrawingImage && GetDrawingImageCache
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, DrawingImageCache002, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest DrawingImageCache002 start";

    auto& instance = RSImageCache::Instance();
    std::map<uint64_t, std::shared_ptr<Drawing::Image>>  imgMap;
    for (uint64_t uniqueId = 1;uniqueId < 16;uniqueId++) {
        auto img = std::make_shared<Drawing::Image>();
        instance.CacheDrawingImage(uniqueId, img);
        imgMap[uniqueId] = img;
    }
    for (const auto& pair : imgMap) {
        EXPECT_EQ(pair.second, instance.GetDrawingImageCache(pair.first));
    }

    GTEST_LOG_(INFO) << "RSImageCacheTest DrawingImageCache002 start";
}

/**
 * @tc.name: ModifyDrawingImageCacheRefCount001
 * @tc.desc: Verify the ReleaseDrawingImageCache
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, ModifyDrawingImageCacheRefCount001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyDrawingImageCacheRefCount001 start";

    auto& instance = RSImageCache::Instance();
    const uint64_t ADDED_ID = 200;
    auto img = std::make_shared<Drawing::Image>();
    instance.CacheDrawingImage(ADDED_ID, img);
    EXPECT_EQ(instance.GetDrawingImageCache(ADDED_ID), img);
    instance.IncreaseDrawingImageCacheRefCount(ADDED_ID);
    instance.ReleaseDrawingImageCache(ADDED_ID);
    EXPECT_EQ(instance.GetDrawingImageCache(ADDED_ID), nullptr);

    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyDrawingImageCacheRefCount001 start";
}

/**
 * @tc.name: ModifyDrawingImageCacheRefCount002
 * @tc.desc: Verify the IncreaseDrawingImageCacheRefCount && ReleaseDrawingImageCache
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, ModifyDrawingImageCacheRefCount002, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyDrawingImageCacheRefCount002 start";

    auto& instance = RSImageCache::Instance();
    const uint64_t ADDED_ID = 300;
    auto img = std::make_shared<Drawing::Image>();
    instance.CacheDrawingImage(ADDED_ID, img);
    for (uint64_t count = 0;count < 10;count++) {
        instance.IncreaseDrawingImageCacheRefCount(ADDED_ID);
    }
    for (uint64_t count = 0;count < 9;count++) {
        instance.ReleaseDrawingImageCache(ADDED_ID);
        EXPECT_NE(instance.GetDrawingImageCache(ADDED_ID), nullptr);
    }
    instance.ReleaseDrawingImageCache(ADDED_ID);
    EXPECT_EQ(instance.GetDrawingImageCache(ADDED_ID), nullptr);

    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyDrawingImageCacheRefCount002 start";
}

/**
 * @tc.name: CachePixelMap001
 * @tc.desc: Verify the GetPixelMapCache
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, CachePixelMap001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest CachePixelMap001 start";

    auto& instance = RSImageCache::Instance();
    const uint64_t UNADDED_ID = 400;
    EXPECT_EQ(instance.GetPixelMapCache(UNADDED_ID), nullptr);

    GTEST_LOG_(INFO) << "RSImageCacheTest CachePixelMap001 start";
}

/**
 * @tc.name: CachePixelMap002
 * @tc.desc: Verify the GetPixelMapCache && CachePixelMap
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, CachePixelMap002, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest CachePixelMap002 start";

    auto& instance = RSImageCache::Instance();
    std::map<uint64_t, std::shared_ptr<Media::PixelMap>>  pixelMap;
    for (uint64_t uniqueId = 1;uniqueId < 16;uniqueId++) {
        auto pixel = std::make_shared<Media::PixelMap>();
        instance.CachePixelMap(uniqueId, pixel);
        pixelMap[uniqueId] = pixel;
    }
    for (const auto& pair : pixelMap) {
        EXPECT_EQ(pair.second, instance.GetPixelMapCache(pair.first));
    }

    GTEST_LOG_(INFO) << "RSImageCacheTest CachePixelMap002 start";
}

/**
 * @tc.name: ModifyPixelMapCacheRefCount001
 * @tc.desc: Verify the ReleasePixelMapCache
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, ModifyPixelMapCacheRefCount001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyPixelMapCacheRefCount001 start";

    auto& instance = RSImageCache::Instance();
    const uint64_t ADDED_ID = 500;
    auto pixel = std::make_shared<Media::PixelMap>();
    instance.CachePixelMap(ADDED_ID, pixel);
    EXPECT_EQ(instance.GetPixelMapCache(ADDED_ID), pixel);
    instance.IncreasePixelMapCacheRefCount(ADDED_ID);
    instance.ReleasePixelMapCache(ADDED_ID);
    EXPECT_EQ(instance.GetPixelMapCache(ADDED_ID), nullptr);

    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyPixelMapCacheRefCount001 start";
}

/**
 * @tc.name: ModifyPixelMapCacheRefCount001
 * @tc.desc: Verify the ReleasePixelMapCache && IncreasePixelMapCacheRefCount
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, ModifyPixelMapCacheRefCount002, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyPixelMapCacheRefCount002 start";

    auto& instance = RSImageCache::Instance();
    const uint64_t ADDED_ID = 600;
    auto pixel = std::make_shared<Media::PixelMap>();
    instance.CachePixelMap(ADDED_ID, pixel);
    for (uint64_t count = 0;count < 10;count++) {
        instance.IncreasePixelMapCacheRefCount(ADDED_ID);
    }
    for (uint64_t count = 0;count < 9;count++) {
        instance.ReleasePixelMapCache(ADDED_ID);
        EXPECT_NE(instance.GetPixelMapCache(ADDED_ID), nullptr);
    }
    instance.ReleasePixelMapCache(ADDED_ID);
    EXPECT_EQ(instance.GetPixelMapCache(ADDED_ID), nullptr);

    GTEST_LOG_(INFO) << "RSImageCacheTest ModifyPixelMapCacheRefCount002 start";
}

/**
 * @tc.name: RenderDrawingImageByPixelMapId001
 * @tc.desc: Verify CacheRenderDrawingImageByPixelMapId && GetRenderDrawingImageCacheByPixelMapId
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, RenderDrawingImageByPixelMapId001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest RenderDrawingImageByPixelMapId001 start";

    auto& instance = RSImageCache::Instance();
    auto img = std::make_shared<Drawing::Image>();
    const uint64_t ADDED_ID = 700;
    const pid_t P_ID = 1000;
    instance.CacheRenderDrawingImageByPixelMapId(ADDED_ID, img, P_ID);
    EXPECT_EQ(img, instance.GetRenderDrawingImageCacheByPixelMapId(ADDED_ID, P_ID));

    const uint64_t P_ID1 = 1001;
    EXPECT_EQ(nullptr, instance.GetRenderDrawingImageCacheByPixelMapId(ADDED_ID, P_ID1));

    const uint64_t ADDED_ID1 = 701;
    EXPECT_EQ(nullptr, instance.GetRenderDrawingImageCacheByPixelMapId(ADDED_ID1, P_ID));

    GTEST_LOG_(INFO) << "RSImageCacheTest RenderDrawingImageByPixelMapId001 start";
}

/**
 * @tc.name: RenderDrawingImageByPixelMapId002
 * @tc.desc: Verify ReleaseDrawingImageCacheByPixelMapId
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, RenderDrawingImageByPixelMapId002, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest RenderDrawingImageByPixelMapId002 start";

    auto& instance = RSImageCache::Instance();
    auto img = std::make_shared<Drawing::Image>();
    auto pixel = std::make_shared<Media::PixelMap>();
    const uint64_t ADDED_ID = 800;
    const pid_t P_ID = 2000;

    instance.CachePixelMap(ADDED_ID, pixel);
    instance.CacheRenderDrawingImageByPixelMapId(ADDED_ID, img, P_ID);
    instance.IncreasePixelMapCacheRefCount(ADDED_ID);
    instance.ReleasePixelMapCache(ADDED_ID);
    EXPECT_EQ(nullptr, instance.GetPixelMapCache(ADDED_ID));
    EXPECT_EQ(nullptr, instance.GetRenderDrawingImageCacheByPixelMapId(ADDED_ID, P_ID));

    GTEST_LOG_(INFO) << "RSImageCacheTest RenderDrawingImageByPixelMapId002 start";
}

static bool GenAstcHeader(uint8_t* header, size_t blockSize, size_t width, size_t height)
{
    if (header == nullptr) {
        return false;
    }
    uint8_t* tmp = header;
    *tmp++ = ASTC_MAGIC_0;
    *tmp++ = ASTC_MAGIC_1;
    *tmp++ = ASTC_MAGIC_2;
    *tmp++ = ASTC_MAGIC_3;
    *tmp++ = static_cast<uint8_t>(blockSize);
    *tmp++ = static_cast<uint8_t>(blockSize);
    // 1 means 3D block size
    *tmp++ = 1;
    *tmp++ = width & MASKBITS_FOR_8BIT;
    *tmp++ = (width >> ASTC_1TH_BYTES) & MASKBITS_FOR_8BIT;
    *tmp++ = (width >> ASTC_2TH_BYTES) & MASKBITS_FOR_8BIT;
    *tmp++ = height & MASKBITS_FOR_8BIT;
    *tmp++ = (height >> ASTC_1TH_BYTES) & MASKBITS_FOR_8BIT;
    *tmp++ = (height >> ASTC_2TH_BYTES) & MASKBITS_FOR_8BIT;
    // astc support 3D, for 2D,the 3D size is 1
    *tmp++ = 1;
    *tmp++ = 0;
    *tmp++ = 0;
    return true;
}

static bool ConstructAstcBody(uint8_t* astcBody, size_t& blockNums, const uint8_t* astcBlockPart)
{
    if (astcBody == nullptr || astcBlockPart == nullptr) {
        return false;
    }

    uint8_t* astcBuf = astcBody;
    for (size_t blockIdx = 0; blockIdx < blockNums; blockIdx++) {
        if (memcpy_s(astcBuf, ASTC_PER_BLOCK_BYTES, astcBlockPart, ASTC_PER_BLOCK_BYTES) != 0) {
            return false;
        }
        astcBuf += ASTC_PER_BLOCK_BYTES;
    }
    return true;
}

static void ConstructPixelAstc(std::unique_ptr<PixelMap>& pixelMap, uint8_t** dataIn)
{
    uint32_t errorCode = 0;
    SourceOptions opts;
    size_t width = 256; // ASTC width 256
    size_t height = 256; // ASTC height 256
    // 4 means ASTC compression format is 4x4
    size_t blockNum = ((width + 4 - 1) / 4) * ((height + 4 - 1) / 4);
    // 16 means ASTC per block bytes and header bytes
    size_t size = blockNum * 16 + 16;
    uint8_t* data = (uint8_t*)malloc(size);

    // 4 means blockSize
    if (!GenAstcHeader(data, 4, width, height)) {
        GTEST_LOG_(INFO) << "GenAstcHeader failed";
    }
    //  16 means header bytes
    if (!ConstructAstcBody(data + 16, blockNum, ASTC_BLOCK4X4_FIT_SUT_ASTC_EXAMPLE0)) {
        GTEST_LOG_(INFO) << "ConstructAstcBody failed";
    }

    std::unique_ptr<ImageSource> imageSource = ImageSource::CreateImageSource(data, size, opts, errorCode);
    ASSERT_EQ(errorCode, SUCCESS);
    ASSERT_NE(imageSource.get(), nullptr);

    DecodeOptions decodeOpts;
    pixelMap = imageSource->CreatePixelMap(decodeOpts, errorCode);
    ASSERT_EQ(errorCode, SUCCESS);
    *dataIn = data;
}

/**
 * @tc.name: RSPixelMapUtil001
 * @tc.desc: Verify RSPixelMapUtil
 * @tc.type:FUNC
 */
HWTEST_F(RSImageCacheTest, RSPixelMapUtil001, TestSize.Level1) {
    GTEST_LOG_(INFO) << "RSImageCacheTest RenderDrawingImageByPixelMapId002 start";
    std::unique_ptr<PixelMap> pixelAstc = std::unique_ptr<PixelMap>();
    uint8_t* data = nullptr;
    ConstructPixelAstc(pixelAstc, &data);
    ASSERT_NE(pixelAstc.get(), nullptr);
    Drawing::Rect src = {0, 0, 256, 256}; // ASTC width 256, height 256
    Drawing::Rect dst = {0, 0, 256, 256}; // ASTC width 256, height 256
    Drawing::Canvas canvas(256, 256); // canvas width 256, height 256
    pixelAstc->rotate(45); // rotate 45 degrees
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::FILL);
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::NONE);
    pixelAstc->scale(0.5, 0.5); // scale to 50%
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::FILL);
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::NONE);
    pixelAstc->crop(0, 0, 128, 128); // crop to 128x128
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::FILL);
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::NONE);
    pixelAstc->flip(true, false);
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::FILL);
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::NONE);
    pixelAstc->translate(10, 10); // translate 10 pixels in x and y direction
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::FILL);
    RSPixelMapUtil::TransformDataSetForAstc(pixelAstc, src, dst, canvas, ImageFit::NONE);
    GTEST_LOG_(INFO) << "RSImageCacheTest RenderDrawingImageByPixelMapId002 start";
}
}
}
