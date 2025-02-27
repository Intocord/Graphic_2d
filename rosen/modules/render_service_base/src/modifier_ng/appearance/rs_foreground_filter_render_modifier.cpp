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

#include "modifier_ng/appearance/rs_foreground_filter_render_modifier.h"

#include "property/rs_properties.h"

namespace OHOS::Rosen::ModifierNG {

const RSForegroundFilterRenderModifier::LegacyPropertyApplierMap
    RSForegroundFilterRenderModifier::LegacyPropertyApplierMap_ = {
        { RSPropertyType::SPHERIZE, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetSpherize> },
        { RSPropertyType::FOREGROUND_EFFECT_RADIUS,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetForegroundEffectRadius> },
        { RSPropertyType::MOTION_BLUR_PARA,
            RSRenderModifier::PropertyApplyHelper<std::shared_ptr<MotionBlurParam>, &RSProperties::SetMotionBlurPara> },
        { RSPropertyType::FLY_OUT_PARAMS,
            RSRenderModifier::PropertyApplyHelper<std::optional<RSFlyOutPara>, &RSProperties::SetFlyOutParams> },
        { RSPropertyType::FLY_OUT_DEGREE,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetFlyOutDegree> },
        { RSPropertyType::DISTORTION_K,
            RSRenderModifier::PropertyApplyHelper<std::optional<float>, &RSProperties::SetDistortionK> },
        { RSPropertyType::ATTRACTION_FRACTION,
            RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetAttractionFraction> },
        { RSPropertyType::SHADOW_MASK, RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetShadowMask> },
        { RSPropertyType::ATTRACTION_DSTPOINT,
            RSRenderModifier::PropertyApplyHelper<Vector2f, &RSProperties::SetAttractionDstPoint> }
    };

} // namespace OHOS::Rosen::ModifierNG
