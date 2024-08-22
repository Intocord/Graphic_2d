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

#include "test_common.h"

#include "common/log_common.h"

// BrushCreate-相关配置接口全调用-BrushDestroy循环调用
void StabilityBrushCreate::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBrushCreate OnTestStability %{public}d", i);
        OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
        OH_Drawing_BrushSetColor(brush, rand.nextU());
        OH_Drawing_BrushGetColor(brush);
        // 2 for test,rand true or false
        OH_Drawing_BrushSetAntiAlias(brush, i % 2 == 0);
        OH_Drawing_BrushIsAntiAlias(brush);
        OH_Drawing_BrushSetAlpha(brush, rand.nextULessThan(0xFF));
        OH_Drawing_ShaderEffect* effect = OH_Drawing_ShaderEffectCreateColorShader(rand.nextU());
        OH_Drawing_BrushSetShaderEffect(brush, effect);
        OH_Drawing_ShadowLayer* layer =
            OH_Drawing_ShadowLayerCreate(rand.nextRangeF(1, bitmapWidth_), rand.nextF(), rand.nextF(), rand.nextU());
        OH_Drawing_BrushSetShadowLayer(brush, layer);
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_BrushSetFilter(brush, filter);
        OH_Drawing_BrushGetFilter(brush, filter);
        OH_Drawing_BrushSetBlendMode(brush, DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
        OH_Drawing_BrushReset(brush);
        OH_Drawing_FilterDestroy(filter);
        OH_Drawing_ShadowLayerDestroy(layer);
        OH_Drawing_ShaderEffectDestroy(effect);
        OH_Drawing_BrushDestroy(brush);
    }
};

// BrushCopy-BrushDestroy循环调用
void StabilityBrushCopy::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    OH_Drawing_Brush* brush1 = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBrushCreate OnTestStability %{public}d", i);
        OH_Drawing_Brush* brush = OH_Drawing_BrushCopy(brush1);
        OH_Drawing_BrushSetColor(brush, rand.nextU());
        OH_Drawing_BrushGetColor(brush);
        // 2 for test,rand true or false
        OH_Drawing_BrushSetAntiAlias(brush, i % 2 == 0);
        OH_Drawing_BrushIsAntiAlias(brush);
        OH_Drawing_BrushSetAlpha(brush, rand.nextULessThan(0xFF));
        OH_Drawing_ShaderEffect* effect = OH_Drawing_ShaderEffectCreateColorShader(rand.nextU());
        OH_Drawing_BrushSetShaderEffect(brush, effect);
        OH_Drawing_ShadowLayer* layer =
            OH_Drawing_ShadowLayerCreate(rand.nextRangeF(1, bitmapWidth_), rand.nextF(), rand.nextF(), rand.nextU());
        OH_Drawing_BrushSetShadowLayer(brush, layer);
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_BrushSetFilter(brush, filter);
        OH_Drawing_BrushGetFilter(brush, filter);
        OH_Drawing_BrushSetBlendMode(brush, DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
        OH_Drawing_BrushReset(brush);
        OH_Drawing_FilterDestroy(filter);
        OH_Drawing_ShadowLayerDestroy(layer);
        OH_Drawing_ShaderEffectDestroy(effect);
        OH_Drawing_BrushDestroy(brush);
    }
    OH_Drawing_BrushDestroy(brush1);
};

static void RandInvoke(OH_Drawing_Brush* brush)
{
    TestRend rand;
    uint32_t funcIndexMax = 10;
    uint32_t index = rand.nextRangeU(0, funcIndexMax);
    switch (index) {
        case RAND_INDEX_0: {
            OH_Drawing_BrushSetColor(brush, rand.nextU());
            break;
        }
        case RAND_INDEX_1: {
            OH_Drawing_BrushGetColor(brush);
            break;
        }
        case RAND_INDEX_2: {
            // 2 for test,rand true or false
            OH_Drawing_BrushSetAntiAlias(brush, rand.nextU() % 2 == 0);
            break;
        }
        case RAND_INDEX_3: {
            OH_Drawing_BrushIsAntiAlias(brush);
            break;
        }
        case RAND_INDEX_4: {
            OH_Drawing_BrushSetAlpha(brush, rand.nextULessThan(0xFF));
            break;
        }
        case RAND_INDEX_5: {
            OH_Drawing_ShaderEffect* effect = OH_Drawing_ShaderEffectCreateColorShader(rand.nextU());
            OH_Drawing_BrushSetShaderEffect(brush, effect);
            OH_Drawing_ShaderEffectDestroy(effect);
            break;
        }
        case RAND_INDEX_6: {
            OH_Drawing_ShadowLayer* layer =
                OH_Drawing_ShadowLayerCreate(rand.nextRangeF(1, 100), rand.nextF(), rand.nextF(), rand.nextU());
            OH_Drawing_BrushSetShadowLayer(brush, layer);
            OH_Drawing_ShadowLayerDestroy(layer);
            break;
        }
        case RAND_INDEX_7: {
            OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
            OH_Drawing_BrushSetFilter(brush, filter);
            OH_Drawing_FilterDestroy(filter);
            break;
        }
        case RAND_INDEX_8: {
            OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
            OH_Drawing_BrushGetFilter(brush, filter);
            OH_Drawing_FilterDestroy(filter);
            break;
        }
        case RAND_INDEX_9: {
            OH_Drawing_BrushSetBlendMode(brush, DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, rand.nextU()));
            break;
        }
        case RAND_INDEX_10: {
            OH_Drawing_BrushReset(brush);
            break;
        }
        default:
        {
            break;
        }
    }
}

////Brush相关操作随机循环调用
void StabilityBrushRandInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand;
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityBrushRandInvoke OnTestStability %{public}d", i);
        OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
        RandInvoke(brush);
        OH_Drawing_BrushDestroy(brush);
    }
};