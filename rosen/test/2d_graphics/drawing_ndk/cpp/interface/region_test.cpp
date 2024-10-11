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

#include <multimedia/image_framework/image_pixel_map_mdk.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_region.h>

#include "test_common.h"

#include "common/log_common.h"

void RegionGetBounds::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    // rect left[100.0f], top[100.0f], right[256.0f], bottom[256.0f]
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f);
    OH_Drawing_RegionSetRect(region, rect);
    // rect left[0.0f], top[400.0f], right[500.0f], bottom[600.0f]
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(0.0f, 400.0f, 500.0f, 600.0f);
    OH_Drawing_RegionGetBounds(region, otherRect);
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_RegionSetRect(region, otherRect);
    bool ret1 = OH_Drawing_RectGetTop(rect) == OH_Drawing_RectGetTop(otherRect);
    bool ret2 = OH_Drawing_RectGetBottom(rect) == OH_Drawing_RectGetBottom(otherRect);
    bool ret3 = OH_Drawing_RectGetLeft(rect) == OH_Drawing_RectGetLeft(otherRect);
    bool ret4 = OH_Drawing_RectGetRight(rect) == OH_Drawing_RectGetRight(otherRect);
    if(ret1 && ret2 && ret3 && ret4) {
        OH_Drawing_CanvasDrawRegion(canvas, region);   
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(otherRect);
}

void RegionEquals::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_Region* region2 = region;
    // rect left[100.0f], top[100.0f], right[256.0f], bottom[256.0f]
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f);
    OH_Drawing_RegionSetRect(region2, rect);
    if(OH_Drawing_RegionEquals(region, region2)){
        OH_Drawing_CanvasDrawRegion(canvas, region2);   
    }
    OH_Drawing_RegionDestroy(region);
}

void RegionQuickContains::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    // rect left[100.0f], top[100.0f], right[256.0f], bottom[256.0f]
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f);
    OH_Drawing_RegionSetRect(region, rect);
    if(OH_Drawing_RegionQuickContains(region, rect)){
        OH_Drawing_CanvasDrawRegion(canvas, region);   
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(rect);
}

void RegionQuickReject::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    // rect left[100.0f], top[100.0f], right[256.0f], bottom[256.0f]
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f);
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    // rect left[400.0f], top[400.0f], right[500.0f], bottom[500.0f]
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(400.0f, 400.0f, 500.0f, 500.0f);
    OH_Drawing_RegionSetRect(other, otherRect);
    if(OH_Drawing_RegionQuickReject(region, other)){
        OH_Drawing_CanvasDrawRegion(canvas, region);   
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(otherRect);
}

void RegionOpWithRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    // rect left[100.0f], top[100.0f], right[256.0f], bottom[256.0f]
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f);
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    // rect left[0.0f], top[400.0f], right[500.0f], bottom[600.0f]
    OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(0.0f, 400.0f, 500.0f, 600.0f);
    OH_Drawing_RegionSetRect(other, otherRect);
    if(OH_Drawing_RegionOpWithRect(region, rect, other, OH_Drawing_RegionOpMode::REGION_OP_MODE_REPLACE)){
        OH_Drawing_CanvasDrawRegion(canvas, region);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(otherRect);
}

void RegionTranslate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    // rect left[100.0f], top[100.0f], right[256.0f], bottom[256.0f]
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100.0f, 100.0f, 256.0f, 256.0f);
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Region* other = OH_Drawing_RegionCreate();
    OH_Drawing_CanvasDrawRegion(canvas, region);
    if(OH_Drawing_RegionTranslate(region, 100, 100, other) == OH_Drawing_ErrorCode::OH_DRAWING_SUCCESS){
        // rect left[200.0f], top[200.0f], right[356.0f], bottom[356.0f]
        OH_Drawing_Rect* otherRect = OH_Drawing_RectCreate(200.0f, 200.0f, 356.0f, 356.0f);
        OH_Drawing_RegionGetBounds(other, rect);
        bool ret1 = OH_Drawing_RectGetLeft(rect) == OH_Drawing_RectGetLeft(otherRect);
        bool ret2 = OH_Drawing_RectGetTop(rect) == OH_Drawing_RectGetTop(otherRect);
        bool ret3 = OH_Drawing_RectGetRight(rect) == OH_Drawing_RectGetRight(otherRect);
        bool ret4 = OH_Drawing_RectGetBottom(rect) == OH_Drawing_RectGetBottom(otherRect);
        if(ret1 && ret2 && ret3 && ret4) {
            OH_Drawing_CanvasDrawRegion(canvas, other);
        }
        OH_Drawing_RectDestroy(otherRect);
    }
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RegionDestroy(other);
    OH_Drawing_RectDestroy(rect);
}

