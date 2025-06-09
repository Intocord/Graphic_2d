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

#include "simple_performance_mask_filter_test.h"

#include <native_drawing/drawing_mask_filter.h>

#include "test_common.h"

void SimplePerformanceMaskFilterCreateBlur::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float sigma = 10.f; // 10.f 高斯模糊的标准偏差
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MaskFilter* maskFilter = OH_Drawing_MaskFilterCreateBlur(OH_Drawing_BlurType::NORMAL, sigma, true);
        OH_Drawing_MaskFilterDestroy(maskFilter);
    }
}