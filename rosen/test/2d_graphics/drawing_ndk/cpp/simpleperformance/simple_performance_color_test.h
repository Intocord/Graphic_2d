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

#ifndef SIMPLE_PERFORMANCE_COLOR_TEST_H
#define SIMPLE_PERFORMANCE_COLOR_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformanceColorFilterCreateBlendMode : public TestBase {
public:
    explicit SimplePerformanceColorFilterCreateBlendMode(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorFilterCreateBlendMode";
    };
    ~SimplePerformanceColorFilterCreateBlendMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorFilterCreateCompose : public TestBase {
public:
    explicit SimplePerformanceColorFilterCreateCompose(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorFilterCreateCompose";
    };
    ~SimplePerformanceColorFilterCreateCompose() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorFilterCreateMatrix : public TestBase {
public:
    explicit SimplePerformanceColorFilterCreateMatrix(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorFilterCreateMatrix";
    };
    ~SimplePerformanceColorFilterCreateMatrix() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorFilterCreateLinearToSrgbGamma : public TestBase {
public:
    explicit SimplePerformanceColorFilterCreateLinearToSrgbGamma(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorFilterCreateLinearToSrgbGamma";
    };
    ~SimplePerformanceColorFilterCreateLinearToSrgbGamma() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorFilterCreateSrgbGammaToLinear : public TestBase {
public:
    explicit SimplePerformanceColorFilterCreateSrgbGammaToLinear(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorFilterCreateSrgbGammaToLinear";
    };
    ~SimplePerformanceColorFilterCreateSrgbGammaToLinear() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorFilterCreateLuma : public TestBase {
public:
    explicit SimplePerformanceColorFilterCreateLuma(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorFilterCreateLuma";
    };
    ~SimplePerformanceColorFilterCreateLuma() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorSpaceCreateSrgb : public TestBase {
public:
    explicit SimplePerformanceColorSpaceCreateSrgb(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorSpaceCreateSrgb";
    };
    ~SimplePerformanceColorSpaceCreateSrgb() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorSpaceCreateSrgbLinear : public TestBase {
public:
    explicit SimplePerformanceColorSpaceCreateSrgbLinear(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorSpaceCreateSrgbLinear";
    };
    ~SimplePerformanceColorSpaceCreateSrgbLinear() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceColorSetArgb : public TestBase {
public:
    explicit SimplePerformanceColorSetArgb(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceColorSetArgb";
    };
    ~SimplePerformanceColorSetArgb() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_COLOR_TEST_H