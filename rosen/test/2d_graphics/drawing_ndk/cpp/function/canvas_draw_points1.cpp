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

#include "canvas_draw_points1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_point.h>
#include "common/log_common.h"

void CanvasDrawPoints1::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff0000ff);
    OH_Drawing_PenSetWidth(pen, 10);   // 10 pen's width
    OH_Drawing_Point2D points[2];      // 2 点个数
    points[0].x = 50;                  // 50 x-coordinate
    points[0].y = 50;                  // 50 y-coordinate
    points[1].x = 100;                 // 100 x-coordinate
    points[1].y = 100;                 // 100 y-coordinate
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPoints(canvas, OH_Drawing_PointMode::POINT_MODE_POINTS, 2, points); // 2 number of points
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}

void CanvasDrawPoints1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}