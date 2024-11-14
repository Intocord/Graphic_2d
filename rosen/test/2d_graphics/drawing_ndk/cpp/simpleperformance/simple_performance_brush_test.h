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

#ifndef SIMPLE_PERFORMANCE_BRUSH_TEST_H
#define SIMPLE_PERFORMANCE_BRUSH_TEST_H
#include "test_base.h"

class SimplePerformanceBrushReset : public TestBase {
public:
    explicit SimplePerformanceBrushReset(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushReset";
    };
    ~SimplePerformanceBrushReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushCopy : public TestBase {
public:
    explicit SimplePerformanceBrushCopy(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushCopy";
    };
    ~SimplePerformanceBrushCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushCreate : public TestBase {
public:
    explicit SimplePerformanceBrushCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushCreate";
    };
    ~SimplePerformanceBrushCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushGetAlpha : public TestBase {
public:
    explicit SimplePerformanceBrushGetAlpha(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushGetAlpha";
    };
    ~SimplePerformanceBrushGetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetAlpha : public TestBase {
public:
    explicit SimplePerformanceBrushSetAlpha(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetAlpha";
    };
    ~SimplePerformanceBrushSetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetBlendMode : public TestBase {
public:
    explicit SimplePerformanceBrushSetBlendMode(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetBlendMode";
    };
    ~SimplePerformanceBrushSetBlendMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushIsAntiAlias : public TestBase {
public:
    explicit SimplePerformanceBrushIsAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushIsAntiAlias";
    };
    ~SimplePerformanceBrushIsAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetAntiAlias : public TestBase {
public:
    explicit SimplePerformanceBrushSetAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetAntiAlias";
    };
    ~SimplePerformanceBrushSetAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushGetColor : public TestBase {
public:
    explicit SimplePerformanceBrushGetColor(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushGetColor";
    };
    ~SimplePerformanceBrushGetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetColor : public TestBase {
public:
    explicit SimplePerformanceBrushSetColor(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetColor";
    };
    ~SimplePerformanceBrushSetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetFilter : public TestBase {
public:
    explicit SimplePerformanceBrushSetFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetFilter";
    };
    ~SimplePerformanceBrushSetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetShaderEffect : public TestBase {
public:
    explicit SimplePerformanceBrushSetShaderEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetShaderEffect";
    };
    ~SimplePerformanceBrushSetShaderEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushSetShadowLayer : public TestBase {
public:
    explicit SimplePerformanceBrushSetShadowLayer(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushSetShadowLayer";
    };
    ~SimplePerformanceBrushSetShadowLayer() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBrushGetFilter : public TestBase {
public:
    explicit SimplePerformanceBrushGetFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBrushGetFilter";
    };
    ~SimplePerformanceBrushGetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_BRUSH_TEST_H