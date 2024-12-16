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

#include "simple_performance_image_filter_test.h"

#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_image_filter.h>
#include <native_drawing/drawing_rect.h>

#include "test_common.h"

const float NUMF_15 = 15.0f;


void SimplePerformanceImageFilterCreateComposeImageFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    // 红绿矩形分别通过颜色过滤器和红色过滤器展现不同的效果
    // 创建模糊滤波器
    float blurSigmaX = 10.0f;
    float blurSigmaY = 10.0f;
    OH_Drawing_ImageFilter* blurFilter = OH_Drawing_ImageFilterCreateBlur(blurSigmaX, blurSigmaY, CLAMP, nullptr);
    // 创建颜色滤波器以去掉红色
    float colorMatrix[20] = {
        0, 0, 0, 0, 0, // 红色通道的输出
        0, 1, 0, 0, 0, // 绿色通道的输出保持不变
        0, 0, 1, 0, 0, // 蓝色通道的输出保持不变
        0, 0, 0, 1, 0  // alpha 通道保持不变
    };
    OH_Drawing_ColorFilter* redRemovalFilter = OH_Drawing_ColorFilterCreateMatrix(colorMatrix);
    OH_Drawing_ImageFilter* colorFilter = OH_Drawing_ImageFilterCreateFromColorFilter(redRemovalFilter, nullptr);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageFilterCreateComposeImageFilter(colorFilter, blurFilter);
    }
    OH_Drawing_ImageFilterDestroy(blurFilter);
    OH_Drawing_ImageFilterDestroy(colorFilter);
    OH_Drawing_ColorFilterDestroy(redRemovalFilter);
}

void SimplePerformanceImageFilterCreateOffsetImageFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    // 设置偏移量
    float dx = 15.0f; // x 方向偏移 15 像素
    float dy = 10.0f; // y 方向偏移 10 像素
    // 创建一个矩形，定义 offset 的应用区域
    OH_Drawing_Rect* cropRect = OH_Drawing_RectCreate(200, 100, 250, 200);
    // 创建偏移图像滤镜
    float blurSigmaX = 10.0f;
    float blurSigmaY = 10.0f;
    OH_Drawing_ImageFilter* inputFilter = OH_Drawing_ImageFilterCreateBlur(blurSigmaX, blurSigmaY, CLAMP, nullptr);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageFilterCreateOffsetImageFilter(dx, dy, inputFilter, cropRect);
    }
    OH_Drawing_RectDestroy(cropRect);
    OH_Drawing_ImageFilterDestroy(inputFilter);
}

void SimplePerformanceImageFilterCreateShaderImageFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    // 创建绿色的图像滤镜
    OH_Drawing_ShaderEffect* shaderEffect =
        OH_Drawing_ShaderEffectCreateColorShader(OH_Drawing_ColorSetArgb(0xFF, 0x00, 0xFF, 0x00));
    // 创建一个矩形，定义 Shader 的应用区域
    OH_Drawing_Rect* cropRect = OH_Drawing_RectCreate(200, 100, 250, 200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageFilter* image = OH_Drawing_ImageFilterCreateShaderImageFilter(shaderEffect, cropRect);
        OH_Drawing_ImageFilterDestroy(image);
    }
    OH_Drawing_RectDestroy(cropRect);
    OH_Drawing_ShaderEffectDestroy(shaderEffect);
}

void SimplePerformanceImageFilterCreateFromBitmap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ImageFilter* imageFilter = nullptr;
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        imageFilter = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    }
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_BitmapDestroy(bitmap);
}

void SimplePerformanceImageFilterCreateFromBitmapWithRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ImageFilter* imageFilter = nullptr;
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_Rect* srcRect = OH_Drawing_RectCreate(0, 0, 10, 10); // 0, 0, 10, 10 创建矩形
    OH_Drawing_Rect* dstRect = OH_Drawing_RectCreate(0, 0, 10, 10); // 0, 0, 10, 10 创建矩形
    for (int i = 0; i < testCount_; i++) {
        imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);
    }
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_RectDestroy(srcRect);
    OH_Drawing_RectDestroy(dstRect);
}

void SimplePerformanceImageFilterCreateFromBlend::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ImageFilter* imageFilter = nullptr;
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BlendMode blendMode = OH_Drawing_BlendMode::BLEND_MODE_SCREEN;
    OH_Drawing_ImageFilter* background = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    OH_Drawing_ImageFilter* foreground = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    for (int i = 0; i < testCount_; i++) {
        imageFilter = OH_Drawing_ImageFilterCreateFromBlend(&blendMode, background, foreground);
    }
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_ImageFilterDestroy(background);
    OH_Drawing_ImageFilterDestroy(foreground);
    OH_Drawing_BitmapDestroy(bitmap);
}
