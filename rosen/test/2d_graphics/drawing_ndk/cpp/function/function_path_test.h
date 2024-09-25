/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef DYSFUNCTION_PATH_TEST_H
#define DYSFUNCTION_PATH_TEST_H

#include <native_drawing/drawing_path.h>

#include "test_base.h"
#include "test_common.h"

// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为1
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为2
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为3
// OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CW
class PathAddRectWithInitialCornerArgs : public TestBase {
public:
    PathAddRectWithInitialCornerArgs(uint32_t start, OH_Drawing_PathDirection pathDirection)
    {
        fileName_ = "PathAddRectWithInitialCornerArgs";
        start_ = start;
        pathDirection_ = pathDirection;
    }
    ~PathAddRectWithInitialCornerArgs() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    uint32_t start_ = 0;
    OH_Drawing_PathDirection pathDirection_ = PATH_DIRECTION_CW;
};

// OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，全部画布外
class PathAddRectWithInitialCornerCanvasPosition : public TestBase {
public:
    PathAddRectWithInitialCornerCanvasPosition(float left, float top, float right, float bottom)
    {
        fileName_ = "PathAddRectWithInitialCornerCanvasPosition";
        left_ = left;
        top_ = top;
        right_ = right;
        bottom_ = bottom;
    }
    ~PathAddRectWithInitialCornerCanvasPosition() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float left_ = 0;
    float top_ = 0;
    float right_ = 0;
    float bottom_ = 0;
};

// OH_Drawing_PathRCubicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRCubicTo接口绘制图形，全部画布外
class PathRCubicToHalfCanvasPosition : public TestBase {
public:
    PathRCubicToHalfCanvasPosition(float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY)
    {
        fileName_ = "PathRCubicToHalfCanvasPosition";
        ctrlX1_ = ctrlX1;
        ctrlY1_ = ctrlY1;
        ctrlX2_ = ctrlX2;
        ctrlY2_ = ctrlY2;
        endX_ = endX;
        endY_ = endY;
    }
    ~PathRCubicToHalfCanvasPosition() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float ctrlX1_ = 0;
    float ctrlY1_ = 0;
    float ctrlX2_ = 0;
    float ctrlY2_ = 0;
    float endX_ = 0;
    float endY_ = 0;
};

// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是小于等于0的数
// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是1
// OH_Drawing_PathRConicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRConicTo接口绘制图形，全部画布外
class PathRConicToTest : public TestBase {
public:
    PathRConicToTest(float ctrlX, float ctrlY, float endX, float endY, float weight)
    {
        fileName_ = "PathRConicToTest";
        ctrlX_ = ctrlX;
        ctrlY_ = ctrlY;
        endX_ = endX;
        endY_ = endY;
        weight_ = weight;
    }
    ~PathRConicToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float ctrlX_ = 0;
    float ctrlY_ = 0;
    float endX_ = 0;
    float endY_ = 0;
    float weight_ = 0;
};

// OH_Drawing_PathRQuadTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRQuadTo接口绘制图形，全部画布外
class PathRQuadToCanvasPosition : public TestBase {
public:
    PathRQuadToCanvasPosition(float ctrlX, float ctrlY, float endX, float endY)
    {
        fileName_ = "PathRQuadToCanvasPosition";
        ctrlX_ = ctrlX;
        ctrlY_ = ctrlY;
        endX_ = endX;
        endY_ = endY;
    }
    ~PathRQuadToCanvasPosition() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float ctrlX_ = 0;
    float ctrlY_ = 0;
    float endX_ = 0;
    float endY_ = 0;
};

// OH_Drawing_PathRLineTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRLineTo接口绘制图形，全部画布外
class PathRLineToCanvasPosition : public TestBase {
public:
    PathRLineToCanvasPosition(float moveX, float moveY, float lineX, float lineY)
    {
        fileName_ = "PathRLineToCanvasPosition";
        moveX_ = moveX;
        moveY_ = moveY;
        lineX_ = lineX;
        lineY_ = lineY;
    }
    ~PathRLineToCanvasPosition() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float moveX_ = 0;
    float moveY_ = 0;
    float lineX_ = 0;
    float lineY_ = 0;
};

// OH_Drawing_PathRMoveTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRMoveTo接口绘制图形，全部画布外
class PathRMoveToCanvasPosition : public TestBase {
public:
    PathRMoveToCanvasPosition(float moveX, float moveY, float lineX, float lineY)
    {
        fileName_ = "PathRMoveToCanvasPosition";
        moveX_ = moveX;
        moveY_ = moveY;
        lineX_ = lineX;
        lineY_ = lineY;
    }
    ~PathRMoveToCanvasPosition() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float moveX_ = 0;
    float moveY_ = 0;
    float lineX_ = 0;
    float lineY_ = 0;
};

// OH_Drawing_PathConicTo接口正常入参验证第六个参数是小于等于0的数
// OH_Drawing_PathConicTo接口正常入参验证第六个参数是1
// OH_Drawing_PathConicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathConicTo接口绘制图形，全部画布外
class PathConicToTest : public TestBase {
public:
    PathConicToTest(float ctrlX, float ctrlY, float endX, float endY, float weight)
    {
        fileName_ = "PathConicToTest";
        ctrlX_ = ctrlX;
        ctrlY_ = ctrlY;
        endX_ = endX;
        endY_ = endY;
        weight_ = weight;
    }
    ~PathConicToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float ctrlX_ = 0;
    float ctrlY_ = 0;
    float endX_ = 0;
    float endY_ = 0;
    float weight_ = 0;
};

// OH_Drawing_PathArcTo接口正常入参验证第七个参数为负数
// OH_Drawing_PathArcTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathArcTo接口绘制图形，全部画布外
class PathArcToTest : public TestBase {
public:
    PathArcToTest(float x1, float y1, float x2, float y2, float startDeg, float sweepDeg)
    {
        fileName_ = "PathArcToTest";
        x1_ = x1;
        y1_ = y1;
        x2_ = x2;
        y2_ = y2;
        startDeg_ = startDeg;
        sweepDeg_ = sweepDeg;
    }
    ~PathArcToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float x1_ = 0;
    float y1_ = 0;
    float x2_ = 0;
    float y2_ = 0;
    float startDeg_ = 0;
    float sweepDeg_ = 0;
};
#endif