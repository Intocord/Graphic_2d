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

#include "simple_performance_color_test.h"

#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_color_space.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>

#include "test_common.h"

void SimplePerformanceColorFilterCreateBlendMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(0x11, BLEND_MODE_DST_ATOP);
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

void SimplePerformanceColorFilterCreateCompose::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ColorFilter* colorFilter1 = OH_Drawing_ColorFilterCreateBlendMode(0xFF, BLEND_MODE_DST_ATOP);
    OH_Drawing_ColorFilter* colorFilter2 = OH_Drawing_ColorFilterCreateBlendMode(0x11, BLEND_MODE_DST_ATOP);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateCompose(colorFilter1, colorFilter2);
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
    OH_Drawing_ColorFilterDestroy(colorFilter1);
    OH_Drawing_ColorFilterDestroy(colorFilter2);
}

void SimplePerformanceColorFilterCreateMatrix::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float colorMatrix[20] = { 1, 0, 0, 0, 0, // 1, 0, 0, 0, 0, 颜色矩阵参数
        0, 1, 0, 0, 0,                       // 0, 1, 0, 0, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0,                   // 0, 0, 0.5, 0.5, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0 };                 // 0, 0, 0.5, 0.5, 0 颜色矩阵参数
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateMatrix(colorMatrix);
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

void SimplePerformanceColorFilterCreateLinearToSrgbGamma::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateLinearToSrgbGamma();
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

void SimplePerformanceColorFilterCreateSrgbGammaToLinear::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateSrgbGammaToLinear();
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

void SimplePerformanceColorFilterCreateLuma::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateLuma();
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

void SimplePerformanceColorSpaceCreateSrgb::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorSpace* colorSpace = OH_Drawing_ColorSpaceCreateSrgb();
        OH_Drawing_ColorSpaceDestroy(colorSpace);
    }
}

void SimplePerformanceColorSpaceCreateSrgbLinear::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorSpace* colorSpace = OH_Drawing_ColorSpaceCreateSrgbLinear();
        OH_Drawing_ColorSpaceDestroy(colorSpace);
    }
}

void SimplePerformanceColorSetArgb::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ColorSetArgb(255, 0, 255, 0); // 255, 0, 255, 0 颜色参数
    }
}
