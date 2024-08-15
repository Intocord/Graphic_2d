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

#include "matrix_set_poly_to_poly.h"
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include "common/log_common.h"

void MatrixSetPloyToPoly::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    int count = 4;
    const int rectX = 0;
    const int rectY = 0;
    const int rectWidth = 100;
    const int rectHeight = 100;
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_PathAddRect(path, rectX, rectY, rectWidth, rectHeight,
                           OH_Drawing_PathDirection::PATH_DIRECTION_CW);
    OH_Drawing_Matrix *matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Point2D src[] = {
        {0, 0}, {100, 0}, {0, 100}, {100, 100}}; // { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } xy-coordinate
    OH_Drawing_Point2D dst[] = {{100, 100},
                                {300, 100},
                                {100, 300},
                                {300, 300}}; // { 100, 100 }, { 300, 100 }, { 100, 300 }, { 300, 300 } xy-coordinate
    OH_Drawing_MatrixSetPolyToPoly(matrix, src, dst, count);
    OH_Drawing_PathTransform(path, matrix);
    OH_Drawing_CanvasDrawPath(canvas, path);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_PathDestroy(path);
}

void MatrixSetPloyToPoly::OnTestPerformance(OH_Drawing_Canvas *canvas) {}