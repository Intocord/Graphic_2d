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
#include "render/rs_wave_gradient_color_shader_filter.h"

#include "src/core/SkOpts.h"


namespace OHOS {
namespace Rosen {
RSWaveGradientColorShaderFilter::RSWaveGradientColorShaderFilter(
    const float radius, const float translateX, const float translateY,
    const std::shared_ptr<RSWaveGradientColorPara>& para, const float geoWidth, const float geoHeight)
    :  waveGradientColorPara_(para), radius_(radius), centerTranX_(translateX), centerTranY_(translateY)
{
    ROSEN_LOGE("RSWaveGradientColorShaderFilter, radius: %{public}f, translateX: %{public}f, translateY: %{public}f, "
        "geoWidth: %{public}f, geoHeight: %{public}f,", radius, translateX, translateY, geoWidth, geoHeight);

    type_ = ShaderFilterType::WAVE_GRADIENT_COLOR;
    geoWidth_ = geoWidth;
    geoHeight_ = geoHeight;
    hash_ = SkOpts::hash(&radius_, sizeof(radius_), hash_);
    hash_ = SkOpts::hash(&centerTranX_, sizeof(centerTranX_), hash_);
    hash_ = SkOpts::hash(&centerTranY_, sizeof(centerTranY_), hash_);
    hash_ = SkOpts::hash(&waveGradientColorPara_, sizeof(waveGradientColorPara_), 0);
    hash_ = SkOpts::hash(&geoWidth_, sizeof(geoWidth_), hash_);
    hash_ = SkOpts::hash(&geoHeight_, sizeof(geoHeight_), hash_);
}

RSWaveGradientColorShaderFilter::~RSWaveGradientColorShaderFilter() = default;

void RSWaveGradientColorShaderFilter::GenerateGEVisualEffect(
    std::shared_ptr<Drawing::GEVisualEffectContainer> visualEffectContainer)
{
    for (auto colorFractionStop : waveGradientColorPara_->colorFractionStops_) {
        colorValueFractionStops_.push_back(
            std::pair<uint32_t, float>(colorFractionStop.first.AsArgbInt(), colorFractionStop.second));
    }
    if (colorValueFractionStops_.size() == 0) {
        return;
    }

    auto gewaveGradientColorFilter = std::make_shared<Drawing::GEVisualEffect>(
        "WAVE_GRADIENT_COLOR", Drawing::DrawingPaintType::BRUSH);
    gewaveGradientColorFilter->SetParam("RADIUS", radius_);
    gewaveGradientColorFilter->SetParam("CENTERTRANX", centerTranX_);
    gewaveGradientColorFilter->SetParam("CENTERTRANY", centerTranY_);
    gewaveGradientColorFilter->SetParam("GEOWIDTH", geoWidth_);
    gewaveGradientColorFilter->SetParam("GEOHEIGHT", geoHeight_);
    gewaveGradientColorFilter->SetParam("TRANX", tranX_);
    gewaveGradientColorFilter->SetParam("TRANY", tranY_);
    gewaveGradientColorFilter->SetParam("CANVASMAT", mat_);
    gewaveGradientColorFilter->SetParam("COLORFRACTIONSTOPS", colorValueFractionStops_);
    gewaveGradientColorFilter->SetParam("DIRECTION", (int)waveGradientColorPara_->direction_);
    gewaveGradientColorFilter->SetParam("ISOFFSCREEN", isOffscreenCanvas_);

    visualEffectContainer->AddToChainedFilter(gewaveGradientColorFilter);
}
} // namespace Rosen
} // namespace OHOS
