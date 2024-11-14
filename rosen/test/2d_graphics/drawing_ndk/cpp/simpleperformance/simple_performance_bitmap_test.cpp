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

#include "simple_performance_bitmap_test.h"

#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>

#include "test_common.h"

void SimplePerformanceBitmapReadPixels::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    const unsigned int width = 100;  // 100 宽度
    const unsigned int height = 100; // 100 高度
    OH_Drawing_Bitmap* cBitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_Image_Info imageInfo { width, height, fCT, fAT };
    void* pixels = new uint32_t[width * height];
    bool resTrue = false;
    // 将位图中的矩形区域像素数据读取到指定的内存缓冲区中,循环攻击此接口
    for (int i = 0; i < testCount_; i++) {
        resTrue = OH_Drawing_BitmapReadPixels(cBitmap, &imageInfo, pixels, width * 4, 0, 0); // 4目标像素数据每行的字节数
    }
    // 释放
    if (pixels != nullptr) {
        delete[] reinterpret_cast<uint32_t*>(pixels);
        pixels = nullptr;
    }
    OH_Drawing_BitmapDestroy(cBitmap);
}

void SimplePerformanceBitmapBuild::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    int32_t w = 128; // 128 宽度
    int32_t h = 128; // 128 高度
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat cFormat { COLOR_FORMAT_ARGB_4444, ALPHA_FORMAT_OPAQUE };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapBuild(bm, w, h, &cFormat);
    }
    OH_Drawing_BitmapDestroy(bm);
}

void SimplePerformanceBitmapCreateFromPixels::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    int32_t w = 256; // 256 宽度
    int32_t h = 256; // 256 高度
    OH_Drawing_Image_Info imageInfo { w, h, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat cFormat{COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE};
    OH_Drawing_BitmapBuild(bitmap, 200, 200, &cFormat); // 200 宽度 200 高度
    void* pixels = OH_Drawing_BitmapGetPixels(bitmap);
    uint32_t rowBytes = w * h * 4; // 4 目标像素数据每行的字节数
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Bitmap* bitmapT = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, rowBytes);
        OH_Drawing_BitmapDestroy(bitmapT);
    }
    OH_Drawing_BitmapDestroy(bitmap);
}

void SimplePerformanceBitmapCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
        OH_Drawing_BitmapDestroy(bm);
    }
}

void SimplePerformanceBitmapGetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapGetWidth(bm);
    }
    OH_Drawing_BitmapDestroy(bm);
}

void SimplePerformanceBitmapGetHeight::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapGetHeight(bm);
    }
    OH_Drawing_BitmapDestroy(bm);
}

void SimplePerformanceBitmapGetPixels::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapGetPixels(bm);
    }
    OH_Drawing_BitmapDestroy(bm);
}

void SimplePerformanceBitmapGetColorFormat::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapGetColorFormat(bm);
    }
    OH_Drawing_BitmapDestroy(bm);
}

void SimplePerformanceBitmapGetAlphaFormat::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapGetAlphaFormat(bm);
    }
    OH_Drawing_BitmapDestroy(bm);
}

void SimplePerformanceBitmapGetImageInfo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    OH_Drawing_Image_Info imageInfo;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BitmapGetImageInfo(bm, &imageInfo);
    }
    OH_Drawing_BitmapDestroy(bm);
}