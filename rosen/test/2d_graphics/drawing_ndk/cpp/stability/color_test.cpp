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

#include "color_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_color_space.h>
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

// ColorFilterCreateBlendMode-ColorFilterDestroy循环
void StabilityColorFilterCreateBlendMode::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorFilterCreateBlendMode OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(
            rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

// ColorFilterCreateCompose-ColorFilterDestroy循环
void StabilityColorFilterCreateCompose::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorFilterCreateCompose OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter1 = OH_Drawing_ColorFilterCreateBlendMode(
            rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
        OH_Drawing_ColorFilter* colorFilter2 = OH_Drawing_ColorFilterCreateBlendMode(
            rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateCompose(colorFilter1, colorFilter2);
        OH_Drawing_ColorFilterDestroy(colorFilter);
        OH_Drawing_ColorFilterDestroy(colorFilter1);
        OH_Drawing_ColorFilterDestroy(colorFilter2);
    }
}

// ColorFilterCreateMatrix-ColorFilterDestroy循环
void StabilityColorFilterCreateMatrix::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    float colorMatrix[20] = { 1, 0, 0, 0, 0, // 1, 0, 0, 0, 0, 颜色矩阵参数
        0, 1, 0, 0, 0,                       // 0, 1, 0, 0, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0,                   // 0, 0, 0.5, 0.5, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0 };                 // 0, 0, 0.5, 0.5, 0 颜色矩阵参数
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorFilterCreateMatrix OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter = colorFilter = OH_Drawing_ColorFilterCreateMatrix(colorMatrix);
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}
// ColorFilterCreateLinearToSrgbGamma-ColorFilterDestroy循环
void StabilityColorFilterCreateLinearToSrgbGamma::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorFilterCreateLinearToSrgbGamma OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateLinearToSrgbGamma();
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

// ColorFilterCreateSrgbGammaToLinear-ColorFilterDestroy循环
void StabilityColorFilterCreateSrgbGammaToLinear::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorFilterCreateSrgbGammaToLinear OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateSrgbGammaToLinear();
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

void StabilityColorFilterCreateLuma::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorFilterCreateLuma OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateLuma();
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
}

// ColorSpaceCreateSrgb-ColorSpaceDestroy循环
void StabilityColorSpaceCreateSrgb::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorSpaceCreateSrgb OnTestStability %{public}d", i);
        OH_Drawing_ColorSpace* colorSpace = OH_Drawing_ColorSpaceCreateSrgb();
        OH_Drawing_ColorSpaceDestroy(colorSpace);
    }
}

// ColorSpaceCreateSrgbLinear-ColorSpaceDestroy循环
void StabilityColorSpaceCreateSrgbLinear::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityColorSpaceCreateSrgbLinear OnTestStability %{public}d", i);
        OH_Drawing_ColorSpace* colorSpace = OH_Drawing_ColorSpaceCreateSrgbLinear();
        OH_Drawing_ColorSpaceDestroy(colorSpace);
    }
}
