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
void RSBorderModifier::SetBorderColor(const Vector4<Color>& color)
{
    Setter(RSPropertyType::BORDER_COLOR, color);
}
const Vector4<Color> RSBorderModifier::GetBorderColor() const
{
    return Getter(RSPropertyType::BORDER_COLOR, Vector4<Color>(RgbPalette::Transparent()));
}
void RSBorderModifier::SetBorderWidth(const Vector4f& width)
{
    Setter(RSPropertyType::BORDER_WIDTH, width);
}
const Vector4f RSBorderModifier::GetBorderWidth() const
{
    return Getter(RSPropertyType::BORDER_WIDTH, Vector4f(0.f));
}
void RSBorderModifier::SetBorderStyle(const Vector4<BorderStyle>& style)
{
    Setter<RSProperty>(RSPropertyType::BORDER_STYLE, style);
}
const Vector4<BorderStyle> RSBorderModifier::GetBorderStyle() const
{
    return Getter(RSPropertyType::BORDER_STYLE, Vector4<BorderStyle>(BorderStyle::NONE));
}
void RSBorderModifier::SetBorderDashWidth(const Vector4f& dashWidth)
{
    Setter(RSPropertyType::BORDER_DASH_WIDTH, dashWidth);
}
const Vector4f RSBorderModifier::GetBorderDashWidth() const
{
    return Getter(RSPropertyType::BORDER_DASH_WIDTH, Vector4f(0.f));
}
void RSBorderModifier::SetBorderDashGap(const Vector4f& dashGap)
{
    Setter(RSPropertyType::BORDER_DASH_GAP, dashGap);
}
const Vector4f RSBorderModifier::GetBorderDashGap() const
{
    return Getter(RSPropertyType::BORDER_DASH_GAP, Vector4f(0.f));
}
} // namespace OHOS::Rosen::ModifierNG