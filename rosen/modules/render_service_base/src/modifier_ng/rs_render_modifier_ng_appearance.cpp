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

#include "modifier_ng/rs_render_modifier_ng_appearance.h"

#include "property/rs_properties.h"

namespace OHOS::Rosen::ModifierNG {

const RSMaskRenderModifier::LegacyPropertyApplierMap RSMaskRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::MASK, RSRenderModifier::PropertyApplyHelper<std::shared_ptr<RSMask>, &RSProperties::SetMask> },

};

const RSTransitionStyleRenderModifier::LegacyPropertyApplierMap
    RSTransitionStyleRenderModifier::LegacyPropertyApplierMap_ = {

    };

const RSOutlineRenderModifier::LegacyPropertyApplierMap RSOutlineRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::OUTLINE_COLOR,
        RSRenderModifier::PropertyApplyHelper<Vector4<Color>, &RSProperties::SetOutlineColor> },
    { RSPropertyType::OUTLINE_WIDTH, RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetOutlineWidth> },
    { RSPropertyType::OUTLINE_STYLE,
        RSRenderModifier::PropertyApplyHelper<Vector4<uint32_t>, &RSProperties::SetOutlineStyle> },
    { RSPropertyType::OUTLINE_DASH_WIDTH,
        RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetOutlineDashWidth> },
    { RSPropertyType::OUTLINE_DASH_GAP,
        RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetOutlineDashGap> },
    { RSPropertyType::OUTLINE_RADIUS,
        RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetOutlineRadius> },

};

const RSShadowRenderModifier::LegacyPropertyApplierMap RSShadowRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::SHADOW_COLOR, RSRenderModifier::PropertyApplyHelper<Color, &RSProperties::SetShadowColor> },
    { RSPropertyType::SHADOW_OFFSET_X, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetShadowOffsetX> },
    { RSPropertyType::SHADOW_OFFSET_Y, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetShadowOffsetY> },
    { RSPropertyType::SHADOW_ALPHA, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetShadowAlpha> },
    { RSPropertyType::SHADOW_ELEVATION,
        RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetShadowElevation> },
    { RSPropertyType::SHADOW_RADIUS, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetShadowRadius> },
    { RSPropertyType::SHADOW_PATH,
        RSRenderModifier::PropertyApplyHelper<std::shared_ptr<RSPath>, &RSProperties::SetShadowPath> },
    { RSPropertyType::SHADOW_MASK, RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetShadowMask> },
    { RSPropertyType::SHADOW_COLOR_STRATEGY,
        RSRenderModifier::PropertyApplyHelper<int, &RSProperties::SetShadowColorStrategy> },
    { RSPropertyType::SHADOW_IS_FILLED, RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetShadowIsFilled> },
};

} // namespace OHOS::Rosen::ModifierNG
