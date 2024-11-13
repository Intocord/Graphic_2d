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

#include "simple_performance_matrix_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

const float NUMF_1 = 1.0f;
const float NUMF_2 = 2.0f;
const float NUMF_3 = 3.0f;
const float NUMF_4 = 4.0f;
const float NUMF_5 = 5.0f;
const float NUMF_7 = 7.0f;
const float NUMF_20 = 20.0f;
const float NUMF_100 = 100.0f;
const float NUMF_200 = 200.0f;
const float NUM_5 = 5;

void SimplePerformanceMatrixReset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixReset(matrix);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixConcat::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix_a = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix_b = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* total = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixConcat(total, matrix_a, matrix_b);
    }
    OH_Drawing_MatrixDestroy(total);
    OH_Drawing_MatrixDestroy(matrix_a);
    OH_Drawing_MatrixDestroy(matrix_b);
}

void SimplePerformanceMatrixInvert::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* inverse = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixInvert(matrix, inverse);
    }
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_MatrixDestroy(inverse);
}

void SimplePerformanceMatrixSetPolyToPoly::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    int count = 4;
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } };     // 0, 100 坐标值
    OH_Drawing_Point2D dst[] = { { 20, 20 }, { 20, 200 }, { 200, 20 }, { 200, 200 } }; // 20, 200 坐标值
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixSetPolyToPoly(matrix, src, dst, count);
    }
    OH_Drawing_MatrixDestroy(matrix);
}
void SimplePerformanceMatrixPreRotate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    // 性能测试:10000次4ms
    OH_Drawing_Matrix* pMatrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    // 将矩阵设置为矩阵左乘围绕轴心点旋转一定角度的单位矩阵后得到的矩阵
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPreRotate(pMatrix, 90, 1, 0); // 90, 1矩阵角度和坐标
    };
    // 释放
    OH_Drawing_MatrixDestroy(pMatrix);
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixPostScale::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    // 性能测试:10000次27ms
    OH_Drawing_Matrix* pMatrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    // 将矩阵设置为矩阵右乘围绕轴心点按一定缩放因子缩放后的单位矩阵后得到的矩阵
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPostScale(pMatrix, 4, 6, 5, 7); // 4, 6, 5, 7缩放比例因子和坐标
    };
    // 释放
    OH_Drawing_MatrixDestroy(pMatrix);
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixPostTranslate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    // 性能测试:10000次2ms
    OH_Drawing_Matrix* pMatrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    // 将矩阵设置为矩阵右乘平移一定距离后的单位矩阵后得到的矩阵.
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPostTranslate(pMatrix, 2, 4); // 2, 4平移距离
    }
    // 释放
    OH_Drawing_MatrixDestroy(pMatrix);
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixIsEqual::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix2 = OH_Drawing_MatrixCreate();
    bool matrixIsEqual = false;
    for (int i = 0; i < testCount_; i++) {
        matrixIsEqual = OH_Drawing_MatrixIsEqual(matrix1, matrix2);
    }
    OH_Drawing_MatrixDestroy(matrix1);
    OH_Drawing_MatrixDestroy(matrix2);
}

void SimplePerformanceMatrixCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = nullptr;
    for (int i = 0; i < testCount_; i++) {
        matrix = OH_Drawing_MatrixCreate();
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixCreateRotation::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        matrix = OH_Drawing_MatrixCreateRotation(NUMF_5, NUMF_7, NUMF_7);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixCreateScale::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        matrix = OH_Drawing_MatrixCreateScale(NUMF_5, NUMF_5, NUMF_7, NUMF_7);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixCreateTranslation::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        matrix = OH_Drawing_MatrixCreateTranslation(NUMF_5, NUMF_5);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixSetMatrix::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixSetMatrix(matrix, NUMF_2, NUMF_1, NUMF_3, NUMF_7, NUMF_5, NUMF_4, NUMF_4, NUMF_1, NUMF_3);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixGetValue::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixGetValue(matrix, NUM_5);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixRotate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixRotate(matrix, NUMF_5, NUMF_7, NUMF_7);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixTranslate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixTranslate(matrix, NUMF_5, NUMF_5);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixScale::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixScale(matrix, NUMF_5, NUMF_7, NUMF_5, NUMF_7);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixIsIdentity::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixIsIdentity(matrix);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixSetRectToRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Rect* src = OH_Drawing_RectCreate(0, 0, NUMF_100, NUMF_100);
    OH_Drawing_Rect* dst = OH_Drawing_RectCreate(0, 0, NUMF_200, NUMF_200);
    OH_Drawing_ScaleToFit stf = SCALE_TO_FIT_FILL;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixSetRectToRect(matrix, src, dst, stf);
    }
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_RectDestroy(src);
    OH_Drawing_RectDestroy(dst);
}

void SimplePerformanceMatrixPreScale::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPreScale(matrix, NUMF_5, NUMF_5, NUMF_2, NUMF_2);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixPreTranslate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPreTranslate(matrix, NUMF_3, NUMF_3);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixPostRotate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPostRotate(matrix, NUMF_5, NUMF_1, 0);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixMapPoints::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    int count = 4;
    OH_Drawing_Point2D src[] = { { 0, 0 }, { NUMF_100, 0 }, { 0, NUMF_100 }, { NUMF_100, NUMF_100 } };
    OH_Drawing_Point2D dst[] = { { NUMF_20, NUMF_20 }, { NUMF_20, NUMF_200 }, { NUMF_200, NUMF_20 },
        { NUMF_200, NUMF_200 } };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixMapPoints(matrix, src, dst, count);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixMapRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Rect* src = OH_Drawing_RectCreate(0, 0, NUMF_100, NUMF_100);
    OH_Drawing_Rect* dst = OH_Drawing_RectCreate(0, 0, NUMF_200, NUMF_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixMapRect(matrix, src, dst);
    }
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_RectDestroy(src);
    OH_Drawing_RectDestroy(dst);
}

void SimplePerformanceMatrixGetAll::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    float values[9] = { 0 };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixGetAll(matrix, values);
    }
    OH_Drawing_MatrixDestroy(matrix);
}
