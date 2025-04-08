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

#ifndef PAINTER_INCLUDE_EFFECT_COLORFILTER_H
#define PAINTER_INCLUDE_EFFECT_COLORFILTER_H

#include <array>
#include <memory>
#include "effect/Effect.h"
#include "painter/BlendMode.h"
#include "painter/color/Color.h"
#include "dstl/Vector.h"

class ColorFilter : public Effect {
public:
    ~ColorFilter() override = default;

    enum class Type : uint8_t {
        MATRIX = 0,
        BLEND,
        COMPOSE,
        LINEAR_SRGB,
        LUMA,
        GAUSSIAN,
        RUNTIME,
        INVALID = 255,
    };

    enum class LinearSrgbDir : uint8_t {
        LINEAR_TO_SRGB = 0,
        SRGB_TO_LINEAR
    };

    static constexpr int OVERDRAW_COLORS_NUM = 6;

    /**
     * @brief Create a MatrixColorFilter object for ColorFilter. The color result needs to be ensured
     *        within mediump precision, otherwise it will cause undefined behavior.
     * @param matrix The matrix information.
     * @param clamp Whether to limit the color range or not.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeMatrixColorFilter(const std::array<float, 20>& matrix,
        bool clamp = true);

    /**
     * @brief Create a LightingColorFilter object for ColorFilter. The color result needs to be ensured
     *        within mediump precision, otherwise it will cause undefined behavior.
     * @param mul The linear part of the color.
     * @param add The translation part of the color.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeLightingColorFilter(const Color& mul, const Color& add);

    /**
     * @brief Create a BlendColorFilter object that blend a color with a specified blending mode. The color result
     *        needs to be ensured within mediump precision, otherwise it will cause undefined behavior.
     * @param color The blended color.
     * @param mode The blend mode of the color.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeBlendColorFilter(Color color, BlendMode mode);

    /**
     * @brief Create a ComposeColorFilter object composed by two color filters. The color result needs to be ensured
     *        within mediump precision, otherwise it will cause undefined behavior.
     * @param outer The outer color filter.
     * @param inner The inner color filter.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeComposeColorFilter(
        std::shared_ptr<ColorFilter> outer, std::shared_ptr<ColorFilter> inner);

    /**
     * @brief Create a LinearSrgbColorFilter object with the LinearSrgbDir.
     * @param dir The direction determines whether linear2rgb or rgb2linear.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeLinearSrgbColorFilter(LinearSrgbDir dir);

    /**
     * @brief Create a LumaColorFilter object.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeLumaColorFilter();

    static std::shared_ptr<ColorFilter> MakeFromData(std::shared_ptr<DataRef> data);

    static std::shared_ptr<DataRef> DumpToData(std::shared_ptr<ColorFilter> filter);

    /**
     * @brief Create a RuntimeColorFilter object. The color result needs to be ensured within mediump precision,
     *        otherwise it will cause undefined behavior.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeRuntimeColorFilter(const char* glsl);

    /**
     * @brief Create a OverdrawColorFilter object. The color result needs to be ensured within mediump precision,
     *        otherwise it will cause undefined behavior.
     * @param colors The colors which is used to mark the overdraw times.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeOverdrawColorFilter(
        const std::array<Color, OVERDRAW_COLORS_NUM>& colors);

    virtual bool Equal(const ColorFilter& other) const = 0;
    EffectType GetEffectType() const override
    {
        return EffectType::COLOR_FILTER;
    }
    virtual Type GetType() const = 0;

    /**
     * @brief Writes text representation of ColorFilter to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into ColorFilter's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const override;

    // virtual std::shared_ptr<Backend::FragmentProcessor> AsFragmentProcessor(const AsFPArgs& asFPArgs) const = 0;

    virtual bool IsAlphaUnchanged() const = 0;

    Color FilterColor(Color c) const;

    /**
     * @brief Create a GaussianColorFilter object.
     * @return The ColorFilter object.
     * @version 1.0
     */
    static std::shared_ptr<ColorFilter> MakeGaussianColorFilter();
};
#endif // PAINTER_INCLUDE_EFFECT_COLORFILTER_H