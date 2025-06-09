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

#include "simple_performance_region_test.h"

#include <native_drawing/drawing_region.h>

#include "test_common.h"

const float NUMF_150 = 150.0f;
const int32_t NUM_15 = 15;

void SimplePerformanceRegionCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = nullptr;
    for (int i = 0; i < testCount_; i++) {
        region = OH_Drawing_RegionCreate();
    }
    OH_Drawing_RegionDestroy(region);
}

void SimplePerformanceRegionSetRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUMF_150, NUMF_150);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionSetRect(region, rect);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRegionContains::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionContains(region, NUM_15, NUM_15);
    }
    OH_Drawing_RegionDestroy(region);
}

void SimplePerformanceRegionOp::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* regionOp = OH_Drawing_RegionCreate();
    OH_Drawing_RegionOpMode mode = REGION_OP_MODE_DIFFERENCE;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionOp(region, regionOp, mode);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(regionOp);
}

void SimplePerformanceRegionSetPath::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Region* clip = OH_Drawing_RegionCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionSetPath(region, path, clip);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RegionDestroy(clip);
}
