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

#ifndef SIMPLE_PERFORMANCE_IMAGE_TEST_H
#define SIMPLE_PERFORMANCE_IMAGE_TEST_H
#include "test_base.h"

class SimplePerformanceImageCreate : public TestBase {
public:
    explicit SimplePerformanceImageCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageCreate";
    };
    ~SimplePerformanceImageCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageBuildFromBitmap : public TestBase {
public:
    explicit SimplePerformanceImageBuildFromBitmap(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageBuildFromBitmap";
    };
    ~SimplePerformanceImageBuildFromBitmap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageGetWidth : public TestBase {
public:
    explicit SimplePerformanceImageGetWidth(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageGetWidth";
    };
    ~SimplePerformanceImageGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageGetHeight : public TestBase {
public:
    explicit SimplePerformanceImageGetHeight(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageGetHeight";
    };
    ~SimplePerformanceImageGetHeight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageGetImageInfo : public TestBase {
public:
    explicit SimplePerformanceImageGetImageInfo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageGetImageInfo";
    };
    ~SimplePerformanceImageGetImageInfo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_IMAGE_TEST_H