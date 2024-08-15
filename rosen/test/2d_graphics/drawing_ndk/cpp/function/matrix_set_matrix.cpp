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

#include "matrix_set_matrix.h"
#include <native_drawing/drawing_matrix.h>
#include "common/log_common.h"

void MatrixSetMatrix::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Matrix *matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(
        matrix, 1, 2, 3, 4, 5, 6, 7, 8,
        9); // 1, 2, 3, 4, 5, 6, 7, 8, 9 scaleX skewX transX skewY scaleY transY persp0 persp1 persp2
    for (int i = 0; i < 9; i++) {
        DRAWING_LOGI("MatrixSetMatrix Each parameter sequentially = %{public}f\n",
        OH_Drawing_MatrixGetValue(matrix, i));
    }
}

void MatrixSetMatrix::OnTestPerformance(OH_Drawing_Canvas *canvas) {}