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
#include "simple_performance_brush_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>

const float NUMF_15 = 15.0f;

void SimplePerformanceBrushReset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushReset(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushCopy::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        demoRef = OH_Drawing_BrushCopy(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
        OH_Drawing_BrushDestroy(demoRef);
    }
};

void SimplePerformanceBrushGetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushGetAlpha(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushSetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetAlpha(demoRef, NUMF_15);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushSetBlendMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetBlendMode(demoRef, BLEND_MODE_CLEAR);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushIsAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushIsAntiAlias(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushSetAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetAntiAlias(demoRef, NUMF_15);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushGetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushGetColor(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushSetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    uint32_t color = 0xFF00FF00;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetColor(demoRef, color);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushSetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetFilter(demoRef, filter);
    }
    OH_Drawing_BrushDestroy(demoRef);
    OH_Drawing_FilterDestroy(filter);
};

void SimplePerformanceBrushSetShaderEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_ShaderEffect* effect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetShaderEffect(demoRef, effect);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void SimplePerformanceBrushSetShadowLayer::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    // 创建一个阴影 2 2 2 颜色 0xFF00FF00
    OH_Drawing_ShadowLayer* effect = OH_Drawing_ShadowLayerCreate(2, 2, 2, 0xFF00FF00);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetShadowLayer(demoRef, effect);
    }
    OH_Drawing_BrushDestroy(demoRef);
    OH_Drawing_ShadowLayerDestroy(effect);
};

void SimplePerformanceBrushGetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushGetFilter(demoRef, filter);
    }
    OH_Drawing_BrushDestroy(demoRef);
    OH_Drawing_FilterDestroy(filter);
};