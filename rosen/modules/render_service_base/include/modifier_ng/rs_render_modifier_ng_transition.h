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

#ifndef RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_BACKGROUND_H
#define RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_BACKGROUND_H

#include "common/rs_obj_geometry.h"
#include "common/rs_vector4.h"
#include "modifier_ng/rs_render_modifier_ng.h"
#include "property/rs_properties.h"

namespace OHOS::Rosen::ModifierNG {

// =============================================
// matrix
class RSB_EXPORT RSTransformRenderModifier : public RSRenderModifier {
public:
    RSTransformRenderModifier() = default;
    ~RSTransformRenderModifier() override = default;

    struct TransformParams {
        float pivotX_ { 0.5f };
        float pivotY_ { 0.5f };
        float pivotZ_ { 0.0f };
        float scaleX_ { 1.0f };
        float scaleY_ { 1.0f };
        float scaleZ_ { 1.0f };
        float skewX_ { 0.0f };
        float skewY_ { 0.0f };
        float skewZ_ { 0.0f };
        float perspX_ { 0.0f };
        float perspY_ { 0.0f };
        float perspZ_ { 0.0f };
        float perspW_ { 1.0f };
        float rotation_ { 0.0f };
        float rotationX_ { 0.0f };
        float rotationY_ { 0.0f };
        float translateX_ { 0.0f };
        float translateY_ { 0.0f };
        float translateZ_ { 0.0f };
        float cameraDistance_ { 0.0f };
        Quaternion quaternion_ { 0.0f, 0.0f, 0.0f, 1.0f };
    };

    static inline constexpr auto Type = ModifierNG::RSModifierType::TRANSFORM;
    ModifierNG::RSModifierType GetType() const override { return Type; };

   void Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) override;

private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
    void onApply(RSModifierContext& context) override;
    void onSync() override;

    void UpdateMatrix2D(RSModifierContext& context);
    void UpdateMatrix3D(RSModifierContext& context);

    void ApplyPerspToMatrix(const RSTransform& trans, Drawing::Matrix& m, bool preConcat);
    void ApplyPerspToMatrix44(const RSTransform& trans, Drawing::Matrix44& m44, bool preConcat);
    void ApplySkewToMatrix44(const RSTransform& trans, Drawing::Matrix44& m44, bool preConcat);

    Drawing::Matrix RotateByEulerAngle(RSModifierContext& context) const;
    Drawing::Matrix44 RotateByQuaternion() const;


    std::optional<RSTransform> trans_;
    bool isZApplicableCamera3D_ = false;
    std::optional<Vector2f> parentPosition_;
    float positionZ_ = { 0.0f };

    // TransformParams renderTransromParams_;
    // bool renderIsZApplicableCamera3D_ = false;
    // std::optional<Vector2f> renderParentPosition_;
    // float renderPositionZ_ = { 0.0f };

    // Staging Value
    Drawing::Matrix stagingMatrix_;
    // Render Value
    Drawing::Matrix renderMatrix_;
};

} // namespace OHOS::Rosen::ModifierNG
#endif // RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_BACKGROUND_H
