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

class SimplePerformanceRectCreate : public TestBase {
public:
    explicit SimplePerformanceRectCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectCreate";
    };
    ~SimplePerformanceRectCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectIntersect : public TestBase {
public:
    explicit SimplePerformanceRectIntersect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectIntersect";
    };
    ~SimplePerformanceRectIntersect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectJoin : public TestBase {
public:
    explicit SimplePerformanceRectJoin(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectJoin";
    };
    ~SimplePerformanceRectJoin() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectSetLeft : public TestBase {
public:
    explicit SimplePerformanceRectSetLeft(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectSetLeft";
    };
    ~SimplePerformanceRectSetLeft() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectSetTop : public TestBase {
public:
    explicit SimplePerformanceRectSetTop(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectSetTop";
    };
    ~SimplePerformanceRectSetTop() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectSetRight : public TestBase {
public:
    explicit SimplePerformanceRectSetRight(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectSetRight";
    };
    ~SimplePerformanceRectSetRight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectSetBottom : public TestBase {
public:
    explicit SimplePerformanceRectSetBottom(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectSetBottom";
    };
    ~SimplePerformanceRectSetBottom() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectGetLeft : public TestBase {
public:
    explicit SimplePerformanceRectGetLeft(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectGetLeft";
    };
    ~SimplePerformanceRectGetLeft() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectGetTop : public TestBase {
public:
    explicit SimplePerformanceRectGetTop(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectGetTop";
    };
    ~SimplePerformanceRectGetTop() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectGetRight : public TestBase {
public:
    explicit SimplePerformanceRectGetRight(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectGetRight";
    };
    ~SimplePerformanceRectGetRight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectGetBottom : public TestBase {
public:
    explicit SimplePerformanceRectGetBottom(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectGetBottom";
    };
    ~SimplePerformanceRectGetBottom() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectGetHeight : public TestBase {
public:
    explicit SimplePerformanceRectGetHeight(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectGetHeight";
    };
    ~SimplePerformanceRectGetHeight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectGetWidth : public TestBase {
public:
    explicit SimplePerformanceRectGetWidth(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectGetWidth";
    };
    ~SimplePerformanceRectGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRectCopy : public TestBase {
public:
    explicit SimplePerformanceRectCopy(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRectCopy";
    };
    ~SimplePerformanceRectCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_RECT_TEST_H