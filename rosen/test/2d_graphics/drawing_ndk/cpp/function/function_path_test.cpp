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

#include <cstdint>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_types.h>

#include "common/log_common.h"

const int PEN_WIDTH = 5;
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为1
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为2
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为3
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CW
void PathAddRectWithInitialCornerArgs::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    float left = 0;
    float top = 0;
    float right = 100;
    float bottom = 100;
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, pathDirection_, start_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathAddRectWithInitialCornerArgs OnTestFunction %{public}d %{public}d", pathDirection_, start_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

// OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，全部画布外
void PathAddRectWithInitialCornerCanvasPosition::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    uint32_t start = 0;
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left_, top_, right_, bottom_);
    OH_Drawing_PathDirection pathDirection = PATH_DIRECTION_CCW;
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, pathDirection, start);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI(
        "PathAddRectWithInitialCornerCanvasPosition OnTestFunction %{public}d %{public}d %{public}d %{public}d", left_,
        top_, right_, bottom_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

// OH_Drawing_PathRCubicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRCubicTo接口绘制图形，全部画布外
void PathRCubicToHalfCanvasPosition::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathRCubicTo(path, ctrlX1_, ctrlY1_, ctrlX2_, ctrlY2_, endX_, endY_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRCubicToHalfCanvasPosition OnTestFunction %{public}d %{public}d %{public}d %{public}d %{public}d "
                 "%{public}d",
        ctrlX1_, ctrlY1_, ctrlX2_, ctrlY2_, endX_, endY_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是小于等于0的数
// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是1
// OH_Drawing_PathRConicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRConicTo接口绘制图形，全部画布外
void PathRConicToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathRConicTo(path, ctrlX_, ctrlY_, endX_, endY_, weight_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRConicToTest OnTestFunction %{public}d %{public}d %{public}d %{public}d %{public}d", ctrlX_,
        ctrlY_, endX_, endY_, weight_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRQuadTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRQuadTo接口绘制图形，全部画布外
void PathRQuadToCanvasPosition::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathRQuadTo(path, ctrlX_, ctrlY_, endX_, endY_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRQuadToCanvasPosition OnTestFunction %{public}d %{public}d", ctrlX_, ctrlY_, endX_, endY_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRLineTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRLineTo接口绘制图形，全部画布外
void PathRLineToCanvasPosition::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathRMoveTo(path, moveX_, moveY_);
    OH_Drawing_PathRLineTo(path, lineX_, lineY_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRLineToCanvasPosition OnTestFunction %{public}d %{public}d %{public}d %{public}d", moveX_, moveY_,
        lineX_, lineY_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathRMoveTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRMoveTo接口绘制图形，全部画布外
void PathRMoveToCanvasPosition::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathRMoveTo(path, moveX_, moveY_);
    OH_Drawing_PathRLineTo(path, lineX_, lineY_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathRMoveToCanvasPosition OnTestFunction %{public}d %{public}d %{public}d %{public}d", moveX_, moveY_,
        lineX_, lineY_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathConicTo接口正常入参验证第六个参数是小于等于0的数
// OH_Drawing_PathConicTo接口正常入参验证第六个参数是1
// OH_Drawing_PathConicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathConicTo接口绘制图形，全部画布外
void PathConicToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathConicTo(path, ctrlX_, ctrlY_, endX_, endY_, weight_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathConicToTest OnTestFunction %{public}d %{public}d %{public}d %{public}d %{public}d", ctrlX_,
        ctrlY_, endX_, endY_, weight_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

// OH_Drawing_PathArcTo接口正常入参验证第七个参数为负数
// OH_Drawing_PathArcTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathArcTo接口绘制图形，全部画布外
void PathArcToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_PathArcTo(path, x1_, y1_, x2_, y2_, startDeg_, sweepDeg_);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("PathArcToTest OnTestFunction %{public}d %{public}d %{public}d %{public}d %{public}d %{public}d", x1_,
        y1_, x2_, y2_, startDeg_, sweepDeg_);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}