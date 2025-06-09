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

#include "simple_performance_path_effect_test.h"

#include <native_drawing/drawing_path_effect.h>

#include "test_common.h"

void SimplePerformancePathEffectCreateDashPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float intervals[2] = { 1, 1 };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect =
            OH_Drawing_CreateDashPathEffect(intervals, 2, 0); // 2, 0 这些数字用于设置路径
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
}