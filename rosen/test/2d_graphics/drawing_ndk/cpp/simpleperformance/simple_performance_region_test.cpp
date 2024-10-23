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


void SimplePerformanceRegionQuickReject::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10, 20, 100, 50); // 10, 20, 100, 50 创建矩形
    bool res = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionQuickReject(region, rect, &res);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect);
}

void SimplePerformanceRegionIsComplex::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    bool contain = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionIsComplex(region, &contain);
    }
    OH_Drawing_RegionDestroy(region);
}

void SimplePerformanceRegionIsRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    bool flag = true;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionIsRect(region, &flag);
    }
    OH_Drawing_RegionDestroy(region);
}

void SimplePerformanceRegionIsEmpty::OnTestPerformance(OH_Drawing_Canvas* canvas) {
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    bool isEmpty = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionIsEmpty(region, &isEmpty);
    }
    OH_Drawing_RegionDestroy(region);
}

void SimplePerformanceRegionSetRegion::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* region2 = OH_Drawing_RegionCreate();
    bool isEmpty = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionSetRegion(region, region2, &isEmpty);
    }
    OH_Drawing_RegionDestroy(region);
}

void SimplePerformanceRegionIsEqual::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* region1 = OH_Drawing_RegionCreate();
    bool res = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionEquals(region, region1, &res);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(region1);
}

void SimplePerformanceRegionGetBounds::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(0.0f, 400.0f, 500.0f, 600.0f); // create rect
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionGetBounds(region, otherRect);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(otherRect);
}

void SimplePerformanceRegionOpWithRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(50.0f, 30.0f, 150.0f, 70.0f); // create rect
    bool res = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionOpWithRect(other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_UNION, &res);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(otherRect);
}

void SimplePerformanceRegionQuickContains::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(50.0f, 30.0f, 150.0f, 70.0f); // create rect
    bool res = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionQuickContains(region, otherRect, &res);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(otherRect);
}

void SimplePerformanceRegionQuickRejectWithRegion::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    bool res = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionQuickRejectWithRegion(region, other, &res);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
}

void SimplePerformanceRegionTranslate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();

    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionTranslate(region, 100, 100, other); // Shift by 100 on the x and y axes
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
}
