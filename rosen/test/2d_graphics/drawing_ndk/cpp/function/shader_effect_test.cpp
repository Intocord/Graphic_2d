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

#include "shader_effect_test.h"

#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_shader_effect.h>

void FunctionShaderEffectCreateBlendShader::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    float kSize = 400; // 画布大小 400
    DrawRect rect = { 0, 0, kSize, kSize };
    OH_Drawing_Point* startPts = OH_Drawing_PointCreate(rect.left, rect.top);
    OH_Drawing_Point* endPts = OH_Drawing_PointCreate(rect.right, rect.bottom);
    const uint32_t colors[] = {
        DRAW_COLORRED, // 0xFFFF0000
        DRAW_COLORBLUE, // 0xFF0000FF
    };
    const uint32_t otherColors[] = {
        DRAW_COLORBLACK, // 0xFF000000
        DRAW_COLORBLACK, // 0xFF000000
    };
    const float pos[] = { 0.0, 0.1 };

    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 20); // 画笔宽度 20
    OH_Drawing_ShaderEffect* srcShaderEffect = OH_Drawing_ShaderEffectCreateLinearGradient(
        startPts, endPts, colors, pos, 2, OH_Drawing_TileMode::REPEAT); // 线性渐变 2 色彩
    OH_Drawing_ShaderEffect* dstShaderEffect = OH_Drawing_ShaderEffectCreateLinearGradient(
        startPts, endPts, otherColors, nullptr, 2, OH_Drawing_TileMode::CLAMP); // 线性渐变 2 色彩
    OH_Drawing_ShaderEffect* shaderEffect = OH_Drawing_ShaderEffectCreateBlendShader(
        dstShaderEffect, srcShaderEffect, BLEND_MODE_SRC);

    OH_Drawing_PenSetShaderEffect(pen, shaderEffect);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 0, 0);
    OH_Drawing_PathLineTo(path, 500, 500); // 画笔路径 500, 500
    OH_Drawing_CanvasDrawPath(canvas, path);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PointDestroy(startPts);
    OH_Drawing_PointDestroy(endPts);
    OH_Drawing_ShaderEffectDestroy(srcShaderEffect);
    OH_Drawing_ShaderEffectDestroy(dstShaderEffect);
    OH_Drawing_ShaderEffectDestroy(shaderEffect);
}