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

#include "canvas_draw_shadow_test.h"
#include "common/drawing_type.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>
#include <native_drawing/drawing_text_typography.h>

#include "performance.h"
#include "test_common.h"

const int G_FOUR = 4;
const int G_TWO = 2;
const int G_SIZE = 1000;
const int G_HUNDRED = 100;
const int G_EIGHT = 180;
const int G_ZERO = 0;
const float G_FIFTY = 50.f;
const float G_HUNDRED_F = 100.f;

void CanvasDrawShadowLineOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    if (drawingType == DRAWING_TYPE_ATTACH_BOTH) {
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DRAWING_TYPE_ATTACH_PEN) {
        OH_Drawing_CanvasDetachBrush(canvas);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DRAWING_TYPE_ATTACH_BRUSH) {
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }
    OH_Drawing_Point3D planeParams;
    OH_Drawing_Point3D devLightPos;
    planeParams.x = G_ZERO;
    planeParams.y = G_ZERO;
    planeParams.z = G_FIFTY;
    devLightPos.x = G_HUNDRED_F;
    devLightPos.y = G_HUNDRED_F;
    devLightPos.z = G_HUNDRED_F;
    float lightRadius = G_FIFTY;
    uint32_t ambientColor = 0x19000000;
    uint32_t spotColor = 0x40000000;
    OH_Drawing_CanvasShadowFlags flag = SHADOW_FLAGS_ALL;
    TestRend rand = TestRend();
    for (int j = 1; j <= testCount; j++) {
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_PathMoveTo(path, 0, G_TWO * (j - 1));
        for (int i = 0; i <= G_SIZE; i++) {
            int x = rand.nextUScalar1() * G_TWO;
            OH_Drawing_PathLineTo(path, i * G_TWO + x, (i % G_TWO) * G_TWO + G_TWO * (j - 1));
        }
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_CanvasDrawShadow(canvas, path, planeParams, devLightPos, lightRadius, ambientColor, spotColor, flag);
        OH_Drawing_PathDestroy(path);
    }
    DESTROY_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_PenDestroy(pen);
}

void CanvasDrawShadowCurveOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    if (drawingType == DRAWING_TYPE_ATTACH_BOTH) {
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DRAWING_TYPE_ATTACH_PEN) {
        OH_Drawing_CanvasDetachBrush(canvas);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DRAWING_TYPE_ATTACH_BRUSH) {
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }

    OH_Drawing_Point3D planeParams;
    OH_Drawing_Point3D devLightPos;
    planeParams.x = G_ZERO;
    planeParams.y = G_ZERO;
    planeParams.z = G_FIFTY;
    devLightPos.x = G_HUNDRED_F;
    devLightPos.y = G_HUNDRED_F;
    devLightPos.z = G_HUNDRED_F;
    float lightRadius = G_FIFTY;
    uint32_t ambientColor = 0x19000000;
    uint32_t spotColor = 0x40000000;
    OH_Drawing_CanvasShadowFlags flag = SHADOW_FLAGS_ALL;

    for (int j = 0; j < testCount; j++) {
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        for (int i = 0; i < G_HUNDRED; i++) {
            OH_Drawing_PathMoveTo(path, (i + 1) * G_FOUR, 1 + j * G_TWO);
            OH_Drawing_PathArcTo(path, i * G_FOUR, j * G_TWO, (i + 1) * G_FOUR, (j + 1) * G_TWO, 0, G_EIGHT);
            OH_Drawing_PathQuadTo(path, G_TWO + i * G_FOUR, j * G_TWO, (i + 1) * G_FOUR, 1 + j * G_TWO);
        }
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_CanvasDrawShadow(canvas, path, planeParams, devLightPos, lightRadius, ambientColor, spotColor, flag);
        OH_Drawing_PathDestroy(path);
    }
    DESTROY_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_PenDestroy(pen);
}

void CanvasDrawShadowLine::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawShadowLineOnTestPerformance(canvas, DRAWING_TYPE_ATTACH_BOTH, testCount_);
}

void CanvasDrawShadowLinePen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawShadowLineOnTestPerformance(canvas, DRAWING_TYPE_ATTACH_PEN, testCount_);
}

void CanvasDrawShadowLineBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawShadowLineOnTestPerformance(canvas, DRAWING_TYPE_ATTACH_BRUSH, testCount_);
}

void CanvasDrawShadowCurve::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawShadowCurveOnTestPerformance(canvas, DRAWING_TYPE_ATTACH_BOTH, testCount_);
}

void CanvasDrawShadowCurvePen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawShadowCurveOnTestPerformance(canvas, DRAWING_TYPE_ATTACH_PEN, testCount_);
}

void CanvasDrawShadowCurveBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawShadowCurveOnTestPerformance(canvas, DRAWING_TYPE_ATTACH_BRUSH, testCount_);
}