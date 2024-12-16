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


void SimplePerformancePathEffectCreateDiscretePathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateDiscretePathEffect(1.0, 1.0, 1);
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
}

void SimplePerformancePathEffectCreateCornerPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateCornerPathEffect(1);
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
}

void SimplePerformancePathEffectCreateComposePathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float intervals[] = { 1, 1, 1 };
    // 线型为虚线，线宽为3，偏移量为0
    OH_Drawing_PathEffect* pathEffect1 = OH_Drawing_CreateDashPathEffect(intervals, 3, 0.0);
    OH_Drawing_PathEffect* pathEffect2 = OH_Drawing_CreateDashPathEffect(intervals, 1, 1.0);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateComposePathEffect(pathEffect1, pathEffect2);
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
    OH_Drawing_PathEffectDestroy(pathEffect1);
    OH_Drawing_PathEffectDestroy(pathEffect2);
}

void SimplePerformancePathEffectCreatePathDashEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreatePathDashEffect(path, 10.0, 10.0,
            OH_Drawing_PathEffectType::PATH_EFFECT_TRANSLATE); // 线宽为10.0，偏移量为10.0
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
    OH_Drawing_PathDestroy(path);
}

void SimplePerformancePathEffectCreateSumPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float intervals[] = { 1, 1, 1 };
    // 线型为虚线，线宽为3，偏移量为0
    OH_Drawing_PathEffect* pathEffect1 = OH_Drawing_CreateDashPathEffect(intervals, 3, 0.0);
    OH_Drawing_PathEffect* pathEffect2 = OH_Drawing_CreateDashPathEffect(intervals, 1, 1.0);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateSumPathEffect(pathEffect1, pathEffect2);
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
    OH_Drawing_PathEffectDestroy(pathEffect1);
    OH_Drawing_PathEffectDestroy(pathEffect2);
}