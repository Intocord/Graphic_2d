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

#include "render/rs_render_variable_radius_blur_filter.h"
#include "ge_visual_effect.h"
#include "ge_visual_effect_container.h"
#include "platform/common/rs_log.h"
#include "render/rs_render_mask.h"
#include "render/rs_render_pixek_map_mask.h"
#include "render/rs_render_ripple_mask.h"
#include "render/rs_shader_mask.h"


namespace OHOS {
namespace Rosen {

void RSRenderVariableRadiusBlurFilterPara::GetDescription(std::string& out) const
{
    out += "RSRenderVariableRadiusBlurFilterPara::[maskType_:" + std::to_string(static_cast<int>(maskType_)) + "]";
}

std::shared_ptr<RSRenderPropertyBase> RSRenderVariableRadiusBlurFilterPara::CreateRenderProperty(RSUIFilterType type)
{
    switch (type)
    {
        case RSUIFilterType::PIXEL_MAP_MASK : {
            return std::make_shared<RSRenderPixelMapMaskPara>(0)
        }
        case RSUIFilterType::RIPPLE_MASK : {
            return std::make_shared<RSRenderRippleMaskPara>(0)
        }
        case RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS : {
            return std::make_shared<RSRenderAnimatableProperty<float>>()
        }
        default: {
            ROSEN_LOGD("RSRenderVariableRadiusBlurFilterPara::CreateRenderPropery nullptr");
            return nullptr;
        }
    }
}

bool RSRenderSoundWaveFilterPara::WriteToParcel(Parcel& parcel)
{
    ROSEN_LOGD("RSRenderVariableRadiusBlurFilterPara::WriteToParcel %{public}d %{public}d %{public}d",
        static_cast<int>(id_), static_cast<int>(type_), static_cast<int>(modifierType_));

    if (!RSMarshallingHelper::Marshalling(parcel, id_) ||
        !RSMarshallingHelper::Marshalling(parcel, static_cast<int16_t>(type_)) ||
        !RSMarshallingHelper::Marshalling(parcel, static_cast<int16_t>(modifierType_))) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::WriteToParcel type Error");
        return false;
    }

    auto maskProperty = GetRenderPropert(maskType_);
    if (maskProperty == nullptr) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::WriteToParcel empty mask");
        return false;
    }
    auto mask = std::static_pointer_cast<RSRenderMaskPara>(maskProperty);
    if (mask == nullptr || !RSMarshallingHelper::Marshalling(parcel, maskType_) || !mask->WriteToParcel(parcel)) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::WriteToParcel mask error");
        return false;
    }

    auto radiusProperty = GetRenderPropert(RSUIFilterType::VARIABLE_RADIUS_BLUR);
    if (radiusProperty == nullptr) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::WriteToParcel empty radius");
        return false;
    }
    if (!RSMarshallingHelper::Marshalling(parcel, RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS) ||
        !RSRenderPropertyBase::Marshalling(parcel, radiusProperty)) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::WriteToParcel radius error");
        return false;
    }
    
    return true;
}

bool RSRenderSoundWaveFilterPara::ReadFromParcel(Parcel& parcel)
{
    ROSEN_LOGD("RSRenderVariableRadiusBlurFilterPara::ReadFromParcel %{public}d %{public}d %{public}d",
        static_cast<int>(id_), static_cast<int>(type_), static_cast<int>(modifierType_));

    if (!RSMarshallingHelper::Unmarshalling(parcel, id_) ||
        !RSMarshallingHelper::Unmarshalling(parcel, type) ||
        !RSMarshallingHelper::Unmarshalling(parcel, modifierType)) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::ReadFromParcel type Error");
        return false;
    }
    
    if (!RSMarshallingHelper::Unmarshalling(parcel, maskType_)) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::ReadFromParcel maskType Error");
        return false;
    }
    auto property = CreateRenderProperty(maskType_);
    if (property == nullptr) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::ReadFromParcel empty mask, maskType: %{public}d",
            static_cast<int>(maskType_));
        return false;
    }
    std::shared_ptr<RSRenderFilterParaBase> maskProperty = std::static_pointer_cast<RSRenderFilterParaBase>(property);
    if (maskProperty == nullptr || !maskProperty->ReadFromParcel(parcel)) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::ReadFromParcel mask Error");
        return false;
    }
    property = CreateRenderProperty(RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS);
    if (RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS != realType ||
        !RSRenderPropertyBase::Unmarshalling(parcel, property)) {
        ROSEN_LOGE("RSRenderVariableRadiusBlurFilterPara::ReadFromParcel read Error: %{public}d",
            static_assert<int>(RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS));
        return false;        
    }
    Setter(RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS, property);
    return true;
}

std::vector<std::shared_ptr<RSRenderPropertyBase>> RSRenderVariableRadiusBlurFilterPara::GetLeafRenderProperties()
{
    std::vector<std::shared_ptr<RSRenderPropertyBase>> out;
    if (maskType_ != RSUIFilterType::NONE) {
        auto mask = std::static_pointer_cast<RSRenderMaskPara>(GetRenderPropert(maskType_));
        if (mask == nullptr) {
            ROSEN_LOGE(
                "RSRenderVariableRadiusBlurFilterPara::GetLeafRenderProperties mask not found, maskType: %{public}d",
                static_cast<int>(maskType_));
                return {};
        }
        out = mask->GetLeafRenderProperties();
    }

    auto value = GetRenderPropert(RSUIFilterType::VARIABLE_RADIUS_BLUR);
    if (value != nullptr) {
        out.emplace_back(value);
    }
    return out;
}

std::shared_ptr<RSRenderMaskPara> RSRenderVariableRadiusBlurFilterPara::GetRenderMask()
{
    auto property = GetRenderPropert(maskType_);
    if (property == nullptr) {
        return nullptr;
    }
    return std::static_pointer_cast<RSRenderMaskPara>(property);
}

bool RSRenderVariableRadiusBlurFilterPara::ParseFilterValues()
{
    auto variableRadiusBlurMask = std::static_pointer_cast<RSRenderMaskPara>(
        GetRenderPropert(GetMaskType()));
    auto variableRadiusBlurRadius = std::static_pointer_cast<RSRenderProperty<float>>(
        GetRenderPropert(RSUIFilterType::VARIABLE_RADIUS_BLUR_RADIUS));
    if (!variableRadiusBlurMask || !variableRadiusBlurRadius) {
        ROSEN_LOGE("RSProperties::GenerateRenderFilterVariableRadiusBlur GetRenderPropert has some nullptr.");
        return false;
    }
    mask_ = std::make_shared<RSShaderMask>(variableRadiusBlurMask);
    blurRadius_ = variableRadiusBlurMask->Get();

#ifndef ENABLE_M133_SKIA
    const auto hashFunc = SkOpts::hash;
#else
    const auto hashFunc = SkChecksum::Hash32;
#endif
    if (mask_) {
        auto maskHash = mask_->Hash();
        hash_ = hashFunc(&blurRadius_, sizeof(maskHash), hash_);
    }
    hash_ = hashFunc(&blurRadius_, sizeof(blurRadius_), hash_);
    return true;
}

void RSRenderVariableRadiusBlurFilterPara::GenerateGEVisualEffect(
    std::shared_ptr<Drawing::GEVisualEffectContainer> visualEffectContainer)
{
    if (visualEffectContainer == nullptr) {
        return;
    }
    if (mask_ == nullptr) {
        ROSEN_LOGW("RSRenderVariableRadiusBlurFilterPara::GenerateGEVisualEffect mask_ is nullptr.");
    }

    auto variableRadiusBlurShaderFilter = std::make_shared<Drawing::GEVisualEffect>(
        Drawing::GE_FILTER_VARIABLE_RADIUS_BLUR, Drawing::DrawingPaintType::BRUSH);
    variableRadiusBlurShaderFilter->SetParam(Drawing::GE_FILTER_VARIABLE_RADIUS_BLUR_MASK,
        mask_ != nullptr ? mask_->GenerateGEShaderMask() : nullptr);
    variableRadiusBlurShaderFilter->SetParam(Drawing::GE_FILTER_VARIABLE_RADIUS_BLUR_RADIUS, blurRadius_);
    visualEffectContainer->AddToChainedFilter(variableRadiusBlurShaderFilter);
}

const std::shared_ptr<Rosen::RSShaderMask>& RSRenderVariableRadiusBlurFilterPara::GetMask() const {
    return mask_;
}
} // namespace Rosen
} // namespace OHOS