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

#include "canvas_reset_matrix1.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_matrix.h>
#include "common/log_common.h"

void CanvasResetMatrix1::OnTestFunction(OH_Drawing_Canvas *canvas) {
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff0000ff); // 0xff0000ff color
    OH_Drawing_PenSetWidth(pen, 10.0);       // 10 pen's width
    OH_Drawing_Matrix *matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixPreRotate(matrix, 45, 100, 100); /* // 45 rotation angle  100, 100 rotation starting point*/
    OH_Drawing_CanvasSetMatrix(canvas, matrix);
    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 rectangular parameter
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasResetMatrix(canvas);
    OH_Drawing_Rect *rect2 = OH_Drawing_RectCreate(200, 100, 300, 200); // 200, 100, 300, 200 rectangular parameter
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_PenDestroy(pen);
}

void CanvasResetMatrix1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}