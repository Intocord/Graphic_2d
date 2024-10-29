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

#include <cstdint>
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
        case RAND_INDEX_0: {
            OH_Drawing_Pen* pen1 = OH_Drawing_PenCopy(pen);
            OH_Drawing_PenDestroy(pen1);
            break;
        }
        case RAND_INDEX_1: {
            // 2 for test,rand true or false
            OH_Drawing_PenSetAntiAlias(pen, (i % 2 == 0));
            break;
        }
        case RAND_INDEX_2: {
            OH_Drawing_PenIsAntiAlias(pen);
            break;
        }
        case RAND_INDEX_3: {
            OH_Drawing_PenSetColor(pen, rand.nextULessThan(0xffffffff));
            break;
        }
        case RAND_INDEX_4: {
            OH_Drawing_PenGetColor(pen);
            break;
        }
        case RAND_INDEX_5: {
            OH_Drawing_PenSetAlpha(pen, rand.nextULessThan(0xff));
            break;
        }
        case RAND_INDEX_6: {
            OH_Drawing_PenGetAlpha(pen);
            break;
        }
        case RAND_INDEX_7: {
            OH_Drawing_PenSetWidth(pen, rand.nextRangeF(0, width));
            break;
        }
        case RAND_INDEX_8: {
            OH_Drawing_PenGetWidth(pen);
            break;
        }
        case RAND_INDEX_9: {
            uint32_t miter = 10;
            OH_Drawing_PenSetMiterLimit(pen, rand.nextULessThan(miter));
            break;
        }
        case RAND_INDEX_10: {
            OH_Drawing_PenGetMiterLimit(pen);
            break;
        }
        case RAND_INDEX_11: {
            OH_Drawing_PenSetCap(pen, DrawGetEnum(LINE_FLAT_CAP, LINE_ROUND_CAP, i));
            break;
        }
        case RAND_INDEX_12: {
            OH_Drawing_PenGetCap(pen);
            break;
        }
        case RAND_INDEX_13: {
            OH_Drawing_PenSetJoin(pen, DrawGetEnum(LINE_MITER_JOIN, LINE_BEVEL_JOIN, i));
            break;
        }
        case RAND_INDEX_14: {
            OH_Drawing_PenGetJoin(pen);
            break;
        }
        case RAND_INDEX_15: {
            OH_Drawing_ShaderEffect* shaderEffect =
                OH_Drawing_ShaderEffectCreateColorShader(rand.nextULessThan(0xffffffff));
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect);
            OH_Drawing_ShaderEffectDestroy(shaderEffect);
            break;
        }
        case RAND_INDEX_16: {
            OH_Drawing_Point* startPt = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            OH_Drawing_Point* endPt = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            // 2 for test, 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect1 = OH_Drawing_ShaderEffectCreateLinearGradient(
                startPt, endPt, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i));
            OH_Drawing_PointDestroy(startPt);
            OH_Drawing_PointDestroy(endPt);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect1);
            OH_Drawing_ShaderEffectDestroy(shaderEffect1);
            break;
        }
        case RAND_INDEX_17: {
            OH_Drawing_Point2D startPt2 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Point2D endPt2 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            // 2 for test, 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect2 = OH_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(
                &startPt2, &endPt2, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i), matrix);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect2);
            OH_Drawing_ShaderEffectDestroy(shaderEffect2);
            OH_Drawing_MatrixDestroy(matrix);
            break;
        }
        case RAND_INDEX_18: {
            OH_Drawing_Point* centerPt = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            float radius = rand.nextRangeF(0, width);
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            // 2 for test, 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect3 = OH_Drawing_ShaderEffectCreateRadialGradient(
                centerPt, radius, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i));
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect3);
            OH_Drawing_PointDestroy(centerPt);
            OH_Drawing_ShaderEffectDestroy(shaderEffect3);
            break;
        }
        case RAND_INDEX_19: {
            OH_Drawing_Point2D centerPt1 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
            float radius = rand.nextRangeF(0, width);
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            // 2 for test, 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect4 = OH_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(
                &centerPt1, radius, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i), matrix1);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect4);
            OH_Drawing_MatrixDestroy(matrix1);
            OH_Drawing_ShaderEffectDestroy(shaderEffect4);
            break;
        }
        case RAND_INDEX_20: {
            OH_Drawing_Point* centerPt2 = OH_Drawing_PointCreate(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            // 2 for test, 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect5 =
                OH_Drawing_ShaderEffectCreateSweepGradient(centerPt2, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i));
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect5);
            OH_Drawing_PointDestroy(centerPt2);
            OH_Drawing_ShaderEffectDestroy(shaderEffect5);
            break;
        }
        case RAND_INDEX_21: {
            OH_Drawing_Image* image = OH_Drawing_ImageCreate();
            OH_Drawing_Matrix* matrix2 =
                OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            // 2 OH_Drawing_MipmapMode enum max
            OH_Drawing_SamplingOptions* option =
                OH_Drawing_SamplingOptionsCreate(DrawGetEnum(FILTER_MODE_NEAREST, FILTER_MODE_LINEAR, i),
                    DrawGetEnum(MIPMAP_MODE_NONE, MIPMAP_MODE_LINEAR, i));
            // 2 for test, 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect6 = OH_Drawing_ShaderEffectCreateImageShader(
                image, DrawGetEnum(CLAMP, DECAL, i), DrawGetEnum(CLAMP, DECAL, i), option, matrix2);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect6);
            OH_Drawing_ImageDestroy(image);
            OH_Drawing_MatrixDestroy(matrix2);
            OH_Drawing_SamplingOptionsDestroy(option);
            OH_Drawing_ShaderEffectDestroy(shaderEffect6);
            break;
        }
        case RAND_INDEX_22: {
            OH_Drawing_Point2D startPt1 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            OH_Drawing_Point2D endPt1 = { rand.nextRangeF(0, width), rand.nextRangeF(0, height) };
            float startRadius = rand.nextRangeF(0, width);
            float endRadius = rand.nextRangeF(0, width);
            const uint32_t Color[] = { rand.nextULessThan(0xffffffff), rand.nextULessThan(0xffffffff) };
            const float pos[] = { 0.0f, 1.0f };
            OH_Drawing_Matrix* matrix3 =
                OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, width), rand.nextRangeF(0, height));
            // 5 OH_Drawing_TileMode enum max
            OH_Drawing_ShaderEffect* shaderEffect7 = OH_Drawing_ShaderEffectCreateTwoPointConicalGradient(
                &startPt1, startRadius, &endPt1, endRadius, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i), matrix3);
            OH_Drawing_PenSetShaderEffect(pen, shaderEffect7);
            OH_Drawing_MatrixDestroy(matrix3);
            OH_Drawing_ShaderEffectDestroy(shaderEffect7);
            break;
        }
        case RAND_INDEX_23: {
            // 10, -5 for test
            OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(rand.nextRangeF(1, 10),
                rand.nextRangeF(-5, 10), rand.nextRangeF(-5, 10), rand.nextULessThan(0xffffffff));
            OH_Drawing_PenSetShadowLayer(pen, shadowLayer);
            OH_Drawing_ShadowLayerDestroy(shadowLayer);
            break;
        }
        case RAND_INDEX_24: {
            // 30 for test
            float intervals = rand.nextRangeF(1, 30);
            // 10 for test
            OH_Drawing_PathEffect* pathEffect =
                OH_Drawing_CreateDashPathEffect(&intervals, rand.nextULessThan(10), rand.nextRangeF(1, 10));
            OH_Drawing_PenSetPathEffect(pen, pathEffect);
            OH_Drawing_PathEffectDestroy(pathEffect);
            break;
        }
        case RAND_INDEX_25: {
            OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
            OH_Drawing_PenSetFilter(pen, filter);
            OH_Drawing_PenGetFilter(pen, filter);
            OH_Drawing_FilterDestroy(filter);
            break;
        }
        case RAND_INDEX_26: {
            // 30 for test
            OH_Drawing_PenSetBlendMode(pen, DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
            OH_Drawing_PenReset(pen);
            break;
        }
        default:
            break;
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
        // 2 for test,rand true or false
        OH_Drawing_PenSetAntiAlias(pen, (i % 2 == 0));
        OH_Drawing_PenIsAntiAlias(pen);
        OH_Drawing_PenSetColor(pen, rand.nextULessThan(0xffffffff));
        OH_Drawing_PenGetColor(pen);
        OH_Drawing_PenSetAlpha(pen, rand.nextULessThan(0xff));
        OH_Drawing_PenGetAlpha(pen);
        OH_Drawing_PenSetWidth(pen, rand.nextRangeF(0, bitmapWidth_));
        OH_Drawing_PenGetWidth(pen);
        // 10 for test
        OH_Drawing_PenSetMiterLimit(pen, rand.nextULessThan(10));
        OH_Drawing_PenGetMiterLimit(pen);
        OH_Drawing_PenSetCap(pen, DrawGetEnum(LINE_FLAT_CAP, LINE_ROUND_CAP, i));
        OH_Drawing_PenGetCap(pen);
        OH_Drawing_PenSetJoin(pen, DrawGetEnum(LINE_MITER_JOIN, LINE_BEVEL_JOIN, i));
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
        // 5 OH_Drawing_TileMode enum max
        OH_Drawing_ShaderEffect* shaderEffect1 =
            OH_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i));
        OH_Drawing_PointDestroy(startPt);
        OH_Drawing_PointDestroy(endPt);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect1);
        OH_Drawing_ShaderEffectDestroy(shaderEffect1);
        // 3.ShaderEffectCreateColorShader
        OH_Drawing_Point2D startPt2 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Point2D endPt2 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
        // 5 OH_Drawing_TileMode enum max
        OH_Drawing_ShaderEffect* shaderEffect2 = OH_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(
            &startPt2, &endPt2, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i), matrix);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect2);
        OH_Drawing_ShaderEffectDestroy(shaderEffect2);
        OH_Drawing_MatrixDestroy(matrix);
        // 4.ShaderEffectCreateRadialGradient
        OH_Drawing_Point* centerPt =
            OH_Drawing_PointCreate(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        float radius = rand.nextRangeF(0, bitmapWidth_);
        // 5 OH_Drawing_TileMode enum max
        OH_Drawing_ShaderEffect* shaderEffect3 =
            OH_Drawing_ShaderEffectCreateRadialGradient(centerPt, radius, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i));
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect3);
        OH_Drawing_PointDestroy(centerPt);
        OH_Drawing_ShaderEffectDestroy(shaderEffect3);
        // 5.ShaderEffectCreateRadialGradientWithLocalMatrix
        OH_Drawing_Point2D centerPt1 = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
        // 5 OH_Drawing_TileMode enum max
        OH_Drawing_ShaderEffect* shaderEffect4 = OH_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(
            &centerPt1, radius, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i), matrix1);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect4);
        OH_Drawing_MatrixDestroy(matrix1);
        OH_Drawing_ShaderEffectDestroy(shaderEffect4);
        // 6.ShaderEffectCreateSweepGradient
        OH_Drawing_Point* centerPt2 =
            OH_Drawing_PointCreate(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        // 5 OH_Drawing_TileMode enum max
        OH_Drawing_ShaderEffect* shaderEffect5 =
            OH_Drawing_ShaderEffectCreateSweepGradient(centerPt2, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i));
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect5);
        OH_Drawing_PointDestroy(centerPt2);
        OH_Drawing_ShaderEffectDestroy(shaderEffect5);
        // 7.ShaderEffectCreateImageShader
        OH_Drawing_Image* image = OH_Drawing_ImageCreate();
        OH_Drawing_Matrix* matrix2 =
            OH_Drawing_MatrixCreateTranslation(rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_));
        // 3 OH_Drawing_MipmapMode enum max, 5 OH_Drawing_TileMode enum max
        OH_Drawing_SamplingOptions* option =
            OH_Drawing_SamplingOptionsCreate(DrawGetEnum(FILTER_MODE_NEAREST, FILTER_MODE_LINEAR, i),
                DrawGetEnum(MIPMAP_MODE_NONE, MIPMAP_MODE_LINEAR, i));
        OH_Drawing_ShaderEffect* shaderEffect6 = OH_Drawing_ShaderEffectCreateImageShader(
            image, DrawGetEnum(CLAMP, DECAL, i), DrawGetEnum(CLAMP, DECAL, i), option, matrix2);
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
        // 2 for test, 5 OH_Drawing_TileMode enum max
        OH_Drawing_ShaderEffect* shaderEffect7 = OH_Drawing_ShaderEffectCreateTwoPointConicalGradient(
            &startPt1, startRadius, &endPt1, endRadius, Color, pos, 2, DrawGetEnum(CLAMP, DECAL, i), matrix3);
        OH_Drawing_PenSetShaderEffect(pen, shaderEffect7);
        OH_Drawing_MatrixDestroy(matrix3);
        OH_Drawing_ShaderEffectDestroy(shaderEffect7);
        // 10, -5, 10 for test
        OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(
            rand.nextRangeF(1, 10), rand.nextRangeF(-5, 10), rand.nextRangeF(-5, 10), rand.nextULessThan(0xffffffff));
        OH_Drawing_PenSetShadowLayer(pen, shadowLayer);
        OH_Drawing_ShadowLayerDestroy(shadowLayer);

        // 1, 30 for test
        float intervals = rand.nextRangeF(1, 30);
        // 10, 10 for test
        OH_Drawing_PathEffect* pathEffect =
            OH_Drawing_CreateDashPathEffect(&intervals, rand.nextULessThan(10), rand.nextRangeF(1, 10));
        OH_Drawing_PenSetPathEffect(pen, pathEffect);
        OH_Drawing_PathEffectDestroy(pathEffect);

        OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
        OH_Drawing_PenSetFilter(pen, filter);
        OH_Drawing_PenGetFilter(pen, filter);
        OH_Drawing_FilterDestroy(filter);
        // 30 OH_Drawing_BlendMode enum max
        OH_Drawing_PenSetBlendMode(pen, DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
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
    // 26 function max index
    int randNumber = 26;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("PenRandomFunc=%{public}d ", i);
        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        PenRandom(pen, rand, rand.nextULessThan(randNumber), bitmapWidth_, bitmapHeight_, i);
        OH_Drawing_PenDestroy(pen);
    }
}