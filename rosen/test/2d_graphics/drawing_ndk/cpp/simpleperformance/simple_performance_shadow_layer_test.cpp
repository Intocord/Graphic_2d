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

#include "simple_performance_shadow_layer_test.h"

#include <native_drawing/drawing_shadow_layer.h>

#include "test_common.h"

const float NUM_F10 = 10.0f;
const float NUM_F5 = 5.0f;

void SimplePerformanceShadowLayerCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ShadowLayer* layer = OH_Drawing_ShadowLayerCreate(NUM_F10, NUM_F5, NUM_F5, 0xFF00FF00);
        OH_Drawing_ShadowLayerDestroy(layer);
    }
}