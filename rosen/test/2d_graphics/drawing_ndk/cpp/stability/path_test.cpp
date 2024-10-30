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
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>

#include "test_common.h"

#include "common/log_common.h"
// PathCreate-PathDestroy循环
void PathCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PathCreateStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_PathDestroy(path);
    }
}
// PathCopy-PathDestroy循环
void PathCopyStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PathCopyStability OnTestStability");
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Path* pathCopy = OH_Drawing_PathCopy(path);
        OH_Drawing_PathDestroy(pathCopy);
    }
    OH_Drawing_PathDestroy(path);
}
// PathCreate-相关配置接口全调用-PathDestroy循环
void PathAllStability::PathCreateTest(OH_Drawing_Path* path)
{
    path = OH_Drawing_PathCreate();
}
void PathAllStability::PathCopyTest(OH_Drawing_Path* path)
{
    OH_Drawing_Path* pathCopy = OH_Drawing_PathCopy(path);
}
void PathAllStability::PathBuildFromSvgStringTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathBuildFromSvgString(path, str_);
}
void PathAllStability::PathSetFillTypeTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathSetFillType(path, DrawGetEnum(PATH_FILL_TYPE_WINDING, PATH_FILL_TYPE_INVERSE_EVEN_ODD, index_));
}
void PathAllStability::PathResetTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathReset(path);
}
void PathAllStability::PathDestroyTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathDestroy(path);
}
void PathAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PathAllStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        index_ = i;
        uint32_t funcIndexMax = SETTING_FUNCTION_PATH_DESTROY;
        for (int j = 0; j <= funcIndexMax; j++) {
            handlers_[j](path_);
        }
    }
}
// Path相关操作接口随机循环调用
void PathRandomStability::PathOpTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathOp(path, srcPath_, DrawGetEnum(PATH_OP_MODE_DIFFERENCE, PATH_OP_MODE_REVERSE_DIFFERENCE, index_));
}
void PathRandomStability::PathMoveToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathMoveTo(path, left_, top_);
}
void PathRandomStability::PathLineToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathLineTo(path, right_, bottom_);
}
void PathRandomStability::PathArcToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathArcTo(path, top_, left_, right_, bottom_, startDeg_, sweepDeg_);
}
void PathRandomStability::PathQuadToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathQuadTo(path, top_, left_, right_, bottom_);
}
void PathRandomStability::PathConicToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathConicTo(path, top_, left_, right_, bottom_, weight_);
}
void PathRandomStability::PathCubicToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathCubicTo(path, top_, left_, top_, left_, right_, bottom_);
}
void PathRandomStability::PathRMoveToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathRMoveTo(path, top_, left_);
}
void PathRandomStability::PathRLineToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathRLineTo(path, right_, bottom_);
}
void PathRandomStability::PathRQuadToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathRQuadTo(path, top_, left_, right_, bottom_);
}
void PathRandomStability::PathRConicToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathRConicTo(path, top_, left_, right_, bottom_, weight_);
}
void PathRandomStability::PathRCubicToTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathRCubicTo(path, top_, left_, top_, left_, right_, bottom_);
}
void PathRandomStability::PathAddRectTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddRect(
        path, top_, left_, right_, bottom_, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, index_));
}
void PathRandomStability::PathAddRectWithInitialCornerTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddRectWithInitialCorner(
        path, rect_, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, index_), start_);
}
void PathRandomStability::PathAddRoundRectTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddRoundRect(path, RoundRect_, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, index_));
}
void PathRandomStability::PathAddOvalWithInitialPointTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddOvalWithInitialPoint(
        path, rect_, start_, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, index_));
}
void PathRandomStability::PathAddOvalTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddOval(path, rect_, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, index_));
}
void PathRandomStability::PathAddArcTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddArc(path, rect_, startAngle_, sweepAngle_);
}
void PathRandomStability::PathAddPathTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddPath(path, srcPath_, matrix_);
}
void PathRandomStability::PathAddPathWithMatrixAndModeTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddPathWithMatrixAndMode(
        path, srcPath_, matrix_, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, index_));
}
void PathRandomStability::PathAddPathWithModeTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddPathWithMode(path, srcPath_, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, index_));
}
void PathRandomStability::PathAddPathWithOffsetAndModeTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddPathWithOffsetAndMode(
        path, srcPath_, left_, right_, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, index_));
}
void PathRandomStability::PathAddPolygonTest(OH_Drawing_Path* path)
{
    OH_Drawing_Point2D points[] = { { 500, 550 }, { 500, 600 } }; // 500, 550, 500, 600 for test
    OH_Drawing_PathAddPolygon(path, points, count_, isClosed_);
}
void PathRandomStability::PathAddCircleTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathAddCircle(path, top_, left_, xRad_, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, index_));
}
void PathRandomStability::PathContainsTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathContains(path, top_, left_);
}
void PathRandomStability::PathTransformTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathTransform(path, matrix_);
}
void PathRandomStability::PathTransformWithPerspectiveClipTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathTransformWithPerspectiveClip(srcPath_, matrix_, dstPath_, applyPerspectiveClip_);
}
void PathRandomStability::PathGetLengthTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathGetLength(path, forceClosed_);
}
void PathRandomStability::PathGetBoundsTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathGetBounds(path, rect_);
}
void PathRandomStability::PathOffsetTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathOffset(srcPath_, dstPath_, top_, left_);
}
void PathRandomStability::PathGetPositionTangentTest(OH_Drawing_Path* path)
{
    OH_Drawing_Point2D position[] = { { 400, 400 } }; // 400,400 for test
    OH_Drawing_Point2D tangent[] = { { 500, 500 } };  // 500,500 for test
    OH_Drawing_PathGetPositionTangent(path, forceClosed_, distance_, position, tangent);
}
void PathRandomStability::PathGetMatrixTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathGetMatrix(path, forceClosed_, distance_, matrix_,
        DrawGetEnum(GET_POSITION_MATRIX, GET_POSITION_AND_TANGENT_MATRIX, index_));
}
void PathRandomStability::PathCloseTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathClose(path);
}
void PathRandomStability::PathIsClosedTest(OH_Drawing_Path* path)
{
    OH_Drawing_PathIsClosed(path, forceClosed_);
}
void PathRandomStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PathRandomStability OnTestStability");
    TestRend rand = TestRend();
    left_ = rand.nextRangeF(sMin_, sMax_);
    top_ = rand.nextRangeF(sMin_, sMax_);
    right_ = rand.nextRangeF(endMin_, endMax_);
    bottom_ = rand.nextRangeF(endMin_, endMax_);
    startDeg_ = rand.nextRangeF(sMin_, sMax_);
    sweepDeg_ = rand.nextRangeF(sMin_, sMax_);
    weight_ = rand.nextRangeF(sMin_, maxWeight_);
    start_ = rand.nextRangeF(sMin_, sMax_);
    xRad_ = rand.nextRangeF(radMin_, radMax_);
    yRad_ = rand.nextRangeF(radMin_, radMax_);
    startAngle_ = rand.nextRangeF(angleMin_, angleMax_);
    sweepAngle_ = rand.nextRangeF(angleMin_, angleMax_);
    distance_ = rand.nextRangeF(sMin_, sMax_);
    matrix_ = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(matrix_, 1, 0, 0, 0, 1, 0, 0, 0, 1); // 1 for test
    path_ = OH_Drawing_PathCreate();
    srcPath_ = OH_Drawing_PathCreate();
    dstPath_ = OH_Drawing_PathCreate();
    rect_ = OH_Drawing_RectCreate(left_, top_, right_, bottom_);
    RoundRect_ = OH_Drawing_RoundRectCreate(rect_, xRad_, yRad_);
    for (int i = 0; i < testCount_; i++) {
        index_ = i;
        uint32_t funcIndexMax = OPERATION_FUNCTION_PATH_IS_CLOSED;
        uint32_t index = rand.nextRangeU(0, funcIndexMax);
        handlers_[index](path_);
    }
    OH_Drawing_RectDestroy(rect_);
    OH_Drawing_RoundRectDestroy(RoundRect_);
    OH_Drawing_PathDestroy(path_);
    OH_Drawing_PathDestroy(srcPath_);
    OH_Drawing_PathDestroy(dstPath_);
    OH_Drawing_MatrixDestroy(matrix_);
}
