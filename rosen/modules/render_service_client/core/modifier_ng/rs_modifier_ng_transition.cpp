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

void RSTransformModifier::SetSandBox(std::optional<Vector2f> parentPosition)
{
    if (!parentPosition.has_value()) {
        properties_.erase(RSPropertyType::SANDBOX);
        return;
    }
    Setter(RSPropertyType::SANDBOX, parentPosition.value());
}

void RSTransformModifier::SetPositionZ(float positionZ)
{
    Setter(RSPropertyType::POSITION_Z, positionZ);
}
void RSTransformModifier::SetPositionZApplicableCamera3D(bool isApplicable)
{
    Setter(RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D, isApplicable);
}

void RSTransformModifier::SetPivot(const Vector2f& pivot)
{
    Setter(RSPropertyType::PIVOT, pivot);
}
void RSTransformModifier::SetPivot(float pivotX, float pivotY)
{
    Setter(RSPropertyType::PIVOT, Vector2f { pivotX, pivotY });
}
void RSTransformModifier::SetPivotX(float pivotX)
{
    auto pivot = Getter(RSPropertyType::PIVOT, Vector2f { 0.5f, 0.5f });
    Setter(RSPropertyType::PIVOT, Vector2f { pivotX, pivot.y_ });
}
void RSTransformModifier::SetPivotY(float pivotY)
{
    auto pivot = Getter(RSPropertyType::PIVOT, Vector2f { 0.5f, 0.5f });
    Setter(RSPropertyType::PIVOT, Vector2f { pivot.x_, pivotY });
}
void RSTransformModifier::SetPivotZ(float pivotZ)
{
    Setter(RSPropertyType::PIVOT_Z, pivotZ);
}

void RSTransformModifier::SetCornerRadius(float cornerRadius)
{
    Setter(RSPropertyType::CORNER_RADIUS, Vector4f(cornerRadius));
}
void RSTransformModifier::SetCornerRadius(const Vector4f& cornerRadius)
{
    Setter(RSPropertyType::CORNER_RADIUS, cornerRadius);
}

void RSTransformModifier::SetRotation(const Quaternion& quaternion)
{
    Setter(RSPropertyType::QUATERNION, quaternion);
}
void RSTransformModifier::SetRotation(float degreeX, float degreeY, float degreeZ)
{
    SetRotationX(degreeX);
    SetRotationY(degreeY);
    SetRotation(degreeZ);
}
void RSTransformModifier::SetRotation(float degree)
{
    Setter(RSPropertyType::ROTATION, degree);
}
void RSTransformModifier::SetRotationX(float degree)
{
    Setter(RSPropertyType::ROTATION_X, degree);
}
void RSTransformModifier::SetRotationY(float degree)
{
    Setter(RSPropertyType::ROTATION_Y, degree);
}
void RSTransformModifier::SetCameraDistance(float cameraDistance)
{
    Setter(RSPropertyType::CAMERA_DISTANCE, cameraDistance);
}

void RSTransformModifier::SetTranslate(const Vector2f& translate)
{
    Setter(RSPropertyType::TRANSLATE, translate);
}
void RSTransformModifier::SetTranslate(float translateX, float translateY, float translateZ)
{
    Setter(RSPropertyType::TRANSLATE, Vector2f(translateX, translateY));
    Setter(RSPropertyType::TRANSLATE_Z, translateZ);
}
void RSTransformModifier::SetTranslateX(float translate)
{
    auto trans = Getter(RSPropertyType::TRANSLATE, Vector2f { 0.f, 0.f });
    Setter(RSPropertyType::TRANSLATE, Vector2f { translate, trans.y_ });
}
void RSTransformModifier::SetTranslateY(float translate)
{
    auto trans = Getter(RSPropertyType::TRANSLATE, Vector2f { 0.f, 0.f });
    Setter(RSPropertyType::TRANSLATE, Vector2f { trans.x_, translate });
}
void RSTransformModifier::SetTranslateZ(float translate)
{
    Setter(RSPropertyType::TRANSLATE_Z, translate);
}

void RSTransformModifier::SetScale(float scale)
{
    Setter(RSPropertyType::SCALE, Vector2f { scale, scale });
}
void RSTransformModifier::SetScale(float scaleX, float scaleY)
{
    Setter(RSPropertyType::SCALE, Vector2f { scaleX, scaleY });
}
void RSTransformModifier::SetScale(const Vector2f& scale)
{
    Setter(RSPropertyType::SCALE, scale);
}
void RSTransformModifier::SetScaleX(float scaleX)
{
    auto scale = Getter(RSPropertyType::SCALE, Vector2f { 1.f, 1.f });
    Setter(RSPropertyType::SCALE, Vector2f { scaleX, scale.y_ });
}
void RSTransformModifier::SetScaleY(float scaleY)
{
    auto scale = Getter(RSPropertyType::SCALE, Vector2f { 1.f, 1.f });
    Setter(RSPropertyType::SCALE, Vector2f { scale.x_, scaleY });
}

void RSTransformModifier::SetSkew(float skew)
{
    Setter(RSPropertyType::SKEW, Vector2f { skew, skew });
}
void RSTransformModifier::SetSkew(float skewX, float skewY)
{
    Setter(RSPropertyType::SKEW, Vector2f { skewX, skewY });
}
void RSTransformModifier::SetSkew(const Vector2f& skew)
{
    Setter(RSPropertyType::SKEW, skew);
}
void RSTransformModifier::SetSkewX(float skewX)
{
    auto skew = Getter(RSPropertyType::SKEW, Vector2f { 0.f, 0.f });
    Setter(RSPropertyType::SKEW, Vector2f { skewX, skew.y_ });
}
void RSTransformModifier::SetSkewY(float skewY)
{
    auto skew = Getter(RSPropertyType::SKEW, Vector2f { 0.f, 0.f });
    Setter(RSPropertyType::SKEW, Vector2f { skew.x_, skewY });
}

void RSTransformModifier::SetPersp(float persp)
{
    Setter(RSPropertyType::PERSP, Vector2f { persp, persp });
}
void RSTransformModifier::SetPersp(float perspX, float perspY)
{
    Setter(RSPropertyType::PERSP, Vector2f { perspX, perspY });
}
void RSTransformModifier::SetPersp(const Vector2f& persp)
{
    Setter(RSPropertyType::PERSP, persp);
}
void RSTransformModifier::SetPerspX(float perspX)
{
    auto persp = Getter(RSPropertyType::PERSP, Vector2f { 0.f, 0.f });
}
void RSTransformModifier::SetPerspY(float perspY)
{
    auto persp = Getter(RSPropertyType::PERSP, Vector2f { 0.f, 0.f });
}

} // namespace OHOS::Rosen::ModifierNG