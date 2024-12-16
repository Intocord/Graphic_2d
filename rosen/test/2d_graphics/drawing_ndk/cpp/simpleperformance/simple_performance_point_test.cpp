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

#include "common/log_common.h"

const float NUMF_3 = 3.0f;
const float NUMF_10 = 10.0f;
const float NUMF_20 = 20.0f;

void SimplePerformancePointEquals::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(NUMF_10, 1);
    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(NUMF_10, 1);
    bool isEqual = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointEquals(point1, point2, &isEqual);
    }
    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
}

void SimplePerformancePointOffset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(NUMF_10, 1);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointOffset(point1, -NUMF_20, -NUMF_3);
    }
    OH_Drawing_PointDestroy(point1);
}

void SimplePerformancePointLength::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float len = 0;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(NUMF_10, 1);
    OH_Drawing_PointLength(point1, &len);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointLength(point1, &len);
    }
    OH_Drawing_PointDestroy(point1);
}

void SimplePerformancePointNegate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(NUMF_10, 1);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PointNegate(point1);
    }
    OH_Drawing_PointDestroy(point1);
}
