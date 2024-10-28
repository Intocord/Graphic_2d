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

#include <native_drawing/drawing_region.h>

#include "region_test.h"
#include "test_common.h"

#include "common/log_common.h"

void RegionIsEqual::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* region2 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f); // create rect
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_RegionSetRect(region2, rect);
    OH_Drawing_Region* region3 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(10.0f, 10.0f, 25.0f, 25.0f); // create rect
    OH_Drawing_RegionSetRect(region3, rect2);
    bool res = false;
    OH_Drawing_RegionEquals(region, region2, &res);
    if (res) {
        DRAWING_LOGE("RegionEquals:: region 和 region2 相等");
    } else {
        DRAWING_LOGE("RegionEquals:: region 和 region2 不相等");
    }
    OH_Drawing_RegionEquals(region, region3, &res);
    if (res) {
        DRAWING_LOGE("RegionEquals:: region 和 region3 相等");
    } else {
        DRAWING_LOGE("RegionEquals:: region 和 region3 不相等");
    }
    OH_Drawing_RegionEquals(region, region2, &res);
    if (res) {
        OH_Drawing_CanvasDrawRegion(canvas, region2);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(region2);
    OH_Drawing_RegionDestroy(region3);
}

void RegionIsEqual::OnTestPerformance(OH_Drawing_Canvas* canvas)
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

void RegionGetBounds::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.0f, 20.0f, 200.0f, 200.0f); // create rect
    DRAWING_LOGE("RegionGetBounds::设置给区域的矩形 left=%{public}f,top=%{public}f,right=%{public}f,bottom=%{public}f",
        OH_Drawing_RectGetLeft(rect), OH_Drawing_RectGetTop(rect), OH_Drawing_RectGetRight(rect),
        OH_Drawing_RectGetBottom(rect));
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(0.0f, 400.0f, 500.0f, 600.0f); // create rect
    OH_Drawing_RegionGetBounds(region, otherRect);
    DRAWING_LOGE("RegionGetBounds::区域的边界 left=%{public}f,top=%{public}f,right=%{public}f,bottom=%{public}f",
        OH_Drawing_RectGetLeft(otherRect), OH_Drawing_RectGetTop(otherRect), OH_Drawing_RectGetRight(otherRect),
        OH_Drawing_RectGetBottom(otherRect));
    bool ret1 = OH_Drawing_RectGetTop(rect) == OH_Drawing_RectGetTop(otherRect);
    bool ret2 = OH_Drawing_RectGetBottom(rect) == OH_Drawing_RectGetBottom(otherRect);
    bool ret3 = OH_Drawing_RectGetLeft(rect) == OH_Drawing_RectGetLeft(otherRect);
    bool ret4 = OH_Drawing_RectGetRight(rect) == OH_Drawing_RectGetRight(otherRect);
    if (ret1 && ret2 && ret3 && ret4) {
        OH_Drawing_CanvasDrawRegion(canvas, region);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(otherRect);
}

void RegionGetBounds::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_CanvasDrawRegion(canvas, region);
    }
    OH_Drawing_RegionDestroy(region);
}

void RegionOpWithRect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* testregion = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.0f, 20.0f, 100.0f, 50.0f); // create rect
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(50.0f, 30.0f, 150.0f, 70.0f); // create rect
    OH_Drawing_RegionSetRect(other, otherRect);

    bool res = false;
    OH_Drawing_RegionOpWithRect(other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_UNION, &res);
    OH_Drawing_RegionTranslate(other, 0, 100, testregion); // Shift by 100 on the Y-axis
    OH_Drawing_CanvasDrawRegion(canvas, testregion);

    OH_Drawing_RegionOpWithRect(other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_INTERSECT, &res);
    OH_Drawing_RegionTranslate(other, 0, 200, testregion); // Shift by 200 on the Y-axis
    OH_Drawing_CanvasDrawRegion(canvas, testregion);

    OH_Drawing_RegionOpWithRect(other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_DIFFERENCE, &res);
    OH_Drawing_RegionTranslate(other, 0, 300, testregion); // Shift by 300 on the Y-axis
    OH_Drawing_CanvasDrawRegion(canvas, testregion);

    OH_Drawing_RegionOpWithRect(
        other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_REVERSE_DIFFERENCE, &res);
    OH_Drawing_RegionTranslate(other, 0, 400, testregion); // Shift by 400 on the Y-axis
    OH_Drawing_CanvasDrawRegion(canvas, testregion);

    OH_Drawing_RegionOpWithRect(other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_XOR, &res);
    OH_Drawing_RegionTranslate(other, 0, 500, testregion); // Shift by 500 on the Y-axis
    OH_Drawing_CanvasDrawRegion(canvas, testregion);

    OH_Drawing_RegionOpWithRect(other, otherRect, region, OH_Drawing_RegionOpMode::REGION_OP_MODE_REPLACE, &res);
    OH_Drawing_RegionTranslate(other, 0, 600, testregion); // Shift by 600 on the Y-axis
    OH_Drawing_CanvasDrawRegion(canvas, testregion);

    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(testregion);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(otherRect);
}

void RegionOpWithRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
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

void RegionQuickContains::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.0f, 20.0f, 100.0f, 50.0f); // create rect
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Rect* testrect1 = OH_Drawing_RectCreate(20.0f, 30.0f, 90.0f, 40.0f); // create rect
    bool res;
    OH_Drawing_RegionQuickContains(region, testrect1, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickContains:: 20, 30, 90, 40 完全包含在区域中");
    } else {
        DRAWING_LOGE("RegionQuickContains:: 20, 30, 90, 40 不完全包含在区域中");
    }
    OH_Drawing_Rect* testrect2 = OH_Drawing_RectCreate(5.0f, 15.0f, 105.0f, 55.0f); // create rect
    OH_Drawing_RegionQuickContains(region, testrect2, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickContains:: 5, 15, 105, 55 完全包含在区域中");
    } else {
        DRAWING_LOGE("RegionQuickContains:: 5, 15, 105, 55 不完全包含在区域中");
    }
    OH_Drawing_Rect* testrect3 = OH_Drawing_RectCreate(80.0f, 60.0f, 120.0f, 70.0f); // create rect
    OH_Drawing_RegionQuickContains(region, testrect3, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickContains:: 80, 60, 120, 70 完全包含在区域中");
    } else {
        DRAWING_LOGE("RegionQuickContains:: 80, 60, 120, 70 不完全包含在区域中");
    }
    OH_Drawing_RegionQuickContains(region, rect, &res);
    if (res) {
        OH_Drawing_CanvasDrawRegion(canvas, region);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(testrect1);
    OH_Drawing_RectDestroy(testrect2);
    OH_Drawing_RectDestroy(testrect3);
}

void RegionQuickContains::OnTestPerformance(OH_Drawing_Canvas* canvas)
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

void RegionQuickRejectWithRegion::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.0f, 20.0f, 100.0f, 50.0f); // create rect
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(120.0f, 60.0f, 150.0f, 70.0f); // create rect
    OH_Drawing_RegionSetRect(other, otherRect);
    bool res = false;
    OH_Drawing_RegionQuickRejectWithRegion(region, other, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickReject:: 20, 30, 90, 40 与区域没有交集");
    } else {
        DRAWING_LOGE("RegionQuickReject:: 20, 30, 90, 40 与区域有交集");
    }
    OH_Drawing_Region* other1 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect1 = OH_Drawing_RectCreate(120.0f, 60.0f, 150.0f, 70.0f); // create rect
    OH_Drawing_RegionSetRect(other1, otherRect1);
    OH_Drawing_RegionQuickRejectWithRegion(region, other1, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickReject:: 120, 60, 150, 70 与区域没有交集");
    } else {
        DRAWING_LOGE("RegionQuickReject:: 120, 60, 150, 70 与区域有交集");
    }
    OH_Drawing_Region* other2 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect2 = OH_Drawing_RectCreate(0.0f, 0.0f, 0.0f, 0.0f); // create rect
    OH_Drawing_RegionSetRect(other2, otherRect2);
    OH_Drawing_RegionQuickRejectWithRegion(region, other2, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickReject:: 空矩形与区域没有交集");
    } else {
        DRAWING_LOGE("RegionQuickReject:: 空矩形与区域有交集");
    }
    OH_Drawing_RegionQuickRejectWithRegion(region, other, &res);
    if (res) {
        OH_Drawing_CanvasDrawRegion(canvas, region);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RegionDestroy(other1);
    OH_Drawing_RegionDestroy(other2);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(otherRect);
    OH_Drawing_RectDestroy(otherRect1);
    OH_Drawing_RectDestroy(otherRect2);
}

void RegionQuickRejectWithRegion::OnTestPerformance(OH_Drawing_Canvas* canvas)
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

void RegionTranslate::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(10.0f, 20.0f, 210.0f, 120.0f); // create rect
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    OH_Drawing_CanvasDrawRegion(canvas, region);
    // Shift by 100 on the x and y axes
    if (OH_Drawing_RegionTranslate(region, 100, 100, other) == OH_Drawing_ErrorCode::OH_DRAWING_SUCCESS) {
        OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(110.0f, 120.0f, 310.0f, 220.0f); // create rect
        OH_Drawing_RegionGetBounds(other, rect);
        bool ret1 = OH_Drawing_RectGetLeft(rect) == OH_Drawing_RectGetLeft(otherRect);
        bool ret2 = OH_Drawing_RectGetTop(rect) == OH_Drawing_RectGetTop(otherRect);
        bool ret3 = OH_Drawing_RectGetRight(rect) == OH_Drawing_RectGetRight(otherRect);
        bool ret4 = OH_Drawing_RectGetBottom(rect) == OH_Drawing_RectGetBottom(otherRect);
        if (ret1 && ret2 && ret3 && ret4) {
            OH_Drawing_CanvasDrawRegion(canvas, other);
        }
        OH_Drawing_RectDestroy(otherRect);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(rect);
}

void RegionTranslate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();

    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RegionTranslate(region, 100, 100, other); // Shift by 100 on the x and y axes
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
}