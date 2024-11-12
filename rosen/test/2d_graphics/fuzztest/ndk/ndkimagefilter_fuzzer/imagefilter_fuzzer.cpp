/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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

#include "imagefilter_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#include "drawing_bitmap.h"
#include "drawing_color_filter.h"
#include "drawing_image_filter.h"
#include "drawing_rect.h"


namespace OHOS {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t TILE_MODE_ENUM_SIZE = 4;
constexpr uint32_t MAX_ROW_BYTES = 10000;
constexpr uint32_t PATH_FIX = 6;
constexpr uint32_t PATH_FOUR = 4;
} // namespace

namespace Drawing {
void NativeImageFilterTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateLinearToSrgbGamma();
    float sigmaX = GetObject<float>();
    float sigmaY = GetObject<float>();
    uint32_t tileMode = GetObject<uint32_t>();
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateBlur(sigmaX, sigmaY,
        static_cast<OH_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), nullptr);
    OH_Drawing_ImageFilter* imageFilterTwo = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter, imageFilter);
    OH_Drawing_ImageFilter* imageFilterThree = OH_Drawing_ImageFilterCreateFromColorFilter(nullptr, imageFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_ImageFilterDestroy(imageFilterTwo);
    OH_Drawing_ImageFilterDestroy(imageFilterThree);
}

void NativeImageFilterFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    OH_Drawing_Bitmap* bitmap = nullptr;
    OH_Drawing_ImageFilter* background = nullptr;
    OH_Drawing_ImageFilter* foreground = nullptr;
    
    background = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    bitmap = OH_Drawing_BitmapCreate();
    background = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);

    uint32_t width = GetObject<uint32_t>() % MAX_ROW_BYTES;
    uint32_t height = GetObject<uint32_t>() % MAX_ROW_BYTES;
    int32_t enum_1 = GetObject<int32_t>();
    OH_Drawing_BitmapFormat bitmapFormat { static_cast<OH_Drawing_ColorFormat>(enum_1 % PATH_FIX),
        static_cast<OH_Drawing_AlphaFormat>(enum_1 % PATH_FOUR) };
    OH_Drawing_BitmapBuild(bitmap, width, height, &bitmapFormat);
    background = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);

    OH_Drawing_Rect* srcRect = nullptr;
    OH_Drawing_Rect* dstRect = nullptr;
    foreground = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);

    const uint32_t right1 = GetObject<uint32_t>() % MAX_ROW_BYTES;
    const uint32_t bottom1 = GetObject<uint32_t>() % MAX_ROW_BYTES;
    dstRect = OH_Drawing_RectCreate(0, 0, right1, bottom1);
    foreground = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);
    OH_Drawing_ImageFilterDestroy(foreground);
    foreground = nullptr;

    const uint32_t right2 = GetObject<uint32_t>() % MAX_ROW_BYTES;
    const uint32_t bottom2 = GetObject<uint32_t>() % MAX_ROW_BYTES;
    srcRect = OH_Drawing_RectCreate(0, 0, right2, bottom2);
    foreground = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);

    OH_Drawing_ImageFilter* imageFilter = nullptr;
    OH_Drawing_BlendMode blendMode = OH_Drawing_BlendMode::BLEND_MODE_SCREEN;
    imageFilter = OH_Drawing_ImageFilterCreateFromBlend(blendMode, nullptr, foreground);
    imageFilter = OH_Drawing_ImageFilterCreateFromBlend(blendMode, background, nullptr);
    imageFilter = OH_Drawing_ImageFilterCreateFromBlend(blendMode, background, foreground);
    OH_Drawing_ImageFilterDestroy(background);
    background = nullptr;
    OH_Drawing_ImageFilterDestroy(foreground);
    foreground = nullptr;
    OH_Drawing_ImageFilterDestroy(imageFilter);
    imageFilter = nullptr;
    OH_Drawing_BitmapDestroy(bitmap);
    bitmap = nullptr;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::NativeImageFilterTest(data, size);
    OHOS::Rosen::Drawing::NativeImageFilterFuzzTest001(data, size);
    return 0;
}
