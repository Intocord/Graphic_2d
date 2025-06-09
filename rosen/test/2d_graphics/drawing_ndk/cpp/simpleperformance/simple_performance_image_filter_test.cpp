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

#include "simple_performance_image_filter_test.h"

#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_image_filter.h>

#include "test_common.h"

const float NUMF_15 = 15.0f;

void SimplePerformanceImageFilterCreateBlur::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ImageFilter* imageFilter = nullptr;
    for (int i = 0; i < testCount_; i++) {
        imageFilter = OH_Drawing_ImageFilterCreateBlur(NUMF_15, NUMF_15, CLAMP, imageFilter);
    }
    OH_Drawing_ImageFilterDestroy(imageFilter);
}

void SimplePerformanceImageFilterCreateFromColorFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ImageFilter* imageFilter = nullptr;
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(0xFF, BLEND_MODE_DST_ATOP);
    for (int i = 0; i < testCount_; i++) {
        imageFilter = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter, imageFilter);
    }
    OH_Drawing_ColorFilterDestroy(colorFilter);
    OH_Drawing_ImageFilterDestroy(imageFilter);
}
