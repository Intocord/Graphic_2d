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

#include "common/log_common.h"

void FunctionMatrixSetSinCos::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    if (matrix == nullptr) {
        DRAWING_LOGE("OH_Drawing_Matrix Create failed to create in %{public}s", __func__);
        return;
    }

    // 设置为单位矩阵
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    float value[9] = {}; // value 的长度
    OH_Drawing_MatrixGetAll(matrix, value);

    DRAWING_LOGI("MatrixSetSinCos::OnTestFunction: 初始矩阵 kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, "
                 "kMTransX=%{public}.1f, kMSkewY=%{public}.1f",
                 value[0], value[1], value[2], value[3]);
    DRAWING_LOGI("MatrixSetSinCos::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, "
                 "kMPersp0=%{public}.1f, kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 value[4], value[5], value[6], value[7], value[8]);

    float angle = 45.0f;                   // 旋转角度
    float radians = angle * M_PI / 180.0f; // 将角度转换为弧度
    float sinValue = sin(radians);         // 计算正弦值
    float cosValue = cos(radians);         // 计算余弦值

    // 设置枢轴点
    float px = 100.0f;                   // 枢轴点x坐标
    float py = 100.0f;                   // 枢轴点y坐标

    // 旋转完之后
    OH_Drawing_MatrixSetSinCos(matrix, sinValue, cosValue, px, py);
    float valueNew[9] = {}; // valueNew 的长度
    OH_Drawing_MatrixGetAll(matrix, valueNew);

    // 旋转后矩阵
    DRAWING_LOGI("MatrixSetSinCos::OnTestFunction: 以旋转角度45,枢轴点(100,100)变换后的矩阵");
    DRAWING_LOGI("MatrixSetSinCos::OnTestFunction: kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, kMTransX=%{public}.1f, "
                 "kMSkewY=%{public}.1f",
                 valueNew[0], valueNew[1], valueNew[2], valueNew[3]);
    DRAWING_LOGI("MatrixSetSinCos::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, "
                 "kMPersp0=%{public}.1f, kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 valueNew[4], valueNew[5], valueNew[6], valueNew[7], valueNew[8]);

    // 清理资源
    OH_Drawing_MatrixDestroy(matrix);
}

void FunctionMatrixSetSkew::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    if (matrix == nullptr) {
        DRAWING_LOGE("OH_Drawing_Matrix Create failed to create in %{public}s", __func__);
        return;
    }

    // 设置为单位矩阵
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    float value[9] = {};
    OH_Drawing_MatrixGetAll(matrix, value);
    DRAWING_LOGI("MatrixSetSkew::OnTestFunction: 初始矩阵 kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, "
                 "kMTransX=%{public}.1f, kMSkewY=%{public}.1f",
                 value[0], value[1], value[2], value[3]);
    DRAWING_LOGI("MatrixSetSkew::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, kMPersp0=%{public}.1f, "
                 "kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 value[4], value[5], value[6], value[7], value[8]);
    // 设置剪切因子
    float kx = 0.5f;  // 水平剪切因子
    float ky = -0.3f; // 垂直剪切因子

    // 设置枢轴点
    float px = 100.0f;  // 枢轴点x坐标
    float py = 100.0f;  // 枢轴点y坐标

    // 设置矩阵以绕枢轴点 (px, py) 进行剪切
    OH_Drawing_MatrixSetSkew(matrix, kx, ky, px, py);
    float valueNew[9] = {}; // valueNew 的长度
    OH_Drawing_MatrixGetAll(matrix, valueNew);

    // 旋转后矩阵
    DRAWING_LOGI("MatrixSetSkew::OnTestFunction: 按照x、y偏斜方向系数0.5f、-0.3f,切斜点x、y坐标100100)变换后的矩阵");
    DRAWING_LOGI("MatrixSetSkew::OnTestFunction: 倾斜后矩阵 kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, "
                 "kMTransX=%{public}.1f, kMSkewY=%{public}.1f",
                 valueNew[0], valueNew[1], valueNew[2], valueNew[3]);
    DRAWING_LOGI("MatrixSetSkew::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, kMPersp0=%{public}.1f, "
                 "kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 valueNew[4], valueNew[5], valueNew[6], valueNew[7], valueNew[8]);

    // 清理资源
    OH_Drawing_MatrixDestroy(matrix);
}

void FunctionMatrixRectStaysRect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    if (matrix == nullptr) {
        DRAWING_LOGE("OH_Drawing_Matrix Create failed to create in %{public}s", __func__);
        return;
    }
    // 设置为单位矩阵
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    // 打印初始矩阵并检查是否能够保持矩形
    bool mapping = false;
    OH_Drawing_MatrixRectStaysRect(matrix, &mapping);
    if (mapping) {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 初始矩阵映射成功");
    } else {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 初始矩阵映射不成功");
    }

    // 应用一些变换
    OH_Drawing_MatrixScale(matrix, 2.0f, 3.0f, 0, 0);     // 缩放
    OH_Drawing_MatrixPostTranslate(matrix, 10.0f, 20.0f); // 平移
    OH_Drawing_MatrixPreRotate(matrix, 90.0f, 0, 0);      // 旋转90度
    float value[9] = {}; // value 的长度
    OH_Drawing_MatrixGetAll(matrix, value);
    DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 应用一些变换后的矩形");
    DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, "
                 "kMTransX=%{public}.1f, kMSkewY=%{public}.1f",
                 value[0], value[1], value[2], value[3]);
    DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, "
                 "kMPersp0=%{public}.1f, kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 value[4], value[5], value[6], value[7], value[8]);
    // 打印变换后的矩阵并检查是否能够保持矩形
    bool mappingNew = false;
    OH_Drawing_MatrixRectStaysRect(matrix, &mappingNew);
    if (mappingNew) {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 变换矩阵映射成功");
    } else {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 变换矩阵映射不成功");
    }

    // 应用一个非矩形保持变换（例如倾斜）
    OH_Drawing_MatrixSetSkew(matrix, 0.5f, 0.5f, 0, 0);
    float valueNewSkew[9] = {}; // valueNewSkew 的长度
    OH_Drawing_MatrixGetAll(matrix, valueNewSkew);

    DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 应用倾斜变换后矩阵");
    DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 倾斜后矩阵 kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, "
                 "kMTransX=%{public}.1f, kMSkewY=%{public}.1f",
                 valueNewSkew[0], valueNewSkew[1], valueNewSkew[2], valueNewSkew[3]);
    DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, "
                 "kMPersp0=%{public}.1f, kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 valueNewSkew[4], valueNewSkew[5], valueNewSkew[6], valueNewSkew[7], valueNewSkew[8]);
    bool mappingNewSkew = false;
    OH_Drawing_MatrixRectStaysRect(matrix, &mappingNewSkew);
    if (mappingNewSkew) {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 倾斜矩阵映射成功");
    } else {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 倾斜矩阵映射不成功");
    }

    // 清理资源
    OH_Drawing_MatrixDestroy(matrix);
}

void FunctionMatrixIsAffine::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    if (matrix == nullptr) {
        DRAWING_LOGE("OH_Drawing_Matrix Create failed to create in %{public}s", __func__);
        return;
    }
    // 设置为单位矩阵
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    // 打印初始矩阵并检查是否能够保持矩形
    bool affine = false;
    OH_Drawing_MatrixIsAffine(matrix, &affine);
    if (affine) {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 初始矩阵是仿射的");
    } else {
        DRAWING_LOGI("MatrixRectStaysRect::OnTestFunction: 初始矩阵不是仿射的");
    }

    // 应用一些变换
    OH_Drawing_MatrixScale(matrix, 2.0f, 3.0f, 0, 0);     // 缩放
    OH_Drawing_MatrixPostTranslate(matrix, 10.0f, 20.0f); // 平移
    OH_Drawing_MatrixPreRotate(matrix, 45.0f, 0, 0);      // 旋转90度
    float value[9] = {}; // value 的长度
    OH_Drawing_MatrixGetAll(matrix, value);
    DRAWING_LOGI("MatrixIsAffine::OnTestFunction: 应用仿射变换后的矩阵");
    DRAWING_LOGI("MatrixIsAffine::OnTestFunction: kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, kMTransX=%{public}.1f, "
                 "kMSkewY=%{public}.1f",
                 value[0], value[1], value[2], value[3]);
    DRAWING_LOGI("MatrixIsAffine::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, kMPersp0=%{public}.1f, "
                 "kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 value[4], value[5], value[6], value[7], value[8]);
    // 打印变换后的矩阵并检查是否能够保持矩形
    bool affineNew = false;
    OH_Drawing_MatrixIsAffine(matrix, &affineNew);
    if (affineNew) {
        DRAWING_LOGI("MatrixIsAffine::OnTestFunction: 应用一些仿射变换后的矩阵是仿射的");
    } else {
        DRAWING_LOGI("MatrixIsAffine::OnTestFunction: 应用一些仿射变换后的矩阵不是仿射的");
    }

    // 应用一个非仿射变换（例如倾斜变换）
    OH_Drawing_MatrixReset(matrix);
    float kMPersp0 = 0.5f;  // 倾斜变换的系数
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, kMPersp0, 0, 1);
    float valueSetPerspX[9] = {}; // valueSetPerspX 的长度
    OH_Drawing_MatrixGetAll(matrix, valueSetPerspX);

    DRAWING_LOGI("MatrixIsAffine::OnTestFunction: 应用倾斜变换后的矩阵");
    DRAWING_LOGI("MatrixIsAffine::OnTestFunction: kMScaleX=%{public}.1f, kMSkewX=%{public}.1f, kMTransX=%{public}.1f, "
                 "kMSkewY=%{public}.1f",
                 valueSetPerspX[0], valueSetPerspX[1], valueSetPerspX[2], valueSetPerspX[3]);
    DRAWING_LOGI("MatrixIsAffine::OnTestFunction: kMScaleY=%{public}.1f, kMTransY=%{public}.1f, kMPersp0=%{public}.1f, "
                 "kMPersp1=%{public}.1f, kMPersp2=%{public}.1f",
                 valueSetPerspX[4], valueSetPerspX[5], valueSetPerspX[6], valueSetPerspX[7], valueSetPerspX[8]);
    bool mappingSetPerspX = false;
    OH_Drawing_MatrixIsAffine(matrix, &mappingSetPerspX);
    if (mappingSetPerspX) {
        DRAWING_LOGI("MatrixIsAffine::OnTestFunction: 倾斜变换后的矩阵是仿射的");
    } else {
        DRAWING_LOGI("MatrixIsAffine::OnTestFunction: 倾斜变换后的矩阵不是仿射的");
    }

    // 清理资源
    OH_Drawing_MatrixDestroy(matrix);
}

void FunctionMatrixPreSkew::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("MatrixPreSkew OnTestFunction");
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 300, 200); // 100, 100, 300, 200 创建矩形
    OH_Drawing_ErrorCode code = OH_DRAWING_SUCCESS;
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    code = OH_Drawing_MatrixPreSkew(matrix, 1, 0, 0, 0);
    if (code == OH_DRAWING_SUCCESS) {
        OH_Drawing_CanvasSetMatrix(canvas, matrix);
        OH_Drawing_CanvasDrawRect(canvas, rect);
    }

    OH_Drawing_MatrixReset(matrix);
    OH_Drawing_CanvasRestore(canvas);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_PenSetColor(pen, 0xFF00FF00);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    code = OH_Drawing_MatrixPreSkew(matrix, 0, 1, 0, 0);
    if (code == OH_DRAWING_SUCCESS) {
        OH_Drawing_CanvasSetMatrix(canvas, matrix);
        OH_Drawing_CanvasDrawRect(canvas, rect);
    }

    OH_Drawing_MatrixReset(matrix);
    OH_Drawing_CanvasRestore(canvas);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_PenSetColor(pen, 0xFF0000FF);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    code = OH_Drawing_MatrixPreSkew(matrix, 1, 0.5, 200, 100); // 倾斜变换
    if (code == OH_DRAWING_SUCCESS) {
        OH_Drawing_CanvasSetMatrix(canvas, matrix);
        OH_Drawing_CanvasDrawRect(canvas, rect);
    }
    OH_Drawing_CanvasRestore(canvas);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_MatrixDestroy(matrix);
}

void FunctionMatrixPostSkew::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 300, 200); // 100, 100, 300, 200 创建矩形
    OH_Drawing_ErrorCode code = OH_DRAWING_SUCCESS;
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    code = OH_Drawing_MatrixPostSkew(matrix, 1, 0, 0, 0);
    if (code == OH_DRAWING_SUCCESS) {
        OH_Drawing_CanvasSetMatrix(canvas, matrix);
        OH_Drawing_CanvasDrawRect(canvas, rect);
    }

    OH_Drawing_MatrixReset(matrix);
    OH_Drawing_CanvasRestore(canvas);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_PenSetColor(pen, 0xFF00FF00);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    code = OH_Drawing_MatrixPostSkew(matrix, 0, 1, 0, 0);
    if (code == OH_DRAWING_SUCCESS) {
        OH_Drawing_CanvasSetMatrix(canvas, matrix);
        OH_Drawing_CanvasDrawRect(canvas, rect);
    }

    OH_Drawing_MatrixReset(matrix);
    OH_Drawing_CanvasRestore(canvas);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_PenSetColor(pen, 0xFF0000FF);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    code = OH_Drawing_MatrixPostSkew(matrix, 1, 0.5, 200, 100); // 倾斜变换
    if (code == OH_DRAWING_SUCCESS) {
        OH_Drawing_CanvasSetMatrix(canvas, matrix);
        OH_Drawing_CanvasDrawRect(canvas, rect);
    }
    OH_Drawing_CanvasRestore(canvas);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_MatrixDestroy(matrix);
}

void FunctionMatrixMapRadius::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    float sx = 2; // 缩放因子
    float sy = 3; // 缩放因子
    OH_Drawing_MatrixScale(matrix, sx, sy, 0, 0);
    OH_Drawing_ErrorCode code = OH_DRAWING_SUCCESS;
    float radius = 10; // 圆的半径
    float radiusDst = 0;
    code = OH_Drawing_MatrixMapRadius(matrix, radius, &radiusDst);
    if (code == OH_DRAWING_SUCCESS && abs(radiusDst * radiusDst - radius * radius * sx * sy) < 1e-6f) {
        DRAWING_LOGI("MatrixMapRadius success");
    } else {
        DRAWING_LOGI("MatrixMapRadius failed");
    }

    radius = 0;
    code = OH_Drawing_MatrixMapRadius(matrix, radius, &radiusDst);
    if (code == OH_DRAWING_SUCCESS && abs(radiusDst * radiusDst - radius * radius * sx * sy) < 1e-6f) {
        DRAWING_LOGI("MatrixMapRadius success");
    } else {
        DRAWING_LOGI("MatrixMapRadius failed");
    }

    radius = -10; // 圆的半径
    code = OH_Drawing_MatrixMapRadius(matrix, radius, &radiusDst);
    if (code == OH_DRAWING_SUCCESS && abs(radiusDst * radiusDst - radius * radius * sx * sy) < 1e-6f) {
        DRAWING_LOGI("MatrixMapRadius success");
    } else {
        DRAWING_LOGI("MatrixMapRadius failed");
    }
    OH_Drawing_MatrixDestroy(matrix);
}