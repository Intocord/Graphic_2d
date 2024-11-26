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
// RegionCreate-RegionDestroy
void RegionCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RegionCreate OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Region* region = OH_Drawing_RegionCreate();
        OH_Drawing_RegionDestroy(region);
    }
}
// RegionCreate-相关配置接口全调用-RegionDestroy循环
void RegionAllStability::RegionCreateTest(OH_Drawing_Region* region)
{
    region = OH_Drawing_RegionCreate();
}
void RegionAllStability::RegionSetRectTest(OH_Drawing_Region* region)
{
    OH_Drawing_RegionSetRect(region, rect_);
}
void RegionAllStability::RegionSetPathTest(OH_Drawing_Region* region)
{
    OH_Drawing_RegionSetPath(region, path_, other_);
}
void RegionAllStability::RegionDestroyTest(OH_Drawing_Region* region)
{
    OH_Drawing_RegionDestroy(region);
}
void RegionAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RegionAllStability OnTestStability");
    other_ = OH_Drawing_RegionCreate();
    rect_ = OH_Drawing_RectCreate(0, 0, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
    path_ = OH_Drawing_PathCreate();
    OH_Drawing_PathLineTo(path_, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
    for (int i = 0; i < testCount_; i++) {
        index_ = i;
        uint32_t funcIndexMax = SETTING_FUNCTION_REGION_DESTROY;
        for (int j = 0; j <= funcIndexMax; j++) {
            handlers_[j](region_);
        }
    }
    OH_Drawing_RectDestroy(rect_);
    OH_Drawing_PathDestroy(path_);
    OH_Drawing_RegionDestroy(other_);
}
// Region相关操作接口随机循环调用
void RegionRandomFuncStability::RegionContainsTest(OH_Drawing_Region* region)
{
    OH_Drawing_RegionContains(region, rand_.nextULessThan(bitmapWidth_), rand_.nextULessThan(bitmapHeight_));
}
void RegionRandomFuncStability::RegionOpTest(OH_Drawing_Region* region)
{
    OH_Drawing_RegionOp(region, other_, DrawGetEnum(REGION_OP_MODE_DIFFERENCE, REGION_OP_MODE_REPLACE, index_));
}
void RegionRandomFuncStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RegionRandomFuncStability OnTestStability");
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        uint32_t funcIndexMax = OPERATION_FUNCTION_REGION_OP;
        uint32_t index = rand.nextRangeU(0, funcIndexMax);
        handlers_[index](region_);
    }
}
