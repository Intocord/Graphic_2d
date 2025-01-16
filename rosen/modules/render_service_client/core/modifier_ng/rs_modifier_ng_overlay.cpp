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

#include "modifier_ng/rs_modifier_ng_overlay.h"

namespace OHOS::Rosen::ModifierNG {
// ===========================================================================
// RSBorderModifier
void RSBorderModifier::SetBorderColor(uint32_t colorValue)
{
    Setter(RSPropertyType::BORDER_COLOR, colorValue);
}
void RSBorderModifier::SetBorderColor(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom)
{
    Setter(RSPropertyType::BORDER_COLOR, Vector4<uint32_t>(left, top, right, bottom));
}
void RSBorderModifier::SetBorderColor(const Vector4<Color>& color)
{
    Setter(RSPropertyType::BORDER_COLOR, color);
}
void RSBorderModifier::SetBorderWidth(float width)
{
    SetBorderWidth(width, width, width, width);
}
void RSBorderModifier::SetBorderWidth(float left, float top, float right, float bottom)
{
    Setter(RSPropertyType::BORDER_WIDTH, Vector4f(left, top, right, bottom));
}
void RSBorderModifier::SetBorderWidth(const Vector4f& width)
{
    Setter(RSPropertyType::BORDER_WIDTH, width);
}
void RSBorderModifier::SetBorderStyle(uint32_t styleValue)
{
    SetBorderStyle(styleValue, styleValue, styleValue, styleValue);
}
void RSBorderModifier::SetBorderStyle(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom)
{
    Setter<RSProperty>(RSPropertyType::BORDER_STYLE, Vector4<uint32_t>(left, top, right, bottom));
}
void RSBorderModifier::SetBorderStyle(const Vector4<BorderStyle>& style)
{
    SetBorderStyle(static_cast<uint32_t>(style.x_), static_cast<uint32_t>(style.y_), static_cast<uint32_t>(style.z_),
        static_cast<uint32_t>(style.w_));
}
void RSBorderModifier::SetBorderDashWidth(const Vector4f& dashWidth)
{
    Setter(RSPropertyType::BORDER_DASH_WIDTH, dashWidth);
}
void RSBorderModifier::SetBorderDashGap(const Vector4f& dashGap)
{
    Setter(RSPropertyType::BORDER_DASH_GAP, dashGap);
}
} // namespace OHOS::Rosen::ModifierNG