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

#ifndef FUNCTION_RECT_TEST_H
#define FUNCTION_RECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FunctionRectIsEmpty : public TestBase {
public:
    explicit FunctionRectIsEmpty(int type) : TestBase(type)
    {
        fileName_ = "FunctionRectIsEmpty";
    };
    ~FunctionRectIsEmpty() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectRound : public TestBase {
public:
    explicit FunctionRectRound(int type) : TestBase(type)
    {
        fileName_ = "FunctionRectRound";
    };
    ~FunctionRectRound() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectRoundOut : public TestBase {
public:
    explicit FunctionRectRoundOut(int type) : TestBase(type)
    {
        fileName_ = "FunctionRectRoundOut";
    };
    ~FunctionRectRoundOut() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectOffSet : public TestBase {
public:
    explicit FunctionRectOffSet(int type) : TestBase(type)
    {
        fileName_ = "FunctionRectOffSet";
    };
    ~FunctionRectOffSet() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectSort : public TestBase {
public:
    explicit FunctionRectSort(int type) : TestBase(type)
    {
        fileName_ = "FunctionRectSort";
    };
    ~FunctionRectSort() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectEquals : public TestBase {
public:
    explicit FunctionRectEquals(int type) : TestBase(type)
    {
        fileName_ = "FunctionRectEquals";
    };
    ~FunctionRectEquals() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_RECT_TEST_H