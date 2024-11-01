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

#include "rect_test.h"

#include <native_drawing/drawing_pen.h>

#include "test_common.h"

#include "common/log_common.h"

const int NUM_10 = 10;
const int NUM_100 = 100;
const int NUM_200 = 200;
const int NUM_300 = 300;
const int NUM_400 = 400;

void FunctionRectRound::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.3, 20.7, 100.2, 50.8); // create rect
    OH_Drawing_RectRound(rect);
    DRAWING_LOGE("left= %{public}.2f,top= %{public}.2f,right= %{public}.2f,bottom= %{public}.2f",
        OH_Drawing_RectGetLeft(rect), OH_Drawing_RectGetTop(rect), OH_Drawing_RectGetRight(rect),
        OH_Drawing_RectGetBottom(rect));
    OH_Drawing_RectDestroy(rect);
}

void FunctionRectRoundOut::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.3, 20.7, 100.2, 50.8); // create rect
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(0, 0, 0, 0);
    OH_Drawing_RectRoundOut(rect, rect2);
    DRAWING_LOGE("left= %{public}.2f,top= %{public}.2f,right= %{public}.2f,bottom= %{public}.2f",
        OH_Drawing_RectGetLeft(rect2), OH_Drawing_RectGetTop(rect2), OH_Drawing_RectGetRight(rect2),
        OH_Drawing_RectGetBottom(rect2));
    DRAWING_LOGE("left= %{public}.2f,top= %{public}.2f,right= %{public}.2f,bottom= %{public}.2f",
        OH_Drawing_RectGetLeft(rect), OH_Drawing_RectGetTop(rect), OH_Drawing_RectGetRight(rect),
        OH_Drawing_RectGetBottom(rect));
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(rect2);
}

void FunctionRectOffSet::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, NUM_10);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_100, NUM_100, NUM_200, NUM_300);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);

    OH_Drawing_RectOffset(rect, NUM_300, NUM_300);
    OH_Drawing_PenSetColor(pen, 0xFF00FF00);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}

void FunctionRectIsEmpty::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, NUM_10);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_100, NUM_100, NUM_200, NUM_300);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    bool isEmpty = false;
    OH_Drawing_RectIsEmpty(rect, &isEmpty);
    DRAWING_LOGI("get rect is empty:%{public}d", isEmpty);

    OH_Drawing_Rect* emptyRect = OH_Drawing_RectCreate(NUM_300, NUM_100, NUM_200, NUM_300);
    OH_Drawing_RectIsEmpty(emptyRect, &isEmpty);
    DRAWING_LOGI("get emptyRect is empty:%{public}d", isEmpty);

    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(emptyRect);
    OH_Drawing_PenDestroy(pen);
}

void FunctionRectSort::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_300, NUM_400, NUM_100, NUM_200);

    DRAWING_LOGI("before get rect left:%{public}f", OH_Drawing_RectGetLeft(rect));
    DRAWING_LOGI("before get rect top:%{public}f", OH_Drawing_RectGetTop(rect));
    DRAWING_LOGI("before get rect right:%{public}f", OH_Drawing_RectGetRight(rect));
    DRAWING_LOGI("before get rect bottom:%{public}f", OH_Drawing_RectGetBottom(rect));
    OH_Drawing_RectSort(rect);
    DRAWING_LOGI("after get rect left:%{public}f", OH_Drawing_RectGetLeft(rect));
    DRAWING_LOGI("after get rect top:%{public}f", OH_Drawing_RectGetTop(rect));
    DRAWING_LOGI("after get rect right:%{public}f", OH_Drawing_RectGetRight(rect));
    DRAWING_LOGI("after get rect bottom:%{public}f", OH_Drawing_RectGetBottom(rect));
    OH_Drawing_RectDestroy(rect);
}

void FunctionRectEquals::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(10, 10, 10, 10); // 10, 10, 10, 10 创建矩形
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(20, 20, 20, 20); // 20, 20, 20, 20 创建矩形
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    bool rectEquals = false;
    OH_Drawing_ErrorCode code = OH_Drawing_RectEquals(rect1, rect2, &rectEquals);
    DRAWING_LOGI("code = %{public}d", code);
    DRAWING_LOGI("rectEquals = %{public}d", rectEquals);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_RectDestroy(rect1);
}