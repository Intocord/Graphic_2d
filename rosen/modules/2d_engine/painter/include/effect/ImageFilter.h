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

#ifndef PAINTER_INCLUDE_EFFECT_IMAGEFILTER_H
#define PAINTER_INCLUDE_EFFECT_IMAGEFILTER_H

#include <iostream>
#include <memory>
#include <limits>

#include "effect/Effect.h"
#include "effect/Shader.h"
#include "effect/ColorFilter.h"
#include "dstl/Vector.h"

static const Rect NO_CROP_RECT = {
    -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(),
    std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity()
};

class ImageFilter : public Effect, public std::enable_shared_from_this<ImageFilter> {
public:
    ~ImageFilter() override = default;

    enum class Type : uint8_t {
        GAUSS_BLUR = 0,
        SDF_BLUR,
        COLOR_FILTER,
        OFFSET,
        COMPOSE,
        IMAGE_SAMPLE,
        ARITHMETIC,
        BLEND,
        SHADER,
        INVALID = 255,
    };

    enum class GradientDirection : uint8_t {
        LEFT = 0,
        TOP,
        RIGHT,
        BOTTOM,
        LEFT_TOP,
        LEFT_BOTTOM,
        RIGHT_TOP,
        RIGHT_BOTTOM,
    };

    enum class MeanBlurDir : uint8_t {
        INVALID = 0,
        HORIZONTAL,
        VERTICAL,
    };

    enum class MapDirection : uint8_t {
        FORWARD_MAP_DIRECTION,
        REVERSE_MAP_DIRECTION,
    };

    /**
     * @brief Create a filter that blur the input filter with the given x and y sigma.
     * @param sigmaX   The blur sigma value for blurring along the X axis.
     * @param sigmaY   The blur sigma value for blurring along the Y axis.
     * @param tileMode The tileMode applied at input edge.
     * @param input    The input filter of blur filter..
     * @param cropRect Optional rectangle that crops the input and output.
     * @return         A shared point to ImageFilter that its type is blur.
     */
    static std::shared_ptr<ImageFilter> MakeBlurImageFilter(float sigmaX, float sigmaY,
        TileMode tileMode, std::shared_ptr<ImageFilter> input, const Rect& cropRect = NO_CROP_RECT);

    /**
     * @brief Create a filter that applies the color filter to the input filter results.
     * @param cf       The color filter that transforms the input image.
     * @param input    The input filter, or uses the source bitmap if this is null.
     * @param cropRect Optional rectangle that crops the inputs and output.
     * @return         A shared point to ImageFilter that its type is ColorFilter.
     */
    static std::shared_ptr<ImageFilter> MakeColorFilterImageFilter(
        std::shared_ptr<ColorFilter> cf, std::shared_ptr<ImageFilter> input, const Rect& cropRect = NO_CROP_RECT);

    /**
     * @brief Create a filter that offsets the input filter by the given vector.
     * @param offsetX  The x offset in local space that the image is shifted.
     * @param offsetY  The y offset in local space that the image is shifted.
     * @param input    The input that will be moved, if null the source bitmap is used instead.
     * @param cropRect Optional rectangle that crops the inputs and output.
     * @return         A shared point to ImageFilter that its type is offset.
     */
    static std::shared_ptr<ImageFilter> MakeOffsetImageFilter(float offsetX, float offsetY,
        std::shared_ptr<ImageFilter> input, const Rect& cropRect = NO_CROP_RECT);

    static std::shared_ptr<ImageFilter> MakeComposeImageFilter(
        std::shared_ptr<ImageFilter> outer, std::shared_ptr<ImageFilter> inner);

    /**
     * @brief Create a filter that draws the 'srcRect' portion of image into 'dstRect' using the given filter quality.
     * @param image       The image that is output by the filter, subset by 'srcRect'.
     * @param srcRect     The source pixels sampled into 'dstRect'.
     * @param dstRect     The local rectangle to draw the image into.
     * @param samplerInfo The information of sampling to use when drawing the image.
     * @return            A shared point to ImageFilter that its type is image sample. Returns null if 'image' is null.
     */
    static std::shared_ptr<ImageFilter> MakeImageSampleImageFilter(
        std::shared_ptr<Image> image, const Rect& srcRect, const Rect& dstRect, SamplerInfo samplerInfo);

    /**
     * @brief Create a filter that implements a custom blend mode.
     * @param k1, k2, k3, k4  The four coefficients used to combine the foreground and background.
     * @param enforcePMColor  If true, the RGB channels will be clamped to the Calculated alpha.
     * @param background      The Background content, using the source bitmap when this is null.
     * @param foreground      The foreground content, using the source bitmap when this is null.
     * @param cropRect        Optional rectangle that crops the inputs and output.
     * @return                A shared point to ImageFilter that its type is arithmetic.
     */
    static std::shared_ptr<ImageFilter> MakeArithmeticImageFilter(
        float k1, float k2, float k3, float k4, std::shared_ptr<ImageFilter> background,
        std::shared_ptr<ImageFilter> foreground, bool enforceAlphaColor = false, const Rect& cropRect = NO_CROP_RECT);

    /**
     * @brief This filter takes an BlendMode and uses it to composite the two filters together
     * @param mode        The blend mode that defines the compositing operation
     * @param background  The Dst pixels used in blending, if null the source bitmap is used.
     * @param foreground  The Src pixels used in blending, if null the source bitmap is used.
     * @param cropRect        Optional rectangle that crops the inputs and output.
     * @return            A shared pointer to ImageFilter that its type is blend.
     */
    static std::shared_ptr<ImageFilter> MakeBlendImageFilter(
        BlendMode mode, std::shared_ptr<ImageFilter> background, std::shared_ptr<ImageFilter> foreground = nullptr,
        const Rect& cropRect = NO_CROP_RECT);

    static std::shared_ptr<ImageFilter> MakeShaderImageFilter(
        std::shared_ptr<Shader> shader, const Rect& cropRect = NO_CROP_RECT);

    static std::shared_ptr<ImageFilter> MakeFromData(std::shared_ptr<DataRef> data);

    static std::shared_ptr<DataRef> DumpToData(std::shared_ptr<ImageFilter> filter);

    virtual bool Equal(const ImageFilter& other) const = 0;
    EffectType GetEffectType() const override
    {
        return EffectType::IMAGE_FILTER;
    }
    virtual Type GetType() const = 0;

    /**
     * @brief Writes text representation of ImageFilter to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into ImageFilter's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const override;

    int CountInputs() const;

    std::shared_ptr<ImageFilter> GetInputs(int i) const;

    // determine whether the imageFilter can be transform to a colorFilter
    virtual std::shared_ptr<ColorFilter> AsColorFilter() const
    {
        return nullptr;
    }

    virtual std::shared_ptr<ColorFilter> IsColorFilterNode() const
    {
        return nullptr;
    }
 
    virtual Rect ComputeFastBounds(const Rect& srcRect) const;

    bool CanComputeFastBounds() const;

    Rect FilterBounds(
        const Rect& srcBounds, const Matrix3& matrix, MapDirection direct, const Rect* inputRect = nullptr) const;
 
protected:
    ImageFilter() = default;
};
#endif // PAINTER_INCLUDE_EFFECT_IMAGEFILTER_H