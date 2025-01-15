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

void PathEffectCreateCornerPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 10); // 画笔宽度 10
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* cornerPathEffect = OH_Drawing_CreateCornerPathEffect(100);
        OH_Drawing_PathEffectDestroy(cornerPathEffect);
    }
    OH_Drawing_PathEffect* cornerPathEffect = OH_Drawing_CreateCornerPathEffect(100);
    OH_Drawing_PenSetPathEffect(pen, cornerPathEffect);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 400, 400); // 矩形 100, 100, 400, 400
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathEffectDestroy(cornerPathEffect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}

void PathEffectCreateDiscretePathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 10); // 画笔宽度 10
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);
    for (int i = 0; i < testCount_; i++) {
        // 间距为100，偏移量为50
        OH_Drawing_PathEffect* discretePathEffect = OH_Drawing_CreateDiscretePathEffect(100, 50);
        OH_Drawing_PathEffectDestroy(discretePathEffect);
    }
    OH_Drawing_PathEffect* discretePathEffect = OH_Drawing_CreateDiscretePathEffect(100, 50); // 间距为100，偏移量为50
    OH_Drawing_PenSetPathEffect(pen, discretePathEffect);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 200, 200); // 矩形 100,100,200,200
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathEffectDestroy(discretePathEffect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}

void PathEffectCreateComposePathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 10); // 画笔宽度 10
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);
    OH_Drawing_PathEffect* cornerPathEffect = OH_Drawing_CreateCornerPathEffect(100);         // 角度为100
    OH_Drawing_PathEffect* discretePathEffect = OH_Drawing_CreateDiscretePathEffect(100, 50); // 间距为100，偏移量为50
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* composePathEffect = OH_Drawing_CreateComposePathEffect(cornerPathEffect,
            discretePathEffect);
        OH_Drawing_PathEffectDestroy(composePathEffect);
    }
    OH_Drawing_PathEffect* composePathEffect = OH_Drawing_CreateComposePathEffect(cornerPathEffect, discretePathEffect);
    OH_Drawing_PenSetPathEffect(pen, composePathEffect);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 400, 400); // 矩形 100, 100, 400, 400
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathEffectDestroy(cornerPathEffect);
    OH_Drawing_PathEffectDestroy(discretePathEffect);
    OH_Drawing_PathEffectDestroy(composePathEffect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}

void PathEffectCreatePathDashEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 5); // 画笔宽度 5
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 10, 10);   // 起点 10, 10
    OH_Drawing_PathLineTo(path, 200, 200); // 线段 200, 200
    OH_Drawing_Path* path1 = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path1, 10, 10);                        // 起点 10, 10
    OH_Drawing_PathLineTo(path1, 200, 200);                      // 线段 200, 200
    OH_Drawing_PathLineTo(path1, 400, 10);                       // 线段 400, 10
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 10, 30); // 矩形 0, 0, 10, 30
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, OH_Drawing_PathDirection::PATH_DIRECTION_CW, 00);
    for (int i = 0; i < testCount_; i++) {
        // 步长30，偏移量20
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreatePathDashEffect(path, 30, 20,
            OH_Drawing_PathEffectType::PATH_EFFECT_TRANSLATE);
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
    // 步长30，偏移量20
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreatePathDashEffect(path, 30, 20,
        OH_Drawing_PathEffectType::PATH_EFFECT_TRANSLATE);
    OH_Drawing_PenSetPathEffect(pen, pathEffect);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, path1);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PathEffectDestroy(pathEffect);
    OH_Drawing_PathDestroy(path1);
    OH_Drawing_PenDestroy(pen);
}

void PathEffectCreateSumPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_PenSetWidth(pen, 5); // 画笔宽度 5
    OH_Drawing_PenSetColor(pen, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_PenSetCap(pen, LINE_ROUND_CAP);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 10, 10);   // 起点 10, 10
    OH_Drawing_PathLineTo(path, 200, 200); // 线段 200, 200
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 10, 30);
    OH_Drawing_PathAddRectWithInitialCorner(path, rect, OH_Drawing_PathDirection::PATH_DIRECTION_CW, 00);
    // 步长30，偏移量20
    OH_Drawing_PathEffect* pathDashEffect = OH_Drawing_CreatePathDashEffect(path, 20, 30,
        OH_Drawing_PathEffectType::PATH_EFFECT_TRANSLATE);
    float valf[2] = { 100, 500 }; // 数组大小为2，值为100, 500
    OH_Drawing_PathEffect* dashPathEffect = OH_Drawing_CreateDashPathEffect(valf, 2, 15); // 间距 2，偏移量 15
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* sumPathEffect = OH_Drawing_CreateSumPathEffect(pathDashEffect, dashPathEffect);
        OH_Drawing_PathEffectDestroy(sumPathEffect);
    }
    OH_Drawing_PathEffect* sumPathEffect = OH_Drawing_CreateSumPathEffect(pathDashEffect, dashPathEffect);
    OH_Drawing_PenSetPathEffect(pen, sumPathEffect);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, path);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathEffectDestroy(pathDashEffect);
    OH_Drawing_PathEffectDestroy(dashPathEffect);
    OH_Drawing_PathEffectDestroy(sumPathEffect);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PathDestroy(path);
}
