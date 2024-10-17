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

#include "bitmap_test.h"

#include <cstdint>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

#include "common/log_common.h"
// BitmapCreate-BitmapBuild-相关配置接口全调用-BitmapDestroy循环调用
void StabilityBitmapCreate::OnTestStability(OH_Drawing_Canvas* canvas)
{
    uint32_t width = bitmapWidth_;
    uint32_t height = bitmapHeight_;
    void* pixels1 = new uint32_t[width * height];
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("BitmapCreate OnTestStability %{public}d", i);
        OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_BitmapFormat format = { colorFormat, DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        if (!bm) {
            DRAWING_LOGE("StabilityBitmapCreate OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_BitmapBuild(bm, width, height, &format);
        OH_Drawing_BitmapGetWidth(bm);
        OH_Drawing_BitmapGetHeight(bm);
        OH_Drawing_BitmapGetColorFormat(bm);
        OH_Drawing_BitmapGetAlphaFormat(bm);
        const void* pixels = OH_Drawing_BitmapGetPixels(bm);
        OH_Drawing_Image_Info info;
        OH_Drawing_BitmapGetImageInfo(bm, &info);
        //4 rgba
        OH_Drawing_BitmapReadPixels(bm, &info, pixels1, width * 4, 0, 0);
        OH_Drawing_CanvasDrawBitmap(canvas, bm, 0, 0);
        OH_Drawing_BitmapDestroy(bm);
    }
    delete[] pixels1;
}

// BitmapCreateFromPixels-相关配置接口全调用-BitmapDestroy循环
void StabilityBitmapCreateFromPixels::OnTestStability(OH_Drawing_Canvas* canvas)
{
    int32_t width = bitmapWidth_;
    int32_t height = bitmapHeight_;
    uint32_t* pixels = new uint32_t[width * height];
    for (int i = 0; i < width * height; i++) {
        pixels[i] = 0xFFFF0000;
    }
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBitmapCreateFromPixels OnTestStability %{public}d", i);
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_Image_Info imageInfo { width, height, colorFormat,
            DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        //4 rgba
        OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * 4);
        OH_Drawing_BitmapGetWidth(bm);
        OH_Drawing_BitmapGetHeight(bm);
        OH_Drawing_BitmapGetColorFormat(bm);
        OH_Drawing_BitmapGetAlphaFormat(bm);
        if (!bm) {
            // 会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            DRAWING_LOGE("StabilityBitmapCreateFromPixels OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_CanvasDrawBitmap(canvas, bm, 0, 0);
        const void* pixels1 = OH_Drawing_BitmapGetPixels(bm);
        OH_Drawing_BitmapDestroy(bm);
    }

    delete[] pixels;
}

// BitmapBuild多次循环调用
void StabilityBitmapInit::OnTestStability(OH_Drawing_Canvas* canvas)
{
    int32_t width = bitmapWidth_;
    int32_t height = bitmapHeight_;
    uint32_t* pixels = new uint32_t[width * height];
    for (int i = 0; i < width * height; i++) {
        pixels[i] = 0xFFFF0000;
    }
    OH_Drawing_Bitmap* bm = nullptr;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBitmapInit OnTestStability %{public}d", i);
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_BitmapFormat format = { colorFormat, DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        OH_Drawing_Image_Info imageInfo { width, height, colorFormat,
            DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        // 2 for test,rand true or false
        if (i % 2 == 0) {
            bm = OH_Drawing_BitmapCreate();
            OH_Drawing_BitmapBuild(bm, width, height, &format);
        } else {
            ////4 rgba, 会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            bm = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * 4);
        }
        OH_Drawing_BitmapGetWidth(bm);
        OH_Drawing_BitmapGetHeight(bm);
        OH_Drawing_BitmapGetColorFormat(bm);
        OH_Drawing_BitmapGetAlphaFormat(bm);
        if (!bm) {
            // 会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            DRAWING_LOGE("StabilityBitmapInit OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_CanvasDrawBitmap(canvas, bm, 0, 0);
        const void* pixels1 = OH_Drawing_BitmapGetPixels(bm);
        OH_Drawing_BitmapDestroy(bm);
        bm = nullptr;
    }
    delete[] pixels;
}

void StabilityBitmapRandInvoke::BitmapGetWidthTest(OH_Drawing_Bitmap* bitmap)
{
    OH_Drawing_BitmapGetWidth(bitmap);
}

void StabilityBitmapRandInvoke::BitmapGetHeightTest(OH_Drawing_Bitmap* bitmap){
    OH_Drawing_BitmapGetHeight(bitmap);
}

void StabilityBitmapRandInvoke::BitmapGetColorFormatTest(OH_Drawing_Bitmap* bitmap)
{
   OH_Drawing_BitmapGetColorFormat(bitmap);
}

void StabilityBitmapRandInvoke::BitmapGetAlphaFormatTest(OH_Drawing_Bitmap* bitmap)
{
    OH_Drawing_BitmapGetAlphaFormat(bitmap);
}

void StabilityBitmapRandInvoke::BitmapGetPixelsTest(OH_Drawing_Bitmap* bitmap)
{
    OH_Drawing_BitmapGetPixels(bitmap);
}

void StabilityBitmapRandInvoke::BitmapGetImageInfoTest(OH_Drawing_Bitmap* bitmap)
{
    OH_Drawing_Image_Info info;
    OH_Drawing_BitmapGetImageInfo(bitmap, &info);
}

void StabilityBitmapRandInvoke::BitmapReadPixelsTest(OH_Drawing_Bitmap* bitmap)
{
    uint32_t* pixels1 = new uint32_t[bitmapWidth_ * bitmapHeight_];
    OH_Drawing_Image_Info info;
    OH_Drawing_BitmapGetImageInfo(bitmap, &info);
    OH_Drawing_BitmapReadPixels(bitmap, &info, pixels1, bitmapWidth_ * 4, 0, 0);
    delete[] pixels1;
}

// Bitmap相关操作随机循环调用
void StabilityBitmapRandInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    int32_t width = bitmapWidth_;
    int32_t height = bitmapHeight_;
    uint32_t* pixels = new uint32_t[width * height];
    for (int i = 0; i < width * height; i++) {
        pixels[i] = 0xFFFF0000;
    }
    OH_Drawing_Bitmap* bm = nullptr;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBitmapRandInvoke OnTestStability %{public}d", i);
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_BitmapFormat format = { colorFormat, DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        OH_Drawing_Image_Info imageInfo { width, height, colorFormat,
            DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        // 2 for test,rand true or false
        if (i % 2 == 0) {
            bm = OH_Drawing_BitmapCreate();
            OH_Drawing_BitmapBuild(bm, width, height, &format);
        } else {
            // 4 rgba,会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            bm = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * 4);
        }
        TestRend rand;
        uint32_t funcIndexMax = OperateFunctionBitmapReadPixels;
        uint32_t index = rand.nextRangeU(0, funcIndexMax);
        handlers_[index](bm);
        if (!bm) {
            // 会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            DRAWING_LOGE("StabilityBitmapRandInvoke OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_CanvasDrawBitmap(canvas, bm, 0, 0);
        OH_Drawing_BitmapDestroy(bm);
        bm = nullptr;
    }
    delete[] pixels;
}

// ImageCreate-ImageBuildFromBitmap-ImageDestroy循环
void StabilityImageCreate::OnTestStability(OH_Drawing_Canvas* canvas)
{
    uint32_t width = bitmapWidth_;
    uint32_t height = bitmapHeight_;
    void* pixels1 = new uint32_t[width * height];
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityImageCreate %{public}d", i);
        OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_BitmapFormat format = { colorFormat, DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        if (!bm) {
            DRAWING_LOGE("StabilityImageCreate OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_BitmapBuild(bm, width, height, &format);
        OH_Drawing_Image* image = OH_Drawing_ImageCreate();
        OH_Drawing_ImageBuildFromBitmap(image, bm);
        OH_Drawing_ImageDestroy(image);
        OH_Drawing_BitmapDestroy(bm);
    }
    delete[] pixels1;
}

static void ImageRandInvoke(OH_Drawing_Image* image)
{
    TestRend rand;
    uint32_t funcIndexMax = 2;
    uint32_t index = rand.nextRangeU(0, funcIndexMax);
    switch (index) {
        case RAND_INDEX_0: {
            OH_Drawing_ImageGetWidth(image);
            break;
        }
        case RAND_INDEX_1: {
            OH_Drawing_ImageGetHeight(image);
            break;
        }
        case RAND_INDEX_2: {
            OH_Drawing_Image_Info info;
            OH_Drawing_ImageGetImageInfo(image, &info);
            break;
        }
        default:
            break;
    }
}

// ImageCreate-相关配置接口全调用-ImageDestroy循环
void StabilityImageInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    uint32_t width = bitmapWidth_;
    uint32_t height = bitmapHeight_;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityImageInvoke %{public}d", i);
        OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_BitmapFormat format = { colorFormat, DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        if (!bm) {
            DRAWING_LOGE("StabilityImageInvoke OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_BitmapBuild(bm, width, height, &format);
        OH_Drawing_Image* image = OH_Drawing_ImageCreate();
        OH_Drawing_ImageBuildFromBitmap(image, bm);
        OH_Drawing_ImageGetWidth(image);
        OH_Drawing_ImageGetHeight(image);
        OH_Drawing_Image_Info info;
        OH_Drawing_ImageGetImageInfo(image, &info);
        OH_Drawing_ImageDestroy(image);
        OH_Drawing_BitmapDestroy(bm);
    }
}

// Image相关操作接口随机循环调用
void StabilityImageRandInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    int32_t width = bitmapWidth_;
    int32_t height = bitmapHeight_;
    uint32_t* pixels = new uint32_t[width * height];
    for (int i = 0; i < width * height; i++) {
        pixels[i] = 0xFFFF0000;
    }
    OH_Drawing_Bitmap* bm = nullptr;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBitmapRandInvoke OnTestStability %{public}d", i);
        OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
        OH_Drawing_BitmapFormat format = { colorFormat, DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        OH_Drawing_Image_Info imageInfo { width, height, colorFormat,
            DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
        // 2 for test,rand true or false
        if (i % 2 == 0) {
            bm = OH_Drawing_BitmapCreate();
            OH_Drawing_BitmapBuild(bm, width, height, &format);
        } else {
            // 4 rgba,会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            bm = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * 4);
        }
        if (!bm) {
            // 会存在报错，format，colorFormat会存在不匹配的情况，正常现象
            DRAWING_LOGE("StabilityBitmapRandInvoke OnTestStability error, bitmap empty", i);
            continue;
        }
        OH_Drawing_Image* image = OH_Drawing_ImageCreate();
        OH_Drawing_ImageBuildFromBitmap(image, bm);
        ImageRandInvoke(image);
        OH_Drawing_ImageDestroy(image);
        OH_Drawing_BitmapDestroy(bm);
        bm = nullptr;
    }
    delete[] pixels;
}
