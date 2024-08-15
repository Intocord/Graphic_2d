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

#include "canvas_draw_oval1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_path.h>
#include "common/log_common.h"

void CanvasDrawOval1::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 300, 300); // 100, 100, 300, 300 左上右下
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_PathAddOval(path, rect, PATH_DIRECTION_CW);
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff0000ff); // 0xff00ff00 color
    OH_Drawing_PenSetWidth(pen, 10);         // 10 pen's width
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawOval(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}

void CanvasDrawOval1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}