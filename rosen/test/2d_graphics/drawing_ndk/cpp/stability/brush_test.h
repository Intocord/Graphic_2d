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

#ifndef STABILITY_BRUSH_TEST_H
#define STABILITY_BRUSH_TEST_H
#include <map>
#include <native_drawing/drawing_filter.h>

#include "test_base.h"
#include "test_common.h"

typedef enum {
    // Operation function
    OperationFunctionBrushIsAntiAlias = 0,
    OperationFunctionBrushGetColor,
    OperationFunctionBrushGetAlpha,
    OperationFunctionBrushGetFilter,
    OperationFunctionBrushReset,
    OperationFunctionBrushMax,
} OperationFunctionBrush;

typedef enum {
    // setting function
    SettingFunctionBrushSetAntiAlias = 0,
    SettingFunctionBrushSetColor,
    SettingFunctionBrushSetAlpha,
    SettingFunctionBrushSetFilter,
    SettingFunctionBrushSetShaderEffect,
    SettingFunctionBrushSetShadowLayer,
    SettingFunctionBrushSetSetBlendMode,
    SettingFunctionBrushMax
} SettingFunctionBrush;

// BrushCreate-相关配置接口全调用-BrushDestroy循环调用
class StabilityBrushCreate : public TestBase {
public:
    StabilityBrushCreate()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBrushCreate";
        filter_ = OH_Drawing_FilterCreate();
    }
    ~StabilityBrushCreate() override
    {
        OH_Drawing_FilterDestroy(filter_);
    };

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;

private:
    TestRend rand_;
    OH_Drawing_Filter* filter_ = nullptr;
    void BrushSetAntiAliasTest(OH_Drawing_Brush* brush);
    void BrushSetColorTest(OH_Drawing_Brush* brush);
    void BrushSetAlphaTest(OH_Drawing_Brush* brush);
    void BrushSetFilterTest(OH_Drawing_Brush* brush);
    void BrushSetShaderEffectTest(OH_Drawing_Brush* brush);
    void BrushSetShadowLayerTest(OH_Drawing_Brush* brush);
    void BrushSetSetBlendModeTest(OH_Drawing_Brush* brush);
    using HandlerFunc = std::function<void(OH_Drawing_Brush*)>;
    std::map<uint32_t, HandlerFunc> handlers_ = {
        { SettingFunctionBrushSetAntiAlias, [this](OH_Drawing_Brush* brush) { return BrushSetAntiAliasTest(brush); } },
        { SettingFunctionBrushSetColor, [this](OH_Drawing_Brush* brush) { return BrushSetColorTest(brush); } },
        { SettingFunctionBrushSetAlpha, [this](OH_Drawing_Brush* brush) { return BrushSetAlphaTest(brush); } },
        { SettingFunctionBrushSetFilter, [this](OH_Drawing_Brush* brush) { return BrushSetFilterTest(brush); } },
        { SettingFunctionBrushSetShaderEffect,
            [this](OH_Drawing_Brush* brush) { return BrushSetShaderEffectTest(brush); } },
        { SettingFunctionBrushSetShadowLayer,
            [this](OH_Drawing_Brush* brush) { return BrushSetShadowLayerTest(brush); } },
        { SettingFunctionBrushSetSetBlendMode,
            [this](OH_Drawing_Brush* brush) { return BrushSetSetBlendModeTest(brush); } },
    };
};

class StabilityBrushCopy : public TestBase {
public:
    StabilityBrushCopy()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBrushCopy";
    }
    ~StabilityBrushCopy() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// Brush相关操作随机循环调用
class StabilityBrushRandInvoke : public TestBase {
public:
    StabilityBrushRandInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBrushRandInvoke";
        filter_ = OH_Drawing_FilterCreate();
    }
    ~StabilityBrushRandInvoke() override
    {
        OH_Drawing_FilterDestroy(filter_);
    };

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;

private:
    TestRend rand_;
    OH_Drawing_Filter* filter_ = nullptr;
    void BrushIsAntiAliasTest(OH_Drawing_Brush* brush);
    void BrushGetColorTest(OH_Drawing_Brush* brush);
    void BrushGetAlphaTest(OH_Drawing_Brush* brush);
    void BrushGetFilterTest(OH_Drawing_Brush* brush);
    void BrushResetTest(OH_Drawing_Brush* brush);
    using HandlerFunc = std::function<void(OH_Drawing_Brush*)>;
    std::map<uint32_t, HandlerFunc> handlers_ = {
        { OperationFunctionBrushIsAntiAlias, [this](OH_Drawing_Brush* brush) { return BrushIsAntiAliasTest(brush); } },
        { OperationFunctionBrushGetColor, [this](OH_Drawing_Brush* brush) { return BrushGetColorTest(brush); } },
        { OperationFunctionBrushGetAlpha, [this](OH_Drawing_Brush* brush) { return BrushGetAlphaTest(brush); } },
        { OperationFunctionBrushGetFilter, [this](OH_Drawing_Brush* brush) { return BrushGetFilterTest(brush); } },
        { OperationFunctionBrushReset, [this](OH_Drawing_Brush* brush) { return BrushResetTest(brush); } }
    };
};

#endif // STABILITY_BRUSH_TEST_H