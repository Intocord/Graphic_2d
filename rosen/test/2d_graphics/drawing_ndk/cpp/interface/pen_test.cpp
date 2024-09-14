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

#include "pen_test.h"

#include <multimedia/image_framework/image_pixel_map_mdk.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>

#include "test_common.h"

#include "common/log_common.h"

const int NUM_100 = 100;
const float NUMF_2 = 2.0f; 
const float NUMF_15 = 15.0f; 

void PenCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = nullptr;
    for (int i = 0; i < testCount_; i++) {
        pen = OH_Drawing_PenCreate();
    }
    OH_Drawing_PenDestroy(pen);
}

void PenCopy::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        pen = OH_Drawing_PenCopy(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetAlpha(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetAlpha(pen, NUMF_15);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetBlendMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetBlendMode(pen, BLEND_MODE_CLEAR);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenIsAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenIsAntiAlias(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetAntiAlias(pen, NUMF_15);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetColor(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    uint32_t color = 0xFF00FFFF;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetColor(pen, color);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetWidth(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetWidth(pen, NUMF_2);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetMiterLimit::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetMiterLimit(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetMiterLimit::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetMiterLimit(pen, NUMF_2);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetCap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetCap(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetCap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetCap(pen, LINE_FLAT_CAP);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetJoin::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetJoin(pen);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetJoin::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetJoin(pen, LINE_MITER_JOIN);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetFilter(pen, filter);
    }
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_FilterDestroy(filter);
}

void PenGetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenGetFilter(pen, filter);
    }
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_FilterDestroy(filter);
}

void PenSetShaderEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_ShaderEffect* effect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetShaderEffect(pen, effect);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PathEffect* path = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetPathEffect(pen, path);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenSetShadowLayer::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_ShadowLayer* shadow = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenSetShadowLayer(pen, shadow);
    }
    OH_Drawing_PenDestroy(pen);
}

void PenGetFillPath::OnTestPerformance(OH_Drawing_Canvas* canvas)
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

void PenReset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PenReset(pen);
    }
    OH_Drawing_PenDestroy(pen);
}
