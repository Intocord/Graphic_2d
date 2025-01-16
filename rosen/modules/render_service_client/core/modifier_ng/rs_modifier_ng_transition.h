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

#ifndef RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER_NG_TRANSITION_H
#define RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER_NG_TRANSITION_H

#include "modifier_ng/rs_modifier_ng.h"

namespace OHOS::Rosen::ModifierNG {
class RSC_EXPORT RSTransformModifier : public RSModifier {
public:
    RSTransformModifier() = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::BORDER;
    ModifierNG::RSModifierType GetType() const override
    {
        return Type;
    };

    void SetSandBox(std::optional<Vector2f> parentPosition);

    void SetPositionZ(float positionZ);
    void SetPositionZApplicableCamera3D(bool isApplicable);

    void SetPivot(const Vector2f& pivot);
    void SetPivot(float pivotX, float pivotY);
    void SetPivotX(float pivotX);
    void SetPivotY(float pivotY);
    void SetPivotZ(float pivotZ);

    void SetCornerRadius(float cornerRadius);
    void SetCornerRadius(const Vector4f& cornerRadius);

    void SetRotation(const Quaternion& quaternion);
    void SetRotation(float degreeX, float degreeY, float degreeZ);
    void SetRotation(float degree);
    void SetRotationX(float degree);
    void SetRotationY(float degree);
    void SetCameraDistance(float cameraDistance);

    void SetTranslate(const Vector2f& translate);
    void SetTranslate(float translateX, float translateY, float translateZ);
    void SetTranslateX(float translate);
    void SetTranslateY(float translate);
    void SetTranslateZ(float translate);

    void SetScale(float scale);
    void SetScale(float scaleX, float scaleY);
    void SetScale(const Vector2f& scale);
    void SetScaleX(float scaleX);
    void SetScaleY(float scaleY);

    void SetSkew(float skew);
    void SetSkew(float skewX, float skewY);
    void SetSkew(const Vector2f& skew);
    void SetSkewX(float skewX);
    void SetSkewY(float skewY);

    void SetPersp(float persp);
    void SetPersp(float perspX, float perspY);
    void SetPersp(const Vector2f& persp);
    void SetPerspX(float perspX);
    void SetPerspY(float perspY);

protected:
};
} // namespace OHOS::Rosen::ModifierNG

#endif // RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER_NG_TRANSITION_H
