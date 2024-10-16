/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "function/function_path_test.h"
#include "common/log_common.h"
#include <cstdint>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_types.h>

const int PEN_WIDTH = 5;

void PathAddRectWithInitialCorner(OH_Drawing_Canvas *canvas, uint32_t start)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float left = 0;
    float top = 0;
    float right = 100;
    float bottom = 100;
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(left, top, right, bottom);
    OH_Drawing_PathDirection pathDirection = PATH_DIRECTION_CW;
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, pathDirection, start);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathAddRectWithInitialCorner OnTestFunction %{public}d", start);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为1
void PathAddRectWithInitialCornerOne::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    uint32_t start = 1;
    PathAddRectWithInitialCorner(canvas, start);
}

// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为2
void PathAddRectWithInitialCornerTwo::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    uint32_t start = 2;
    PathAddRectWithInitialCorner(canvas, start);
}

// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为3
void PathAddRectWithInitialCornerThree::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    uint32_t start = 3;
    PathAddRectWithInitialCorner(canvas, start);
}

// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CW
void PathAddRectWithInitialCornerFour::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float left = 0;
    float top = 0;
    float right = 100;
    float bottom = 100;
    uint32_t start = 0;
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(left, top, right, bottom);
    OH_Drawing_PathDirection pathDirection = PATH_DIRECTION_CW;
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, pathDirection, start);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathAddRectWithInitialCornerFour OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

// OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，一半画布内，一半画布外
void PathAddRectWithInitialCornerHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float left = -50;
    float top = 0;
    float right = 50;
    float bottom = 100;
    uint32_t start = 0;
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(left, top, right, bottom);
    OH_Drawing_PathDirection pathDirection = PATH_DIRECTION_CCW;
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, pathDirection, start);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathAddRectWithInitialCornerHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

// OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，全部画布外
void PathAddRectWithInitialCornerCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float left = -200;
    float top = -200;
    float right = -100;
    float bottom = -100;
    uint32_t start = 0;
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(left, top, right, bottom);
    OH_Drawing_PathDirection pathDirection = PATH_DIRECTION_CCW;
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, pathDirection, start);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathAddRectWithInitialCornerCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

// OH_Drawing_PathRCubicTo接口绘制图形，一半画布内，一半画布外
void PathRCubicToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX1 = -200;
    float ctrlY1 = -200;
    float ctrlX2 = -150;
    float ctrlY2 = -150;
    float endX = 200;
    float endY = 200;
    OH_Drawing_PathRCubicTo(path, ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRCubicToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRCubicTo接口绘制图形，全部画布外
void PathRCubicToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX1 = -200;
    float ctrlY1 = -200;
    float ctrlX2 = -130;
    float ctrlY2 = -130;
    float endX = -10;
    float endY = -10;
    OH_Drawing_PathRCubicTo(path, ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRCubicToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是小于等于0的数
void PathRConicToTestArgsOne::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = 100;
    float ctrlY = 100;
    float endX = 200;
    float endY = 200;
    float weight = 0;
    OH_Drawing_PathRConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRConicToTestArgsOne OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是1
void PathRConicToTestArgsTwo::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = 100;
    float ctrlY = 100;
    float endX = 200;
    float endY = 150;
    float weight = 1;
    OH_Drawing_PathRConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRConicToTestArgsTwo OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRConicTo接口绘制图形，一半画布内，一半画布外
void PathRConicToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = -100;
    float ctrlY = -100;
    float endX = 80;
    float endY = 100;
    float weight = 1;
    OH_Drawing_PathRConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRConicToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRConicTo接口绘制图形，全部画布外
void PathRConicToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = -200;
    float ctrlY = -200;
    float endX = -150;
    float endY = -100;
    float weight = 1;
    OH_Drawing_PathRConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRConicToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRQuadTo接口绘制图形，一半画布内，一半画布外
void PathRQuadToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = -200;
    float ctrlY = -200;
    float endX = 150;
    float endY = 100;
    OH_Drawing_PathRQuadTo(path, ctrlX, ctrlY, endX, endY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRQuadToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRQuadTo接口绘制图形，全部画布外
void PathRQuadToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = -200;
    float ctrlY = -200;
    float endX = -150;
    float endY = -100;
    float x = 0;
    float y = 0;
    OH_Drawing_PathMoveTo(path, x, y);
    OH_Drawing_PathRQuadTo(path, ctrlX, ctrlY, endX, endY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRQuadToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRLineTo接口绘制图形，一半画布内，一半画布外
void PathRLineToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float moveX = -100;
    float moveY = -100;
    float lineX = 300;
    float lineY = 300;
    OH_Drawing_PathRMoveTo(path, moveX, moveY);
    OH_Drawing_PathRLineTo(path, lineX, lineY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRLineToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRLineTo接口绘制图形，全部画布外
void PathRLineToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float moveX = -200;
    float moveY = -200;
    float lineX = -100;
    float lineY = -100;
    OH_Drawing_PathRMoveTo(path, moveX, moveY);
    OH_Drawing_PathRLineTo(path, lineX, lineY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRLineToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRMoveTo接口绘制图形，一半画布内，一半画布外
void PathRMoveToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float moveX = 200;
    float moveY = 200;
    float lineX = -200;
    float lineY = -200;
    OH_Drawing_PathRMoveTo(path, moveX, moveY);
    OH_Drawing_PathRLineTo(path, lineX, lineY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRMoveToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRMoveTo接口绘制图形，全部画布外
void PathRMoveToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float moveX = -100;
    float moveY = -100;
    float lineX = -200;
    float lineY = -200;
    OH_Drawing_PathRMoveTo(path, moveX, moveY);
    OH_Drawing_PathRLineTo(path, lineX, lineY);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRMoveToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathConicTo接口正常入参验证第六个参数是小于等于0的数
void PathConicToTestArgsOne::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = 100;
    float ctrlY = 400;
    float endX = 400;
    float endY = 500;
    float weight = 0;
    OH_Drawing_PathConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathConicToTestArgsOne OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathConicTo接口正常入参验证第六个参数是1
void PathConicToTestArgsTwo::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = 100;
    float ctrlY = 400;
    float endX = 400;
    float endY = 500;
    float weight = 1;
    OH_Drawing_PathConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathConicToTestArgsTwo OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathConicTo接口绘制图形，一半画布内，一半画布外
void PathConicToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = -100;
    float ctrlY = -100;
    float endX = 180;
    float endY = 100;
    float weight = 1;
    OH_Drawing_PathConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathConicToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathConicTo接口绘制图形，全部画布外
void PathConicToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float ctrlX = -100;
    float ctrlY = -100;
    float endX = -180;
    float endY = -160;
    float weight = 1;
    OH_Drawing_PathConicTo(path, ctrlX, ctrlY, endX, endY, weight);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathConicToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathArcTo接口正常入参验证第七个参数为负数
void PathArcToTestArgs::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float x1 = 100;
    float y1 = 100;
    float x2 = 300;
    float y2 = 400;
    float startDeg = 0;
    float sweepDeg = -180;
    OH_Drawing_PathArcTo(path, x1, y1, x2, y2, startDeg, sweepDeg);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathArcToTestArgs OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathArcTo接口绘制图形，一半画布内，一半画布外
void PathArcToHalfCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float x = -100;
    float y = -100;
    float x1 = 300;
    float y1 = 400;
    float startDeg = 0;
    float sweepDeg = -180;
    OH_Drawing_PathArcTo(path, x, y, x1, y1, startDeg, sweepDeg);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathArcToHalfCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathArcTo接口绘制图形，全部画布外
void PathArcToCanvasOutSide::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float x = -100;
    float y = -100;
    float x1 = -300;
    float y1 = -400;
    float startDeg = 0;
    float sweepDeg = -180;
    OH_Drawing_PathArcTo(path, x, y, x1, y1, startDeg, sweepDeg);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathArcToCanvasOutSide OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}