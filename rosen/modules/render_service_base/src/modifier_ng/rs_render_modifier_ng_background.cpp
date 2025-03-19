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

#include "drawable/rs_property_drawable_utils.h"
#include "modifier_ng/rs_render_modifier_utils.h"
#include "pipeline/rs_recording_canvas.h"
#include "property/rs_properties.h"
#include "property/rs_properties_painter.h"

namespace OHOS::Rosen::ModifierNG {

// void RSTransitionStyleRenderModifier::onApply(RSModifierContext& context) {}

// void RSBackgroundStyleRenderModifier::onApply(RSModifierContext& context) {}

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

const RSBackgroundStyleRenderModifier::LegacyPropertyApplierMap
    RSBackgroundStyleRenderModifier::LegacyPropertyApplierMap_ = {

    };

} // namespace OHOS::Rosen::ModifierNG
