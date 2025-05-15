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
#include "ui_effect/mask/include/mask_para.h"
#include "modifier/rs_render_property.h"
#include "platform/common/rs_log.h"
#include "render/rs_mask.h"
#include "render/rs_render_edge_light_filter.h"
#include "render/rs_render_filter_base.h"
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
    auto iter = properties_.find(RSUIFilterType::EDGE_LIGHT_ALPHA);
    if (iter != properties_.end()) {
        auto alpha = std::static_pointer_cast<RSAnimatableProperty<float>>(iter->second);
        if (alpha) {
            sprintf_s(buffer, UINT8_MAX, "[alpha: %f]", alpha->Get());
            out.append(buffer);
        } else {
            out += "[alpha: nullptr]";
        }
    }

    iter = properties_.find(RSUIFilterType::EDGE_LIGHT_COLOR);
    if (iter != properties_.end()) {
        auto color = std::static_pointer_cast<RSAnimatableProperty<Vector4f>>(iter->second);
        if (color) {
            sprintf_s(buffer, UINT8_MAX, "[color: argb[%f, %f, %f, %f]]",
                color->Get().x_, color->Get().y_, color->Get().z_, color->Get().w_);
            out.append(buffer);
        } else {
            out += "[alpha: nullptr]";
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

    auto alpha = edgeLightProperty->GetPropertyWithFilterType<RSAnimatableProperty<float>>(
        RSUIFilterType::EDGE_LIGHT_ALPHA);
    auto color = edgeLightProperty->GetPropertyWithFilterType<RSAnimatableProperty<Vector4f>>(
        RSUIFilterType::EDGE_LIGHT_COLOR);
    if (alpha == nullptr || color == nullptr) {
        ROSEN_LOGW("RSUIEdgeLightFilterPara::SetProperty null NG!");
        return;
    }

    SetAlpha(alpha->Get());
    SetColor(color->Get());
    auto mask = edgeLightProperty->GetRSProperty(maskType_);
    if (mask == nullptr) {
        return;
    }
    auto uiMaskPara = std::static_pointer_cast<RSUIMaskPara>(mask);

    auto oldMask = GetRSProperty(maskType_);
    if (oldMask == nullptr) {
        SetMask(uiMaskPara);
    } else {
        auto oldUIMaskPara = std::static_pointer_cast<RSUIMaskPara>(oldMask);
        oldUIMaskPara->SetProperty(uiMaskPara);
    }
}

void RSUIEdgeLightFilterPara::SetEdgeLight(const std::shared_ptr<EdgeLightPara>& edgeLight)
{
    if (edgeLight == nullptr) {
        return;
    }

    SetAlpha(edgeLight->GetAlpha());
    SetColor(edgeLight->GetColor());

    auto maskPara = edgeLight->GetMask();
    if (maskPara == nullptr) {
        return;
    }
    maskType_ = RSUIMaskPara::ConvertMaskType(maskPara->GetMaskParaType());
    std::shared_ptr<RSUIMaskPara> maskProperty = CreateMask(maskType_);
    if (maskProperty == nullptr) {
        return;
    }
    maskProperty->SetPara(maskPara);
    SetMask(maskProperty);
}

void RSUIEdgeLightFilterPara::SetAlpha(float alpha)
{
    Setter<RSAnimatableProperty<float>>(RSUIFilterType::EDGE_LIGHT_ALPHA, alpha);
}

void RSUIEdgeLightFilterPara::SetColor(Vector4f color)
{
    Setter<RSAnimatableProperty<Vector4f>>(RSUIFilterType::EDGE_LIGHT_COLOR, color);
}

void RSUIEdgeLightFilterPara::SetMask(std::shared_ptr<RSUIMaskPara> mask)
{
    if (mask == nullptr) {
        ROSEN_LOGW("RSUIEdgeLightFilterPara::SetMask mask nullptr");
        return;
    }
    properties_[mask->GetType()] = mask;
}

bool RSUIEdgeLightFilterPara::CreateRSRenderFilterAlpha(std::shared_ptr<RSRenderEdgeLightFilterPara> frProperty)
{
    // para:EDGE_LIGHT_ALPHA
    auto alpha = std::static_pointer_cast<RSAnimatableProperty<float>>(
        GetRSProperty(RSUIFilterType::EDGE_LIGHT_ALPHA));
    if (alpha == nullptr) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilterAlpha not found EDGE_LIGHT_ALPHA");
        return false;
    }

    auto renderAlpha = std::make_shared<RSRenderAnimatableProperty<float>>(
        alpha->Get(), alpha->GetId(), RSRenderPropertyType::PROPERTY_FLOAT);
    frProperty->Setter(RSUIFilterType::EDGE_LIGHT_ALPHA, renderAlpha);
    return true;
}

bool RSUIEdgeLightFilterPara::CreateRSRenderFilterColor(std::shared_ptr<RSRenderEdgeLightFilterPara> frProperty)
{
    // para:EDGE_LIGHT_COLOR
    auto color = std::static_pointer_cast<RSAnimatableProperty<Vector4f>>(
        GetRSProperty(RSUIFilterType::EDGE_LIGHT_COLOR));
    if (color == nullptr) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilterColor not found EDGE_LIGHT_COLOR");
        return false;
    }

    auto renderColor = std::make_shared<RSRenderAnimatableProperty<Vector4f>>(
        color->Get(), color->GetId(), RSRenderPropertyType::PROPERTY_VECTOR4F);
    frProperty->Setter(RSUIFilterType::EDGE_LIGHT_COLOR, renderColor);
    return true;
}

bool RSUIEdgeLightFilterPara::CreateRSRenderFilterMask(std::shared_ptr<RSRenderEdgeLightFilterPara> frProperty)
{
    if (maskType_ == RSUIFilterType::NONE) {
        return true;
    }
    auto mask = std::static_pointer_cast<RSUIMaskPara>(GetRSProperty(maskType_));
    if (mask == nullptr) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilterMask not found mask");
        return false;
    }
    auto maskProperty = mask->CreateRSRenderFilter();
    if (maskProperty == nullptr) {
        ROSEN_LOGE("RSUIEdgeLightFilterPara::CreateRSRenderFilterMask not found mask render");
        return false;
    }
    frProperty->Setter(maskType_, maskProperty);
    return true;
}

std::shared_ptr<RSRenderFilterParaBase> RSUIEdgeLightFilterPara::CreateRSRenderFilter()
{
    auto frProperty = std::make_shared<RSRenderEdgeLightFilterPara>(id_, maskType_);
    if (!CreateRSRenderFilterAlpha(frProperty) ||
        !CreateRSRenderFilterColor(frProperty) ||
        !CreateRSRenderFilterMask(frProperty)) {
        return nullptr;
    }

    return frProperty;
}

std::vector<std::shared_ptr<RSPropertyBase>> RSUIEdgeLightFilterPara::GetLeafProperties()
{
    std::vector<std::shared_ptr<RSPropertyBase>> out;
    if (maskType_ != RSUIFilterType::NONE) {
        auto mask = std::static_pointer_cast<RSUIMaskPara>(GetRSProperty(maskType_));
        if (mask == nullptr) {
            ROSEN_LOGE("RSUIEdgeLightFilterPara::GetLeafProperties not found mask");
            return {};
        }
        out = mask->GetLeafProperties();
    }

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