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

#include "filter_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_color_space.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_image_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

#include "common/log_common.h"

static void filterRandIndex0(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    float sigma = 10.f; // 10.f 高斯模糊的标准偏差
    // 2 for test,rand true or false
    OH_Drawing_MaskFilter* maskFilter =
        OH_Drawing_MaskFilterCreateBlur(DrawGetEnum(OH_Drawing_BlurType::NORMAL, INNER, i), sigma, i % 2 == 0);
    OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    OH_Drawing_MaskFilterDestroy(maskFilter);
}

static void filterRandIndex1(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(
        rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

static void filterRandIndex2(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter1 = OH_Drawing_ColorFilterCreateBlendMode(
        rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
    OH_Drawing_ColorFilter* colorFilter2 = OH_Drawing_ColorFilterCreateBlendMode(
        rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateCompose(colorFilter1, colorFilter2);
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter1);
    OH_Drawing_ColorFilterDestroy(colorFilter2);
}

static void filterRandIndex3(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    float colorMatrix[20] = { 1, 0, 0, 0, 0, // 1, 0, 0, 0, 0, 颜色矩阵参数
        0, 1, 0, 0, 0,                       // 0, 1, 0, 0, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0,                   // 0, 0, 0.5, 0.5, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0 };                 // 0, 0, 0.5, 0.5, 0 颜色矩阵参数
    OH_Drawing_ColorFilter* colorFilter = colorFilter = OH_Drawing_ColorFilterCreateMatrix(colorMatrix);
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

static void filterRandIndex4(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter = colorFilter = OH_Drawing_ColorFilterCreateLinearToSrgbGamma();
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

static void filterRandIndex5(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter = colorFilter = OH_Drawing_ColorFilterCreateLinearToSrgbGamma();
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

static void filterRandIndex6(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateLuma();
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

static void filterRandIndex7(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(
        rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter, nullptr);
    OH_Drawing_FilterSetImageFilter(filter, imageFilter);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

static void filterRandIndex8(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ImageFilter* imageFilter =
        OH_Drawing_ImageFilterCreateBlur(10, 20, DrawGetEnum(CLAMP, DECAL, i), nullptr);
    OH_Drawing_FilterSetImageFilter(filter, imageFilter);
    OH_Drawing_ImageFilterDestroy(imageFilter);
}

static void filterRandIndex9(OH_Drawing_Filter* filter, TestRend rand, std::int32_t i)
{
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(
        rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter, nullptr);
    // 10 for test, 20 for test
    OH_Drawing_ImageFilter* imageFilter1 =
        OH_Drawing_ImageFilterCreateBlur(10, 20, DrawGetEnum(CLAMP, DECAL, i), imageFilter);
    OH_Drawing_FilterSetImageFilter(filter, imageFilter1);
    OH_Drawing_FilterGetColorFilter(filter, colorFilter);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_ImageFilterDestroy(imageFilter1);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}

// FilterCreate-FilterDestroy循环
void StabilityFilterCreate::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityFilterCreate OnTestStability %{public}d", i);
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_FilterDestroy(filter);
    }
}

// FilterCreate-相关配置接口全调用-FilterDestroy循环
void StabilityFilterInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityFilterInvoke OnTestStability %{public}d", i);
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        float sigma = 10.f; // 10.f 高斯模糊的标准偏差
        // 2 for test,rand true or false
        OH_Drawing_MaskFilter* maskFilter =
            OH_Drawing_MaskFilterCreateBlur(DrawGetEnum(OH_Drawing_BlurType::NORMAL, INNER, i), sigma, i % 2 == 0);
        OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
        OH_Drawing_MaskFilterDestroy(maskFilter);

        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateSrgbGammaToLinear();
        OH_Drawing_FilterSetColorFilter(filter, colorFilter);
        OH_Drawing_FilterGetColorFilter(filter, colorFilter);
        OH_Drawing_ColorFilterDestroy(colorFilter);

        OH_Drawing_ColorFilter* colorFilter1 = OH_Drawing_ColorFilterCreateSrgbGammaToLinear();
        OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter1, nullptr);
        OH_Drawing_FilterSetImageFilter(filter, imageFilter);
        OH_Drawing_ImageFilterDestroy(imageFilter);
        OH_Drawing_ColorFilterDestroy(colorFilter1);
        OH_Drawing_FilterDestroy(filter);
    }
}

static void RandInvoke(OH_Drawing_Filter* filter, std::int32_t i)
{
    TestRend rand;
    uint32_t funcIndexMax = 9;
    uint32_t index = rand.nextRangeU(0, funcIndexMax);
    switch (index) {
        case RAND_INDEX_0: {
            filterRandIndex0(filter, rand, i);
            break;
        }
        case RAND_INDEX_1: {
            filterRandIndex1(filter, rand, i);
            break;
        }
        case RAND_INDEX_2: {
            filterRandIndex2(filter, rand, i);
            break;
        }
        case RAND_INDEX_3: {
            filterRandIndex3(filter, rand, i);
            break;
        }
        case RAND_INDEX_4: {
            filterRandIndex4(filter, rand, i);
            break;
        }
        case RAND_INDEX_5: {
            filterRandIndex5(filter, rand, i);
            break;
        }
        case RAND_INDEX_6: {
            filterRandIndex6(filter, rand, i);
            break;
        }
        case RAND_INDEX_7: {
            filterRandIndex7(filter, rand, i);
            break;
        }
        case RAND_INDEX_8: {
            filterRandIndex8(filter, rand, i);
            break;
        }
        case RAND_INDEX_9: {
            filterRandIndex9(filter, rand, i);
            break;
        }
        default:
            break;
    }
}

// FilterCreate-相关配置接口全调用-FilterDestroy循环
void StabilityFilterRandInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityFilterRandInvoke OnTestStability %{public}d", i);
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        RandInvoke(filter, i);
        OH_Drawing_FilterDestroy(filter);
    }
}

// ImageFilterCreateBlur-ImageFilterDestroy循环
void StabilityImageFilterCreateBlur::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityImageFilterCreateBlur OnTestStability %{public}d", i);
        // 10 for test, 20 for test
        OH_Drawing_ImageFilter* imageFilter =
            OH_Drawing_ImageFilterCreateBlur(10, 20, DrawGetEnum(CLAMP, DECAL, i), nullptr);
        // 10 for test, 20 for test
        OH_Drawing_ImageFilter* imageFilter1 =
            OH_Drawing_ImageFilterCreateBlur(10, 20, DrawGetEnum(CLAMP, DECAL, i), imageFilter);
        OH_Drawing_ImageFilterDestroy(imageFilter1);
        OH_Drawing_ImageFilterDestroy(imageFilter);
    }
}

// ImageFilterCreateFromColorFilter-ImageFilterDestroy循环
void StabilityImageFilterCreateFromColorFilter::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityImageFilterCreateFromColorFilter OnTestStability %{public}d", i);
        OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(
            rand.nextU(), DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
        OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter, nullptr);
        OH_Drawing_ImageFilter* imageFilter1 = OH_Drawing_ImageFilterCreateFromColorFilter(colorFilter, imageFilter);
        OH_Drawing_ImageFilterDestroy(imageFilter1);
        OH_Drawing_ImageFilterDestroy(imageFilter);
    }
}