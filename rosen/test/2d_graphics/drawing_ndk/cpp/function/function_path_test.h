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
class PathAddRectWithInitialCornerTest : public TestBase {
public:
    PathAddRectWithInitialCornerTest()
    {
        fileName_ = "PathAddRectWithInitialCornerTest";
    }
    ~PathAddRectWithInitialCornerTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathRCubicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRCubicTo接口绘制图形，全部画布外
class PathRCubicToTest : public TestBase {
private:
    struct Point {
        float x;
        float y;
    };
public:
    PathRCubicToTest()
    {
        fileName_ = "PathRCubicToHalfCanvasPosition";
    }
    ~PathRCubicToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是小于等于0的数
// OH_Drawing_PathRConicTo接口正常入参验证第六个参数是1
// OH_Drawing_PathRConicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRConicTo接口绘制图形，全部画布外
class PathRConicToTest : public TestBase {
public:
    PathRConicToTest()
    {
        fileName_ = "PathRConicToTest";
    }
    ~PathRConicToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathRQuadTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRQuadTo接口绘制图形，全部画布外
class PathRQuadToTest : public TestBase {
public:
    PathRQuadToTest()
    {
        fileName_ = "PathRQuadToTest";
    }
    ~PathRQuadToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathRLineTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRLineTo接口绘制图形，全部画布外
class PathRLineToTest : public TestBase {
public:
    PathRLineToTest()
    {
        fileName_ = "PathRLineToTest";
    }
    ~PathRLineToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathRMoveTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathRMoveTo接口绘制图形，全部画布外
class PathRMoveToTest : public TestBase {
public:
    PathRMoveToTest()
    {
        fileName_ = "PathRMoveToTest";
    }
    ~PathRMoveToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathConicTo接口正常入参验证第六个参数是小于等于0的数
// OH_Drawing_PathConicTo接口正常入参验证第六个参数是1
// OH_Drawing_PathConicTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathConicTo接口绘制图形，全部画布外
class PathConicToTest : public TestBase {
public:
    PathConicToTest()
    {
        fileName_ = "PathConicToTest";
    }
    ~PathConicToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_PathArcTo接口正常入参验证第七个参数为负数
// OH_Drawing_PathArcTo接口绘制图形，一半画布内，一半画布外
// OH_Drawing_PathArcTo接口绘制图形，全部画布外
class PathArcToTest : public TestBase {

public:
    PathArcToTest()
    {
        fileName_ = "PathArcToTest";
    }
    ~PathArcToTest() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif