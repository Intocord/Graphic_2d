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

#ifndef FUNCTION_REGION_TEST_H
#define FUNCTION_REGION_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FunctionRegionQuickReject : public TestBase {
public:
    explicit FunctionRegionQuickReject(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionQuickReject";
    };
    ~FunctionRegionQuickReject() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionIsComplex : public TestBase {
public:
    explicit FunctionRegionIsComplex(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionIsComplex";
    };
    ~FunctionRegionIsComplex() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionIsRect : public TestBase {
public:
    explicit FunctionRegionIsRect(int type) : TestBase(type)
    { 
        fileName_ = "FunctionRegionIsRect"; 
    };
    ~FunctionRegionIsRect() override{};
	
protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;

class FunctionRegionIsEmpty : public TestBase {
public:
    explicit FunctionRegionIsEmpty(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionIsEmpty";
    };
    ~FunctionRegionIsEmpty() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionSetRegion : public TestBase {
public:
    explicit FunctionRegionSetRegion(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionSetRegion";
    };
    ~FunctionRegionSetRegion() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
class FunctionRegionIsEqual : public TestBase {
public:
    explicit FunctionRegionIsEqual(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionIsEqual";
    };
    ~FunctionRegionIsEqual() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionGetBounds : public TestBase {
public:
    explicit FunctionRegionGetBounds(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionGetBounds";
    };
    ~FunctionRegionGetBounds() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionOpWithRect : public TestBase {
public:
    explicit FunctionRegionOpWithRect(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionOpWithRect";
    };
    ~FunctionRegionOpWithRect() override {};

protected:
    void FunctionOnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionQuickContains : public TestBase {
public:
    explicit FunctionRegionQuickContains(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionQuickContains";
    };
    ~FunctionRegionQuickContains() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionQuickRejectWithRegion : public TestBase {
public:
    explicit FunctionRegionQuickRejectWithRegion(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionQuickRejectWithRegion";
    };
    ~FunctionRegionQuickRejectWithRegion() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionTranslate : public TestBase {
public:
    explicit FunctionRegionTranslate(int type) : TestBase(type)
    {
        fileName_ = "FunctionRegionTranslate";
    };
    ~FunctionRegionTranslate() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_REGION_TEST_H