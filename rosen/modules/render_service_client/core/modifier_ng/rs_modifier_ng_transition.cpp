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

#include "modifier_ng/rs_modifier_ng_transition.h"

namespace OHOS::Rosen::ModifierNG {
// =============================================
// RSAlphaModifier
void RSAlphaModifier::SetAlpha(float alpha)
{
    Setter(RSPropertyType::ALPHA, alpha);
}
float RSAlphaModifier::GetAlpha() const
{
    return Getter(RSPropertyType::ALPHA, 1.f);
}

void RSAlphaModifier::SetAlphaOffscreen(bool alphaOffscreen)
{
    Setter(RSPropertyType::ALPHA_OFFSCREEN, alphaOffscreen);
}
bool RSAlphaModifier::GetAlphaOffscreen() const
{
    return Getter(RSPropertyType::ALPHA_OFFSCREEN, false);
}

// =============================================
// RSTransformModifier
void RSTransformModifier::SetSandBox(std::optional<Vector2f> parentPosition)
{
    if (!parentPosition.has_value()) {
        properties_.erase(RSPropertyType::SANDBOX);
        return;
    }
    Setter(RSPropertyType::SANDBOX, parentPosition.value());
}
std::optional<Vector2f> RSTransformModifier::GetSandBox() const
{
    auto it = properties_.find(RSPropertyType::SANDBOX);
    if (it == properties_.end()) {
        return std::nullopt;
    }
    return std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(it->second)->Get();
}

void RSTransformModifier::SetPositionZ(float positionZ)
{
    Setter(RSPropertyType::POSITION_Z, positionZ);
}
float RSTransformModifier::GetPositionZ() const
{
    return Getter(RSPropertyType::POSITION_Z, 0.f);
}
void RSTransformModifier::SetPositionZApplicableCamera3D(bool isApplicable)
{
    Setter(RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D, isApplicable);
}
bool RSTransformModifier::GetPositionZApplicableCamera3D() const
{
    return Getter(RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D, true);
}

void RSTransformModifier::SetPivot(const Vector2f& pivot)
{
    Setter(RSPropertyType::PIVOT, pivot);
}
Vector2f RSTransformModifier::GetPivot() const
{
    return Getter(RSPropertyType::PIVOT, Vector2f { 0.5f, 0.5f });
}

void RSTransformModifier::SetPivotZ(float pivotZ)
{
    Setter(RSPropertyType::PIVOT_Z, pivotZ);
}
float RSTransformModifier::GetPivotZ() const
{
    return Getter(RSPropertyType::PIVOT_Z, 0.f);
}

void RSTransformModifier::SetCornerRadius(const Vector4f& cornerRadius)
{
    Setter(RSPropertyType::CORNER_RADIUS, cornerRadius);
}
Vector4f RSTransformModifier::GetCornerRadius() const
{
    return Getter(RSPropertyType::CORNER_RADIUS, Vector4f(0.f));
}

void RSTransformModifier::SetQuaternion(const Quaternion& quaternion)
{
    Setter(RSPropertyType::QUATERNION, quaternion);
}

void RSTransformModifier::SetRotation(float degree)
{
    Setter(RSPropertyType::ROTATION, degree);
}
float RSTransformModifier::GetRotation() const
{
    return Getter(RSPropertyType::ROTATION, 0.f);
}
void RSTransformModifier::SetRotationX(float degree)
{
    Setter(RSPropertyType::ROTATION_X, degree);
}
float RSTransformModifier::GetRotationX() const
{
    return Getter(RSPropertyType::ROTATION_X, 0.f);
}
void RSTransformModifier::SetRotationY(float degree)
{
    Setter(RSPropertyType::ROTATION_Y, degree);
}
float RSTransformModifier::GetRotationY() const
{
    return Getter(RSPropertyType::ROTATION_Y, 0.f);
}
void RSTransformModifier::SetCameraDistance(float cameraDistance)
{
    Setter(RSPropertyType::CAMERA_DISTANCE, cameraDistance);
}
float RSTransformModifier::GetCameraDistance() const
{
    return Getter(RSPropertyType::CAMERA_DISTANCE, 0.f);
}

void RSTransformModifier::SetTranslate(const Vector2f& translate)
{
    Setter(RSPropertyType::TRANSLATE, translate);
}
Vector2f RSTransformModifier::GetTranslate() const
{
    return Getter(RSPropertyType::TRANSLATE, Vector2f());
}

void RSTransformModifier::SetTranslateZ(float translate)
{
    Setter(RSPropertyType::TRANSLATE_Z, translate);
}
float RSTransformModifier::GetTranslateZ() const
{
    return Getter(RSPropertyType::TRANSLATE_Z, 0.f);
}

void RSTransformModifier::SetScale(const Vector2f& scale)
{
    Setter(RSPropertyType::SCALE, scale);
}
Vector2f RSTransformModifier::GetScale() const
{
    return Getter(RSPropertyType::SCALE, Vector2f());
}

void RSTransformModifier::SetSkew(const Vector2f& skew)
{
    Setter(RSPropertyType::SKEW, skew);
}
Vector2f RSTransformModifier::GetSkew() const
{
    return Getter(RSPropertyType::SKEW, Vector2f());
}

void RSTransformModifier::SetPersp(const Vector2f& persp)
{
    Setter(RSPropertyType::PERSP, persp);
}
Vector2f RSTransformModifier::GetPersp() const
{
    return Getter(RSPropertyType::PERSP, Vector2f());
}

} // namespace OHOS::Rosen::ModifierNG