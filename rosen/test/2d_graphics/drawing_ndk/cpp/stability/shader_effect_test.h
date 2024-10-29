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

#ifndef STABILITY_SHADER_EFFECT_H
#define STABILITY_SHADER_EFFECT_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

// ShaderEffectCreateColorShader-ShaderEffectDestroy循环
class ShaderEffectCreateColorShaderStability : public TestBase {
public:
    ShaderEffectCreateColorShaderStability()
    {
        fileName_ = "ShaderEffectCreateColorShaderStability";
    }
    ~ShaderEffectCreateColorShaderStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateLinearGradient-ShaderEffectDestroy循环
class ShaderEffectCreateLinearGradientStability : public TestBase {
public:
    ShaderEffectCreateLinearGradientStability()
    {
        fileName_ = "ShaderEffectCreateLinearGradientStability";
    }
    ~ShaderEffectCreateLinearGradientStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateLinearGradientWithLocalMatrix-ShaderEffectDestroy循环
class ShaderEffectCreateLinearGradientWithLocalMatrixStability : public TestBase {
public:
    ShaderEffectCreateLinearGradientWithLocalMatrixStability()
    {
        fileName_ = "ShaderEffectCreateLinearGradientWithLocalMatrixStability";
    }
    ~ShaderEffectCreateLinearGradientWithLocalMatrixStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateRadialGradient-ShaderEffectDestroy循环
class ShaderEffectCreateRadialGradientStability : public TestBase {
public:
    ShaderEffectCreateRadialGradientStability()
    {
        fileName_ = "ShaderEffectCreateRadialGradientStability";
    }
    ~ShaderEffectCreateRadialGradientStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateRadialGradientWithLocalMatrix-ShaderEffectDestroy循环
class ShaderEffectCreateRadialGradientWithLocalMatrixStability : public TestBase {
public:
    ShaderEffectCreateRadialGradientWithLocalMatrixStability()
    {
        fileName_ = "ShaderEffectCreateRadialGradientWithLocalMatrixStability";
    }
    ~ShaderEffectCreateRadialGradientWithLocalMatrixStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateSweepGradient-ShaderEffectDestroy循环
class ShaderEffectCreateSweepGradientStability : public TestBase {
public:
    ShaderEffectCreateSweepGradientStability()
    {
        fileName_ = "ShaderEffectCreateSweepGradientStability";
    }
    ~ShaderEffectCreateSweepGradientStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateImageShader-ShaderEffectDestroy循环
class ShaderEffectCreateImageShaderStability : public TestBase {
public:
    ShaderEffectCreateImageShaderStability()
    {
        fileName_ = "ShaderEffectCreateImageShaderStability";
    }
    ~ShaderEffectCreateImageShaderStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// ShaderEffectCreateTwoPointConicalGradient-ShaderEffectDestroy循环
class ShaderEffectCreateTwoPointConicalGradientStability : public TestBase {
public:
    ShaderEffectCreateTwoPointConicalGradientStability()
    {
        fileName_ = "ShaderEffectCreateTwoPointConicalGradientStability";
    }
    ~ShaderEffectCreateTwoPointConicalGradientStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

#endif // STABILITY_SHADER_EFFECT_H
