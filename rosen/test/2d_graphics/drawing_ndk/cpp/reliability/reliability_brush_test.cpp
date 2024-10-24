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

#include "reliability_brush_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_image_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>
#include <thread>

#include "test_common.h"

#include "common/log_common.h"

// 两个线程
static void threadFunction(OH_Drawing_Canvas* canvas)
{
    float drawCount = 100;
    for (int i = 0; i < drawCount; i++) {
        DrawingFunc(canvas);
    }
}

// detach brush后，再调用draw接口
void ReliabilityDetachBrush::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityDetachBrush OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDetachBrush(canvas);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}

// attach brush后调用destroy接口，再调用draw接口
void ReliabilityAttachBrush::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityAttachBrush OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_BrushDestroy(brush);
    DrawingFunc(canvas);
}

// brush setShaderEffect后销毁ShaderEffect，再调用draw接口
void ReliabilityBrushSetShaderEffect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetShaderEffect OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_ShaderEffect* shaderEffect = OH_Drawing_ShaderEffectCreateColorShader(DRAW_COLORGREEN);
    OH_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_ShaderEffectDestroy(shaderEffect);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}

// brush setShadowLayer后销毁ShadowLayer，再调用draw接口
void ReliabilityBrushSetShadowLayer::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetShadowLayer OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(4.0, 3, 3, 0xFFFFFFFF);
    OH_Drawing_BrushSetShadowLayer(brush, shadowLayer);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_ShadowLayerDestroy(shadowLayer);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}

// brush setFilter后销毁Filter，再调用draw接口
void ReliabilityBrushSetFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetFilter OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_FilterDestroy(filter);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}

// brush setFilter后销毁ImageFilter，再调用draw接口
void ReliabilityBrushSetImageFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetImageFilter OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_BrushSetFilter(brush, filter);
    float sigmaX = 10;
    float sigmaY = 10;
    OH_Drawing_ImageFilter* imageFilter =
        OH_Drawing_ImageFilterCreateBlur(sigmaX, sigmaY, OH_Drawing_TileMode::CLAMP, nullptr);
    OH_Drawing_FilterSetImageFilter(filter, imageFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}

// brush setFilter后销毁MaskFilter，再调用draw接口
void ReliabilityBrushSetMaskFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetMaskFilter OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    float sigma = 10;
    bool respectCTM = true;
    OH_Drawing_MaskFilter* maskFilter = OH_Drawing_MaskFilterCreateBlur(OH_Drawing_BlurType::SOLID, sigma, respectCTM);
    OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_MaskFilterDestroy(maskFilter);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}
// brush setFilter后销毁ColorFilter，再调用draw接口
void ReliabilityBrushSetColorFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetColorFilter OnTestReliability");
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_ColorFilter* colorFilter =
        OH_Drawing_ColorFilterCreateBlendMode(DRAW_COLORGREEN, OH_Drawing_BlendMode::BLEND_MODE_CLEAR);
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_ColorFilterDestroy(colorFilter);
    DrawingFunc(canvas);
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，detach brush
void ReliabilityDetachBrushJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityDetachBrushJoinThread OnTestReliability");
    float drawCount = 100;
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    std::thread subThread(threadFunction, canvas);
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasDetachBrush(canvas);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，brush调用destroy接口
void ReliabilityAttachBrushJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityAttachBrushJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_BrushDestroy(brush);
    }
    subThread.join();
}

// draw过程中，brush 销毁ShaderEffect
void ReliabilityBrushSetShaderEffectJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetShaderEffectJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_ShaderEffect* shaderEffect = OH_Drawing_ShaderEffectCreateColorShader(DRAW_COLORGREEN);
        OH_Drawing_BrushSetShaderEffect(brush, shaderEffect);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，brush 销毁ShadowLayer
void ReliabilityBrushSetShadowLayerJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetShadowLayerJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(4.0, 3, 3, 0xFFFFFFFF);
        OH_Drawing_BrushSetShadowLayer(brush, shadowLayer);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_ShadowLayerDestroy(shadowLayer);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，brush 销毁Filter
void ReliabilityBrushSetFilterJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetFilterJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_BrushSetFilter(brush, filter);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_FilterDestroy(filter);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，brush 销毁ImageFilter
void ReliabilityBrushSetImageFilterJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetImageFilterJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_BrushSetFilter(brush, filter);
        float sigmaX = 10;
        float sigmaY = 10;
        OH_Drawing_ImageFilter* imageFilter =
            OH_Drawing_ImageFilterCreateBlur(sigmaX, sigmaY, OH_Drawing_TileMode::CLAMP, nullptr);
        OH_Drawing_FilterSetImageFilter(filter, imageFilter);
        OH_Drawing_BrushSetFilter(brush, filter);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_FilterDestroy(filter);
        OH_Drawing_ImageFilterDestroy(imageFilter);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，brush 销毁MaskFilter
void ReliabilityBrushSetMaskFilterJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetMaskFilterJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        float sigma = 10;
        bool respectCTM = true;
        OH_Drawing_MaskFilter* maskFilter =
            OH_Drawing_MaskFilterCreateBlur(OH_Drawing_BlurType::SOLID, sigma, respectCTM);
        OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
        OH_Drawing_BrushSetFilter(brush, filter);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_FilterDestroy(filter);
        OH_Drawing_MaskFilterDestroy(maskFilter);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}

// draw过程中，brush 销毁ColorFilter
void ReliabilityBrushSetColorFilterJoinThread::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("ReliabilityBrushSetColorFilterJoinThread OnTestReliability");
    float drawCount = 100;
    std::thread subThread(threadFunction, canvas);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_ColorFilter* colorFilter =
            OH_Drawing_ColorFilterCreateBlendMode(DRAW_COLORGREEN, OH_Drawing_BlendMode::BLEND_MODE_CLEAR);
        OH_Drawing_FilterSetColorFilter(filter, colorFilter);
        OH_Drawing_BrushSetFilter(brush, filter);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_FilterDestroy(filter);
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
    subThread.join();
    OH_Drawing_BrushDestroy(brush);
}