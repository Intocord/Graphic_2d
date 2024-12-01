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
#include "ge_wave_gradient_color_shader_filter.h"

#include "ge_log.h"
#include "ge_system_properties.h"

namespace OHOS {
namespace Rosen {

namespace {
constexpr static uint8_t DIRECTION_NUM = 4;
} // namespace

GEWaveGradientColorShaderFilter::GEWaveGradientColorShaderFilter(
    const Drawing::GEWaveGradientColorShaderFilterParams& params)
{
    geoWidth_ = params.geoWidth;
    geoHeight_ = params.geoHeight;
    waveGradientColorPara_ = std::make_shared<GEWaveGradientColorPara>(
        params.radius, params.centerTranX, params.centerTranY,
        params.colorFractionStops, static_cast<GEGradientDirection>(params.direction));
    mat_ = params.mat;
    tranX_ = params.tranX;
    tranY_ = params.tranY;
    isOffscreenCanvas_ = params.isOffscreenCanvas;
}

std::shared_ptr<Drawing::RuntimeEffect> GEWaveGradientColorShaderFilter::waveGradientColorShaderEffect_ = nullptr;

std::shared_ptr<Drawing::Image> GEWaveGradientColorShaderFilter::ProcessImage(Drawing::Canvas& canvas,
    const std::shared_ptr<Drawing::Image> image, const Drawing::Rect& src, const Drawing::Rect& dst)
{
    auto& para = waveGradientColorPara_;
    if (!image || para == nullptr || para->radius_ <= 0) {
        return image;
    }
    LOGD("GEWaveGradientColorShaderFilter::DrawImageRect%{public}f, %{public}f, %{public}f, "
        "%{public}f, %{public}f, %{public}f, %{public}f, %{public}d",
        para->radius_, para->centerTranX_, para->centerTranY_,
        geoWidth_, geoHeight_, tranX_, tranY_, (int)isOffscreenCanvas_);

    auto clipIPadding = Drawing::Rect(0, 0, geoWidth_ * imageScale_, geoHeight_ * imageScale_);
    uint8_t directionBias = 0;
    auto alphaGradientShader = MakeAlphaGradientShader(clipIPadding, para, directionBias);
    if (alphaGradientShader == nullptr) {
        LOGE("GEWaveGradientColorShaderFilter::ProcessImage alphaGradientShader null");
        return image;
    }

    return DrawWaveGradientColor(image, canvas, alphaGradientShader, dst);
}

std::shared_ptr<Drawing::ShaderEffect> GEWaveGradientColorShaderFilter::MakeAlphaGradientShader(
    const Drawing::Rect& clipBounds, const std::shared_ptr<GEWaveGradientColorPara>& para, uint8_t directionBias)
{
    if (para->colorFractionStops_.size() < 1) {
        return nullptr;
    }

    std::vector<Drawing::ColorQuad> c;
    std::vector<Drawing::scalar> p;
    Drawing::Point pts[2];  // 2 size of points

    uint8_t direction = static_cast<uint8_t>(para->direction_);
    if (directionBias != 0) {
        TransformGradientColorDirection(direction, directionBias);
    }
    bool result = GetGEGradientDirectionPoints(pts, clipBounds, static_cast<GEGradientDirection>(direction));
    pts[0] += Drawing::Point(para->centerTranX_, para->centerTranY_);
    if (!result) {
        return nullptr;
    }
    uint8_t ColorMax = 255; // 255 max number of color
    uint8_t ColorMin = 0;
    if (para->colorFractionStops_[0].second > 0.01) { // 0.01 represents the fraction bias
        c.emplace_back(Drawing::Color::ColorQuadSetARGB(ColorMin, ColorMin, ColorMin, ColorMin));
        p.emplace_back(para->colorFractionStops_[0].second - 0.01); // 0.01 represents the fraction bias
    }
    for (size_t i = 0; i < para->colorFractionStops_.size(); i++) {
        c.emplace_back(Drawing::Color::ColorQuadSetARGB(para->colorFractionStops_[i].first.GetAlpha(),
            para->colorFractionStops_[i].first.GetRed(), para->colorFractionStops_[i].first.GetGreen(),
            para->colorFractionStops_[i].first.GetBlue()));
        p.emplace_back(para->colorFractionStops_[i].second);
    }
    // 0.01 represents the fraction bias
    if (para->colorFractionStops_[para->colorFractionStops_.size() - 1].second < (1 - 0.01)) {
        c.emplace_back(Drawing::Color::ColorQuadSetARGB(ColorMin, ColorMax, ColorMax, ColorMax));
        // 0.01 represents the fraction bias
        p.emplace_back(para->colorFractionStops_[para->colorFractionStops_.size() - 1].second + 0.01);
    }
    return Drawing::ShaderEffect::CreateRadialGradient(pts[0], para->radius_, c, p, Drawing::TileMode::CLAMP);
}

void GEWaveGradientColorShaderFilter::TransformGradientColorDirection(uint8_t& direction, const uint8_t directionBias)
{
    if (direction == static_cast<uint8_t>(GEGradientDirection::LEFT_BOTTOM)) {
        direction += 2; // 2 is used to transtorm diagnal direction.
    } else if (direction == static_cast<uint8_t>(GEGradientDirection::RIGHT_TOP) ||
               direction == static_cast<uint8_t>(GEGradientDirection::RIGHT_BOTTOM)) {
        direction -= 1; // 1 is used to transtorm diagnal direction.
    }
    // if (direction <= static_cast<uint8_t>(GEGradientDirection::BOTTOM)) {
    //     if (direction < directionBias) {
    //         direction += DIRECTION_NUM;
    //     }
    //     direction -= directionBias;
    // } else {
    //     direction -= DIRECTION_NUM;
    //     if (direction < directionBias) {
    //         direction += DIRECTION_NUM;
    //     }
    //     direction -= directionBias;
    //     direction += DIRECTION_NUM;
    // }
    if (direction == static_cast<uint8_t>(GEGradientDirection::RIGHT_BOTTOM)) {
        direction -= 2; // 2 is used to restore diagnal direction.
    } else if (direction == static_cast<uint8_t>(GEGradientDirection::LEFT_BOTTOM) ||
               direction == static_cast<uint8_t>(GEGradientDirection::RIGHT_TOP)) {
        direction += 1; // 1 is used to restore diagnal direction.
    }
}

bool GEWaveGradientColorShaderFilter::GetGEGradientDirectionPoints(
    Drawing::Point (&pts)[2], const Drawing::Rect& clipBounds, GEGradientDirection direction) // 2 size of points
{
    switch (direction) {
        case GEGradientDirection::BOTTOM: {
            pts[0].Set(clipBounds.GetWidth() / 2 + clipBounds.GetLeft(), clipBounds.GetTop()); // 2 middle of width;
            pts[1].Set(clipBounds.GetWidth() / 2 + clipBounds.GetLeft(), clipBounds.GetBottom()); // 2  middle of width;
            break;
        }
        case GEGradientDirection::TOP: {
            pts[0].Set(clipBounds.GetWidth() / 2 + clipBounds.GetLeft(), clipBounds.GetBottom()); // 2  middle of width;
            pts[1].Set(clipBounds.GetWidth() / 2 + clipBounds.GetLeft(), clipBounds.GetTop());    // 2  middle of width;
            break;
        }
        case GEGradientDirection::RIGHT: {
            pts[0].Set(clipBounds.GetLeft(), clipBounds.GetHeight() / 2 + clipBounds.GetTop()); // 2  middle of height;
            pts[1].Set(clipBounds.GetRight(),
                clipBounds.GetHeight() / 2 + clipBounds.GetTop()); // 2  middle of height;
            break;
        }
        case GEGradientDirection::LEFT: {
            pts[0].Set(clipBounds.GetRight(),
                clipBounds.GetHeight() / 2 + clipBounds.GetTop());                              // 2  middle of height;
            pts[1].Set(clipBounds.GetLeft(), clipBounds.GetHeight() / 2 + clipBounds.GetTop()); // 2  middle of height;
            break;
        }
        default: {
        }
    }
    return ProcessGradientDirectionPoints(pts, clipBounds, direction);
}

bool GEWaveGradientColorShaderFilter::ProcessGradientDirectionPoints(
    Drawing::Point (&pts)[2], const Drawing::Rect& clipBounds, GEGradientDirection direction)  // 2 size of points
{
    switch (direction) {
        case GEGradientDirection::RIGHT_BOTTOM: {
            pts[0].Set(clipBounds.GetLeft(), clipBounds.GetTop());
            pts[1].Set(clipBounds.GetRight(), clipBounds.GetBottom());
            break;
        }
        case GEGradientDirection::LEFT_TOP: {
            pts[0].Set(clipBounds.GetRight(), clipBounds.GetBottom());
            pts[1].Set(clipBounds.GetLeft(), clipBounds.GetTop());
            break;
        }
        case GEGradientDirection::LEFT_BOTTOM: {
            pts[0].Set(clipBounds.GetRight(), clipBounds.GetTop());
            pts[1].Set(clipBounds.GetLeft(), clipBounds.GetBottom());
            break;
        }
        case GEGradientDirection::RIGHT_TOP: {
            pts[0].Set(clipBounds.GetLeft(), clipBounds.GetBottom());
            pts[1].Set(clipBounds.GetRight(), clipBounds.GetTop());
            break;
        }
        default: {
        }
    }
    Drawing::Matrix pointsMat = mat_;
    if (isOffscreenCanvas_) {
        pointsMat.PostTranslate(-tranX_, -tranY_);
    }
    std::vector<Drawing::Point> points(pts, pts + 2); // 2 size of pts
    pointsMat.MapPoints(points, points, points.size());
    pts[0].Set(points[0].GetX(), points[0].GetY());
    pts[1].Set(points[1].GetX(), points[1].GetY());
    return true;
}

std::shared_ptr<Drawing::Image> GEWaveGradientColorShaderFilter::DrawWaveGradientColor(
    const std::shared_ptr<Drawing::Image>& image, Drawing::Canvas& canvas,
    std::shared_ptr<Drawing::ShaderEffect> alphaGradientShader, const Drawing::Rect& dst)
{
    if (image == nullptr) {
        LOGE("GEWaveGradientColorShaderFilter::DrawWaveGradientColor image is null");
        return image;
    }

    auto imageInfo = image->GetImageInfo();
    if (imageInfo.GetWidth() < 1e-6 || imageInfo.GetHeight() < 1e-6) {
        return image;
    }
    auto srcRect = Drawing::Rect(0, 0, imageInfo.GetWidth(), imageInfo.GetHeight());

    Drawing::Matrix inputMatrix;
    inputMatrix.Translate(dst.GetLeft(), dst.GetTop());
    inputMatrix.PostScale(dst.GetWidth() / imageInfo.GetWidth(), dst.GetHeight() / imageInfo.GetHeight());

    auto srcImageShader = Drawing::ShaderEffect::CreateImageShader(*image, Drawing::TileMode::CLAMP,
        Drawing::TileMode::CLAMP, Drawing::SamplingOptions(Drawing::FilterMode::LINEAR), inputMatrix);
    auto builder = MakeWaveGradientColorShader(srcImageShader, alphaGradientShader);
    auto outImageInfo = Drawing::ImageInfo(dst.GetWidth(), dst.GetHeight(), image->GetImageInfo().GetColorType(),
        image->GetImageInfo().GetAlphaType(), image->GetImageInfo().GetColorSpace());
    auto outImage = builder->MakeImage(canvas.GetGPUContext().get(), nullptr, outImageInfo, false);

    return outImage;
}

std::shared_ptr<Drawing::RuntimeShaderBuilder> GEWaveGradientColorShaderFilter::MakeWaveGradientColorShader(
    std::shared_ptr<Drawing::ShaderEffect> srcImageShader, std::shared_ptr<Drawing::ShaderEffect> gradientShader)
{
    if (waveGradientColorShaderEffect_ == nullptr) {
        static const char* prog = R"(
            uniform shader srcImageShader;
            uniform shader gradientShader;
            half4 main(float2 coord)
            {
                vec3 srcColor = vec3(srcImageShader.eval(coord).r,
                    srcImageShader.eval(coord).g, srcImageShader.eval(coord).b);
                vec3 gradientColor = vec3(gradientShader.eval(coord).r,
                    gradientShader.eval(coord).g, gradientShader.eval(coord).b);
                vec3 color = (1.0 - srcColor) * (gradientShader - 1.0) + 1.0;
                vec3 color = gradientShader * srcImageShader.eval(coord).a;
                return vec4(color, srcImageShader.eval(coord).a * gradientShader.eval(coord).a);
            }
        )";
        waveGradientColorShaderEffect_ = Drawing::RuntimeEffect::CreateForShader(prog);
        if (waveGradientColorShaderEffect_ == nullptr) {
            return nullptr;
        }
    }

    auto builder = std::make_shared<Drawing::RuntimeShaderBuilder>(waveGradientColorShaderEffect_);
    builder->SetChild("srcImageShader", srcImageShader);
    builder->SetChild("gradientShader", gradientShader);
    return builder;
}

std::string GEWaveGradientColorShaderFilter::GetDescription()
{
    return "GEWaveGradientColorShaderFilter";
}

std::string GEWaveGradientColorShaderFilter::GetDetailedDescription()
{
    if (!waveGradientColorPara_) {
        return "GEWaveGradientColorShaderFilter, radius: unavailable";
    }
    return "GEWaveGradientColorShaderFilter, radius: " + std::to_string(waveGradientColorPara_->radius_) +
        ", translateX: " + std::to_string(waveGradientColorPara_->centerTranX_) +
        ", translateY: " + std::to_string(waveGradientColorPara_->centerTranY_);
}
} // namespace Rosen
} // namespace OHOS
