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

#ifndef SIMPLE_PERFORMANCE_FILTER_TEST_H
#define SIMPLE_PERFORMANCE_FILTER_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformanceFilterCreate : public TestBase {
public:
    explicit SimplePerformanceFilterCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFilterCreate";
    }
    ~SimplePerformanceFilterCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFilterSetMaskFilter : public TestBase {
public:
    explicit SimplePerformanceFilterSetMaskFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFilterSetMaskFilter";
    }
    ~SimplePerformanceFilterSetMaskFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFilterSetImageFilter : public TestBase {
public:
    explicit SimplePerformanceFilterSetImageFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFilterSetImageFilter";
    }
    ~SimplePerformanceFilterSetImageFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFilterSetColorFilter : public TestBase {
public:
    explicit SimplePerformanceFilterSetColorFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFilterSetColorFilter";
    }
    ~SimplePerformanceFilterSetColorFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFilterGetColorFilter : public TestBase {
public:
    explicit SimplePerformanceFilterGetColorFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFilterGetColorFilter";
    };
    ~SimplePerformanceFilterGetColorFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // SIMPLE_PERFORMANCE_FILTER_TEST_H