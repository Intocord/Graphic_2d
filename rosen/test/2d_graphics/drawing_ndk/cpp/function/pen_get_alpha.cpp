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

#include "pen_get_alpha.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

void PenGetAlpha::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xffff0000); // 0xffff0000 color
    OH_Drawing_PenSetWidth(pen, 10);         // 10 pen's width
    OH_Drawing_PenSetAlpha(pen, 255);        // 255 alpha
    DRAWING_LOGI("PenGetAlpha alpha is %{public}d", OH_Drawing_PenGetAlpha(pen));
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(400, 400, 500, 500); // 400, 400, 500, 500 rectangular parameter
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);

    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}

void PenGetAlpha::OnTestPerformance(OH_Drawing_Canvas *canvas) {}