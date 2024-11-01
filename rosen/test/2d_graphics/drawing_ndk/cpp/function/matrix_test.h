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

#ifndef FUNCTION_MATRIX_TEST_H
#define FUNCTION_MATRIX_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FunctionMatrixSetSinCos : public TestBase {
public:
    explicit FunctionMatrixSetSinCos(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixSetSinCos";
    }
    ~FunctionMatrixSetSinCos() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionMatrixSetSkew : public TestBase {
public:
    explicit FunctionMatrixSetSkew(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixSetSkew";
    }
    ~FunctionMatrixSetSkew() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionMatrixRectStaysRect : public TestBase {
public:
    explicit FunctionMatrixRectStaysRect(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixRectStaysRect";
    }
    ~FunctionMatrixRectStaysRect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionMatrixIsAffine : public TestBase {
public:
    explicit FunctionMatrixIsAffine(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixIsAffine";
    }
    ~FunctionMatrixIsAffine() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionMatrixPreSkew : public TestBase {
public:
    explicit FunctionMatrixPreSkew(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixPreSkew";
    }
    ~FunctionMatrixPreSkew() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionMatrixPostSkew : public TestBase {
public:
    explicit FunctionMatrixPostSkew(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixPostSkew";
    }
    ~FunctionMatrixPostSkew() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionMatrixMapRadius : public TestBase {
public:
    explicit FunctionMatrixMapRadius(int type) : TestBase(type)
    {
        fileName_ = "FunctionMatrixMapRadius";
    }
    ~FunctionMatrixMapRadius() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_MATRIX_TEST_H