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

#include "test_base.h"
#include "test_common.h"

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3301
class PathAddRectWithInitialCornerOne : public TestBase {
public:
    PathAddRectWithInitialCornerOne()
    {
        fileName_ = "PathAddRectWithInitialCornerOne";
    }
    ~PathAddRectWithInitialCornerOne() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3302
class PathAddRectWithInitialCornerTwo : public TestBase {
public:
    PathAddRectWithInitialCornerTwo()
    {
        fileName_ = "PathAddRectWithInitialCornerTwo";
    }
    ~PathAddRectWithInitialCornerTwo() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3303
class PathAddRectWithInitialCornerThree : public TestBase {
public:
    PathAddRectWithInitialCornerThree()
    {
        fileName_ = "PathAddRectWithInitialCornerThree";
    }
    ~PathAddRectWithInitialCornerThree() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3304
class PathAddRectWithInitialCornerFour : public TestBase {
public:
    PathAddRectWithInitialCornerFour()
    {
        fileName_ = "PathAddRectWithInitialCornerFour";
    }
    ~PathAddRectWithInitialCornerFour() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3305
class PathAddRectWithInitialCornerHalfCanvasOutSide : public TestBase {
public:
    PathAddRectWithInitialCornerHalfCanvasOutSide()
    {
        fileName_ = "PathAddRectWithInitialCornerHalfCanvasOutSide";
    }
    ~PathAddRectWithInitialCornerHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3306
class PathAddRectWithInitialCornerCanvasOutSide : public TestBase {
public:
    PathAddRectWithInitialCornerCanvasOutSide()
    {
        fileName_ = "PathAddRectWithInitialCornerCanvasOutSide";
    }
    ~PathAddRectWithInitialCornerCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3401
class PathRCubicToHalfCanvasOutSide : public TestBase {
public:
    PathRCubicToHalfCanvasOutSide()
    {
        fileName_ = "PathRCubicToHalfCanvasOutSide";
    }
    ~PathRCubicToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3402
class PathRCubicToCanvasOutSide : public TestBase {
public:
    PathRCubicToCanvasOutSide()
    {
        fileName_ = "PathRCubicToCanvasOutSide";
    }
    ~PathRCubicToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3501
class PathRConicToTestArgsOne : public TestBase {
public:
    PathRConicToTestArgsOne()
    {
        fileName_ = "PathRConicToTestArgsOne";
    }
    ~PathRConicToTestArgsOne() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3502
class PathRConicToTestArgsTwo : public TestBase {
public:
    PathRConicToTestArgsTwo()
    {
        fileName_ = "PathRConicToTestArgsTwo";
    }
    ~PathRConicToTestArgsTwo() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3503
class PathRConicToHalfCanvasOutSide : public TestBase {
public:
    PathRConicToHalfCanvasOutSide()
    {
        fileName_ = "PathRConicToHalfCanvasOutSide";
    }
    ~PathRConicToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3504
class PathRConicToCanvasOutSide : public TestBase {
public:
    PathRConicToCanvasOutSide()
    {
        fileName_ = "PathRConicToCanvasOutSide";
    }
    ~PathRConicToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3601
class PathRQuadToHalfCanvasOutSide : public TestBase {
public:
    PathRQuadToHalfCanvasOutSide()
    {
        fileName_ = "PathRQuadToHalfCanvasOutSide";
    }
    ~PathRQuadToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3602
class PathRQuadToCanvasOutSide : public TestBase {
public:
    PathRQuadToCanvasOutSide()
    {
        fileName_ = "PathRQuadToCanvasOutSide";
    }
    ~PathRQuadToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3701
class PathRLineToHalfCanvasOutSide : public TestBase {
public:
    PathRLineToHalfCanvasOutSide()
    {
        fileName_ = "PathRLineToHalfCanvasOutSide";
    }
    ~PathRLineToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3702
class PathRLineToCanvasOutSide : public TestBase {
public:
    PathRLineToCanvasOutSide()
    {
        fileName_ = "PathRLineToCanvasOutSide";
    }
    ~PathRLineToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3801
class PathRMoveToHalfCanvasOutSide : public TestBase {
public:
    PathRMoveToHalfCanvasOutSide()
    {
        fileName_ = "PathRMoveToHalfCanvasOutSide";
    }
    ~PathRMoveToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3802
class PathRMoveToCanvasOutSide : public TestBase {
public:
    PathRMoveToCanvasOutSide()
    {
        fileName_ = "PathRMoveToCanvasOutSide";
    }
    ~PathRMoveToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3901
class PathConicToTestArgsOne : public TestBase {
public:
    PathConicToTestArgsOne()
    {
        fileName_ = "PathConicToTestArgsOne";
    }
    ~PathConicToTestArgsOne() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3902
class PathConicToTestArgsTwo : public TestBase {
public:
    PathConicToTestArgsTwo()
    {
        fileName_ = "PathConicToTestArgsTwo";
    }
    ~PathConicToTestArgsTwo() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3903
class PathConicToHalfCanvasOutSide : public TestBase {
public:
    PathConicToHalfCanvasOutSide()
    {
        fileName_ = "PathConicToHalfCanvasOutSide";
    }
    ~PathConicToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3904
class PathConicToCanvasOutSide : public TestBase {
public:
    PathConicToCanvasOutSide()
    {
        fileName_ = "PathConicToCanvasOutSide";
    }
    ~PathConicToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4001
class PathArcToTestArgs : public TestBase {
public:
    PathArcToTestArgs()
    {
        fileName_ = "PathArcToTestArgs";
    }
    ~PathArcToTestArgs() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4002
class PathArcToHalfCanvasOutSide : public TestBase {
public:
    PathArcToHalfCanvasOutSide()
    {
        fileName_ = "PathArcToHalfCanvasOutSide";
    }
    ~PathArcToHalfCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

// SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4003
class PathArcToCanvasOutSide : public TestBase {
public:
    PathArcToCanvasOutSide()
    {
        fileName_ = "PathArcToCanvasOutSide";
    }
    ~PathArcToCanvasOutSide() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
#endif