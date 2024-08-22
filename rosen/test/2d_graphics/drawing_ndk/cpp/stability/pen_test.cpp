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

#include "pen_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_memory_stream.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>
#include <native_drawing/drawing_text_blob.h>
#include <native_drawing/drawing_typeface.h>
#include <native_drawing/drawing_types.h>

#include "test_common.h"

#include "common/log_common.h"

void PenRandom(OH_Drawing_Pen* pen, TestRend rand, int randNumber, uint32_t width, uint32_t height, int i)
{
    switch (randNumber) {
        case 0: {
            OH_Drawing_Pen* pen1 = OH_Drawing_PenCopy(pen);
            OH_Drawing_PenDestroy(pen1);
        }
        case 1: {
            OH_Drawing_PenSetAntiAlias(pen, (i % 2 == 0));
        }
        case 2: {
            OH_Drawing_PenIsAntiAlias(pen);
        }
        case 3: {
            OH_Drawing_PenSetColor(pen, rand.nextULessThan(0xffffffff));
        }
        case 4: {
            OH_Drawing_PenGetColor(pen);
        }
        case 5: {
            OH_Drawing_PenSetAlpha(pen, rand.nextULessThan(0xff));
        }
        case 6: {
            OH_Drawing_PenGetAlpha(pen);
        }
        case 7: {
            OH_Drawing_PenSetWidth(pen, rand.nextRangeF(0, width));
        }
        case 8: {
            OH_Drawing_PenGetWidth(pen);
        }
        case 9: {
            OH_Drawing_PenSetMiterLimit(pen, rand.nextULessThan(10));
        }
        case 10: {
            OH_Drawing_PenGetMiterLimit(pen);
        }
        case 11: {
            OH_Drawing_PenSetCap(pen, (OH_Drawing_PenLineCapStyle)(i % 4));
        }
        case 12: {
            OH_Drawing_PenGetCap(pen);
        }
        case 13: {
            OH_Drawing_PenSetJoin(pen, (OH_Drawing_PenLineJoinStyle)(i % 4));
        }
        case 14: {
            OH_Drawing_PenGetJoin(pen);
        }
        case 15: {
            OH_Drawing_ShaderEffect* shaderEffect =
                OH_Drawing_ShaderEffectCreateColorShader(rand.nextULessThan(0xffffffff));
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect);
            OH_Drawing_ShaderEffectDestroy(shaderEffect);
        }
        case 16: {
            OH_Drawing_Point* startPt = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            OH_Drawing_Point* endPt = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_ShaderEffect* shaderEffect1 = OH_Drawing_ShaderEffectCreateLinearGradient(
                startPt, endPt, Color, pos, 2, (OH_Drawing_TileMode)(i % 5));
            OH_Drawing_PointDestroy(startPt);
            OH_Drawing_PointDestroy(endPt);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect1);
            OH_Drawing_ShaderEffectDestroy(shaderEffect1);
        }
        case 17: {
            OH_Drawing_Point2D startPt2 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Point2D endPt2 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_ShaderEffect* shaderEffect2 = OH_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(
                &startPt2, &endPt2, Color, pos, 2, (OH_Drawing_TileMode)(i % 5), matrix);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect2);
            OH_Drawing_ShaderEffectDestroy(shaderEffect2);
            OH_Drawing_MatrixDestroy(matrix);
        }
        case 18: {
            OH_Drawing_Point* centerPt = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            float radius = rand.nextRangeF(0, width);
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_ShaderEffect* shaderEffect3 = OH_Drawing_ShaderEffectCreateRadialGradient(
                centerPt, radius, Color, pos, 2, (OH_Drawing_TileMode)(i % 5));
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect3);
            OH_Drawing_PointDestroy(centerPt);
            OH_Drawing_ShaderEffectDestroy(shaderEffect3);
        }
        case 19: {
            OH_Drawing_Point2D centerPt1 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
            float radius = rand.nextRangeF(0, width);
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_ShaderEffect* shaderEffect4 = OH_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(
                &centerPt1, radius, Color, pos, 2, (OH_Drawing_TileMode)(i % 5), matrix1);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect4);
            OH_Drawing_MatrixDestroy(matrix1);
            OH_Drawing_ShaderEffectDestroy(shaderEffect4);
        }
        case 20: {
            OH_Drawing_Point* centerPt2 = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_ShaderEffect* shaderEffect5 =
                OH_Drawing_ShaderEffectCreateSweepGradient(centerPt2, Color, pos, 2, (OH_Drawing_TileMode)(i % 5));
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect5);
            OH_Drawing_PointDestroy(centerPt2);
            OH_Drawing_ShaderEffectDestroy(shaderEffect5);
        }
        case 21: {
            OH_Drawing_Image* image = OH_Drawing_ImageCreate();
            OH_Drawing_Matrix* matrix2 =
                OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            OH_Drawing_SamplingOptions* option =
                OH_Drawing_SamplingOptionsCreate((OH_Drawing_FilterMode)(i % 2), (OH_Drawing_MipmapMode)(i % 3));
            OH_Drawing_ShaderEffect* shaderEffect6 = OH_Drawing_ShaderEffectCreateImageShader(
                image, (OH_Drawing_TileMode)(i % 5), (OH_Drawing_TileMode)(i % 5), option, matrix2);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect6);
            OH_Drawing_ImageDestroy(image);
            OH_Drawing_MatrixDestroy(matrix2);
            OH_Drawing_SamplingOptionsDestroy(option);
            OH_Drawing_ShaderEffectDestroy(shaderEffect6);
        }
        case 22: {
            OH_Drawing_Point2D startPt1 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Point2D endPt1 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            float startRadius = rand.nextRangeF(0, width);
            float endRadius = rand.nextRangeF(0, width);
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_Matrix* matrix3 =
                OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            OH_Drawing_ShaderEffect* shaderEffect7 = OH_Drawing_ShaderEffectCreateTwoPointConicalGradient(
                &startPt1, startRadius, &endPt1, endRadius, Color, pos, 2, (OH_Drawing_TileMode)(i % 5), matrix3);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect7);
            OH_Drawing_MatrixDestroy(matrix3);
            OH_Drawing_ShaderEffectDestroy(shaderEffect7);
        }
        case 23: {
            OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(rand.nextRangeF(1, 10),
                rand.nextRangeF(-5, 10), rand.nextRangeF(-5, 10), rand.nextULessThan(0xffffffff));
            OH_Drawing_PenSetShadowLayer(pen, shadowLayer);
            OH_Drawing_ShadowLayerDestroy(shadowLayer);
        }
        case 24: {
            float intervals = rand.nextRangeF(1, 30);
            OH_Drawing_PathEffect* pathEffect =
                OH_Drawing_CreateDashPathEffect(&intervals, rand.nextULessThan(10), rand.nextRangeF(1, 10));
            OH_Drawing_PenSetPathEffect(pen, pathEffect);
            OH_Drawing_PathEffectDestroy(pathEffect);
        }
        case 25: {
            OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
            OH_Drawing_PenSetFilter(pen, filter);
            OH_Drawing_PenGetFilter(pen, filter);
            OH_Drawing_FilterDestroy(filter);
        }
        case 26: {
            OH_Drawing_PenSetBlendMode(pen, (OH_Drawing_BlendMode)(i % 30));
            OH_Drawing_PenReset(pen);
        }
    }
}
// PenCreate-PenDestroy循环
void PenCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PenCreateStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("PenCreateStability=%{public}d ", i);
        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        OH_Drawing_PenDestroy(pen);
    }
}
// PenCopy-PenDestroy循环
void PenCopyStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PathCopyStability OnTestStability");
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("PathCopyStability=%{public}d ", i);
        OH_Drawing_Pen* pen1 = OH_Drawing_PenCopy(pen);
        OH_Drawing_PenDestroy(pen1);
    }
    OH_Drawing_PenDestroy(pen);
}
// PenCreate-相关配置接口全调用-PenDestroy循环-PenAllFunc
void PenAllFunc::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PathCopyStability OnTestStability");
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("PathCopyStability=%{public}d ", i);
        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        OH_Drawing_Pen* pen1 = OH_Drawing_PenCopy(pen);
        OH_Drawing_PenSetAntiAlias(pen, (i % 2 == 0));
        OH_Drawing_PenIsAntiAlias(pen);
        OH_Drawing_PenSetColor(pen, rand.nextULessThan(0xffffffff));
        OH_Drawing_PenGetColor(pen);
        OH_Drawing_PenSetAlpha(pen, rand.nextULessThan(0xff));
        OH_Drawing_PenGetAlpha(pen);
        OH_Drawing_PenSetWidth(pen, rand.nextRangeF(0, bitmapWidth_));
        OH_Drawing_PenGetWidth(pen);
        OH_Drawing_PenSetMiterLimit(pen, rand.nextULessThan(10));
        OH_Drawing_PenGetMiterLimit(pen);
        OH_Drawing_PenSetCap(pen, (OH_Drawing_PenLineCapStyle)(i % 4));
        OH_Drawing_PenGetCap(pen);
        OH_Drawing_PenSetJoin(pen, (OH_Drawing_PenLineJoinStyle)(i % 4));
        OH_Drawing_PenGetJoin(pen);
        // 1.OH_Drawing_ShaderEffectCreateColorShader
        OH_Drawing_ShaderEffect* shaderEffect =
            OH_Drawing_ShaderEffectCreateColorShader(rand.nextULessThan(0xffffffff));
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect);
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
        // 2.ShaderEffectCreateColorShader
        OH_Drawing_Point* startPt =
            OH_Drawing_PointCreate(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        OH_Drawing_Point* endPt =
            OH_Drawing_PointCreate(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
        const float pos[] = { 0.0f, 1.0f };
        OH_Drawing_ShaderEffect* shaderEffect1 =
            OH_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, Color, pos, 2, (OH_Drawing_TileMode)(i % 5));
        OH_Drawing_PointDestroy(startPt);
        OH_Drawing_PointDestroy(endPt);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect1);
        OH_Drawing_ShaderEffectDestroy(shaderEffect1);
        // 3.ShaderEffectCreateColorShader
        OH_Drawing_Point2D startPt2 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Point2D endPt2 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
        OH_Drawing_ShaderEffect* shaderEffect2 = OH_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(
            &startPt2, &endPt2, Color, pos, 2, (OH_Drawing_TileMode)(i % 5), matrix);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect2);
        OH_Drawing_ShaderEffectDestroy(shaderEffect2);
        OH_Drawing_MatrixDestroy(matrix);
        // 4.ShaderEffectCreateRadialGradient
        OH_Drawing_Point* centerPt =
            OH_Drawing_PointCreate(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        float radius = rand.nextRangeF(0, bitmapWidth_);
        OH_Drawing_ShaderEffect* shaderEffect3 =
            OH_Drawing_ShaderEffectCreateRadialGradient(centerPt, radius, Color, pos, 2, (OH_Drawing_TileMode)(i % 5));
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect3);
        OH_Drawing_PointDestroy(centerPt);
        OH_Drawing_ShaderEffectDestroy(shaderEffect3);
        // 5.ShaderEffectCreateRadialGradientWithLocalMatrix
        OH_Drawing_Point2D centerPt1 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
        OH_Drawing_ShaderEffect* shaderEffect4 = OH_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(
            &centerPt1, radius, Color, pos, 2, (OH_Drawing_TileMode)(i % 5), matrix1);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect4);
        OH_Drawing_MatrixDestroy(matrix1);
        OH_Drawing_ShaderEffectDestroy(shaderEffect4);
        // 6.ShaderEffectCreateSweepGradient
        OH_Drawing_Point* centerPt2 =
            OH_Drawing_PointCreate(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        OH_Drawing_ShaderEffect* shaderEffect5 =
            OH_Drawing_ShaderEffectCreateSweepGradient(centerPt2, Color, pos, 2, (OH_Drawing_TileMode)(i % 5));
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect5);
        OH_Drawing_PointDestroy(centerPt2);
        OH_Drawing_ShaderEffectDestroy(shaderEffect5);
        // 7.ShaderEffectCreateImageShader
        OH_Drawing_Image* image = OH_Drawing_ImageCreate();
        OH_Drawing_Matrix* matrix2 =
            OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        OH_Drawing_SamplingOptions* option =
            OH_Drawing_SamplingOptionsCreate((OH_Drawing_FilterMode)(i % 2), (OH_Drawing_MipmapMode)(i % 3));
        OH_Drawing_ShaderEffect* shaderEffect6 = OH_Drawing_ShaderEffectCreateImageShader(
            image, (OH_Drawing_TileMode)(i % 5), (OH_Drawing_TileMode)(i % 5), option, matrix2);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect6);
        OH_Drawing_ImageDestroy(image);
        OH_Drawing_MatrixDestroy(matrix2);
        OH_Drawing_SamplingOptionsDestroy(option);
        OH_Drawing_ShaderEffectDestroy(shaderEffect6);
        // 8.ShaderEffectCreateTwoPointConicalGradient
        OH_Drawing_Point2D startPt1 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Point2D endPt1 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        float startRadius = rand.nextRangeF(0, bitmapWidth_);
        float endRadius = rand.nextRangeF(0, bitmapWidth_);
        OH_Drawing_Matrix* matrix3 =
            OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        OH_Drawing_ShaderEffect* shaderEffect7 = OH_Drawing_ShaderEffectCreateTwoPointConicalGradient(
            &startPt1, startRadius, &endPt1, endRadius, Color, pos, 2, (OH_Drawing_TileMode)(i % 5), matrix3);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect7);
        OH_Drawing_MatrixDestroy(matrix3);
        OH_Drawing_ShaderEffectDestroy(shaderEffect7);

        OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(
            rand.nextRangeF(1, 10), rand.nextRangeF(-5, 10), rand.nextRangeF(-5, 10), rand.nextULessThan(0xffffffff));
        OH_Drawing_PenSetShadowLayer(pen, shadowLayer);
        OH_Drawing_ShadowLayerDestroy(shadowLayer);

        float intervals = rand.nextRangeF(1, 30);
        OH_Drawing_PathEffect* pathEffect =
            OH_Drawing_CreateDashPathEffect(&intervals, rand.nextULessThan(10), rand.nextRangeF(1, 10));
        OH_Drawing_PenSetPathEffect(pen, pathEffect);
        OH_Drawing_PathEffectDestroy(pathEffect);

        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_PenSetFilter(pen, filter);
        OH_Drawing_PenGetFilter(pen, filter);
        OH_Drawing_FilterDestroy(filter);

        OH_Drawing_PenSetBlendMode(pen, (OH_Drawing_BlendMode)(i % 30));
        OH_Drawing_PenReset(pen);

        OH_Drawing_PenDestroy(pen1);
        OH_Drawing_PenDestroy(pen);
    }
}
// Pen相关操作接口随机循环调用-PenRandomFunc
void PenRandomFunc::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PenRandomFunc OnTestStability");
    TestRend rand;
    int randNumber = 26;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("PenRandomFunc=%{public}d ", i);
        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        PenRandom(pen, rand, rand.nextULessThan(randNumber), bitmapWidth_, bitmapHeight_, i);
        OH_Drawing_PenDestroy(pen);
    }
}