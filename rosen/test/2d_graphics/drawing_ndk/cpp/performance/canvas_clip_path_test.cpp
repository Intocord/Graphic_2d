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

const int G_SIZE_X = 1000;
const int G_SIZE_Y = 1000;
const int G_FIFTY = 50;
const int G_TEN = 10;
const int G_TWO = 2;
const int G_TWENTY = 20;
const int G_FIVE = 5;
const int G_EIGHT = 180;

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
    for (int j = 1; j <= G_SIZE_X; j++) {
        for (int i = 0; i < G_SIZE_Y; i++) {
            int x = rand.nextUScalar1() * G_TWO;
            OH_Drawing_PathLineTo(path, i * G_TWO + x, (i % G_TWO) * G_TWO + G_TWO * (j - 1));
        }
        OH_Drawing_PathMoveTo(path, 0, G_TWO * j);
    }
    OH_Drawing_CanvasDrawPath(canvas, path);
    int drawCount = 20;
    for (int i = 0; i < drawCount; i++) {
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
    for (int j = 0; j < G_FIFTY; j++) {
        for (int i = 0; i < G_FIFTY; i++) {
            OH_Drawing_PathMoveTo(path, (i + 1) * G_TWENTY, G_FIVE + j * G_TEN);
            OH_Drawing_PathArcTo(path, i * G_TWENTY, j * G_TEN, (i + 1) * G_TWENTY, (j + 1) * G_TEN, 0, G_EIGHT);
            OH_Drawing_PathQuadTo(path, G_TEN + i * G_TWENTY, j * G_TEN, (i + 1) * G_TWENTY, G_FIVE + j * G_TEN);
        }
        OH_Drawing_CanvasDrawPath(canvas, path);
    }
    int drawCount = 25;
    for (int j = 0; j < drawCount; j++) {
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