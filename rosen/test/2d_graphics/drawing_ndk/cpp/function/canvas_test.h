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

#ifndef FUNCTION_CANVAS_TEST_H
#define FUNCTION_CANVAS_TEST_H
#include <bits/alltypes.h>
#include <multimedia/player_framework/native_avscreen_capture_base.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FunctionCanvasIsOpaque : public TestBase {
public:
    explicit FunctionCanvasIsOpaque(int type) : TestBase(type)
    {
        fileName_ = "FunctionCanvasIsOpaque";
    };

    ~FunctionCanvasIsOpaque() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionCanvasQuickRejectByPath : public TestBase {
public:
    explicit FunctionCanvasQuickRejectByPath(int type) : TestBase(type)
    {
        fileName_ = "FunctionCanvasQuickRejectByPath";
    };

    ~FunctionCanvasQuickRejectByPath() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionCanvasQuickRejectByRect : public TestBase {
public:
    explicit FunctionCanvasQuickRejectByRect(int type) : TestBase(type)
    {
        fileName_ = "FunctionCanvasQuickRejectByRect";
    };

    ~FunctionCanvasQuickRejectByRect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionCanvasDrawArcWithCenter : public TestBase {
public:
    explicit FunctionCanvasDrawArcWithCenter(int type) : TestBase(type)
    {
        fileName_ = "FunctionCanvasDrawArcWithCenter";
    };
    ~FunctionCanvasDrawArcWithCenter() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionCanvasDrawNestedRoundRect : public TestBase {
public:
    explicit FunctionCanvasDrawNestedRoundRect(int type) : TestBase(type)
    {
        fileName_ = "FunctionCanvasDrawNestedRoundRect";
    };
    ~FunctionCanvasDrawNestedRoundRect() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
#endif // FUNCTION_CANVAS_TEST_H
