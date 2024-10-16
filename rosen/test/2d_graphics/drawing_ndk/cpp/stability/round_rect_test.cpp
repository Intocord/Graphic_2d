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

#include "test_base.h"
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

#include "test_common.h"

#include "common/log_common.h"

void RoundRectRandom(
    OH_Drawing_RoundRect* roundRect, TestRend rand, int randNumber, uint32_t width, uint32_t height, int i)
{
    switch (randNumber) {
        case RAND_INDEX_0: {
            OH_Drawing_Point2D positions = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            // 5 OH_Drawing_CornerPos enum max
            OH_Drawing_RoundRectSetCorner(roundRect, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, i),
                positions);
            break;
        }
        case RAND_INDEX_1: {
            // 5 OH_Drawing_CornerPos enum max
            OH_Drawing_RoundRectGetCorner(roundRect, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, i));
            break;
        }
        default:
            break;
    }
}
// RoundRectCreate-RoundRectDestroy循环
void RoundRectCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectCreate OnTestStability");
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("RoundRectCreate=%{public}d ", i);
        OH_Drawing_Rect* rect =
            OH_Drawing_RectCreate(0, 0, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RoundRect* roundRect =
            OH_Drawing_RoundRectCreate(rect, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RectDestroy(rect);
        OH_Drawing_RoundRectDestroy(roundRect);
    }
}
// RoundRectCreate-相关配置接口全调用-RoundRectDestroy循环
void RoundRectAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectAll OnTestStability");
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("RoundRectAll=%{public}d ", i);
        OH_Drawing_Rect* rect =
            OH_Drawing_RectCreate(0, 0, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RoundRect* roundRect =
            OH_Drawing_RoundRectCreate(rect, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_Point2D positions = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        // 5 OH_Drawing_CornerPos enum max
        OH_Drawing_RoundRectSetCorner(roundRect, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, i),
            positions);
        // 5 OH_Drawing_CornerPos enum max
        OH_Drawing_RoundRectGetCorner(roundRect, DrawGetEnum(CORNER_POS_TOP_LEFT, CORNER_POS_BOTTOM_LEFT, i));
        OH_Drawing_RectDestroy(rect);
        OH_Drawing_RoundRectDestroy(roundRect);
    }
}
// RoundRect相关操作接口随机循环调用
void RoundRectRandomFuncStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectRandomFunc OnTestStability");
    TestRend rand;
    int randNumber = 1;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("RoundRectRandomFunc=%{public}d ", i);
        OH_Drawing_Rect* rect =
            OH_Drawing_RectCreate(0, 0, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RoundRect* roundRect =
            OH_Drawing_RoundRectCreate(rect, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        RoundRectRandom(roundRect, rand, rand.nextULessThan(randNumber), bitmapWidth_, bitmapHeight_, i);
        OH_Drawing_RectDestroy(rect);
        OH_Drawing_RoundRectDestroy(roundRect);
    }
}