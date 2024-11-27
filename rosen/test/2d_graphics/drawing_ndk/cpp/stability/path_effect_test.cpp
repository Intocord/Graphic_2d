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

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>

#include "test_common.h"

#include "common/log_common.h"

// CreateDashPathEffect-PathEffectDestroy循环调用
void CreateDashPathEffectStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, DRAW_COLORGREEN);
    float penWidth = 5;
    OH_Drawing_PenSetWidth(pen, penWidth);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    TestRend rand = TestRend();
    float intervals[2] = { 1, 1 };
    int count = 2;
    float phase = 0;
    float x = rand.nextUScalar1() * 300;
    float y = rand.nextUScalar1() * 300;
    float x1 = rand.nextUScalar1() * 300;
    float y1 = rand.nextUScalar1() * 300;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateDashPathEffect(intervals, count, phase);
        OH_Drawing_PathEffectDestroy(pathEffect);
        DRAWING_LOGI("CreateDashPathEffectStability OnTestStability %{public}d", i);
    }
    OH_Drawing_CanvasDrawLine(canvas, x, y, x1, y1);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}