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

#include "test_common.h"

#include "common/log_common.h"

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