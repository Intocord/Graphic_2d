/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef PAINTER_INCLUDE_EFFECT_SHADER_H
#define PAINTER_INCLUDE_EFFECT_SHADER_H

#include <memory>

#include "effect/Effect.h"
#include "painter/BlendMode.h"
#include "painter/color/Color.h"
#include "painter/ColorSpace.h"
#include "painter/image/Image.h"
#include "painter/image/SamplerInfo.h"
#include "utils/MatrixX.h"
#include "dstl/Vector.h"

struct AngleBiasScale {
    float bias = 0.0f;
    float scale = 1.0f;
    bool operator == (const AngleBiasScale& that) const
    {
        return bias == that.bias && scale == that.scale;
    }
};

struct LightSource {
    Vector3 mLightPosition;
    Vector3 mViewPosition;
    Vector3 mSpecularStrength;
};

class Shader : public Effect, public std::enable_shared_from_this<Shader> {
public:
    ~Shader() override = default;

    enum class Type : uint8_t {
        COLOR4F = 0,
        COLOR_SPACE,
        BLEND,
        IMAGE,
        LINEAR_GRADIENT,
        RADIAL_GRADIENT,
        SWEEP_GRADIENT,
        CONICAL_RADIAL_GRADIENT,
        CONICAL_STRIP_GRADIENT,
        CONICAL_FOCAL_GRADIENT,
        EMPTY,
        LIGHT_UP,
        RUNTIME,
        PICTURE,

        MAX_VALUE = PICTURE,
        VALUE_NUM = MAX_VALUE + 1,
        INVALID = 255,
    };

    static std::shared_ptr<Shader> MakeColorShader(Color color);

    static std::shared_ptr<Shader> MakeColorSpaceShader(Color color, std::shared_ptr<ColorSpace> colorSpace);
    static std::shared_ptr<Shader> MakeBlendShader(
        BlendMode mode, std::shared_ptr<Shader> dst, std::shared_ptr<Shader> src);

    static std::shared_ptr<Shader> MakeImageShader(std::shared_ptr<Image> image, SamplerInfo info,
        const Matrix3* localMatrix = nullptr);

    static std::shared_ptr<Shader> MakeLinearGradientShader(
        const Vector2& startPoint, const Vector2& endPoint,
        const DSTL::Vector<Color>& colors, const DSTL::Vector<float>& positions,
        const TileMode tileMode = TileMode::CLAMP, const bool premultipliedAlpha = false,
        const Matrix3& localMatrix = Matrix3::Identity());

    static std::shared_ptr<Shader> MakeRadialGradientShader(
        const Vector2& centerPoint, float radius,
        const DSTL::Vector<Color>& colors, const DSTL::Vector<float>& positions,
        const TileMode tileMode = TileMode::CLAMP, const bool premultipliedAlpha = false,
        const Matrix3& localMatrix = Matrix3::Identity());

    static std::shared_ptr<Shader> MakeSweepGradientShader(
        const Vector2& centerPoint,
        const DSTL::Vector<Color>& colors, const DSTL::Vector<float>& positions,
        const TileMode tileMode = TileMode::CLAMP, float startAngle = 0.0f, float endAngle = 360.0f,
        const bool premultipliedAlpha = false, const Matrix3& localMatrix = Matrix3::Identity());

    static std::shared_ptr<Shader> MakeTwoPointConicalGradientShader(
        const Vector2& startPoint, const Vector2& endPoint, const Vector2& radius,
        const DSTL::Vector<Color>& colors, const DSTL::Vector<float>& positions,
        const TileMode tileMode = TileMode::CLAMP, const bool premultipliedAlpha = false,
        const Matrix3& localMatrix = Matrix3::Identity());

    static std::shared_ptr<Shader> MakeLightUpShader(float lightUpDeg, std::shared_ptr<Shader> imageShader);

    // static std::shared_ptr<Shader> MakePictureShader(std::shared_ptr<Picture> picture, SamplerInfo info,
    //     const Matrix3& localMatrix, const Rect& rect);

    static std::shared_ptr<Shader> MakeFromData(std::shared_ptr<DataRef> data);

    static std::shared_ptr<DataRef> DumpToData(std::shared_ptr<Shader> shader);

    virtual bool IsGradient() const
    {
        return false;
    }

    // virtual std::shared_ptr<Backend::FragmentProcessor> AsFragmentProcessor(const AsFPArgs& asFPArgs) const = 0;

    virtual bool Equal(const Shader& other) const = 0;
    EffectType GetEffectType() const override
    {
        return EffectType::SHADER;
    }
    virtual Type GetShaderType() const= 0;

    /**
     * @brief Writes text representation of Shader to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into Shader's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const override;
};
#endif // PAINTER_INCLUDE_EFFECT_SHADER_H