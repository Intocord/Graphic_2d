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

#include "modifier_ng/rs_render_modifier_ng_background.h"
#include "pipeline/rs_canvas_drawing_render_node.h"

#include "property/rs_properties.h"

namespace OHOS::Rosen::ModifierNG {

// void RSMaskRenderModifier::onApply(RSModifierContext& context) {}

// void RSTransitionStyleRenderModifier::onApply(RSModifierContext& context) {}

// void RSOutlineRenderModifier::onApply(RSModifierContext& context) {}

// void RSShadowRenderModifier::onApply(RSModifierContext& context) {}

// void RSBackgroundColorRenderModifier::onApply(RSModifierContext& context) {}

// void RSBackgroundShaderRenderModifier::onApply(RSModifierContext& context) {}

// void RSBackgroundImageRenderModifier::onApply(RSModifierContext& context) {}

// void RSBackgroundFilterRenderModifier::onApply(RSModifierContext& context) {}

// void RSBackgroundStyleRenderModifier::onApply(RSModifierContext& context) {}

const RSBackgroundColorRenderModifier::LegacyPropertyApplierMap
    RSBackgroundColorRenderModifier::LegacyPropertyApplierMap_ = {
        { RSPropertyType::BACKGROUND_COLOR,
            RSRenderModifier::PropertyApplyHelper<Color, &RSProperties::SetBackgroundColor> },
        { RSPropertyType::BG_BRIGHTNESS_RATES,
            RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetBgBrightnessRates> },
        { RSPropertyType::BG_BRIGHTNESS_SATURATION,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBgBrightnessSaturation> },
        { RSPropertyType::BG_BRIGHTNESS_POSCOEFF,
            RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetBgBrightnessPosCoeff> },
        { RSPropertyType::BG_BRIGHTNESS_NEGCOEFF,
            RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetBgBrightnessNegCoeff> },
        { RSPropertyType::BG_BRIGHTNESS_FRACTION,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBgBrightnessFract> },
    };

const RSBackgroundShaderRenderModifier::LegacyPropertyApplierMap
    RSBackgroundShaderRenderModifier::LegacyPropertyApplierMap_ = {

    };

const RSBackgroundImageRenderModifier::LegacyPropertyApplierMap
    RSBackgroundImageRenderModifier::LegacyPropertyApplierMap_ = {
        { RSPropertyType::BG_IMAGE,
            RSRenderModifier::PropertyApplyHelper<std::shared_ptr<RSImage>, &RSProperties::SetBgImage> },
        { RSPropertyType::BG_IMAGE_INNER_RECT,
            RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetBgImageInnerRect> },
        { RSPropertyType::BG_IMAGE_WIDTH,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBgImageWidth> },
        { RSPropertyType::BG_IMAGE_HEIGHT,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBgImageHeight> },
        { RSPropertyType::BG_IMAGE_POSITION_X,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBgImagePositionX> },
        { RSPropertyType::BG_IMAGE_POSITION_Y,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBgImagePositionY> },
    };

const RSBackgroundFilterRenderModifier::LegacyPropertyApplierMap
    RSBackgroundFilterRenderModifier::LegacyPropertyApplierMap_ = {
        { RSPropertyType::SYSTEMBAREFFECT,
            RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetSystemBarEffect> },
        { RSPropertyType::WATER_RIPPLE_PROGRESS,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetWaterRippleProgress> },
        { RSPropertyType::WATER_RIPPLE_PARAMS, RSRenderModifier::PropertyApplyHelper<std::optional<RSWaterRipplePara>,
                                                   &RSProperties::SetWaterRippleParams> },
        { RSPropertyType::MAGNIFIER_PARA, RSRenderModifier::PropertyApplyHelper<std::shared_ptr<RSMagnifierParams>,
                                              &RSProperties::SetMagnifierParams> },
        { RSPropertyType::BACKGROUND_BLUR_RADIUS,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBackgroundBlurRadius> },
        { RSPropertyType::BACKGROUND_BLUR_SATURATION,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBackgroundBlurSaturation> },
        { RSPropertyType::BACKGROUND_BLUR_BRIGHTNESS,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBackgroundBlurBrightness> },
        { RSPropertyType::BACKGROUND_BLUR_MASK_COLOR,
            RSRenderModifier::PropertyApplyHelper<Color, &RSProperties::SetBackgroundBlurMaskColor> },
        { RSPropertyType::BACKGROUND_BLUR_COLOR_MODE,
            RSRenderModifier::PropertyApplyHelper<int, &RSProperties::SetBackgroundBlurColorMode> },
        { RSPropertyType::BACKGROUND_BLUR_RADIUS_X,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBackgroundBlurRadiusX> },
        { RSPropertyType::BACKGROUND_BLUR_RADIUS_Y,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetBackgroundBlurRadiusY> },
    };

const RSUseEffectRenderModifier::LegacyPropertyApplierMap RSUseEffectRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::USE_EFFECT, RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetUseEffect> },
    { RSPropertyType::USE_EFFECT_TYPE, RSRenderModifier::PropertyApplyHelper<int, &RSProperties::SetUseEffectType> },
};

const RSDynamicLightUpRenderModifier::LegacyPropertyApplierMap
    RSDynamicLightUpRenderModifier::LegacyPropertyApplierMap_ = {
        { RSPropertyType::DYNAMIC_LIGHT_UP_RATE,
            RSRenderModifier::PropertyApplyHelper<std::optional<float>, &RSProperties::SetDynamicLightUpRate> },
        { RSPropertyType::DYNAMIC_LIGHT_UP_DEGREE,
            RSRenderModifier::PropertyApplyHelper<std::optional<float>, &RSProperties::SetDynamicLightUpDegree> },
    };

const RSBackgroundStyleRenderModifier::LegacyPropertyApplierMap
    RSBackgroundStyleRenderModifier::LegacyPropertyApplierMap_ = {

    };

void RSBackgroundStyleRenderModifier::onApply(RSModifierContext& context)
{
    auto node = target_.lock();
    if (node->GetType() == RSRenderNodeType::CANVAS_DRAWING_NODE) {
        needClearOp_ = true;
    }
    stagingIsCanvasNode_ = node->IsInstanceOf<RSCanvasRenderNode>() &&
        !node->IsInstanceOf<RSCanvasDrawingRenderNode>();
    stagingGravity_ = context.frameGravity_;
    stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::BACKGROUND_STYLE, nullptr);
    needSync_ = true;
}

} // namespace OHOS::Rosen::ModifierNG
