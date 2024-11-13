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

#ifndef SIMPLE_PERFORMANCE_POINT_TEST_H
#define SIMPLE_PERFORMANCE_POINT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_point.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformancePointCreate : public TestBase {
public:
    explicit SimplePerformancePointCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePointCreate";
    };
    ~SimplePerformancePointCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePointGetX : public TestBase {
public:
    explicit SimplePerformancePointGetX(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePointGetX";
    };
    ~SimplePerformancePointGetX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePointGetY : public TestBase {
public:
    explicit SimplePerformancePointGetY(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePointGetY";
    };
    ~SimplePerformancePointGetY() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePointSet : public TestBase {
public:
    explicit SimplePerformancePointSet(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePointSet";
    };
    ~SimplePerformancePointSet() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // SIMPLE_PERFORMANCE_POINT_TEST_H