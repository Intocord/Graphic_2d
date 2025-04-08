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

#include "modifier_ng/geometry/rs_frame_modifier.h"

#include <memory>
#include <optional>

#include "rs_frame_modifier.h"
#include "modifier_ng/rs_modifier_ng.h"

namespace OHOS::Rosen::ModifierNG {
void RSFrameModifier::SetFrame(Vector4f frame)
{
    Setter(RSPropertyType::FRAME, frame);
}

void RSFrameModifier::SetFrameGravity(const Gravity& gravity)
{
    Setter<RSProperty, Gravity>(RSPropertyType::FRAME_GRAVITY, gravity);
}

// void RSFrameModifier::SetFrameSize(Vector2f size) {
//     Setter(RSPropertyType::FRAME_SIZE, size);
// }

// void RSFrameModifier::SetFrameWidth(float width) {
//     Setter(RSPropertyType::FRAME_WIDTH, width);
// }

// void RSFrameModifier::SetFrameHeight(float height) {
//     Setter(RSPropertyType::FRAME_HEIGHT, height);
// }

// void RSFrameModifier::SetFramePosition(Vector2f position) {
//     Setter(RSPropertyType::FRAME_POSITION, position);
// }

// void RSFrameModifier::SetFramePositionX(float positionX) {
//     Setter(RSPropertyType::FRAME_POSITION_X, positionX);
// }

// void RSFrameModifier::SetFramePositionY(float positionY) {
//     Setter(RSPropertyType::FRAME_POSITION_Y, positionY);
// }

Vector4f RSFrameModifier::GetFrame() const
{
    return Getter(RSPropertyType::FRAME, Vector4f(0.0f, 0.0f, 0.0f, 0.0f));
}

Gravity RSFrameModifier::GetFrameGravity() const
{
    return Getter<Gravity>(RSPropertyType::FRAME_GRAVITY, {});
}

// Vector2f RSFrameModifier::GetFrameSize() const {
//     return Getter(RSPropertyType::FRAME_SIZE, Vector2f(0.0f, 0.0f));
// }

// float RSFrameModifier::GetFrameWidth() const {
//     return Getter(RSPropertyType::FRAME_WIDTH, 0.0f);
// }

// float RSFrameModifier::GetFrameHeight() const {
//     return Getter(RSPropertyType::FRAME_HEIGHT, 0.0f);
// }

// Vector2f RSFrameModifier::GetFramePosition() const {
//     return Getter(RSPropertyType::FRAME_POSITION, Vector2f(0.0f, 0.0f));
// }

// float RSFrameModifier::GetFramePositionX() const {
//     return Getter(RSPropertyType::FRAME_POSITION_X, 0.0f);
// }

// float RSFrameModifier::GetFramePositionY() const {
//     return Getter(RSPropertyType::FRAME_POSITION_Y, 0.0f);
// }

// float RSFrameModifier::GetFrameOffsetX() const {
//     return Getter(RSPropertyType::FRAME_OFFSET_X, 0.0f);
// }

// float RSFrameModifier::GetFrameOffsetY() const {
//     return Getter(RSPropertyType::FRAME_OFFSET_Y, 0.0f);
// }
} // namespace OHOS::Rosen::ModifierNG
