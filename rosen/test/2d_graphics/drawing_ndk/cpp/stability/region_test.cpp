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

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_error_code.h>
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

void RegionRandom(OH_Drawing_Region* region, TestRend rand, int randNumber, uint32_t width, uint32_t height, int i)
{
    switch (randNumber) {
        case RAND_INDEX_0: {
            OH_Drawing_RegionContains(region, rand.nextULessThan(width), rand.nextULessThan(height));
            break;
        }
        case RAND_INDEX_1: {
            OH_Drawing_Region* other = OH_Drawing_RegionCreate();
            // 7 OH_Drawing_RegionOpMode enum max
            OH_Drawing_RegionOp(region, other, DrawGetEnum(REGION_OP_MODE_DIFFERENCE, REGION_OP_MODE_REPLACE, i));
            OH_Drawing_RegionDestroy(other);
            break;
        }
        case RAND_INDEX_2: {
            OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, rand.nextULessThan(width), rand.nextULessThan(height));
            OH_Drawing_RegionSetRect(region, rect);
            break;
        }
        case RAND_INDEX_3: {
            OH_Drawing_Path* path = OH_Drawing_PathCreate();
            OH_Drawing_Region* other = OH_Drawing_RegionCreate();
            OH_Drawing_PathLineTo(path, rand.nextULessThan(width), rand.nextULessThan(height));
            OH_Drawing_RegionSetPath(region, path, other);
            OH_Drawing_RegionDestroy(other);
            OH_Drawing_PathDestroy(path);
            break;
        }
        default:
            break;
    }
}

// RegionCreate-RegionDestroy
void RegionCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RegionCreate OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("RegionCreate=%{public}d ", i);
        OH_Drawing_Region* region = OH_Drawing_RegionCreate();
        OH_Drawing_RegionDestroy(region);
    }
}
// RegionCreate-相关配置接口全调用-RegionDestroy循环
void RegionAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RegionAllStability OnTestStability");
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("RegionAllStability=%{public}d ", i);
        OH_Drawing_Region* other = OH_Drawing_RegionCreate();
        OH_Drawing_Region* region = OH_Drawing_RegionCreate();
        OH_Drawing_Rect* rect =
            OH_Drawing_RectCreate(0, 0, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_PathLineTo(path, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RegionContains(region, rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapHeight_));
        OH_Drawing_RegionOp(region, other, DrawGetEnum(REGION_OP_MODE_DIFFERENCE, REGION_OP_MODE_REPLACE, i));
        OH_Drawing_RegionSetRect(region, rect);
        OH_Drawing_RegionSetPath(region, path, other);
        OH_Drawing_RegionDestroy(region);
        OH_Drawing_PathDestroy(path);
        OH_Drawing_RectDestroy(rect);
    }
}
// Region相关操作接口随机循环调用
void RegionRandomFuncStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RegionRandomFuncStability OnTestStability");
    TestRend rand;
    int randNumber = 3;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("RegionRandomFuncStability=%{public}d ", i);
        OH_Drawing_Region* region = OH_Drawing_RegionCreate();
        RegionRandom(region, rand, rand.nextULessThan(randNumber), bitmapWidth_, bitmapHeight_, i);
        OH_Drawing_RegionDestroy(region);
    }
}

