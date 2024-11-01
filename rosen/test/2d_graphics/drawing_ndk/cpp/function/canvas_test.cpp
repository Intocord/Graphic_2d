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

#include "canvas_test.h"

#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_round_rect.h>

#include "test_common.h"

#include "common/log_common.h"

void FunctionCanvasIsOpaque::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    bool isOpaque = false;
    DRAWING_LOGI(" isOpaque = %{public}d", isOpaque);
    OH_Drawing_ErrorCode code = OH_Drawing_CanvasIsOpaque(canvas, &isOpaque);
    DRAWING_LOGI("code1 = %{public}d", code);
    DRAWING_LOGI("isOpaque = %{public}d", isOpaque);
}

void FunctionCanvasQuickRejectByPath::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    bool quickReject = false;
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 5, 5);   // 5, 5 坐标
    OH_Drawing_PathLineTo(path, 10, 10); // 10, 10 坐标
    OH_Drawing_ErrorCode code = OH_Drawing_CanvasQuickRejectByPath(canvas, path, &quickReject);
    DRAWING_LOGI("code = %{public}d", code);
    DRAWING_LOGI("quickReject = %{public}d", quickReject);
}

void FunctionCanvasQuickRejectByRect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    bool quickReject = false;
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(20, 20, 20, 20); // 20, 20, 20, 20 创建矩形
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_ErrorCode code = OH_Drawing_CanvasQuickRejectByRect(canvas, rect1, &quickReject);
    DRAWING_LOGI("code = %{public}d", code);
    DRAWING_LOGI("quickReject = %{public}d", quickReject);
}

void FunctionCanvasDrawArcWithCenter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0x45, 0x71, 0xC4));
    OH_Drawing_PenSetAntiAlias(pen, true);
    float penWidth = 3.f;
    OH_Drawing_PenSetWidth(pen, penWidth);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(20, 20, 120, 120);
    OH_Drawing_CanvasDrawArcWithCenter(canvas, rect, 0.f, 180.f, false);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestory(pen);
}

void FunctionCanvasDrawNestedRoundRect::OnTestFunction(OH_Drawing_Canvas *canvas) {
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0x45, 0x71, 0xC4));
    OH_Drawing_PenSetAntiAlias(pen, true);
    float penWidth = 3.f;
    OH_Drawing_PenSetWidth(pen, penWidth);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100,100, 300, 300); // 100, 100, 300, 300 创建矩形
    OH_Drawing_RoundRect* outer = OH_Drawing_RoundRectCreate(rect, 10, 10);
    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(120, 120, 280, 280); // 120, 120, 280, 280 创建矩形
    OH_Drawing_RoundRect* inner = OH_Drawing_RoundRectCreate(rect1, 10, 10);
    OH_Drawing_CanvasDrawNestedRoundRect(canvas, outer, inner);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RoundRectDestory(outer);
    OH_Drawing_RoundRectDestory(inner);
    OH_Drawing_PenDestory(pen);
}