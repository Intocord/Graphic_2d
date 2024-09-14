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

#ifndef INTERFACE_BRUSH_TEST_H
#define INTERFACE_BRUSH_TEST_H
#include "test_base.h"

class BrushReset : public TestBase {
public:
    explicit BrushReset(int type) : TestBase(type)
    {
        fileName_ = "BrushReset";
    };
    ~BrushReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushCopy : public TestBase {
public:
    explicit BrushCopy(int type) : TestBase(type)
    {
        fileName_ = "BrushCopy";
    };
    ~BrushCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushCreate : public TestBase {
public:
    explicit BrushCreate(int type) : TestBase(type)
    {
        fileName_ = "BrushCreate";
    };
    ~BrushCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushGetAlpha : public TestBase {
public:
    explicit BrushGetAlpha(int type) : TestBase(type)
    {
        fileName_ = "BrushGetAlpha";
    };
    ~BrushGetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetAlpha : public TestBase {
public:
    explicit BrushSetAlpha(int type) : TestBase(type)
    {
        fileName_ = "BrushSetAlpha";
    };
    ~BrushSetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetBlendMode : public TestBase {
public:
    explicit BrushSetBlendMode(int type) : TestBase(type)
    {
        fileName_ = "BrushSetBlendMode";
    };
    ~BrushSetBlendMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushIsAntiAlias : public TestBase {
public:
    explicit BrushIsAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "BrushIsAntiAlias";
    };
    ~BrushIsAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetAntiAlias : public TestBase {
public:
    explicit BrushSetAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "BrushSetAntiAlias";
    };
    ~BrushSetAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushGetColor : public TestBase {
public:
    explicit BrushGetColor(int type) : TestBase(type)
    {
        fileName_ = "BrushGetColor";
    };
    ~BrushGetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetColor : public TestBase {
public:
    explicit BrushSetColor(int type) : TestBase(type)
    {
        fileName_ = "BrushSetColor";
    };
    ~BrushSetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetFilter : public TestBase {
public:
    explicit BrushSetFilter(int type) : TestBase(type)
    {
        fileName_ = "BrushSetFilter";
    };
    ~BrushSetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetShaderEffect : public TestBase {
public:
    explicit BrushSetShaderEffect(int type) : TestBase(type)
    {
        fileName_ = "BrushSetShaderEffect";
    };
    ~BrushSetShaderEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushSetShadowLayer : public TestBase {
public:
    explicit BrushSetShadowLayer(int type) : TestBase(type)
    {
        fileName_ = "BrushSetShadowLayer";
    };
    ~BrushSetShadowLayer() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class BrushGetFilter : public TestBase {
public:
    explicit BrushGetFilter(int type) : TestBase(type)
    {
        fileName_ = "BrushGetFilter";
    };
    ~BrushGetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_BRUSH_TEST_H