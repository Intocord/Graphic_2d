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

#include "modifier_ng/appearance/rs_env_foreground_color_render_modifier.h"

#include "drawable/rs_property_drawable_utils.h"
#include "property/rs_properties.h"

namespace OHOS::Rosen::ModifierNG {
const RSEnvForegroundColorRenderModifier::LegacyPropertyApplierMap
    RSEnvForegroundColorRenderModifier::LegacyPropertyApplierMap_ = {
        // { RSPropertyType::ENV_FOREGROUND_COLOR,
        //     RSRenderModifier::PropertyApplyHelper<Color, &RSProperties::SetEnvForegroundColor> },
        // { RSPropertyType::ENV_FOREGROUND_COLOR_STRATEGY,
        //     RSRenderModifier::PropertyApplyHelper<ForegroundColorStrategyType,
        //         &RSProperties::SetEnvForegroundColorStrategy> },
    };

void RSEnvForegroundColorRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    switch (renderEnvForegroundColorStrategy_) {
        case ForegroundColorStrategyType::INVERT_BACKGROUNDCOLOR: {
            // TODO: we need to check if RSPropertyDrawableUtils::GetInvertBackgroundColor depends on RSProperties
            Color color = RSPropertyDrawableUtils::GetInvertBackgroundColor(
                canvas, renderNeedClipToBounds_, renderBoundsRect_, renderBackgroundColor_);
            canvas.SetEnvForegroundColor(color);
        }
        default: {
            // Use the renderEnvForegroundColor if no stratgy is provided
            canvas.SetEnvForegroundColor(renderEnvForegroundColor_);
        }
    }
}

void RSEnvForegroundColorRenderModifier::OnApply(RSModifierContext& context)
{
    // TODO: env foreground color onUpdate()
    // auto& drawCmdModifiers = const_cast<RSRenderContent::DrawCmdContainer&>(node.GetDrawCmdModifiers());
    // auto itr = drawCmdModifiers.find(RSModifierType::ENV_FOREGROUND_COLOR);
    // if (itr == drawCmdModifiers.end() || itr->second.empty()) {
    //     return false;
    // }
    // const auto& modifier = itr->second.back();
    // auto renderProperty = std::static_pointer_cast<RSRenderAnimatableProperty<Color>>(modifier->GetProperty());
    // stagingEnvFGColor_ = renderProperty->Get();
    // needSync_ = true;
    // return true;

    // TODO: env foreground color strategy onUpdate()
    // auto& drawCmdModifiers = const_cast<RSRenderContent::DrawCmdContainer&>(node.GetDrawCmdModifiers());
    // auto itr = drawCmdModifiers.find(RSModifierType::ENV_FOREGROUND_COLOR_STRATEGY);
    // if (itr == drawCmdModifiers.end() || itr->second.empty()) {
    //     return false;
    // }
    // const auto& modifier = itr->second.back();
    // auto property = std::static_pointer_cast<RSRenderProperty<ForegroundColorStrategyType>>(modifier->GetProperty());
    // stagingEnvFGColorStrategy_ = property->Get();
    // const auto& renderProperties = node.GetRenderProperties();
    // stagingBackgroundColor_ = renderProperties.GetBackgroundColor();
    // stagingNeedClipToBounds_ = renderProperties.GetClipToBounds();
    // stagingBoundsRect_ = renderProperties.GetBounds();
    // needSync_ = true;
    // return true;

    stagingEnvForegroundColor_ = Getter(RSPropertyType::ENV_FOREGROUND_COLOR, Color(0.0f, 0.0f, 0.0f, 1.0f));
    stagingEnvForegroundColorStrategy_ =
        Getter(RSPropertyType::ENV_FOREGROUND_COLOR_STRATEGY, ForegroundColorStrategyType::INVALID);

    // TODO: we need to figure out how to get these values
    // stagingNeedClipToBounds_;
    // stagingBackgroundColor_;

    // std::shared_ptr<RSObjAbsGeometry> boundsGeo_;
    auto boundsGeo = context.GetBoundsRect();
    stagingBoundsRect_ = { boundsGeo.GetLeft(), boundsGeo.GetTop(), boundsGeo.GetWidth(), boundsGeo.GetHeight() };
}

void RSEnvForegroundColorRenderModifier::OnSync()
{
    if (!needSync_) {
        return;
    }

    std::swap(stagingEnvForegroundColor_, renderEnvForegroundColor_);
    std::swap(stagingEnvForegroundColorStrategy_, renderEnvForegroundColorStrategy_);
    std::swap(stagingNeedClipToBounds_, renderNeedClipToBounds_);
    std::swap(stagingBackgroundColor_, renderBackgroundColor_);
    std::swap(stagingBoundsRect_, renderBoundsRect_);

    needSync_ = false;
}
} // namespace OHOS::Rosen::ModifierNG
