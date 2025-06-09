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

#include "simple_performance_pen_test.h"

#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>

#include "test_common.h"

const int NUM_100 = 100;
const float NUMF_2 = 2.0f;
const float NUMF_15 = 15.0f;

void SimplePerformancePenCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        OH_Drawing_PenDestroy(pen);
    }
}

void SimplePerformancePenCopy::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        pen = OH_Drawing_PenCopy(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetAlpha(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetAlpha(pen, NUMF_15);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetBlendMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetBlendMode(pen, BLEND_MODE_CLEAR);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenIsAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenIsAntiAlias(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetAntiAlias(pen, NUMF_15);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetColor(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    uint32_t color = 0xFF00FFFF;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetColor(pen, color);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetWidth(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetWidth(pen, NUMF_2);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetMiterLimit::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetMiterLimit(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetMiterLimit::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetMiterLimit(pen, NUMF_2);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetCap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetCap(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetCap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetCap(pen, LINE_FLAT_CAP);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetJoin::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetJoin(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetJoin::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetJoin(pen, LINE_MITER_JOIN);
    }
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetFilter(pen, filter);
    }

    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetFilter(pen, filter);
    }
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetShaderEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_ShaderEffect* effect = OH_Drawing_ShaderEffectCreateColorShader(0xFFFF0000);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetShaderEffect(pen, effect);
    }
    OH_Drawing_ShaderEffectDestroy(effect);
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    float intervals[] = { 1, 1, 1 };
    // 数组长度为3，间隔为1，偏移为0
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateDashPathEffect(intervals, 3, 0.0);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetPathEffect(pen, pathEffect);
    }
    OH_Drawing_PathEffectDestroy(pathEffect);
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenSetShadowLayer::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    // 阴影颜色为红色，阴影半径为3，阴影X轴偏移为3，阴影Y轴偏移为0
    OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(3.f, -3.f, 3.f, 0xFF00FF00);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetShadowLayer(pen, shadowLayer);
    }
    OH_Drawing_ShadowLayerDestroy(shadowLayer);
    OH_Drawing_PenDestroy(pen);
}

void SimplePerformancePenGetFillPath::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_Path* dst = OH_Drawing_PathCreate();
    OH_Drawing_Path* src = OH_Drawing_PathCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetFillPath(pen, dst, src, rect, matrix);
    }
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(dst);
    OH_Drawing_PathDestroy(src);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformancePenReset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenReset(pen);
    }
    OH_Drawing_PenDestroy(pen);
}
