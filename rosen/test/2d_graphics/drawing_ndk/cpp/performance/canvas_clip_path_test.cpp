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

const int gSizeX = 1000;
const int gSizeY = 1000;
const int gFifty = 50;
const int gTen = 10;
const int gTwo = 2;
const int gTwenty = 20;
const int gFive = 5;
const int gEight = 180;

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
    for (int j = 1; j <= gSizeX; j++) {
        for (int i = 0; i < gSizeY; i++) {
            int x = rand.nextUScalar1() * gTwo;
            OH_Drawing_PathLineTo(path, i * gTwo + x, (i % gTwo) * gTwo + gTwo * (j - 1));
        }
        OH_Drawing_PathMoveTo(path, 0, gTwo * j);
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
    for (int j = 0; j < gFifty; j++) {
        for (int i = 0; i < gFifty; i++) {
            OH_Drawing_PathMoveTo(path, (i + 1) * gTwenty, gFive + j * gTen);
            OH_Drawing_PathArcTo(path, i * gTwenty, j * gTen, (i + 1) * gTwenty, (j + 1) * gTen, 0, gEight);
            OH_Drawing_PathQuadTo(path, gTen + i * gTwenty, j * gTen, (i + 1) * gTwenty, gFive + j * gTen);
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