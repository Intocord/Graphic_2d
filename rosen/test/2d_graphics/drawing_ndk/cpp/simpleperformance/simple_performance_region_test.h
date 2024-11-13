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

#ifndef SIMPLE_PERFORMANCE_REGION_TEST_H
#define SIMPLE_PERFORMANCE_REGION_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"
class SimplePerformanceRegionCreate : public TestBase {
public:
    explicit SimplePerformanceRegionCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionCreate";
    };
    ~SimplePerformanceRegionCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionSetRect : public TestBase {
public:
    explicit SimplePerformanceRegionSetRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionSetRect";
    };
    ~SimplePerformanceRegionSetRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionContains : public TestBase {
public:
    explicit SimplePerformanceRegionContains(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionContains";
    };
    ~SimplePerformanceRegionContains() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionOp : public TestBase {
public:
    explicit SimplePerformanceRegionOp(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionOp";
    };
    ~SimplePerformanceRegionOp() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionSetPath : public TestBase {
public:
    explicit SimplePerformanceRegionSetPath(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionSetPath";
    };
    ~SimplePerformanceRegionSetPath() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_REGION_TEST_H