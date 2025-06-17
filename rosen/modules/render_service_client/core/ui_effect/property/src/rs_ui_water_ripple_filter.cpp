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

#include "ui_effect/property/include/rs_ui_water_ripple_filter.h"

#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {

bool RSWaterRippleFilterPara::Equals(const std::shared_ptr<RSUIFilterParaBase>& other)
{
    if (other == nullptr || other->GetType() != RSUIFilterType::WATER_RIPPLE) {
        return false;
    }

    return true;
}

void RSWaterRippleFilterPara::SetProperty(const std::shared_ptr<RSUIFilterParaBase>& other)
{
    if (other == nullptr || other->GetType() != RSUIFilterType::WATER_RIPPLE) {
        ROSEN_LOGW("RSWaterRippleFilterPara::SetProperty type NG %{public}d!",
            other == nullptr ? -1 : static_cast<int>(other->GetType()));
        return;
    }
    auto waterRippleFilter = std::static_pointer_cast<RSMagnifierParams>(other);
    if (waterRippleFilter == nullptr) {
        ROSEN_LOGW("RSWaterRippleFilterPara::SetProperty waterRippleFilter is nullptr!");
        return;
    }
    auto progressProperty = std::static_pointer_cast<RSAnimatableProperty<float>>(
        waterRippleFilter->GetRSProperty(RSUIFilterType::WATER_RIPPLE_PROGRESS));
    auto waterRippleParaProperty = std::static_pointer_cast<RSProperty<RSWaterRipplePara>>(
        waterRippleFilter->GetRSProperty(RSUIFilterType::WATER_RIPPLE_PARAMS));
    if (progressProperty == nullptr || waterRippleParaProperty == nullptr) {
        ROSEN_LOGW("RSWaterRippleFilterPara::SetProperty progressProperty or waterRippleParaProperty is nullptr!");
        return;
    }
    SetProgress(progressProperty->Get());
    SetRSWaterRipplePara(waterRippleParaProperty->Get());
}

void RSWaterRippleFilterPara::SetWaterRippleFilterPara(std::shared_ptr<WaterRipplePara>& waterRipplePara)
{
    if (!waterRipplePara) {
        return;
    }
    auto progress = waterRipplePara->GetProgress();
    SetProgress(progress);
    auto wavecount = waterRipplePara->GetWaveCount();
    auto rippleCenterX = waterRipplePara->GetRippleCenterX();
    auto rippleCenterY = waterRipplePara->GetRippleCenterY();
    auto rippleMode = waterRipplePara->GetRippleMode();
    RSWaterRipplePara params = { wavecount, rippleCenterX, rippleCenterY, rippleMode };
    SetRSWaterRipplePara(RSWaterRipplePara);
}

void RSWaterRippleFilterPara::SetProgress(float progress)
{
    Setter<RSAnimatableProperty<float>>(RSUIFilterType::WATER_RIPPLE_PROGRESS, progress);
}

void RSWaterRippleFilterPara::SetRSWaterRipplePara(const RSWaterRipplePara& para)
{
    Setter<RSProperty<RSWaterRipplePara>>(RSUIFilterType::WATER_RIPPLE_PARAMS, para);
}

std::shared_ptr<RSRenderFilterParaBase> RSWaterRippleFilterPara::CreateRSRenderFilter()
{
    auto renderFilter = std::make_shared<RSWaterRippleShaderFilter>(id_);
    renderFilter->SetModifierType(modifierType_);

    auto progressProperty =
        std::static_pointer_cast<RSAnimatableProperty<float>>(GetRSProperty(RSUIFilterType::WATER_RIPPLE_PROGRESS));
    auto waterRippleParaProperty =
        std::static_pointer_cast<RSProperty<RSWaterRipplePara>>(GetRSProperty(RSUIFilterType::WATER_RIPPLE_PARAMS));

    if (progressProperty == nullptr || waterRippleParaProperty == nullptr) {
        ROSEN_LOGW(
            "RSWaterRippleFilterPara::CreateRSRenderFilter not found progressProperty or waterRippleParaProperty");
        return nullptr;
    }
    std::shared_ptr<RSRenderPropertyBase> progressRenderProperty = std::make_shared<RSRenderAnimatableProperty<float>>(
        progressProperty->Get(), progressProperty->GetId(), RSRenderPropertyType::PROPERTY_FLOAT);
    renderFilter->Setter(RSUIFilterType::WATER_RIPPLE_PROGRESS, progressRenderProperty);

    std::shared_ptr<RSRenderPropertyBase> waterRippleParaRenderProperty =
        std::make_shared<RSRenderProperty<RSWaterRipplePara>>(waterRippleParaProperty->Get(),
            waterRippleParaProperty->GetId(), RSRenderPropertyType::WATER_RIPPLE_PARAMS);
    renderFilter->Setter(RSUIFilterType::WATER_RIPPLE_PARAMS, waterRippleParaRenderProperty);
    return renderFilter;
}

void RSWaterRippleFilterPara::Dump(std::string& out) const
{
    out += "RSWaterRippleFilterPara:[progress:";
    auto iter = properties_.find(RSUIFilterType::WATER_RIPPLE_PROGRESS);
    if (iter != properties_.end()) {
        auto progress = std::static_pointer_cast<RSAnimatableProperty<float>>(iter->second);
        if (progress != nullptr) {
            out += std::to_string(progress->Get()) + ", ";
        } else {
            out += "nullptr, ";
        }
    }

    out += "params:(";
    iter = properties_.find(RSUIFilterType::WATER_RIPPLE_PARAMS);
    if (iter != properties_.end()) {
        auto params = std::static_pointer_cast<RSProperty<RSWaterRipplePara>>(iter->second);
        if (params != nullptr) {
            out += "waveCount: " + std::to_string(params->Get().waveCount) + ", ";
            out += "rippleCenterX: " + std::to_string(params->Get().rippleCenterX) + ", ";
            out += "rippleCenterY: " + std::to_string(params->Get().rippleCenterY) + ", ";
            out += "rippleMode: " + std::to_string(params->Get().rippleMode) + ")";
        } else {
            out += "nullptr)";
        }
    }
    out += "]";
}

} // namespace Rosen
} // namespace OHOS