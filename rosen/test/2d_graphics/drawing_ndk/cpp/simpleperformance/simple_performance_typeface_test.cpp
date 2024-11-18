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

#include "simple_performance_typeface_test.h"

#include <bits/alltypes.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_memory_stream.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>
#include <native_drawing/drawing_typeface.h>

#include "test_common.h"
#include "simple_performance_typeface_test.h"

#include "common/log_common.h"

const float_t NUM_50 = (50);
const float_t NUM_60 = (60);
const float_t NUM_100 = (100);
const float_t NUM_200 = (200);
const float_t NUM_600 = (600);

void SimplePerformanceTypefaceIsEqual::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    bool isEqual = false;

    OH_Drawing_Typeface* typeface_A = OH_Drawing_TypefaceCreateDefault();
    OH_Drawing_Typeface* typeface_B = OH_Drawing_TypefaceCreateDefault();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TypefaceIsEqual(typeface_A, typeface_B, &isEqual);
    }

    OH_Drawing_TypefaceDestroy(typeface_A);
    OH_Drawing_TypefaceDestroy(typeface_B);
}