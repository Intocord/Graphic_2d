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

#include "region_test.h"

#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_pen.h>

#include "test_common.h"
#include "common/log_common.h"

void FunctionRegionQuickReject::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 区域不为空，区域与矩形不相交，返回true  ---------
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(10, 20, 100, 50); // 10, 20, 100, 50 创建矩形
    OH_Drawing_RegionSetRect(region, rect1);
    OH_Drawing_Rect* testRect1 = OH_Drawing_RectCreate(200, 300, 200, 400); // 200, 300, 200, 400 创建矩形
    bool flag = true;
    OH_Drawing_RegionQuickReject(region, testRect1, &flag);
    DRAWING_LOGE("RegionQuickReject: flag = %{public}s", flag ? "true" : "false");
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(testRect1);
}

void FunctionRegionIsComplex::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 如果区域包含多个矩形，则返回true-----------
    OH_Drawing_Region* region1 = OH_Drawing_RegionCreate();
    OH_Drawing_Region* region2 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(10, 20, 100, 50); // 10, 20, 100, 50 创建矩形
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(30, 40, 80, 70);  // 30, 40, 80, 70 创建矩形
    OH_Drawing_RegionSetRect(region1, rect1);
    OH_Drawing_RegionSetRect(region2, rect2);
    OH_Drawing_RegionOp(region1, region2, REGION_OP_MODE_UNION);
    bool flag = false;
    OH_Drawing_RegionIsComplex(region1, &flag);
    DRAWING_LOGE("RegionIsComplex: flag = %{public}s", flag ? "true" : "false");
    OH_Drawing_RegionDestroy(region1);
    OH_Drawing_RegionDestroy(region2);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
}

void FunctionRegionIsRect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 5); // 5 for test
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(300, 300, 200, 200); // 200 for test
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    bool isRect = true;
    OH_Drawing_ErrorCode errorCode = OH_Drawing_ErrorCodeGet();
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_CanvasDrawRegion(canvas, region);
    DRAWING_LOGI("RegionIsRect function setRect isRect: %{public}d 错误码：%{public}d", isRect, errorCode);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
}

void FunctionRegionIsEmpty::OnTestFunction(OH_Drawing_Canvas* canvas) {
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 10); // 10 width
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);

    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    bool isEmpty1 = false;
    OH_Drawing_RegionIsEmpty(region, &isEmpty1);
    if (isEmpty1) {
        DRAWING_LOGI("testTag OH_Drawing_RegionIsEmpty: empty region return empty");
    } else {
        DRAWING_LOGI("testTag OH_Drawing_RegionIsEmpty: empty region return not empty");
    }
    bool isEmpty2 = false;
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.f, 100.f, 300.f, 300.f); // 100, 100, 300, 300 创建矩形
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_RegionIsEmpty(region, &isEmpty2);
    if (isEmpty2) {
        DRAWING_LOGI("testTag OH_Drawing_RegionIsEmpty: region return empty");
    } else {
        DRAWING_LOGI("testTag OH_Drawing_RegionIsEmpty: region return not empty");
    }
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_PenDestroy(pen);
}

void FunctionRegionSetRegion::OnTestFunction(OH_Drawing_Canvas* canvas) {
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 10); // 10 width
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);

    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* regionCopy = OH_Drawing_RegionCreate();
    bool isRegion = false;
    OH_Drawing_RegionSetRegion(region, regionCopy, &isRegion);
    if (isRegion) {
        DRAWING_LOGI("testTag OH_Drawing_RegionSetRegion: set empty region success");
    } else {
        DRAWING_LOGI("testTag OH_Drawing_RegionSetRegion: set empty region fail");
    }
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.f, 100.f, 300.f, 300.f); // 100, 100, 300, 300 创建矩形
    OH_Drawing_RegionSetRect(regionCopy, rect);
    OH_Drawing_RegionSetRegion(region, regionCopy, &isRegion);
    if (isRegion) {
        DRAWING_LOGI("testTag OH_Drawing_RegionSetRegion: set region success");
    } else {
        DRAWING_LOGI("testTag OH_Drawing_RegionSetRegion: set region fail");
    }
    bool isPointIn1 = OH_Drawing_RegionContains(region, 101, 101); // 101,101 点的坐标
    bool isPointIn2 = OH_Drawing_RegionContains(region, 299, 299); // 299,299 点的坐标
    bool isPointIn3 = OH_Drawing_RegionContains(region, 200, 200); // 200,200 点的坐标
    if (isPointIn1 && isPointIn2 && isPointIn3) {
        DRAWING_LOGI("testTag OH_Drawing_RegionSetRegion: copy region success");
    } else {
        DRAWING_LOGI("testTag OH_Drawing_RegionSetRegion: copy region fail");
    }
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(regionCopy);
    OH_Drawing_PenDestroy(pen);
}

void FunctionRegionIsEqual::OnTestFunction(OH_Drawing_Canvas* canvas)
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

void FunctionRegionGetBounds::OnTestFunction(OH_Drawing_Canvas* canvas)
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

void FunctionRegionOpWithRect::OnTestFunction(OH_Drawing_Canvas* canvas)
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

void FunctionRegionQuickContains::OnTestFunction(OH_Drawing_Canvas* canvas)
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

void FunctionRegionQuickRejectWithRegion::OnTestFunction(OH_Drawing_Canvas* canvas)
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
        DRAWING_LOGE("RegionQuickRejectWithRegion:: 20, 30, 90, 40 与区域没有交集");
    } else {
        DRAWING_LOGE("RegionQuickRejectWithRegion:: 20, 30, 90, 40 与区域有交集");
    }
    OH_Drawing_Region* other1 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect1 = OH_Drawing_RectCreate(120.0f, 60.0f, 150.0f, 70.0f); // create rect
    OH_Drawing_RegionSetRect(other1, otherRect1);
    OH_Drawing_RegionQuickRejectWithRegion(region, other1, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickRejectWithRegion:: 120, 60, 150, 70 与区域没有交集");
    } else {
        DRAWING_LOGE("RegionQuickRejectWithRegion:: 120, 60, 150, 70 与区域有交集");
    }
    OH_Drawing_Region* other2 = OH_Drawing_RegionCreate();
    OH_Drawing_Rect* otherRect2 = OH_Drawing_RectCreate(0.0f, 0.0f, 0.0f, 0.0f); // create rect
    OH_Drawing_RegionSetRect(other2, otherRect2);
    OH_Drawing_RegionQuickRejectWithRegion(region, other2, &res);
    if (res) {
        DRAWING_LOGE("RegionQuickRejectWithRegion:: 空矩形与区域没有交集");
    } else {
        DRAWING_LOGE("RegionQuickRejectWithRegion:: 空矩形与区域有交集");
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

void FunctionRegionTranslate::OnTestFunction(OH_Drawing_Canvas* canvas)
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