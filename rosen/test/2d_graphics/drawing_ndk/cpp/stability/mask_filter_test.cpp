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

#include "mask_filter_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_rect.h>

#include "test_common.h"

#include "common/log_common.h"

// MaskFilterCreateBlur-MaskFilterDestroy循环
void MaskFilterCreateBlurStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MaskFilterCreateBlurStability OnTestStability");
    TestRend rand = TestRend();
    for (int i = 0; i < testCount_; i++) {
        float min = 1;
        // 50 for test
        float max = 50;
        float sigma = rand.nextRangeF(min, max);
        OH_Drawing_MaskFilter* maskFilter = OH_Drawing_MaskFilterCreateBlur(DrawGetEnum(NORMAL, INNER, i), sigma, true);
        OH_Drawing_MaskFilterDestroy(maskFilter);
    }
}
