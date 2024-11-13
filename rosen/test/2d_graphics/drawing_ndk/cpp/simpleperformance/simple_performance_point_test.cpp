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

#include "simple_performance_point_test.h"

#include "test_common.h"

const int NUM_10 = 10;
const int NUM_60 = 60;
const int NUM_100 = 100;

void SimplePerformancePointCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Point* point = OH_Drawing_PointCreate(NUM_100, NUM_60);
        OH_Drawing_PointDestroy(point);
    }
}

void SimplePerformancePointGetX::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* point = OH_Drawing_PointCreate(NUM_100, NUM_60);
    float x = 0;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointGetX(point, &x);
    }
    OH_Drawing_PointDestroy(point);
}

void SimplePerformancePointGetY::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* point = OH_Drawing_PointCreate(NUM_100, NUM_60);
    float y = 0;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointGetY(point, &y);
    }
    OH_Drawing_PointDestroy(point);
}

void SimplePerformancePointSet::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* point = OH_Drawing_PointCreate(NUM_100, NUM_60);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointSet(point, NUM_10, NUM_100);
    }
    OH_Drawing_PointDestroy(point);
}
