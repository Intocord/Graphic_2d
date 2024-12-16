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

#ifndef SIMPLE_PERFORMANCE_MATRIX_TEST_H
#define SIMPLE_PERFORMANCE_MATRIX_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"


class SimplePerformanceMatrixSetSinCos : public TestBase {
public:
    explicit SimplePerformanceMatrixSetSinCos(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixSetSinCos";
    }
    ~SimplePerformanceMatrixSetSinCos() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixSetSkew : public TestBase {
public:
    explicit SimplePerformanceMatrixSetSkew(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixSetSkew";
    }
    ~SimplePerformanceMatrixSetSkew() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixRectStaysRect : public TestBase {
public:
    explicit SimplePerformanceMatrixRectStaysRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixRectStaysRect";
    }
    ~SimplePerformanceMatrixRectStaysRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixIsAffine : public TestBase {
public:
    explicit SimplePerformanceMatrixIsAffine(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixIsAffine";
    }
    ~SimplePerformanceMatrixIsAffine() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPreSkew : public TestBase {
public:
    explicit SimplePerformanceMatrixPreSkew(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPreSkew";
    }
    ~SimplePerformanceMatrixPreSkew() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPostSkew : public TestBase {
public:
    explicit SimplePerformanceMatrixPostSkew(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPostSkew";
    }
    ~SimplePerformanceMatrixPostSkew() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixMapRadius : public TestBase {
public:
    explicit SimplePerformanceMatrixMapRadius(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixMapRadius";
    }
    ~SimplePerformanceMatrixMapRadius() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_MATRIX_TEST_H
