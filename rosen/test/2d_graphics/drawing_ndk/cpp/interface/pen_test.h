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

#ifndef INTERFACE_PEN_TEST_H
#define INTERFACE_PEN_TEST_H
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

class PenCreate : public TestBase {
public:
    explicit PenCreate(int type) : TestBase(type)
    {
        fileName_ = "PenCreate";
    };
    ~PenCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenCopy : public TestBase {
public:
    explicit PenCopy(int type) : TestBase(type)
    {
        fileName_ = "PenCopy";
    };
    ~PenCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetAlpha : public TestBase {
public:
    explicit PenGetAlpha(int type) : TestBase(type)
    {
        fileName_ = "PenGetAlpha";
    };
    ~PenGetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetAlpha : public TestBase {
public:
    explicit PenSetAlpha(int type) : TestBase(type)
    {
        fileName_ = "PenSetAlpha";
    };
    ~PenSetAlpha() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetBlendMode : public TestBase {
public:
    explicit PenSetBlendMode(int type) : TestBase(type)
    {
        fileName_ = "PenSetBlendMode";
    };
    ~PenSetBlendMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenIsAntiAlias : public TestBase {
public:
    explicit PenIsAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "PenIsAntiAlias";
    };
    ~PenIsAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetAntiAlias : public TestBase {
public:
    explicit PenSetAntiAlias(int type) : TestBase(type)
    {
        fileName_ = "PenSetAntiAlias";
    };
    ~PenSetAntiAlias() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetColor : public TestBase {
public:
    explicit PenGetColor(int type) : TestBase(type)
    {
        fileName_ = "PenGetColor";
    };
    ~PenGetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetColor : public TestBase {
public:
    explicit PenSetColor(int type) : TestBase(type)
    {
        fileName_ = "PenSetColor";
    };
    ~PenSetColor() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetWidth : public TestBase {
public:
    explicit PenGetWidth(int type) : TestBase(type)
    {
        fileName_ = "PenGetWidth";
    };
    ~PenGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetWidth : public TestBase {
public:
    explicit PenSetWidth(int type) : TestBase(type)
    {
        fileName_ = "PenSetWidth";
    };
    ~PenSetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetMiterLimit : public TestBase {
public:
    explicit PenGetMiterLimit(int type) : TestBase(type)
    {
        fileName_ = "PenGetMiterLimit";
    };
    ~PenGetMiterLimit() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetMiterLimit : public TestBase {
public:
    explicit PenSetMiterLimit(int type) : TestBase(type)
    {
        fileName_ = "PenSetMiterLimit";
    };
    ~PenSetMiterLimit() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetCap : public TestBase {
public:
    explicit PenGetCap(int type) : TestBase(type)
    {
        fileName_ = "PenGetCap";
    };
    ~PenGetCap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetCap : public TestBase {
public:
    explicit PenSetCap(int type) : TestBase(type)
    {
        fileName_ = "PenSetCap";
    };
    ~PenSetCap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetJoin : public TestBase {
public:
    explicit PenGetJoin(int type) : TestBase(type)
    {
        fileName_ = "PenGetJoin";
    };
    ~PenGetJoin() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetJoin : public TestBase {
public:
    explicit PenSetJoin(int type) : TestBase(type)
    {
        fileName_ = "PenSetJoin";
    };
    ~PenSetJoin() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetFilter : public TestBase {
public:
    explicit PenSetFilter(int type) : TestBase(type)
    {
        fileName_ = "PenSetFilter";
    };
    ~PenSetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetFilter : public TestBase {
public:
    explicit PenGetFilter(int type) : TestBase(type)
    {
        fileName_ = "PenGetFilter";
    };
    ~PenGetFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetShaderEffect : public TestBase {
public:
    explicit PenSetShaderEffect(int type) : TestBase(type)
    {
        fileName_ = "PenSetShaderEffect";
    };
    ~PenSetShaderEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetPathEffect : public TestBase {
public:
    explicit PenSetPathEffect(int type) : TestBase(type)
    {
        fileName_ = "PenSetPathEffect";
    };
    ~PenSetPathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenSetShadowLayer : public TestBase {
public:
    explicit PenSetShadowLayer(int type) : TestBase(type)
    {
        fileName_ = "PenSetShadowLayer";
    };
    ~PenSetShadowLayer() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenGetFillPath : public TestBase {
public:
    explicit PenGetFillPath(int type) : TestBase(type)
    {
        fileName_ = "PenGetFillPath";
    };
    ~PenGetFillPath() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PenReset : public TestBase {
public:
    explicit PenReset(int type) : TestBase(type)
    {
        fileName_ = "PenReset";
    };
    ~PenReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_PEN_TEST_H
