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

#include "simple_performance_filter_test.h"

#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_image_filter.h>
#include <native_drawing/drawing_mask_filter.h>

#include "test_common.h"

const int NUM_10 = 10;

void SimplePerformanceFilterCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_FilterDestroy(filter);
    }
}

void SimplePerformanceFilterSetMaskFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_MaskFilter* maskFilter = OH_Drawing_MaskFilterCreateBlur(OH_Drawing_BlurType::NORMAL, NUM_10, true);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    }
    OH_Drawing_MaskFilterDestroy(maskFilter);
    OH_Drawing_FilterDestroy(filter);
}

void SimplePerformanceFilterSetImageFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    float sigmaX = 0.f;
    float sigmaY = 0.f;
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateBlur(sigmaX, sigmaY, CLAMP, nullptr);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FilterSetImageFilter(filter, imageFilter);
    }
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_FilterDestroy(filter);
}

void SimplePerformanceFilterSetColorFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(0xFFFFFFFF,
        OH_Drawing_BlendMode::BLEND_MODE_SRC);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    }
    OH_Drawing_ColorFilterDestroy(colorFilter);
    OH_Drawing_FilterDestroy(filter);
}

void SimplePerformanceFilterGetColorFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(0xFFFFFFFF,
        OH_Drawing_BlendMode::BLEND_MODE_SRC);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    }
    OH_Drawing_ColorFilterDestroy(colorFilter);
    OH_Drawing_FilterDestroy(filter);
}
