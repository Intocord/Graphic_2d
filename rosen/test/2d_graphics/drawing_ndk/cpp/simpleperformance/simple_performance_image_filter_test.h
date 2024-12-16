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

#ifndef SIMPLE_PERFORMANCE_IMAGE_FILTER_TEST_H
#define SIMPLE_PERFORMANCE_IMAGE_FILTER_TEST_H
#include "test_base.h"


class SimplePerformanceImageFilterCreateComposeImageFilter : public TestBase {
public:
    explicit SimplePerformanceImageFilterCreateComposeImageFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageFilterCreateComposeImageFilter";
    };
    ~SimplePerformanceImageFilterCreateComposeImageFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageFilterCreateOffsetImageFilter : public TestBase {
public:
    explicit SimplePerformanceImageFilterCreateOffsetImageFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageFilterCreateOffsetImageFilter";
    };
    ~SimplePerformanceImageFilterCreateOffsetImageFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageFilterCreateShaderImageFilter : public TestBase {
public:
    explicit SimplePerformanceImageFilterCreateShaderImageFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageFilterCreateShaderImageFilter";
    };
    ~SimplePerformanceImageFilterCreateShaderImageFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageFilterCreateFromBitmap : public TestBase {
public:
    explicit SimplePerformanceImageFilterCreateFromBitmap(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageFilterCreateFromBitmap";
    };
    ~SimplePerformanceImageFilterCreateFromBitmap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageFilterCreateFromBitmapWithRect : public TestBase {
public:
    explicit SimplePerformanceImageFilterCreateFromBitmapWithRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageFilterCreateFromBitmapWithRect";
    };
    ~SimplePerformanceImageFilterCreateFromBitmapWithRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceImageFilterCreateFromBlend : public TestBase {
public:
    explicit SimplePerformanceImageFilterCreateFromBlend(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceImageFilterCreateFromBlend";
    };
    ~SimplePerformanceImageFilterCreateFromBlend() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // SIMPLE_PERFORMANCE_IMAGE_FILTER_TEST_H