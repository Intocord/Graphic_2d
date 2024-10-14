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

#ifndef INTERFACE_FONT_MGR_TEST_H
#define INTERFACE_FONT_MGR_TEST_H
#include "test_base.h"

class FontMgrGetFamilyCount : public TestBase {
public:
    explicit FontMgrGetFamilyCount(int type) : TestBase(type)
    {
        fileName_ = "FontMgrGetFamilyCount";
    };
    ~FontMgrGetFamilyCount() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMgrMatchFamilyStyle : public TestBase {
public:
    explicit FontMgrMatchFamilyStyle(int type) : TestBase(type)
    {
        fileName_ = "FontMgrMatchFamilyStyle";
    };
    ~FontMgrMatchFamilyStyle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMgrMatchFamilyStyleCharacter : public TestBase {
public:
    explicit FontMgrMatchFamilyStyleCharacter(int type) : TestBase(type)
    {
        fileName_ = "FontMgrMatchFamilyStyleCharacter";
    };
    ~FontMgrMatchFamilyStyleCharacter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMgrMatchFamily : public TestBase {
public:
    explicit FontMgrMatchFamily(int type) : TestBase(type)
    {
        fileName_ = "FontMgrMatchFamily";
    };
    ~FontMgrMatchFamily() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMgrGetFamilyName : public TestBase {
public:
    explicit FontMgrGetFamilyName(int type) : TestBase(type)
    {
        fileName_ = "FontMgrGetFamilyName";
    };
    ~FontMgrGetFamilyName() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMgrCreateFontStyleSet : public TestBase {
public:
    explicit FontMgrCreateFontStyleSet(int type) : TestBase(type)
    {
        fileName_ = "FontMgrCreateFontStyleSet";
    };
    ~FontMgrCreateFontStyleSet() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMgrCreate : public TestBase {
public:
    explicit FontMgrCreate(int type) : TestBase(type)
    {
        fileName_ = "FontMgrCreate";
    };
    ~FontMgrCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontStyleSetCreateTypeface : public TestBase {
public:
    explicit FontStyleSetCreateTypeface(int type) : TestBase(type)
    {
        fileName_ = "FontStyleSetCreateTypeface";
    };
    ~FontStyleSetCreateTypeface() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontStyleSetGetStyle : public TestBase {
public:
    explicit FontStyleSetGetStyle(int type) : TestBase(type)
    {
        fileName_ = "FontStyleSetGetStyle";
    };
    ~FontStyleSetGetStyle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontStyleSetFreeStyleName : public TestBase {
public:
    explicit FontStyleSetFreeStyleName(int type) : TestBase(type)
    {
        fileName_ = "FontStyleSetFreeStyleName";
    };
    ~FontStyleSetFreeStyleName() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontStyleSetMatchStyle : public TestBase {
public:
    explicit FontStyleSetMatchStyle(int type) : TestBase(type)
    {
        fileName_ = "FontStyleSetMatchStyle";
    };
    ~FontStyleSetMatchStyle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontStyleSetCount : public TestBase {
public:
    explicit FontStyleSetCount(int type) : TestBase(type)
    {
        fileName_ = "FontStyleSetCount";
    };
    ~FontStyleSetCount() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_FONT_MGR_TEST_H