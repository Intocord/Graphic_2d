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

#include "path_test.h"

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

const int NUM_3 = 3;
const int NUM_10 = 10;
const int NUM_20 = 20;
const int NUM_50 = 50;
const int NUM_100 = 100;
const int NUM_150 = 150;
const int NUM_200 = 200;
const int NUM_300 = 300;
const float NUMF_30 = 30.0f;

void PathTransformWithPerspectiveClip::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Path* dstPath = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathTransformWithPerspectiveClip(path, matrix, dstPath, applyPerspectiveClip);
    }
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(dstPath);
}

void PathSetFillType::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathSetFillType(path, fType);
    }
    OH_Drawing_PathDestroy(path);
}

void PathGetLength::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float length = 0; // 0 路径长度
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        length = OH_Drawing_PathGetLength(path, bClosed);
    }
    OH_Drawing_PathDestroy(path);
}

void PathClose::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathClose(path);
        OH_Drawing_PathReset(path);
    }
    OH_Drawing_PathDestroy(path);
}

void PathOffset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Path* pathDst = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathOffset(path, pathDst, NUM_10, NUM_100);
    }
    OH_Drawing_PathDestroy(pathDst);
    OH_Drawing_PathDestroy(path);
}

void PathReset::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathReset(path);
    }
    OH_Drawing_PathDestroy(path);
}

void PathQuadTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* pathQuad = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathQuadTo(pathQuad, NUM_10, NUM_100, NUM_50, NUM_200);
    }
    OH_Drawing_PathDestroy(pathQuad);
}

void PathEffectCreateDashPathEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    float intervals[2] = { 1, 1 };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathEffect* pathEffect =
            OH_Drawing_CreateDashPathEffect(intervals, 2, 0); // 2, 0 这些数字用于设置路径
        OH_Drawing_PathEffectDestroy(pathEffect);
    }
}

void PathCopy::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* pathQuad = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Path* pathCopy = OH_Drawing_PathCopy(pathQuad);
        OH_Drawing_PathDestroy(pathCopy);
    }
    OH_Drawing_PathDestroy(pathQuad);
}

void PathCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_PathDestroy(path);
    }
}

void PathLineTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathLineTo(path, NUM_100, NUM_200);
    }
    OH_Drawing_PathDestroy(path);
}

void PathArcTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathArcTo(path, NUM_10, NUM_20, NUM_100, NUM_150, 0, 0);
    }
    OH_Drawing_PathDestroy(path);
}

void PathConicTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathConicTo(path, NUM_10, NUM_20, NUM_50, NUM_100, 0); // 0 是传递给OH_Drawing_PathConicTo函数的权重参数
    }
    OH_Drawing_PathDestroy(path);
}

void PathAddPathWithMatrixAndMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix* m = OH_Drawing_MatrixCreate();
    OH_Drawing_Path* sourcePath = OH_Drawing_PathCreate();
    OH_Drawing_Path* targetPath = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddPathWithMatrixAndMode(targetPath, sourcePath, m, PATH_ADD_MODE_EXTEND);
    }
    OH_Drawing_PathDestroy(targetPath);
    OH_Drawing_PathDestroy(sourcePath);
    OH_Drawing_MatrixDestroy(m);
}

void PathAddOvalWithInitialPoint::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Rect* recv = OH_Drawing_RectCreate(NUM_10, NUM_100, NUM_20, NUM_200);
    // 添加椭圆路径点
    uint32_t start = renderer.nextU();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddOvalWithInitialPoint(path, recv, start, PATH_DIRECTION_CW);
    }
    OH_Drawing_RectDestroy(recv);
    // 销毁对象
    OH_Drawing_PathDestroy(path);
}

void PathAddArc::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Rect* recv = OH_Drawing_RectCreate(NUM_10, NUM_100, NUM_20, NUM_200);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddArc(path, recv, renderer.nextF(), renderer.nextF());
    }
    OH_Drawing_RectDestroy(recv);
    // 销毁对象
    OH_Drawing_PathDestroy(path);
}

void PathCubicTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathCubicTo(path, NUM_10, NUM_100, NUM_100, 0, NUM_150, NUM_100);
    }
    OH_Drawing_PathDestroy(path);
}

void PathRMoveTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathRMoveTo(path, NUM_10, NUM_100);
    }
    OH_Drawing_PathDestroy(path);
}

void PathRLineTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathRLineTo(path, NUM_10, NUM_100);
    }
    OH_Drawing_PathDestroy(path);
}

void PathRQuadTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathRQuadTo(path, NUM_10, NUM_20, NUM_100, NUM_150);
    }
    OH_Drawing_PathDestroy(path);
}

void PathRConicTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathRConicTo(path, NUM_10, NUM_20, NUM_100, NUM_150, NUM_10);
    }
    OH_Drawing_PathDestroy(path);
}

void PathRCubicTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathRCubicTo(path, NUM_10, NUM_100, NUM_100, 0, NUM_150, NUM_100);
    }
    OH_Drawing_PathDestroy(path);
}

void PathAddRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddRect(path, NUM_10, NUM_200, NUM_100, NUM_300, PATH_DIRECTION_CCW);
    }
    OH_Drawing_PathDestroy(path);
}

void PathAddRectWithInitialCorner::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rc = OH_Drawing_RectCreate(NUM_10, NUM_200, NUM_100, NUM_300);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddRectWithInitialCorner(path, rc, OH_Drawing_PathDirection::PATH_DIRECTION_CCW, 0);
    }
    OH_Drawing_RectDestroy(rc);
    OH_Drawing_PathDestroy(path);
}

void PathAddRoundRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Rect* rc = OH_Drawing_RectCreate(NUM_10, NUM_200, NUM_100, NUM_300);
    OH_Drawing_RoundRect* rrc = OH_Drawing_RoundRectCreate(rc, NUM_10, NUM_20);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddRoundRect(path, rrc, PATH_DIRECTION_CCW);
    }
    OH_Drawing_RectDestroy(rc);
    OH_Drawing_RoundRectDestroy(rrc);
    OH_Drawing_PathDestroy(path);
}

void PathAddPath::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Path* srcPath = OH_Drawing_PathCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddPath(path, srcPath, matrix);
    }
    OH_Drawing_CanvasDrawPath(canvas, path);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_PathDestroy(path);
}

void PathTransform::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Matrix* m = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathTransform(path, m);
    }
    OH_Drawing_MatrixDestroy(m);
    OH_Drawing_PathDestroy(path);
}

void PathAddOval::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(NUM_10, NUM_200, NUM_100, NUM_300);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddOval(path, rect, OH_Drawing_PathDirection::PATH_DIRECTION_CW);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PathDestroy(path);
}

// 有花费时间但是没有图片
void PathContains::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathContains(path, NUM_100, NUM_200);
    }
    OH_Drawing_PathDestroy(path);
}

void PathAddPathWithMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Path* srcPath = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddPathWithMode(path, srcPath, addMode);
    }
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(srcPath);
}

void PathAddPathWithOffsetAndMode::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Path* srcPath = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddPathWithOffsetAndMode(path, srcPath, NUM_100, NUM_200, addMode);
    }
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(srcPath);
}

void PathMoveTo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathMoveTo(path, NUM_10, NUM_20);
    }
    OH_Drawing_PathDestroy(path);
}

void PathAddCircle::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddCircle(path, NUM_10, NUM_20, NUMF_30, OH_Drawing_PathDirection::PATH_DIRECTION_CW);
    }
    OH_Drawing_PathDestroy(path);
}

void PathAddPolygon::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Point2D positions[] = { { NUM_100, NUM_100 }, { NUM_200, NUM_100 }, { NUM_150, NUM_200 } };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathAddPolygon(path, positions, NUM_3, true);
    }
    OH_Drawing_PathDestroy(path);
}

void PathGetBounds::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, NUM_100, NUM_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathGetBounds(path, rect);
    }
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect);
}

void PathIsClosed::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathIsClosed(path, true);
    }
    OH_Drawing_PathDestroy(path);
}

void PathGetPositionTangent::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Point2D cPosition[] = { { NUM_100, NUM_100 }, { NUM_200, NUM_100 }, { NUM_150, NUM_200 } };
    OH_Drawing_Point2D cTangent[] = { { NUM_50, NUM_100 }, { NUM_200, NUM_10 }, { NUM_300, NUM_200 } };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathGetPositionTangent(path, true, NUMF_30, cPosition, cTangent);
    }
    OH_Drawing_PathDestroy(path);
}

void PathOp::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Path* path2 = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathOp(path, path2, OH_Drawing_PathOpMode::PATH_OP_MODE_INTERSECT);
    }
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(path2);
}

void PathGetMatrix::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathGetMatrix(path, true, NUMF_30, matrix, OH_Drawing_PathMeasureMatrixFlags::GET_POSITION_MATRIX);
    }
    OH_Drawing_PathDestroy(path);
    OH_Drawing_MatrixDestroy(matrix);
}

void PathBuildFromSvgString::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    char str[NUM_10] = "helloword";
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathBuildFromSvgString(path, str);
    }
    OH_Drawing_PathDestroy(path);
}