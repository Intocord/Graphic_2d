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

#include "brush_get_alpha.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void BrushGetAlpha::OnTestFunction(OH_Drawing_Canvas *canvas) {
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xff00ff00); // 0xff00ff00 color
    OH_Drawing_BrushSetAlpha(brush, 255);        // 255 alpha
    DRAWING_LOGI("BrushGetAlpha alpha is %{public}d", OH_Drawing_BrushGetAlpha(brush));
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(400, 400, 500, 500); // 400, 400, 500, 500 rectangular parameter
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachBrush(canvas);

    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BrushDestroy(brush);
}

void BrushGetAlpha::OnTestPerformance(OH_Drawing_Canvas *canvas) {}