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
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
        OH_Drawing_MatrixSetMatrix(matrix, 2, 1, 1, 1, 1, 1, 1, 1, 1);
        int matrixValue = OH_Drawing_MatrixGetValue(matrix, 0);
        OH_Drawing_MatrixDestroy(matrix);
        DRAWING_LOGI("MatrixCreateStability OnTestStability %{public}d", matrixValue);
    }
}
// MatrixCreateRotation-MatrixDestroy循环
void MatrixCreateRotationStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    float min = 0;
    float max = 30;
    for (int i = 0; i < testCount_; i++) {
        float deg = rand.nextRangeF(min, max);
        float x = rand.nextRangeF(min, max);
        float y = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* rotationMatrix = OH_Drawing_MatrixCreateRotation(deg, x, y);
        DRAWING_LOGI("MatrixCreateRotationStability OnTestStability %{public}d", i);
        OH_Drawing_MatrixDestroy(rotationMatrix);
    }
}
// MatrixCreateScale-MatrixDestroy循环
void MatrixCreateScaleStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    float min = 1;
    float max = 10;
    for (int i = 0; i < testCount_; i++) {
        float sx = rand.nextRangeF(min, max);
        float sy = rand.nextRangeF(min, max);
        float px = rand.nextRangeF(min, max);
        float py = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* scaleMatrix = OH_Drawing_MatrixCreateScale(sx, sy, px, py);
        DRAWING_LOGI("MatrixCreateScaleStability OnTestStability %{public}d", i);
        OH_Drawing_MatrixDestroy(scaleMatrix);
    }
}
// MatrixCreateTranslation-MatrixDestroy循环
void MatrixCreateTranslationStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    float min = 0;
    float max = 200;
    for (int i = 0; i < testCount_; i++) {
        float dx = rand.nextRangeF(min, max);
        float dy = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* translationMatrix = OH_Drawing_MatrixCreateTranslation(dx, dy);
        DRAWING_LOGI("MatrixCreateTranslationStability OnTestStability %{public}d", i);
        OH_Drawing_MatrixDestroy(translationMatrix);
    }
}
// MatrixCreate-相关配置接口全调用-MatrixDestroy循环
void MatrixAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix0 = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* totalMatrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* inverse = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(matrix0, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    OH_Drawing_MatrixSetMatrix(matrix1, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    OH_Drawing_Rect* rectSrc = OH_Drawing_RectCreate(0, 0, 200, 200);
    OH_Drawing_Rect* rectDst = OH_Drawing_RectCreate(200, 200, 500, 500);
    OH_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } };
    OH_Drawing_Point2D dst[] = { { 20, 20 }, { 20, 200 }, { 200, 20 }, { 200, 200 } };
    TestRend rand = TestRend();
    float min = 0;
    float max = 100;
    for (int i = 0; i < testCount_; i++) {
        float deg = rand.nextRangeF(min, max);
        float x = rand.nextRangeF(min, max);
        float y = rand.nextRangeF(min, max);
        float sx = rand.nextRangeF(min, max);
        float sy = rand.nextRangeF(min, max);
        float px = rand.nextRangeF(min, max);
        float py = rand.nextRangeF(min, max);
        float dx = rand.nextRangeF(min, max);
        float dy = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* rotationMatrix = OH_Drawing_MatrixCreateRotation(deg, x, y);
        OH_Drawing_Matrix* scaleMatrix = OH_Drawing_MatrixCreateScale(sx, sy, px, py);
        OH_Drawing_Matrix* translationMatrix = OH_Drawing_MatrixCreateTranslation(dx, dy);
        OH_Drawing_MatrixSetRectToRect(
            rotationMatrix, rectSrc, rectDst, DrawGetEnum(SCALE_TO_FIT_FILL, SCALE_TO_FIT_END, i));
        OH_Drawing_MatrixPreRotate(rotationMatrix, deg, x, y);
        OH_Drawing_MatrixPreScale(scaleMatrix, sx, sy, px, py);
        OH_Drawing_MatrixPreTranslate(translationMatrix, dx, dy);
        OH_Drawing_MatrixPostRotate(rotationMatrix, deg, x, y);
        OH_Drawing_MatrixPostScale(scaleMatrix, sx, sy, px, py);
        OH_Drawing_MatrixPostTranslate(translationMatrix, dx, dy);
        OH_Drawing_MatrixReset(rotationMatrix);
        OH_Drawing_MatrixConcat(totalMatrix, matrix0, matrix1);
        bool result = false;
        result = OH_Drawing_MatrixIsEqual(translationMatrix, matrix0);
        OH_Drawing_MatrixPostRotate(scaleMatrix, deg, x, y);
        float value[] = {};
        OH_Drawing_MatrixGetAll(totalMatrix, value);
        float index = 0;
        OH_Drawing_MatrixGetValue(totalMatrix, index);
        OH_Drawing_MatrixRotate(rotationMatrix, deg, x, y);
        OH_Drawing_MatrixTranslate(translationMatrix, dx, dy);
        OH_Drawing_MatrixScale(scaleMatrix, sx, sy, px, py);
        OH_Drawing_MatrixInvert(matrix0, inverse);
        int srcLen = 4;
        float count = rand.nextRangeF(0, srcLen);
        OH_Drawing_MatrixSetPolyToPoly(matrix0, src, dst, count);
        OH_Drawing_MatrixMapPoints(matrix0, src, dst, count);
        OH_Drawing_MatrixMapRect(matrix0, rectSrc, rectDst);
        OH_Drawing_MatrixIsEqual(matrix0, matrix1);
        OH_Drawing_MatrixIsIdentity(matrix0);
        OH_Drawing_MatrixDestroy(rotationMatrix);
        OH_Drawing_MatrixDestroy(scaleMatrix);
        OH_Drawing_MatrixDestroy(translationMatrix);
        DRAWING_LOGI("MatrixAllStability OnTestStability %{public}d ", i);
    }
    OH_Drawing_MatrixDestroy(matrix0);
    OH_Drawing_MatrixDestroy(matrix1);
    OH_Drawing_MatrixDestroy(totalMatrix);
    OH_Drawing_MatrixDestroy(inverse);
    OH_Drawing_RectDestroy(rectSrc);
    OH_Drawing_RectDestroy(rectDst);
}
// Matrix相关操作接口随机循环调用
void MatrixRandomStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix0 = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* totalMatrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Matrix* inverse = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(matrix0, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    OH_Drawing_MatrixSetMatrix(matrix1, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    OH_Drawing_Rect* rectSrc = OH_Drawing_RectCreate(0, 0, 200, 200);
    OH_Drawing_Rect* rectDst = OH_Drawing_RectCreate(200, 200, 500, 500);
    int count = 4;
    OH_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } };
    OH_Drawing_Point2D dst[] = { { 20, 20 }, { 20, 200 }, { 200, 20 }, { 200, 200 } };
    int InterfaceCount = 21;
    TestRend rand = TestRend();
    float min = 0;
    float max = 100;
    for (int i = 0; i < testCount_; i++) {
        float deg = rand.nextRangeF(min, max);
        float x = rand.nextRangeF(min, max);
        float y = rand.nextRangeF(min, max);
        float sx = rand.nextRangeF(min, max);
        float sy = rand.nextRangeF(min, max);
        float px = rand.nextRangeF(min, max);
        float py = rand.nextRangeF(min, max);
        float dx = rand.nextRangeF(min, max);
        float dy = rand.nextRangeF(min, max);
        OH_Drawing_Matrix* rotationMatrix = OH_Drawing_MatrixCreateRotation(deg, x, y);
        OH_Drawing_Matrix* scaleMatrix = OH_Drawing_MatrixCreateScale(sx, sy, px, py);
        OH_Drawing_Matrix* translationMatrix = OH_Drawing_MatrixCreateTranslation(dx, dy);
        switch (rand.nextRangeU(0, InterfaceCount)) {
            case 0: {
                OH_Drawing_MatrixSetRectToRect(
                    rotationMatrix, rectSrc, rectDst, DrawGetEnum(SCALE_TO_FIT_FILL, SCALE_TO_FIT_END, i));
                break;
            }
            case 1: {
                OH_Drawing_MatrixPreRotate(rotationMatrix, deg, x, y);
                break;
            }
            case 2: {
                OH_Drawing_MatrixPreScale(scaleMatrix, sx, sy, px, py);
                break;
            }
            case 3: {
                OH_Drawing_MatrixPreTranslate(translationMatrix, dx, dy);
                break;
            }
            case 4: {
                OH_Drawing_MatrixPostRotate(rotationMatrix, deg, x, y);
                break;
            }
            case 5: {
                OH_Drawing_MatrixPostScale(scaleMatrix, sx, sy, px, py);
                break;
            }
            case 6: {
                OH_Drawing_MatrixPostTranslate(translationMatrix, dx, dy);
                break;
            }
            case 7: {
                OH_Drawing_MatrixReset(rotationMatrix);
                break;
            }
            case 8: {
                OH_Drawing_MatrixConcat(totalMatrix, matrix0, matrix1);
                break;
            }
            case 9: {
                bool result = false;
                result = OH_Drawing_MatrixIsEqual(translationMatrix, matrix0);
                break;
            }
            case 10: {
                OH_Drawing_MatrixPostRotate(scaleMatrix, deg, x, y);
                break;
            }
            case 11: {
                float value[] = {};
                OH_Drawing_MatrixGetAll(totalMatrix, value);
                break;
            }
            case 12: {
                float index = 0;
                OH_Drawing_MatrixGetValue(totalMatrix, index);
                break;
            }
            case 13: {
                OH_Drawing_MatrixRotate(rotationMatrix, deg, x, y);
                break;
            }
            case 14: {
                OH_Drawing_MatrixTranslate(translationMatrix, dx, dy);
                break;
            }
            case 15: {
                OH_Drawing_MatrixScale(scaleMatrix, sx, sy, px, py);
                break;
            }
            case 16: {
                OH_Drawing_MatrixInvert(matrix0, inverse);
                break;
            }
            case 17: {
                OH_Drawing_MatrixSetPolyToPoly(matrix0, src, dst, count);
                break;
            }
            case 18: {
                OH_Drawing_MatrixMapPoints(matrix0, src, dst, count);
                break;
            }
            case 19: {
                OH_Drawing_MatrixMapRect(matrix0, rectSrc, rectDst);
                break;
            }
            case 20: {
                OH_Drawing_MatrixIsEqual(matrix0, matrix1);
                break;
            }
            case 21: {
                OH_Drawing_MatrixIsIdentity(matrix0);
                break;
            }
        }
        OH_Drawing_MatrixDestroy(rotationMatrix);
        OH_Drawing_MatrixDestroy(scaleMatrix);
        OH_Drawing_MatrixDestroy(translationMatrix);
        DRAWING_LOGI("MatrixRandomStability OnTestStability %{public}d ", i);
    }
    OH_Drawing_MatrixDestroy(matrix0);
    OH_Drawing_MatrixDestroy(matrix1);
    OH_Drawing_MatrixDestroy(totalMatrix);
    OH_Drawing_MatrixDestroy(inverse);
    OH_Drawing_RectDestroy(rectSrc);
    OH_Drawing_RectDestroy(rectDst);
}