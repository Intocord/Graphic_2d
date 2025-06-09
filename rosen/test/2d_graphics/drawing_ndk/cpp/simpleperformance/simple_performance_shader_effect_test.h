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

#ifndef SIMPLE_PERFORMANCE_SHADER_EFFECT_TEST_H
#define SIMPLE_PERFORMANCE_SHADER_EFFECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformanceShaderEffectCreateLinearGradient : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateLinearGradient(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateLinearGradient";
    }
    ~SimplePerformanceShaderEffectCreateLinearGradient() override {};

protected:
    int rectWidth_ = 0;
    int rectHeight_ = 0;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateRadialGradient : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateRadialGradient(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateRadialGradient";
    }
    ~SimplePerformanceShaderEffectCreateRadialGradient() override {};

protected:
    int rectWidth_ = 0;
    int rectHeight_ = 0;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateImageShader : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateImageShader(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateImageShader";
    }
    ~SimplePerformanceShaderEffectCreateImageShader() override {};

protected:
    int rectWidth_ = 0;
    int rectHeight_ = 0;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateSweepGradient : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateSweepGradient(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateSweepGradient";
    }
    ~SimplePerformanceShaderEffectCreateSweepGradient() override {};

protected:
    int rectWidth_ = 0;
    int rectHeight_ = 0;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateLinearGradientWithLocalMatrix : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateLinearGradientWithLocalMatrix(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateLinearGradientWithLocalMatrix";
    };
    ~SimplePerformanceShaderEffectCreateLinearGradientWithLocalMatrix() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateRadialGradientWithLocalMatrix : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateRadialGradientWithLocalMatrix(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateRadialGradientWithLocalMatrix";
    };
    ~SimplePerformanceShaderEffectCreateRadialGradientWithLocalMatrix() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateColorShader : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateColorShader(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateColorShader";
    };
    ~SimplePerformanceShaderEffectCreateColorShader() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceShaderEffectCreateTwoPointConicalGradient : public TestBase {
public:
    explicit SimplePerformanceShaderEffectCreateTwoPointConicalGradient(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceShaderEffectCreateTwoPointConicalGradient";
    };
    ~SimplePerformanceShaderEffectCreateTwoPointConicalGradient() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // SIMPLE_PERFORMANCE_SHADER_EFFECT_TEST_H