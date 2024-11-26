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

#include "round_rect_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_base.h"
#include "test_common.h"

#include "common/log_common.h"

// RoundRectCreate-RoundRectDestroy循环
void RoundRectCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectCreate OnTestStability");
    TestRend rand;
    OH_Drawing_Rect* rect =
        OH_Drawing_RectCreate(0, 0, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RoundRect* roundRect =
            OH_Drawing_RoundRectCreate(rect, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RoundRectDestroy(roundRect);
    }
    OH_Drawing_RectDestroy(rect);
}
// RoundRectCreate-相关配置接口全调用-RoundRectDestroy循环
void RoundRectAllStability::RoundRectCreateTest(OH_Drawing_RoundRect* roundRect)
{
    OH_Drawing_Rect* rect =
        OH_Drawing_RectCreate(0, 0, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
    roundRect = OH_Drawing_RoundRectCreate(rect, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
}
void RoundRectAllStability::RoundRectSetCornerTest(OH_Drawing_RoundRect* roundRect)
{
    OH_Drawing_Point2D positions = { rand_.nextRangeF(0, bitmapWidth_), rand_.nextRangeF(0, bitmapHeight_) };
    OH_Drawing_RoundRectSetCorner(
        roundRect, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, index_), positions);
}
void RoundRectAllStability::RoundRectDestroyTest(OH_Drawing_RoundRect* roundRect)
{
    OH_Drawing_RoundRectDestroy(roundRect);
}
void RoundRectAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectAll OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        index_ = i;
        uint32_t funcIndexMax = SETTING_FUNCTION_ROUND_RECT_DESTROY;
        for (int j = 0; j <= funcIndexMax; j++) {
            handlers_[j](roundRect_);
        }
    }
}
// RoundRect相关操作接口随机循环调用
void RoundRectRandomFuncStability::RoundRectGetCornerTest(OH_Drawing_RoundRect* roundRect)
{
    OH_Drawing_RoundRectGetCorner(roundRect, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, index_));
}
void RoundRectRandomFuncStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectRandomFunc OnTestStability");
    OH_Drawing_Rect* rect =
        OH_Drawing_RectCreate(0, 0, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
    roundRect_ =
        OH_Drawing_RoundRectCreate(rect, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
    OH_Drawing_Point2D positions = { rand_.nextRangeF(0, bitmapWidth_), rand_.nextRangeF(0, bitmapHeight_) };
    OH_Drawing_RoundRectSetCorner(
        roundRect_, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, index_), positions);
    for (int i = 0; i < testCount_; i++) {
        index_ = i;
        uint32_t funcIndexMax = OPERATION_FUNCTION_ROUND_RECT_GET_CORNER;
        uint32_t index = rand_.nextRangeU(0, funcIndexMax);
        handlers_[index](roundRect_);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect_);
}