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
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_PathDestroy(path);
        DRAWING_LOGI("PathCreateStability OnTestStability %{public}d", i);
    }
}
// PathCopy-PathDestroy循环
void PathCopyStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    float x = rand.nextUScalar1() * 300;
    float y = rand.nextUScalar1() * 300;
    float x1 = rand.nextUScalar1() * 300;
    float y1 = rand.nextUScalar1() * 300;
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Path* pathCopy = OH_Drawing_PathCopy(path);
        OH_Drawing_PathDestroy(pathCopy);
        DRAWING_LOGI("PathCopyStability OnTestStability %{public}d", i);
    }
    OH_Drawing_PathDestroy(path);
    OH_Drawing_CanvasDrawLine(canvas, x, y, x1, y1);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
// PathCreate-相关配置接口全调用-PathDestroy循环
void PathAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    float sMin = 0;
    float sMax = 100;
    float endMin = 200;
    float endMax = 300;
    float maxWeight = 1;
    float radMin = 1;
    float radMax = 20;
    float angleMin = 0;
    float angleMax = 360;
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 2);
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    for (int i = 0; i < testCount_; i++) {
        float left = rand.nextRangeF(sMin, sMax);
        float top = rand.nextRangeF(sMin, sMax);
        float right = rand.nextRangeF(endMin, endMax);
        float bottom = rand.nextRangeF(endMin, endMax);
        float startDeg = rand.nextRangeF(sMin, sMax);
        float sweepDeg = rand.nextRangeF(sMin, sMax);
        float weight = rand.nextRangeF(sMin, maxWeight);
        uint32_t start = rand.nextRangeF(sMin, sMax);
        float xRad = rand.nextRangeF(radMin, radMax);
        float yRad = rand.nextRangeF(radMin, radMax);
        float startAngle = rand.nextRangeF(angleMin, angleMax);
        float sweepAngle = rand.nextRangeF(angleMin, angleMax);
        bool forceClosed = false;
        float distance = rand.nextRangeF(sMin, sMax);
        OH_Drawing_Point2D position[] = { { 400, 400 } };
        OH_Drawing_Point2D tangent[] = { { 500, 500 } };
        bool applyPerspectiveClip = true;
        OH_Drawing_Point2D points[] = { { 500, 550 }, { 500, 600 } };
        uint32_t count = 2;
        bool isClosed = false;
        const char* str = "M150 0 L75 200 L225 200 Z";
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
        OH_Drawing_RoundRect* RoundRect = OH_Drawing_RoundRectCreate(rect, xRad, yRad);
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_Path* srcPath = OH_Drawing_PathCreate();
        OH_Drawing_Path* dstPath = OH_Drawing_PathCreate();
        OH_Drawing_PathOp(path, srcPath, DrawGetEnum(PATH_OP_MODE_DIFFERENCE, PATH_OP_MODE_REVERSE_DIFFERENCE, i));
        OH_Drawing_PathBuildFromSvgString(path, str);
        OH_Drawing_PathMoveTo(path, top, left);
        OH_Drawing_PathLineTo(path, right, bottom);
        OH_Drawing_Path* pathCopy = OH_Drawing_PathCopy(path);
        OH_Drawing_PathArcTo(path, top, left, right, bottom, startDeg, sweepDeg);
        OH_Drawing_PathQuadTo(path, top, left, right, bottom);
        OH_Drawing_PathConicTo(path, top, left, right, bottom, weight);
        OH_Drawing_PathCubicTo(path, top, left, top, left, right, bottom);
        OH_Drawing_PathRMoveTo(path, top, left);
        OH_Drawing_PathRLineTo(path, right, bottom);
        OH_Drawing_PathRQuadTo(path, top, left, right, bottom);
        OH_Drawing_PathRConicTo(path, top, left, right, bottom, weight);
        OH_Drawing_PathRCubicTo(path, top, left, top, left, right, bottom);
        OH_Drawing_PathAddRect(path, top, left, right, bottom, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
        OH_Drawing_PathAddRectWithInitialCorner(
            path, rect, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i), start);
        OH_Drawing_PathAddRoundRect(path, RoundRect, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
        OH_Drawing_PathAddOvalWithInitialPoint(
            path, rect, start, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
        OH_Drawing_PathAddOval(path, rect, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
        OH_Drawing_PathAddArc(path, rect, startAngle, sweepAngle);
        OH_Drawing_PathAddPath(path, srcPath, matrix);
        OH_Drawing_PathAddPathWithMatrixAndMode(
            path, srcPath, matrix, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, i));
        OH_Drawing_PathAddPathWithMode(path, srcPath, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, i));
        OH_Drawing_PathAddPathWithOffsetAndMode(
            path, srcPath, left, right, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, i));
        OH_Drawing_PathAddPolygon(path, points, count, isClosed);
        OH_Drawing_PathAddCircle(path, top, left, xRad, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
        OH_Drawing_PathContains(path, top, left);
        OH_Drawing_PathTransform(path, matrix);
        OH_Drawing_PathTransformWithPerspectiveClip(srcPath, matrix, dstPath, applyPerspectiveClip);
        OH_Drawing_PathSetFillType(path, DrawGetEnum(PATH_FILL_TYPE_WINDING, PATH_FILL_TYPE_INVERSE_EVEN_ODD, i));
        OH_Drawing_PathGetLength(pathCopy, forceClosed);
        OH_Drawing_PathGetBounds(path, rect);
        OH_Drawing_PathOffset(srcPath, dstPath, top, left);
        OH_Drawing_PathGetPositionTangent(path, forceClosed, distance, position, tangent);
        OH_Drawing_PathGetMatrix(
            path, forceClosed, distance, matrix, DrawGetEnum(GET_POSITION_MATRIX, GET_POSITION_AND_TANGENT_MATRIX, i));
        OH_Drawing_PathClose(pathCopy);
        OH_Drawing_PathReset(pathCopy);
        OH_Drawing_PathIsClosed(path, forceClosed);
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_CanvasDrawPath(canvas, pathCopy);
        OH_Drawing_CanvasDrawPath(canvas, srcPath);
        OH_Drawing_CanvasDrawPath(canvas, dstPath);
        OH_Drawing_RectDestroy(rect);
        OH_Drawing_PathDestroy(path);
        OH_Drawing_PathDestroy(srcPath);
        OH_Drawing_PathDestroy(dstPath);
        OH_Drawing_PathDestroy(pathCopy);
        DRAWING_LOGI("PathAllStability OnTestStability %{public}d", i);
    }
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_MatrixDestroy(matrix);
}
// Path相关操作接口随机循环调用
void PathRandomStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    float sMin = 0;
    float sMax = 100;
    float endMin = 200;
    float endMax = 300;
    float maxWeight = 1;
    float radMin = 1;
    float radMax = 20;
    float angleMin = 0;
    float angleMax = 360;
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 2);
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, 1, 0, 0, 0, 1);
    for (int i = 0; i < testCount_; i++) {
        float left = rand.nextRangeF(sMin, sMax);
        float top = rand.nextRangeF(sMin, sMax);
        float right = rand.nextRangeF(endMin, endMax);
        float bottom = rand.nextRangeF(endMin, endMax);
        float startDeg = rand.nextRangeF(sMin, sMax);
        float sweepDeg = rand.nextRangeF(sMin, sMax);
        float weight = rand.nextRangeF(sMin, maxWeight);
        uint32_t start = rand.nextRangeF(sMin, sMax);
        float xRad = rand.nextRangeF(radMin, radMax);
        float yRad = rand.nextRangeF(radMin, radMax);
        float startAngle = rand.nextRangeF(angleMin, angleMax);
        float sweepAngle = rand.nextRangeF(angleMin, angleMax);
        bool forceClosed = false;
        float distance = rand.nextRangeF(sMin, sMax);
        OH_Drawing_Point2D position[] = { { 400, 400 } };
        OH_Drawing_Point2D tangent[] = { { 500, 500 } };
        bool applyPerspectiveClip = true;
        OH_Drawing_Point2D points[] = { { 500, 550 }, { 500, 600 } };
        uint32_t count = 2;
        bool isClosed = false;
        const char* str = "M150 0 L75 200 L225 200 Z";
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
        OH_Drawing_RoundRect* RoundRect = OH_Drawing_RoundRectCreate(rect, xRad, yRad);
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_Path* srcPath = OH_Drawing_PathCreate();
        OH_Drawing_Path* dstPath = OH_Drawing_PathCreate();
        OH_Drawing_Path* pathCopy = OH_Drawing_PathCopy(path);
        int InterfaceCount = 36;
        switch (rand.nextRangeU(0, InterfaceCount)) {
            case 0: {
                OH_Drawing_PathOp(
                    path, srcPath, DrawGetEnum(PATH_OP_MODE_DIFFERENCE, PATH_OP_MODE_REVERSE_DIFFERENCE, i));
                break;
            }
            case 1: {
                OH_Drawing_PathBuildFromSvgString(path, str);
                break;
            }
            case 2: {
                OH_Drawing_PathMoveTo(path, top, left);
                break;
            }
            case 3: {
                OH_Drawing_PathLineTo(path, right, bottom);
                break;
            }
            case 4: {
                OH_Drawing_PathArcTo(path, top, left, right, bottom, startDeg, sweepDeg);
                break;
            }
            case 5: {
                OH_Drawing_PathQuadTo(path, top, left, right, bottom);
                break;
            }
            case 6: {
                OH_Drawing_PathConicTo(path, top, left, right, bottom, weight);
                break;
            }
            case 7: {
                OH_Drawing_PathCubicTo(path, top, left, top, left, right, bottom);
                break;
            }
            case 8: {
                OH_Drawing_PathRMoveTo(path, top, left);
                break;
            }
            case 9: {
                OH_Drawing_PathRLineTo(path, right, bottom);
                break;
            }
            case 10: {
                OH_Drawing_PathRQuadTo(path, top, left, right, bottom);
                break;
            }
            case 11: {
                OH_Drawing_PathRConicTo(path, top, left, right, bottom, weight);
                break;
            }
            case 12: {
                OH_Drawing_PathRCubicTo(path, top, left, top, left, right, bottom);
                break;
            }
            case 13: {
                OH_Drawing_PathAddRect(
                    path, top, left, right, bottom, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
                break;
            }
            case 14: {
                OH_Drawing_PathAddRectWithInitialCorner(
                    path, rect, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i), start);
                break;
            }
            case 15: {
                OH_Drawing_PathAddRoundRect(path, RoundRect, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
                break;
            }
            case 16: {
                OH_Drawing_PathAddOvalWithInitialPoint(
                    path, rect, start, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
                break;
            }
            case 17: {
                OH_Drawing_PathAddOval(path, rect, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
                break;
            }
            case 18: {
                OH_Drawing_PathAddArc(path, rect, startAngle, sweepAngle);
                break;
            }
            case 19: {
                OH_Drawing_PathAddPath(path, srcPath, matrix);
                break;
            }
            case 20: {
                OH_Drawing_PathAddPathWithMatrixAndMode(
                    path, srcPath, matrix, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, i));
                break;
            }
            case 21: {
                OH_Drawing_PathAddPathWithMode(
                    path, srcPath, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, i));
                break;
            }
            case 22: {
                OH_Drawing_PathAddPathWithOffsetAndMode(
                    path, srcPath, left, right, DrawGetEnum(PATH_ADD_MODE_APPEND, PATH_ADD_MODE_EXTEND, i));
                break;
            }
            case 23: {
                OH_Drawing_PathAddPolygon(path, points, count, isClosed);
                break;
            }
            case 24: {
                OH_Drawing_PathAddCircle(path, top, left, xRad, DrawGetEnum(PATH_DIRECTION_CW, PATH_DIRECTION_CCW, i));
                break;
            }
            case 25: {
                OH_Drawing_PathContains(path, top, left);
                break;
            }
            case 26: {
                OH_Drawing_PathTransform(path, matrix);
                break;
            }
            case 27: {
                OH_Drawing_PathTransformWithPerspectiveClip(srcPath, matrix, dstPath, applyPerspectiveClip);
                break;
            }
            case 28: {
                OH_Drawing_PathSetFillType(
                    path, DrawGetEnum(PATH_FILL_TYPE_WINDING, PATH_FILL_TYPE_INVERSE_EVEN_ODD, i));
                break;
            }
            case 29: {
                OH_Drawing_PathGetLength(pathCopy, forceClosed);
                break;
            }
            case 30: {
                OH_Drawing_PathGetBounds(path, rect);
                break;
            }
            case 31: {
                OH_Drawing_PathOffset(srcPath, dstPath, top, left);
                break;
            }
            case 32: {
                OH_Drawing_PathGetPositionTangent(path, forceClosed, distance, position, tangent);
                break;
            }
            case 33: {
                OH_Drawing_PathGetMatrix(path, forceClosed, distance, matrix,
                    DrawGetEnum(GET_POSITION_MATRIX, GET_POSITION_AND_TANGENT_MATRIX, i));
                break;
            }
            case 34: {
                OH_Drawing_PathClose(pathCopy);
                break;
            }
            case 35: {
                OH_Drawing_PathReset(pathCopy);
                break;
            }
            case 36: {
                OH_Drawing_PathIsClosed(path, forceClosed);
                break;
            }
        }
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_CanvasDrawPath(canvas, pathCopy);
        OH_Drawing_CanvasDrawPath(canvas, srcPath);
        OH_Drawing_CanvasDrawPath(canvas, dstPath);
        OH_Drawing_RectDestroy(rect);
        OH_Drawing_PathDestroy(path);
        OH_Drawing_PathDestroy(srcPath);
        OH_Drawing_PathDestroy(dstPath);
        OH_Drawing_PathDestroy(pathCopy);
        DRAWING_LOGI("PathRandomStability OnTestStability %{public}d", i);
    }
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_MatrixDestroy(matrix);
}
