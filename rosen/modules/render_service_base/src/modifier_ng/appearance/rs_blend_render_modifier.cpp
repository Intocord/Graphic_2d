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

#include "modifier_ng/appearance/rs_blend_render_modifier.h"

#include "common/rs_optional_trace.h"
#include "drawable/rs_property_drawable_utils.h"
#include "property/rs_properties.h"
#include "property/rs_properties_def.h"

namespace OHOS::Rosen::ModifierNG {
constexpr int TRACE_LEVEL_TWO = 2;

const RSBlendRenderModifier::LegacyPropertyApplierMap RSBlendRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::COLOR_BLEND_MODE, RSRenderModifier::PropertyApplyHelper<int, &RSProperties::SetColorBlendMode> },
    { RSPropertyType::COLOR_BLEND_APPLY_TYPE,
        RSRenderModifier::PropertyApplyHelper<int, &RSProperties::SetColorBlendApplyType> },
    { RSPropertyType::FG_BRIGHTNESS_RATES,
        RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetFgBrightnessRates> },
    { RSPropertyType::FG_BRIGHTNESS_SATURATION,
        RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetFgBrightnessSaturation> },
    { RSPropertyType::FG_BRIGHTNESS_POSCOEFF,
        RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetFgBrightnessPosCoeff> },
    { RSPropertyType::FG_BRIGHTNESS_NEGCOEFF,
        RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetFgBrightnessNegCoeff> },
    { RSPropertyType::FG_BRIGHTNESS_FRACTION,
        RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetFgBrightnessFract> }
};

void RSBlendRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    // TODO
}

/*
 * Protected Methods
 */
void RSBlendRenderModifier::OnApply(RSModifierContext& context)
{
    stagingColorBlendMode_ = Getter(RSPropertyType::COLOR_BLEND_MODE, 0);
    stagingColorBlendApplyType_ = Getter(RSPropertyType::COLOR_BLEND_APPLY_TYPE, 0);

    if (stagingFgBrightnessParams_.has_value()) {
        stagingFgBrightnessParams_ = std::make_optional<RSDynamicBrightnessPara>();
    }
    stagingFgBrightnessParams_->rates_ = Getter(RSPropertyType::FG_BRIGHTNESS_RATES, Vector4f());
    stagingFgBrightnessParams_->saturation_ = Getter(RSPropertyType::FG_BRIGHTNESS_SATURATION, 0.0f);
    stagingFgBrightnessParams_->posCoeff_ = Getter(RSPropertyType::FG_BRIGHTNESS_POSCOEFF, Vector4f());
    stagingFgBrightnessParams_->negCoeff_ = Getter(RSPropertyType::FG_BRIGHTNESS_NEGCOEFF, Vector4f());
    stagingFgBrightnessParams_->fraction_ = Getter(RSPropertyType::FG_BRIGHTNESS_FRACTION, 1.0f);

    auto GetFgBrightnessDescription = [&](const std::optional<RSDynamicBrightnessPara>& fgParams) -> std::string {
        if (fgParams.has_value() == false) {
            return "";
        }

        std::string description = "ForegroundBrightness, cubicCoeff: " + std::to_string(fgParams->rates_.x_) +
                                  ", quadCoeff: " + std::to_string(fgParams->rates_.y_) +
                                  ", rate: " + std::to_string(fgParams->rates_.z_) +
                                  ", lightUpDegree: " + std::to_string(fgParams->rates_.w_) +
                                  ", saturation: " + std::to_string(fgParams->saturation_) +
                                  ", fgBrightnessFract: " + std::to_string(fgParams->fraction_);
        return description;
    };

    if (stagingFgBrightnessParams_.has_value() && stagingFgBrightnessParams_->IsValid()) {
        if (Rosen::RSSystemProperties::GetDebugTraceLevel() >= TRACE_LEVEL_TWO) {
            stagingPropertyDescription_ = GetFgBrightnessDescription(stagingFgBrightnessParams_);
        }
        stagingBlender_ = RSPropertyDrawableUtils::MakeDynamicBrightnessBlender(stagingFgBrightnessParams_.value());
        stagingIsDangerous_ = false;
    } else if (stagingColorBlendMode_ && stagingColorBlendMode_ != static_cast<int>(RSColorBlendMode::NONE)) {
        if (Rosen::RSSystemProperties::GetDebugTraceLevel() >= TRACE_LEVEL_TWO) {
            stagingPropertyDescription_ = "BlendMode, blendMode: " + std::to_string(stagingColorBlendMode_) +
                                          " blendApplyType: " + std::to_string(stagingColorBlendApplyType_);
        }
        // map blendMode to Drawing::BlendMode and convert to Blender
        stagingBlender_ =
            Drawing::Blender::CreateWithBlendMode(static_cast<Drawing::BlendMode>(stagingColorBlendMode_ - 1));
        stagingIsDangerous_ =
            RSPropertyDrawableUtils::IsDangerousBlendMode(stagingColorBlendMode_ - 1, stagingColorBlendApplyType_);
    } else {
        // TODO: log
    }
}

void RSBlendRenderModifier::OnSync()
{
    if (!needSync_) {
        return;
    }

    std::swap(stagingColorBlendMode_, renderColorBlendMode_);
    std::swap(stagingColorBlendApplyType_, renderColorBlendApplyType_);
    std::swap(stagingFgBrightnessParams_, renderFgBrightnessParams_);
    renderBlender_.reset();
    std::swap(stagingBlender_, renderBlender_);
    std::swap(stagingPropertyDescription_, renderPropertyDescription_);
    std::swap(stagingIsDangerous_, renderIsDangerous_);
    needSync_ = false;
}
} // namespace OHOS::Rosen::ModifierNG
