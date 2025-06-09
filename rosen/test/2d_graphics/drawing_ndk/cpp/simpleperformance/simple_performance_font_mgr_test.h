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

#ifndef SIMPLE_PERFORMANCE_FONT_MGR_TEST_H
#define SIMPLE_PERFORMANCE_FONT_MGR_TEST_H
#include "test_base.h"

class SimplePerformanceFontMgrGetFamilyCount : public TestBase {
public:
    explicit SimplePerformanceFontMgrGetFamilyCount(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrGetFamilyCount";
    };
    ~SimplePerformanceFontMgrGetFamilyCount() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMgrMatchFamilyStyle : public TestBase {
public:
    explicit SimplePerformanceFontMgrMatchFamilyStyle(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrMatchFamilyStyle";
    };
    ~SimplePerformanceFontMgrMatchFamilyStyle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMgrMatchFamilyStyleCharacter : public TestBase {
public:
    explicit SimplePerformanceFontMgrMatchFamilyStyleCharacter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrMatchFamilyStyleCharacter";
    };
    ~SimplePerformanceFontMgrMatchFamilyStyleCharacter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMgrMatchFamily : public TestBase {
public:
    explicit SimplePerformanceFontMgrMatchFamily(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrMatchFamily";
    };
    ~SimplePerformanceFontMgrMatchFamily() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMgrGetFamilyName : public TestBase {
public:
    explicit SimplePerformanceFontMgrGetFamilyName(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrGetFamilyName";
    };
    ~SimplePerformanceFontMgrGetFamilyName() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMgrCreateFontStyleSet : public TestBase {
public:
    explicit SimplePerformanceFontMgrCreateFontStyleSet(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrCreateFontStyleSet";
    };
    ~SimplePerformanceFontMgrCreateFontStyleSet() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMgrCreate : public TestBase {
public:
    explicit SimplePerformanceFontMgrCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMgrCreate";
    };
    ~SimplePerformanceFontMgrCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontStyleSetCreateTypeface : public TestBase {
public:
    explicit SimplePerformanceFontStyleSetCreateTypeface(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontStyleSetCreateTypeface";
    };
    ~SimplePerformanceFontStyleSetCreateTypeface() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontStyleSetGetStyle : public TestBase {
public:
    explicit SimplePerformanceFontStyleSetGetStyle(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontStyleSetGetStyle";
    };
    ~SimplePerformanceFontStyleSetGetStyle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontStyleSetFreeStyleName : public TestBase {
public:
    explicit SimplePerformanceFontStyleSetFreeStyleName(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontStyleSetFreeStyleName";
    };
    ~SimplePerformanceFontStyleSetFreeStyleName() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontStyleSetMatchStyle : public TestBase {
public:
    explicit SimplePerformanceFontStyleSetMatchStyle(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontStyleSetMatchStyle";
    };
    ~SimplePerformanceFontStyleSetMatchStyle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontStyleSetCount : public TestBase {
public:
    explicit SimplePerformanceFontStyleSetCount(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontStyleSetCount";
    };
    ~SimplePerformanceFontStyleSetCount() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_FONT_MGR_TEST_H