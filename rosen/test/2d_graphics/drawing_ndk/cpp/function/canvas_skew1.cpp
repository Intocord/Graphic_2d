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

#include "canvas_skew1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasSkew1::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_CanvasSkew(canvas, 0.5, 0);                             // 0.5 offset angle
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 400, 400); // 100, 100, 400, 400 rectangular parameter
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_RectDestroy(rect);
}

void CanvasSkew1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}