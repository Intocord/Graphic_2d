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

#include "simple_performance_rect_test.h"

#include <native_drawing/drawing_pen.h>

#include "test_common.h"

#include "common/log_common.h"

const int NUM_10 = 10;
const int NUM_100 = 100;
const int NUM_200 = 200;
const int NUM_300 = 300;
const int NUM_400 = 400;

void SimplePerformanceRectRound::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectRound(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectRoundOut::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* sRect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    OH_Drawing_Rect* dRect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectRoundOut(sRect, dRect);
    }
    OH_Drawing_RectDestroy(sRect);
    OH_Drawing_RectDestroy(dRect);
}

void SimplePerformanceRectOffSet::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectOffset(rect, NUM_100, NUM_100);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectIsEmpty::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    bool isEmpty = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectIsEmpty(rect, &isEmpty);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectSort::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectSort(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectEquals::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    bool rectEquals;
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    OH_Drawing_Rect* other = OH_Drawing_RectCreate(NUM_10, NUM_10, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectEquals(rect, other, &rectEquals);
    }
    OH_Drawing_RectDestroy(other);
    OH_Drawing_RectDestroy(rect);
}
