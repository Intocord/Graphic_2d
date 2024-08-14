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

#include "canvas_clip_round_rect1.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include "common/log_common.h"
#include "dm/drawbitmaprect.h"

void CanvasClipRoundRect1::OnTestFunction(OH_Drawing_Canvas *canvas) {
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xff0000ff);                       // 0xff00ff00 color
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 rectangular parameter
    OH_Drawing_RoundRect *roundrect =
        OH_Drawing_RoundRectCreate(rect, 20, 20); // 20, 20 the radius of the rounded corner
    OH_Drawing_CanvasClipRoundRect(canvas, roundrect, DIFFERENCE, true);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRoundRect(canvas, roundrect);
    OH_Drawing_CanvasDetachBrush(canvas);

    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundrect);
    OH_Drawing_BrushDestroy(brush);
}

void CanvasClipRoundRect1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}