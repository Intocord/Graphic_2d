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

#include "ui_effect/property/include/rs_ui_edge_light_filter.h"

#include "platform/common/rs_log.h"
#include "render/rs_render_edge_light_filter.h"
namespace OHOS {
namespace Rosen {

bool RSUIEdgeLightFilterPara::Equals(const std::shared_ptr<RSUIFilterParaBase>& other)
{
    if (other == nullptr || other->GetType() != RSUIFilterType::EDGE_LIGHT) {
            ROSEN_LOGW("RSUIEdgeLightFilterPara::Equals type NG %{public}d!",
                other == nullptr ? -1 : static_cast<int>(other->GetType()));
            return false;
    }

    // check variables
    return true;
}

void RSUIEdgeLightFilterPara::Dump(std::string& out) const
{
    out += "RSUIEdgeLightFilterPara: [";
    char buffer[UINT8_MAX] = { 0 };
    auto iter = properties_.find(RSUIFilterType::EDGE_LIGHT_DETECT_COLOR);
    if (iter != properties_.end()) {
        auto detectColor = std::static_pointer_cast<RSProperty<uint32_t>>(iter->second);
        if (detectColor) {
            sprintf_s(buffer, UINT8_MAX, "[detectColor: %d]", detectColor->Get());
            out.append(buffer);
        } else {
            out += "[detectColor: nullptr]";
        }
    }

    out += "]";
}

void RSUIEdgeLightFilterPara::SetProperty(const std::shared_ptr<RSUIFilterParaBase>& other)
{
    if (other == nullptr || other->GetType() != RSUIFilterType::EDGE_LIGHT) {
        ROSEN_LOGW("RSUIEdgeLightFilterPara::SetProperty type NG %{public}d!",
            other == nullptr ? -1 : static_cast<int>(other->GetType()));
        return;
    }

    auto edgeLightProperty = std::static_pointer_cast<RSUIEdgeLightFilterPara>(other);
    if (edgeLightProperty == nullptr) {
        ROSEN_LOGW("RSUIEdgeLightFilterPara::SetProperty edgeLightProperty NG!");
        return;
    }

    auto detectColor = edgeLightProperty->GetPropertyWithFilterType<RSProperty<Color>>(
        RSUIFilterType::EDGE_LIGHT_DETECT_COLOR);
    auto color = edgeLightProperty->GetPropertyWithFilterType<RSProperty<Color>>(RSUIFilterType::EDGE_LIGHT_COLOR);
    auto edgeThreshold = edgeLightProperty->GetPropertyWithFilterType<RSProperty<float>>(
        RSUIFilterType::EDGE_LIGHT_EDGE_THRESHOLD);
    auto edgeIntensity = edgeLightProperty->GetPropertyWithFilterType<RSAnimatableProperty<float>>(
        RSUIFilterType::EDGE_LIGHT_EDGE_INTENSITY);
    auto softThreshold = edgeLightProperty->GetPropertyWithFilterType<RSProperty<float>>(
        RSUIFilterType::EDGE_LIGHT_EDGE_SOFT_THRESHOLD);
    auto bloomLevel = edgeLightProperty->GetPropertyWithFilterType<RSProperty<int>>(
        RSUIFilterType::EDGE_LIGHT_BLOOM_LEVEL);
    auto useRawColor = edgeLightProperty->GetPropertyWithFilterType<RSProperty<bool>>(
        RSUIFilterType::EDGE_LIGHT_USE_RAW_COLOR);
    auto gradient = edgeLightProperty->GetPropertyWithFilterType<RSProperty<bool>>(
        RSUIFilterType::EDGE_LIGHT_GRADIENT);
    auto alphaProgress = edgeLightProperty->GetPropertyWithFilterType<RSAnimatableProperty<float>>(
        RSUIFilterType::EDGE_LIGHT_ALPHA_PROGRESS);
    auto addImage = edgeLightProperty->GetPropertyWithFilterType<RSProperty<bool>>(
        RSUIFilterType::EDGE_LIGHT_ADD_IMAGE);
    if (detectColor == nullptr || color == nullptr || edgeThreshold == nullptr ||
        edgeIntensity == nullptr || softThreshold == nullptr || bloomLevel == nullptr ||
        useRawColor == nullptr || gradient == nullptr || alphaProgress == nullptr ||
        addImage == nullptr) {
        ROSEN_LOGW("RSUIEdgeLightFilterPara::SetProperty null NG!");
        return;
    }

    SetDetectColor(detectColor->Get());
    SetColor(color->Get());
    SetEdgeThreshold(edgeThreshold->Get());
    SetEdgeIntensity(edgeIntensity->Get());
    SetEdgeSoftThreshold(softThreshold->Get());
    SetBloomLevel(bloomLevel->Get());
    SetUseRawColor(useRawColor->Get());
    SetGradient(gradient->Get());
    SetAlphaProgress(alphaProgress->Get());
    SetAddImage(addImage->Get());
}

void RSUIEdgeLightFilterPara::SetEdgeLight(const std::shared_ptr<EdgeLightPara>& edgeLight)
{
    if (edgeLight == nullptr) {
        return;
    }

    SetDetectColor(edgeLight->GetDetectColor());
    SetColor(edgeLight->GetColor());
    SetEdgeThreshold(edgeLight->GetEdgeThreshold());
    SetEdgeIntensity(edgeLight->GetEdgeIntensity());
    SetEdgeSoftThreshold(edgeLight->GetEdgeSoftThreshold());
    SetBloomLevel(edgeLight->GetBloomLevel());
    SetUseRawColor(edgeLight->GetUseRawColor());
    SetGradient(edgeLight->GetGradient());
    SetAlphaProgress(edgeLight->GetAlphaProgress());
    SetAddImage(edgeLight->GetAddImage());
}

void RSUIEdgeLightFilterPara::SetDetectColor(uint32_t detectColor)
{
    auto argb = Color::FromArgbInt(detectColor);
    Setter<RSProperty<Color>>(RSUIFilterType::EDGE_LIGHT_DETECT_COLOR, argb);
}

void RSUIEdgeLightFilterPara::SetColor(uint32_t color)
{
    auto argb = Color::FromArgbInt(color);
    Setter<RSProperty<Color>>(RSUIFilterType::EDGE_LIGHT_COLOR, argb);
}

void RSUIEdgeLightFilterPara::SetEdgeThreshold(float edgeThreshold)
{
    Setter<RSProperty<float>>(RSUIFilterType::EDGE_LIGHT_EDGE_THRESHOLD, edgeThreshold);
}

void RSUIEdgeLightFilterPara::SetEdgeIntensity(float edgeIntensity)
{
    Setter<RSAnimatableProperty<float>>(RSUIFilterType::EDGE_LIGHT_EDGE_INTENSITY, edgeIntensity);
}

void RSUIEdgeLightFilterPara::SetEdgeSoftThreshold(float edgeSoftThreshold)
{
    Setter<RSProperty<float>>(RSUIFilterType::EDGE_LIGHT_EDGE_SOFT_THRESHOLD, edgeSoftThreshold);
}

void RSUIEdgeLightFilterPara::SetBloomLevel(int bloomLevel)
{
    Setter<RSProperty<int>>(RSUIFilterType::EDGE_LIGHT_BLOOM_LEVEL, bloomLevel);
}

void RSUIEdgeLightFilterPara::SetUseRawColor(bool useRawColor)
{
    Setter<RSProperty<bool>>(RSUIFilterType::EDGE_LIGHT_USE_RAW_COLOR, useRawColor);
}

void RSUIEdgeLightFilterPara::SetGradient(bool gradient)
{
    Setter<RSProperty<bool>>(RSUIFilterType::EDGE_LIGHT_GRADIENT, gradient);
}

void RSUIEdgeLightFilterPara::SetAlphaProgress(float alphaProgress)
{
    Setter<RSAnimatableProperty<float>>(RSUIFilterType::EDGE_LIGHT_ALPHA_PROGRESS, useRawColor);
}

void RSUIEdgeLightFilterPara::SetAddImage(bool addImage)
{
    Setter<RSProperty<bool>>(RSUIFilterType::EDGE_LIGHT_ADD_IMAGE, addImage);
}

void RSUIEdgeLightFilterPara::SetMask(std::shared_ptr<RSUIMaskPara> mask)
{
    if (mask == nullptr) {
        ROSEN_LOGW("RSUIEdgeLightFilterPara::SetMask mask nullptr");
        return;
    }
    properties_[mask->GetType()] = mask;
}

bool RSUIEdgeLightFilterPara::SetRSRenderPropertyWithUIFilterType(RSRenderEdgeLightFilterPara& renderPara,
    RSUIFilterType uiFilterType) const
{
    auto property = GetRSProperty(uiFilterType);
    if (property == nullptr) {
        return false;
    }
    auto renderProperty = property->GetRenderProperty();
    if (renderProperty == nullptr) {
        return false;
    }
    para->Setter(uiFilterType, renderProperty);
    return true;
}

std::shared_ptr<RSRenderFilterParaBase> RSUIEdgeLightFilterPara::CreateRSRenderFilter()
{
    auto renderFilterPara = std::make_shared<RSRenderEdgeLightFilterPara>(id_, maskType_);
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_DETECT_COLOR)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter detectColor set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_COLOR)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter color set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_EDGE_THRESHOLD)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter edgeThreshold set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_EDGE_INTENSITY)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter edgeIntensity set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_EDGE_SOFT_THRESHOLD)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter edgeSoftThreshold set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_BLOOM_LEVEL)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter bloomLevel set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_USE_RAW_COLOR)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter useRawColor set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_GRADIENT)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter gradient set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_ALPHA_PROGRESS)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter alphaProgress set failed");
        return nullptr;
    }
    
    if (!SetRSRenderPropertyWithUIFilterType(*renderFilterPara, EDGE_LIGHT_ADD_IMAGE)) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilter addImage set failed");
        return nullptr;
    }

    return renderFilterPara;
}

std::vector<std::shared_ptr<RSPropertyBase>> RSUIEdgeLightFilterPara::GetLeafProperties()
{
    std::vector<std::shared_ptr<RSPropertyBase>> out;
    for (auto& [k, v] : properties_) {
        out.emplace_back(v);
    }
    return out;
}

std::shared_ptr<RSUIMaskPara> RSUIEdgeLightFilterPara::CreateMask(RSUIFilterType type)
{
    switch (type) {
        case RSUIFilterType::RIPPLE_MASK: {
            return std::make_shared<RSUIRippleMaskPara>();
        }
        default:
            return nullptr;
    }
}
} // namespace Rosen
} // namespace OHOS