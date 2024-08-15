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

#include "pen_is_anti_alias.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void PenIsAntialias::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff00ff00); // 0xff00ff00 color
    OH_Drawing_PenSetWidth(pen, 10);         // 10 pen's width
    OH_Drawing_PenSetAntiAlias(pen, true);
    DRAWING_LOGI("PenIsAntiAlias antialias1 is %{public}d", OH_Drawing_PenIsAntiAlias(pen));
    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(400, 400, 500, 500); // 400, 400, 500, 500 rectangular parameter
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenSetAntiAlias(pen, false);
    DRAWING_LOGI("PenIsAntiAlias antialias2 is %{public}d", OH_Drawing_PenIsAntiAlias(pen));
    OH_Drawing_Rect *rect2 = OH_Drawing_RectCreate(200, 200, 300, 300); // 200, 200, 300, 300 rectangular parameter
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    OH_Drawing_CanvasDetachPen(canvas);

    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_PenDestroy(pen);
}

void PenIsAntialias::OnTestPerformance(OH_Drawing_Canvas *canvas) {}