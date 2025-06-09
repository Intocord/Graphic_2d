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

#include "simple_performance_shader_effect_test.h"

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

const int NUM_2 = 2;
const int NUM_10 = 10;
const int NUM_20 = 20;
const int NUM_30 = 30;
const int NUM_40 = 40;
const int NUM_50 = 50;
const int NUM_300 = 300;
const float NUMF_10 = 10.0f;
const float NUMF_5 = 5.0f;

void SimplePerformanceShaderEffectCreateLinearGradient::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* startPt = OH_Drawing_PointCreate(NUM_20, NUM_20);
    OH_Drawing_Point* endPt = OH_Drawing_PointCreate(NUM_300, NUM_300);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_20, NUM_20, NUM_300, NUM_300); // 创建一个矩形
    uint32_t colors[] = { 0xFFFFFFFF };
    float pos[] = { 0.0f, 1.0f };
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, colors, pos, NUM_2,
            OH_Drawing_TileMode::CLAMP);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PointDestroy(startPt);
    OH_Drawing_PointDestroy(endPt);
}

void SimplePerformanceShaderEffectCreateRadialGradient::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* centerPt = OH_Drawing_PointCreate(NUM_20, NUM_20);
    float pos[] = { 0.0f, 1.0f };
    uint32_t colors[] = { 0xFFFFFFFF }; // 白色到黑色的渐变
    uint32_t size = NUM_20;
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_50, NUM_50, NUM_300, NUM_300); // 创建一个矩形
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateRadialGradient(centerPt, NUM_20, colors, pos, size,
            OH_Drawing_TileMode::CLAMP);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_PointDestroy(centerPt);
}

void SimplePerformanceShaderEffectCreateImageShader::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_SamplingOptions* option = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NONE);

    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreateTranslation(100, 100); // 100 平移
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_20, NUM_50, NUM_300, NUM_300);
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateImageShader(image, OH_Drawing_TileMode::CLAMP,
            OH_Drawing_TileMode::CLAMP, option, matrix);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_SamplingOptionsDestroy(option);
}

void SimplePerformanceShaderEffectCreateSweepGradient::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* centerPt = OH_Drawing_PointCreate(NUM_20, NUM_20);
    int fCount = NUM_50;
    float positions[NUM_50];

    positions[0] = 0.0f;
    positions[1] = 0.1f; // 0.1 位置值
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    uint32_t colors[] = { 0xFFFFFFFF };
    for (int i = 2; i < fCount; ++i) {
        positions[i] = static_cast<float>(i) / (fCount - 1.0f); // 1.0 边界值 -1
    }
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_20, NUM_50, NUM_300, NUM_300);
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateSweepGradient(centerPt, colors, positions, fCount,
            OH_Drawing_TileMode::CLAMP);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PointDestroy(centerPt);
    OH_Drawing_BrushDestroy(brush);
}

void SimplePerformanceShaderEffectCreateLinearGradientWithLocalMatrix::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    uint32_t colors[] = { 0xFFFFFFFF };
    float pos = NUMF_10;
    OH_Drawing_Point2D startPt = { NUM_10, NUM_20 };
    OH_Drawing_Point2D endPt = { NUM_40, NUM_30 };
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(&startPt, &endPt, colors, &pos,
            NUM_10, OH_Drawing_TileMode::CLAMP, matrix);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceShaderEffectCreateRadialGradientWithLocalMatrix::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    uint32_t colors[] = { 0xFFFFFFFF };
    float pos = NUMF_10;
    OH_Drawing_Point2D startPt = { NUM_10, NUM_20 };
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(&startPt, NUMF_10, colors, &pos,
            NUM_10, OH_Drawing_TileMode::CLAMP, matrix);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceShaderEffectCreateColorShader::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateColorShader(NUM_10);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
}

void SimplePerformanceShaderEffectCreateTwoPointConicalGradient::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    uint32_t colors[] = { 0xFFFFFFFF };
    float pos = NUMF_10;
    OH_Drawing_Point2D startPt = { NUM_10, NUM_20 };
    OH_Drawing_Point2D endPt = { NUM_40, NUM_30 };
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_ShaderEffect* shaderEffect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        shaderEffect = OH_Drawing_ShaderEffectCreateTwoPointConicalGradient(&startPt, NUMF_5, &endPt, NUMF_5, colors,
            &pos, NUM_10, OH_Drawing_TileMode::CLAMP, matrix);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_MatrixDestroy(matrix);
}