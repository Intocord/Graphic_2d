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


void SimplePerformanceMatrixSetSinCos::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixSetSinCos(matrix, NUMF_1, NUMF_1, NUMF_20, NUMF_20);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixSetSkew::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixSetSkew(matrix, NUMF_1, NUMF_1, NUMF_20, NUMF_20);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixRectStaysRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    bool mapping = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixRectStaysRect(matrix, &mapping);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixIsAffine::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    bool affine = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixIsAffine(matrix, &affine);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixPreSkew::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPreSkew(matrix, NUM_5, NUM_5, NUM_5, NUM_5);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixPostSkew::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixPostSkew(matrix, NUM_5, NUM_5, NUM_5, NUM_5);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void SimplePerformanceMatrixMapRadius::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    float radiusDst = 0;
    float radius = NUMF_5;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MatrixMapRadius(matrix, radius, &radiusDst);
    }
    OH_Drawing_MatrixDestroy(matrix);
}