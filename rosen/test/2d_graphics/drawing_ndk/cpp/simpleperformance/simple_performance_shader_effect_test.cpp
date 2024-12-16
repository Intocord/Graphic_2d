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


void SimplePerformanceShaderEffectCreateBlendShader::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    const uint32_t color = 0xFFFF0000;
    OH_Drawing_ShaderEffect* dstShaderEffect = OH_Drawing_ShaderEffectCreateColorShader(color);
    OH_Drawing_Point* startPt = OH_Drawing_PointCreate(NUM_20, NUM_20);
    OH_Drawing_Point* endPt = OH_Drawing_PointCreate(NUM_300, NUM_300);
    uint32_t colors[] = { 0xFFFFFFFF };
    float pos[] = { 0.0f, 1.0f };
    OH_Drawing_ShaderEffect* srcShaderEffect = OH_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, colors,
        pos, 1, OH_Drawing_TileMode::CLAMP);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ShaderEffect* shaderEffect = OH_Drawing_ShaderEffectCreateBlendShader(dstShaderEffect,
            srcShaderEffect, BLEND_MODE_SRC);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    OH_Drawing_ShaderEffectDestroy(dstShaderEffect);
    OH_Drawing_ShaderEffectDestroy(srcShaderEffect);
    OH_Drawing_PointDestroy(startPt);
    OH_Drawing_PointDestroy(endPt);
}