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
#include "brush_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>

#include "common/log_common.h"

const float NUMF_15 = 15.0f;

void BrushReset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushReset(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushCopy::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        demoRef = OH_Drawing_BrushCopy(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = nullptr;
    for (int i = 0; i < testCount_; i++) {
        demoRef = OH_Drawing_BrushCreate();
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushGetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushGetAlpha(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushSetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetAlpha(demoRef, NUMF_15);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushSetBlendMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetBlendMode(demoRef, BLEND_MODE_CLEAR);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushIsAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushIsAntiAlias(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushSetAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetAntiAlias(demoRef, NUMF_15);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushGetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushGetColor(demoRef);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushSetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    uint32_t color = 0xFF00FF00;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetColor(demoRef, color);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushSetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetFilter(demoRef, filter);
    }
    OH_Drawing_BrushDestroy(demoRef);
    OH_Drawing_FilterDestroy(filter);
};

void BrushSetShaderEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_ShaderEffect* effect = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetShaderEffect(demoRef, effect);
    }
    OH_Drawing_BrushDestroy(demoRef);
};

void BrushSetShadowLayer::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_ShadowLayer* effect = OH_Drawing_ShadowLayerCreate(2, 2, 2, 0xFF00FF00);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushSetShadowLayer(demoRef, effect);
    }
    OH_Drawing_BrushDestroy(demoRef);
    OH_Drawing_ShadowLayerDestroy(effect);
};

void BrushGetFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* demoRef = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_BrushGetFilter(demoRef, filter);
    }
    OH_Drawing_BrushDestroy(demoRef);
    OH_Drawing_FilterDestroy(filter);
};