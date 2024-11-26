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

#include "canvas_clip_path_test.h"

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

#include "performance.h"
#include "test_common.h"

#include "common/drawing_type.h"

const int g_Sizex = 1000;
const int g_Sizey = 1000;
const int g_Fifty = 50;
const int g_Ten = 10;
const int g_Two = 2;
const int g_Twenty = 20;
const int g_Five = 5;
const int g_Eight = 180;

void PerformanceCanvasClipPathLine(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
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

    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 0, 0);
    TestRend rand = TestRend();
    for (int j = 1; j <= g_Sizex; j++) {
        for (int i = 0; i < g_Sizey; i++) {
            int x = rand.nextUScalar1() * g_Two;
            OH_Drawing_PathLineTo(path, i * g_Two + x, (i % g_Two) * g_Two + g_Two * (j - 1));
        }
        OH_Drawing_PathMoveTo(path, 0, g_Two * j);
    }
    OH_Drawing_CanvasDrawPath(canvas, path);

    for (int i = 0; i < testCount; i++) {
        OH_Drawing_CanvasClipPath(canvas, path, OH_Drawing_CanvasClipOp::INTERSECT, true);
    }

    DESTROY_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_PenDestroy(pen);
}

void PerformanceCanvasClipPathCurve(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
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

    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int j = 0; j < g_Fifty; j++) {
        for (int i = 0; i < g_Fifty; i++) {
            OH_Drawing_PathMoveTo(path, (i + 1) * g_Twenty, g_Five + j * g_Ten);
            OH_Drawing_PathArcTo(path, i * g_Twenty, j * g_Ten, (i + 1) * g_Twenty, (j + 1) * g_Ten, 0, g_Eight);
            OH_Drawing_PathQuadTo(path, g_Ten + i * g_Twenty, j * g_Ten, (i + 1) * g_Twenty, g_Five + j * g_Ten);
        }
        OH_Drawing_CanvasDrawPath(canvas, path);
    }
    for (int j = 0; j < testCount; j++) {
        OH_Drawing_CanvasClipPath(canvas, path, OH_Drawing_CanvasClipOp::INTERSECT, true);
    }

    DESTROY_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_PenDestroy(pen);
}

void CanvasClipPathLine::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCanvasClipPathLine(canvas, DRAWING_TYPE_ATTACH_BOTH, testCount_);
}

void CanvasClipPathLinePen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCanvasClipPathLine(canvas, DRAWING_TYPE_ATTACH_PEN, testCount_);
}

void CanvasClipPathLineBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCanvasClipPathLine(canvas, DRAWING_TYPE_ATTACH_BRUSH, testCount_);
}

void CanvasClipPathCurve::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCanvasClipPathCurve(canvas, DRAWING_TYPE_ATTACH_BOTH, testCount_);
}

void CanvasClipPathCurvePen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCanvasClipPathCurve(canvas, DRAWING_TYPE_ATTACH_PEN, testCount_);
}

void CanvasClipPathCurveBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCanvasClipPathCurve(canvas, DRAWING_TYPE_ATTACH_BRUSH, testCount_);
}