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

#include "path_effect_test.h"

#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>

void FunctionPathEffectCreateComposePathEffect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 10); // 画笔宽度 10
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);

    OH_Drawing_PathEffect* pathDashEffect1 = OH_Drawing_CreateCornerPathEffect(-100); // 角度为-100
    OH_Drawing_PathEffect* pathDashEffect2 = OH_Drawing_CreateDiscretePathEffect(100, -50, 0); // 间距为100，偏移量为-50
    OH_Drawing_PathEffect* pathDashEffect3 = OH_Drawing_CreateComposePathEffect(pathDashEffect1, pathDashEffect2);
    OH_Drawing_PenSetPathEffect(pen, pathDashEffect3);
    OH_Drawing_CanvasAttachPen(canvas, pen);

    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 400, 400); // 矩形 100,100,400,400
    OH_Drawing_CanvasDrawRect(canvas, rect);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathEffectDestroy(pathDashEffect1);
    OH_Drawing_PathEffectDestroy(pathDashEffect2);
    OH_Drawing_PathEffectDestroy(pathDashEffect3);
    OH_Drawing_PenDestroy(pen);
}

void FunctionPathEffectCreateSumPathEffect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 10); // 画笔宽度 10
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);

    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 150, 100); // 起点 150,100
    OH_Drawing_PathLineTo(path, 150, 300); // 线段 150,300

    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 140, 140);
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, OH_Drawing_PathDirection::PATH_DIRECTION_CW, 00);
    OH_Drawing_PathEffect* pathEffect1 = OH_Drawing_CreatePathDashEffect(path, 20, 30,
        OH_Drawing_PathEffectType::PATH_EFFECT_TRANSLATE);
    float valf[2] = { 100, 500 }; // 偏移量 100,500
    OH_Drawing_PathEffect* pathEffect2 = OH_Drawing_CreateDashPathEffect(valf, 2, 0); // 间距 2，偏移量 0
    OH_Drawing_PathEffect* pathEffect3 = OH_Drawing_CreateSumPathEffect(pathEffect1, pathEffect2);
    OH_Drawing_PenSetPathEffect(pen, pathEffect3);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, path);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathEffectDestroy(pathEffect1);
    OH_Drawing_PathEffectDestroy(pathEffect2);
    OH_Drawing_PathEffectDestroy(pathEffect3);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PathDestroy(path);
}