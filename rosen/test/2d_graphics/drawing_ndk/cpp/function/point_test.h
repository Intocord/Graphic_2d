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

#ifndef FUNCTION_POINT_TEST_H
#define FUNCTION_POINT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_point.h>

#include "test_base.h"

class FunctionPointEquals : public TestBase {
public:
    explicit FunctionPointEquals(int type) : TestBase(type)
    {
        fileName_ = "FunctionPointEquals";
    };
    ~FunctionPointEquals() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionPointOffset : public TestBase {
public:
    explicit FunctionPointOffset(int type) : TestBase(type)
    {
        fileName_ = "FunctionPointOffset";
    };
    ~FunctionPointOffset() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionPointLength : public TestBase {
public:
    explicit FunctionPointLength(int type) : TestBase(type)
    {
        fileName_ = "FunctionPointLength";
    };
    ~FunctionPointLength() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionPointNegate : public TestBase {
public:
    explicit FunctionPointNegate(int type) : TestBase(type)
    {
        fileName_ = "FunctionPointNegate";
    };
    ~FunctionPointNegate() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_POINT_TEST_H