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

#include "test_common.h"

const int NUM_10 = 10;
const int NUM_100 = 100;
const int NUM_200 = 200;

void SimplePerformanceRectCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
        OH_Drawing_RectDestroy(rect);
    }
}

void SimplePerformanceRectIntersect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    OH_Drawing_Rect* other = OH_Drawing_RectCreate(NUM_10, NUM_10, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectIntersect(rect, other);
    }
    OH_Drawing_RectDestroy(other);
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectJoin::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    OH_Drawing_Rect* other = OH_Drawing_RectCreate(NUM_10, NUM_10, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectJoin(rect, other);
    }
    OH_Drawing_RectDestroy(other);
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectSetLeft::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectSetLeft(rect, NUM_10);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectSetTop::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectSetTop(rect, NUM_10);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectSetRight::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectSetRight(rect, NUM_10);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectSetBottom::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectSetBottom(rect, NUM_10);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectGetLeft::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectGetLeft(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectGetTop::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectGetTop(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectGetRight::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectGetRight(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectGetBottom::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectGetBottom(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectGetHeight::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectGetHeight(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectGetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectGetWidth(rect);
    }
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRectCopy::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    OH_Drawing_Rect* other = OH_Drawing_RectCreate(NUM_10, NUM_10, NUM_200, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectCopy(rect, other);
    }
    OH_Drawing_RectDestroy(other);
    OH_Drawing_RectDestroy(rect);
}
