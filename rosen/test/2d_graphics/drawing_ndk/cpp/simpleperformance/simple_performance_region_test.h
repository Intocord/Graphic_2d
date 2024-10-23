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


class SimplePerformanceRegionQuickReject : public TestBase {
public:
    explicit SimplePerformanceRegionQuickReject(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionQuickReject";
    };
    ~SimplePerformanceRegionQuickReject() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionIsComplex : public TestBase {
public:
    explicit SimplePerformanceRegionIsComplex(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionIsComplex";
    };
    ~SimplePerformanceRegionIsComplex() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionIsRect : public TestBase {
public:
    explicit SimplePerformanceRegionIsRect(int type) : TestBase(type)
    { 
        fileName_ = "SimplePerformanceRegionIsRect"; 
    };
    ~SimplePerformanceRegionIsRect() override{};
	
protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionIsEmpty : public TestBase {
public:
    explicit SimplePerformanceRegionIsEmpty(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionIsEmpty";
    };
    ~SimplePerformanceRegionIsEmpty() override{};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionSetRegion : public TestBase {
public:
    explicit SimplePerformanceRegionSetRegion(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionSetRegion";
    };
    ~SimplePerformanceRegionSetRegion() override{};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionIsEqual : public TestBase {
public:
    explicit SimplePerformanceRegionIsEqual(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionIsEqual";
    };
    ~SimplePerformanceRegionIsEqual() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionGetBounds : public TestBase {
public:
    explicit SimplePerformanceRegionGetBounds(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionGetBounds";
    };
    ~SimplePerformanceRegionGetBounds() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionOpWithRect : public TestBase {
public:
    explicit SimplePerformanceRegionOpWithRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionOpWithRect";
    };
    ~SimplePerformanceRegionOpWithRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionQuickContains : public TestBase {
public:
    explicit SimplePerformanceRegionQuickContains(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionQuickContains";
    };
    ~SimplePerformanceRegionQuickContains() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionQuickRejectWithRegion : public TestBase {
public:
    explicit SimplePerformanceRegionQuickRejectWithRegion(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionQuickRejectWithRegion";
    };
    ~SimplePerformanceRegionQuickRejectWithRegion() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceRegionTranslate : public TestBase {
public:
    explicit SimplePerformanceRegionTranslate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceRegionTranslate";
    };
    ~SimplePerformanceRegionTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_REGION_TEST_H
