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

#include "canvas_is_clip_empty.h"
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include "common/log_common.h"

void CanvasIsClipEmpty::OnTestFunction(OH_Drawing_Canvas *canvas) {
    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 rectangular parameter
    OH_Drawing_RoundRect *roundrect1 =
        OH_Drawing_RoundRectCreate(rect1, 20, 20); // 20, 20 the radius of the rounded corner
    bool isClipEmpty1 = false;
    OH_Drawing_CanvasClipRoundRect(canvas, roundrect1, OH_Drawing_CanvasClipOp::DIFFERENCE, true);
    DRAWING_LOGI("CanvasIsClipEmpty isClipEmpty1 is %{public}d", OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty1));
    OH_Drawing_Rect *rect2 = OH_Drawing_RectCreate(400, 400, 500, 500); // 400, 400, 500, 500 rectangular parameter
    OH_Drawing_RoundRect *roundrect2 =
        OH_Drawing_RoundRectCreate(rect2, 20, 20); // 20, 20 the radius of the rounded corner
    bool isClipEmpty2 = true;
    OH_Drawing_CanvasClipRoundRect(canvas, roundrect2, OH_Drawing_CanvasClipOp::INTERSECT, true);
    DRAWING_LOGI("CanvasIsClipEmpty isClipEmpty2 is %{public}d", OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty2));
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_RoundRectDestroy(roundrect1);
    OH_Drawing_RoundRectDestroy(roundrect2);
}

void CanvasIsClipEmpty::OnTestPerformance(OH_Drawing_Canvas *canvas) {}