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

#ifndef SIMPLE_PERFORMANCE_PEN_TEST_H
#define SIMPLE_PERFORMANCE_PEN_TEST_H
#include <bits/alltypes.h>
#include <multimedia/player_framework/native_avscreen_capture_base.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_sampling_options.h>

#include "napi/native_api.h"
#include "test_base.h"
#include "test_common.h"

class SimplePerformancePenCreate : public TestBase {
public:
    explicit SimplePerformancePenCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenCreate";
    };
    ~SimplePerformancePenCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenCopy : public TestBase {
public:
    explicit SimplePerformancePenCopy(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenCopy";
    };
    ~SimplePerformancePenCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetAlpha : public TestBase {
public:
    explicit SimplePerformancePenGetAlpha(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetAlpha";
    };
    ~SimplePerformancePenGetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetAlpha : public TestBase {
public:
    explicit SimplePerformancePenSetAlpha(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetAlpha";
    };
    ~SimplePerformancePenSetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetBlendMode : public TestBase {
public:
    explicit SimplePerformancePenSetBlendMode(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetBlendMode";
    };
    ~SimplePerformancePenSetBlendMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenIsAntiAlias : public TestBase {
public:
    explicit SimplePerformancePenIsAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenIsAntiAlias";
    };
    ~SimplePerformancePenIsAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetAntiAlias : public TestBase {
public:
    explicit SimplePerformancePenSetAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetAntiAlias";
    };
    ~SimplePerformancePenSetAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetColor : public TestBase {
public:
    explicit SimplePerformancePenGetColor(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetColor";
    };
    ~SimplePerformancePenGetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetColor : public TestBase {
public:
    explicit SimplePerformancePenSetColor(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetColor";
    };
    ~SimplePerformancePenSetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetWidth : public TestBase {
public:
    explicit SimplePerformancePenGetWidth(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetWidth";
    };
    ~SimplePerformancePenGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetWidth : public TestBase {
public:
    explicit SimplePerformancePenSetWidth(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetWidth";
    };
    ~SimplePerformancePenSetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetMiterLimit : public TestBase {
public:
    explicit SimplePerformancePenGetMiterLimit(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetMiterLimit";
    };
    ~SimplePerformancePenGetMiterLimit() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetMiterLimit : public TestBase {
public:
    explicit SimplePerformancePenSetMiterLimit(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetMiterLimit";
    };
    ~SimplePerformancePenSetMiterLimit() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetCap : public TestBase {
public:
    explicit SimplePerformancePenGetCap(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetCap";
    };
    ~SimplePerformancePenGetCap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetCap : public TestBase {
public:
    explicit SimplePerformancePenSetCap(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetCap";
    };
    ~SimplePerformancePenSetCap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetJoin : public TestBase {
public:
    explicit SimplePerformancePenGetJoin(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetJoin";
    };
    ~SimplePerformancePenGetJoin() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetJoin : public TestBase {
public:
    explicit SimplePerformancePenSetJoin(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetJoin";
    };
    ~SimplePerformancePenSetJoin() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetFilter : public TestBase {
public:
    explicit SimplePerformancePenSetFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetFilter";
    };
    ~SimplePerformancePenSetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetFilter : public TestBase {
public:
    explicit SimplePerformancePenGetFilter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetFilter";
    };
    ~SimplePerformancePenGetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetShaderEffect : public TestBase {
public:
    explicit SimplePerformancePenSetShaderEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetShaderEffect";
    };
    ~SimplePerformancePenSetShaderEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetPathEffect : public TestBase {
public:
    explicit SimplePerformancePenSetPathEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetPathEffect";
    };
    ~SimplePerformancePenSetPathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenSetShadowLayer : public TestBase {
public:
    explicit SimplePerformancePenSetShadowLayer(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenSetShadowLayer";
    };
    ~SimplePerformancePenSetShadowLayer() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenGetFillPath : public TestBase {
public:
    explicit SimplePerformancePenGetFillPath(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenGetFillPath";
    };
    ~SimplePerformancePenGetFillPath() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePenReset : public TestBase {
public:
    explicit SimplePerformancePenReset(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePenReset";
    };
    ~SimplePerformancePenReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_PEN_TEST_H
