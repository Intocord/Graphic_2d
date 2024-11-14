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

#include "simple_performance_round_rect_test.h"

#include "test_common.h"

const int NUM_10 = 10;
const int NUM_100 = 100;
const int NUM_200 = 200;

void SimplePerformanceRoundRectCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_100, NUM_100, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, NUM_200, NUM_200);
        OH_Drawing_RoundRectDestroy(roundRect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRoundRectSetCorner::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_100, NUM_100, NUM_200, NUM_200);
    OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, NUM_200, NUM_200);
    OH_Drawing_Corner_Radii radius = { NUM_10, NUM_10 };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RoundRectSetCorner(roundRect, OH_Drawing_CornerPos::CORNER_POS_TOP_RIGHT, radius);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect);
}

void SimplePerformanceRoundRectGetCorner::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_100, NUM_100, NUM_200, NUM_200);
    OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Corner_Radii retrievedRadius = OH_Drawing_RoundRectGetCorner(roundRect,
            OH_Drawing_CornerPos::CORNER_POS_TOP_LEFT);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect);
}

void SimplePerformanceRoundRectOffset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_100, NUM_100, NUM_200, NUM_200);
    OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RoundRectOffset(roundRect, NUM_10, NUM_10);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect);
}
