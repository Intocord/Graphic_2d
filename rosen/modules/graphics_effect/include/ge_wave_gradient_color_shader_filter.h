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
#ifndef GRAPHICS_EFFECT_GE_WAVE_GRADIENT_COLOR_SHADER_FILTER_H
#define GRAPHICS_EFFECT_GE_WAVE_GRADIENT_COLOR_SHADER_FILTER_H

#include "ge_gradient_blur_para.h"
#include "ge_shader_filter.h"
#include "ge_visual_effect.h"

#include "draw/canvas.h"
#include "effect/runtime_effect.h"
#include "effect/runtime_shader_builder.h"
#include "image/image.h"

namespace OHOS {
namespace Rosen {
class GEWaveGradientColorShaderFilter : public GEShaderFilter {
public:
    GEWaveGradientColorShaderFilter(const Drawing::GEWaveGradientColorShaderFilterParams& params);
    GEWaveGradientColorShaderFilter(const GEWaveGradientColorShaderFilter&) = delete;
    GEWaveGradientColorShaderFilter operator=(const GEWaveGradientColorShaderFilter&) = delete;
    ~GEWaveGradientColorShaderFilter() override = default;

    std::shared_ptr<Drawing::Image> ProcessImage(Drawing::Canvas& canvas, const std::shared_ptr<Drawing::Image> image,
        const Drawing::Rect& src, const Drawing::Rect& dst) override;

    std::string GetDescription();
    std::string GetDetailedDescription();
    void SetBoundsGeometry(float geoWidth, float geoHeight)
    {
        geoWidth_ = geoWidth;
        geoHeight_ = geoHeight;
    }

private:
    static void TransformGradientColorDirection(uint8_t& direction, const uint8_t directionBias);
    static void ComputeScale(float width, float height, bool useMaskAlgorithm);

    std::shared_ptr<GEWaveGradientColorPara> waveGradientColorPara_ = nullptr;
    inline static float imageScale_ = 1.f;
    inline static float geoWidth_ = 0.f;
    inline static float geoHeight_ = 0.f;
    inline static float tranX_ = 0.f;
    inline static float tranY_ = 0.f;
    inline static bool isOffscreenCanvas_ = true;

    static uint8_t CalcDirectionBias(const Drawing::Matrix& mat);
    static bool GetGEGradientDirectionPoints(
        Drawing::Point (&pts)[2], const Drawing::Rect& clipBounds, GEGradientDirection direction);  // 2 size of points
    static std::shared_ptr<Drawing::ShaderEffect> MakeAlphaGradientShader(
        const Drawing::Rect& clipBounds, const std::shared_ptr<GEWaveGradientColorPara>& para, uint8_t directionBias);
    static std::shared_ptr<Drawing::Image> DrawWaveGradientColor(const std::shared_ptr<Drawing::Image>& image,
        Drawing::Canvas& canvas, std::shared_ptr<Drawing::ShaderEffect> alphaGradientShader, const Drawing::Rect& dst);
    static std::shared_ptr<Drawing::RuntimeShaderBuilder> MakeWaveGradientColorShader(
        std::shared_ptr<Drawing::ShaderEffect> srcImageShader, std::shared_ptr<Drawing::ShaderEffect> gradientShader);
    static bool ProcessGradientDirectionPoints(
        Drawing::Point (&pts)[2], const Drawing::Rect& clipBounds, GEGradientDirection direction);  // 2 size of points
    static std::shared_ptr<Drawing::RuntimeEffect> waveGradientColorShaderEffect_;
    inline static Drawing::Matrix mat_;
};

} // namespace Rosen
} // namespace OHOS

#endif // GRAPHICS_EFFECT_GE_WAVE_GRADIENT_COLOR_SHADER_FILTER_H
