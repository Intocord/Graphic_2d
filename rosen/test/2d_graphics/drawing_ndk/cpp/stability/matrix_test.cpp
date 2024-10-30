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

#include "matrix_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>

#include "test_common.h"

#include "common/log_common.h"

// MatrixCreate-MatrixDestroy循环
void MatrixCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MatrixCreateStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
        OH_Drawing_MatrixDestroy(matrix);
    }
}
// MatrixCreateRotation-MatrixDestroy循环
void MatrixCreateRotationStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MatrixCreateRotationStability OnTestStability");
    TestRend rand;
    float min = 0;
    float max = 30;
    for (int i = 0; i < testCount_; i++) {
        float deg = rand.nextRangeF(min, max);
        float x = rand.nextRangeF(min, max);
        float y = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* rotationMatrix = OH_Drawing_MatrixCreateRotation(deg, x, y);
        OH_Drawing_MatrixDestroy(rotationMatrix);
    }
}
// MatrixCreateScale-MatrixDestroy循环
void MatrixCreateScaleStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MatrixCreateScaleStability OnTestStability");
    TestRend rand;
    float min = 1;
    float max = 10;
    for (int i = 0; i < testCount_; i++) {
        float sx = rand.nextRangeF(min, max);
        float sy = rand.nextRangeF(min, max);
        float px = rand.nextRangeF(min, max);
        float py = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* scaleMatrix = OH_Drawing_MatrixCreateScale(sx, sy, px, py);
        OH_Drawing_MatrixDestroy(scaleMatrix);
    }
}
// MatrixCreateTranslation-MatrixDestroy循环
void MatrixCreateTranslationStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MatrixCreateTranslationStability OnTestStability");
    TestRend rand;
    float min = 0;
    float max = 200;
    for (int i = 0; i < testCount_; i++) {
        float dx = rand.nextRangeF(min, max);
        float dy = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* translationMatrix = OH_Drawing_MatrixCreateTranslation(dx, dy);
        OH_Drawing_MatrixDestroy(translationMatrix);
    }
}

void MatrixAllStability::MatrixSetMatrixTest(OH_Drawing_Matrix* matrix)
{
    // 1, 2, 3, 4, 5, 6, 7, 8, 9 for test
    OH_Drawing_MatrixSetMatrix(matrix, 1, 2, 3, 4, 5, 6, 7, 8, 9);
}
// MatrixCreate-相关配置接口全调用-MatrixDestroy循环
void MatrixAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();

    TestRend rand = TestRend();

    for (int i = 0; i < testCount_; i++) {
        handlers_[rand.nextRangeU(0, SETTING_FUNCTION_MATRIX_MAX - 1)](matrix);
    }
    OH_Drawing_MatrixDestroy(matrix);
}

void MatrixRandomStability::MatrixSetRectToRectTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixSetRectToRect(
        matrix, rectSrc_, rectDst_, DrawGetEnum(SCALE_TO_FIT_FILL, SCALE_TO_FIT_END, rand_.nextU()));
}
void MatrixRandomStability::MatrixSetPolyToPolyTest(OH_Drawing_Matrix* matrix)
{
    // 4 ployto ploy points count
    int count = 4;
    // 0,100 for test
    OH_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } };
    // 20,200 for test
    OH_Drawing_Point2D dst[] = { { 20, 20 }, { 20, 200 }, { 200, 20 }, { 200, 200 } };
    OH_Drawing_MatrixSetPolyToPoly(matrix, src, dst, count);
}
void MatrixRandomStability::MatrixPreRotateTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixPreRotate(matrix, rand_.nextF(), rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixPreScaleTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixPreScale(matrix, rand_.nextF(), rand_.nextF(), rand_.nextF(), rand_.nextF());
}

void MatrixRandomStability::MatrixPreTranslateTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixPreTranslate(matrix, rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixPostRotateTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixPostRotate(matrix, rand_.nextF(), rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixPostScaleTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixPostScale(matrix, rand_.nextF(), rand_.nextF(), rand_.nextF(), rand_.nextF());
}

void MatrixRandomStability::MatrixPostTranslateTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixPostTranslate(matrix, rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixResetTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixReset(matrix);
}
void MatrixRandomStability::MatrixConcatTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixConcat(matrix, matrixA_, matrixB_);
}
void MatrixRandomStability::MatrixGetAllTest(OH_Drawing_Matrix* matrix)
{
    float value[9];
    OH_Drawing_MatrixGetAll(matrix, value);
}
void MatrixRandomStability::MatrixGetValueTest(OH_Drawing_Matrix* matrix)
{
    // 9 matrix = 3 * 3
    for (int i = 0; i < 9; i++) {
        OH_Drawing_MatrixGetValue(matrix, i);
    }
}
void MatrixRandomStability::MatrixRotateTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixRotate(matrix, rand_.nextF(), rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixTranslateTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixTranslate(matrix, rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixScaleTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixScale(matrix, rand_.nextF(), rand_.nextF(), rand_.nextF(), rand_.nextF());
}
void MatrixRandomStability::MatrixInvertTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixInvert(matrix, matrixA_);
}
void MatrixRandomStability::MatrixMapPointsTest(OH_Drawing_Matrix* matrix)
{
    int count = 4;
    // 0,100 for test
    OH_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } };
    // 20,200 for test
    OH_Drawing_Point2D dst[] = { { 20, 20 }, { 20, 200 }, { 200, 20 }, { 200, 200 } };
    OH_Drawing_MatrixMapPoints(matrix, src, dst, count);
}

void MatrixRandomStability::MatrixMapRectTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixMapRect(matrix, rectSrc_, rectDst_);
}
void MatrixRandomStability::MatrixIsEqualTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixIsEqual(matrix, matrixB_);
}
void MatrixRandomStability::MatrixIsIdentityTest(OH_Drawing_Matrix* matrix)
{
    OH_Drawing_MatrixIsIdentity(matrix);
}

// Matrix相关操作接口随机循环调用
void MatrixRandomStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MatrixRandomStability OnTestStability");
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreateScale(1, 1, 0, 0);
    for (int i = 0; i < testCount_; i++) {
        handlers_[rand_.nextRangeU(0, OPERATION_FUNCTION_MATRIX_MAX - 1)](matrix);
    }
    OH_Drawing_MatrixDestroy(matrix);
}