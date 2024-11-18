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

#ifndef SIMPLE_PERFORMANCE_RECT_TEST_H
#define SIMPLE_PERFORMANCE_RECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformanceRectIsEmpty : public TestBase {
public:
    explicit SimplePerformanceRectIsEmpty(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectIsEmpty";
    };
    ~SimplePerformanceRectIsEmpty() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectRound : public TestBase {
public:
    explicit SimplePerformanceRectRound(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectRound";
    };
    ~SimplePerformanceRectRound() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectRoundOut : public TestBase {
public:
    explicit SimplePerformanceRectRoundOut(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectRoundOut";
    };
    ~SimplePerformanceRectRoundOut() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectOffSet : public TestBase {
public:
    explicit SimplePerformanceRectOffSet(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectOffSet";
    };
    ~SimplePerformanceRectOffSet() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectSort : public TestBase {
public:
    explicit SimplePerformanceRectSort(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectSort";
    };
    ~SimplePerformanceRectSort() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectEquals : public TestBase {
public:
    explicit SimplePerformanceRectEquals(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectEquals";
    };
    ~SimplePerformanceRectEquals() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // SIMPLE_PERFORMANCE_RECT_TEST_H