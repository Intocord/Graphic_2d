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

#include "modifier_ng/rs_render_modifier_ng_transition.h"


#include "property/rs_properties.h"
#include "utils/camera3d.h"

namespace OHOS::Rosen::ModifierNG {

// constexpr unsigned RECT_POINT_NUM = 4;
// constexpr unsigned LEFT_TOP_POINT = 0;
// constexpr unsigned RIGHT_TOP_POINT = 1;
// constexpr unsigned RIGHT_BOTTOM_POINT = 2;
// constexpr unsigned LEFT_BOTTOM_POINT = 3;
constexpr float INCH_TO_PIXEL = 72;
constexpr float EPSILON = 1e-6f;
constexpr float DEGREE_TO_RADIAN = M_PI / 180;

const RSTransformRenderModifier::LegacyPropertyApplierMap RSTransformRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::TRANSLATE,
        PropertyApplyHelperAdd<Vector2f, &RSProperties::SetTranslate, &RSProperties::GetTranslate> },
    { RSPropertyType::TRANSLATE_Z,
        PropertyApplyHelperAdd<float, &RSProperties::SetTranslateZ, &RSProperties::GetTranslateZ> },
    { RSPropertyType::SCALE,
        RSRenderModifier::PropertyApplyHelperMultiply<Vector2f, &RSProperties::SetScale, &RSProperties::GetScale> },
    { RSPropertyType::ROTATION,
        RSRenderModifier::PropertyApplyHelperMultiply<float, &RSProperties::SetRotation, &RSProperties::GetRotation> },
    { RSPropertyType::ROTATION_X,
        RSRenderModifier::PropertyApplyHelperAdd<float, &RSProperties::SetRotationX, &RSProperties::GetRotationX> },
    { RSPropertyType::ROTATION_Y,
        RSRenderModifier::PropertyApplyHelperAdd<float, &RSProperties::SetRotationY, &RSProperties::GetRotationY> },
    { RSPropertyType::QUATERNION, RSRenderModifier::PropertyApplyHelper<Quaternion, &RSProperties::SetQuaternion> },
    { RSPropertyType::SKEW,
        RSRenderModifier::PropertyApplyHelperAdd<Vector3f, &RSProperties::SetSkew, &RSProperties::GetSkew> },
    { RSPropertyType::PIVOT, RSRenderModifier::PropertyApplyHelper<Vector2f, &RSProperties::SetPivot> },
    { RSPropertyType::PIVOT_Z, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetPivotZ> },
    { RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D,
        RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetPositionZApplicableCamera3D> },
    { RSPropertyType::PERSP, RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetPersp> },
};

} // namespace OHOS::Rosen::ModifierNG

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::onApply(RSModifierContext& context) {
    trans_->pivotX_ = Getter<Vector2f>(RSPropertyType::PIVOT, { 0.5f, 0.5f })[0];
    trans_->pivotY_ = Getter<Vector2f>(RSPropertyType::PIVOT, { 0.5f, 0.5f })[1];
    trans_->pivotZ_ = Getter<float>(RSPropertyType::PIVOT_Z, 0.5f);
    trans_->scaleX_ = Getter<Vector2f>(RSPropertyType::SCALE, { 1.0f, 1.0f })[0];
    trans_->scaleY_ = Getter<Vector2f>(RSPropertyType::SCALE, { 1.0f, 1.0f })[1];
    trans_->scaleZ_ = Getter<float>(RSPropertyType::SCALE_Z, 1.f);
    trans_->skewX_ = Getter<Vector2f>(RSPropertyType::SKEW, { 0.0f, 0.0f })[0];
    trans_->skewY_ = Getter<Vector2f>(RSPropertyType::SKEW, { 0.0f, 0.0f })[1];
    // trans_->skewZ_ = Getter<float>(RSPropertyType::SKEW_Z, 0.0f);
    trans_->perspX_ = Getter<Vector4f>(RSPropertyType::PERSP, { 0.0f, 0.0f, 0.0f, 1.0f })[0];
    trans_->perspY_ = Getter<Vector4f>(RSPropertyType::PERSP, { 0.0f, 0.0f, 0.0f, 1.0f })[1];
    trans_->perspZ_ = Getter<Vector4f>(RSPropertyType::PERSP, { 0.0f, 0.0f, 0.0f, 1.0f })[2];
    trans_->perspW_ = Getter<Vector4f>(RSPropertyType::PERSP, { 0.0f, 0.0f, 0.0f, 1.0f })[3];
    trans_->rotation_ = Getter<float>(RSPropertyType::ROTATION, 0.0f);
    trans_->rotationX_ = Getter<float>(RSPropertyType::ROTATION_X, 0.0f);
    trans_->rotationY_ = Getter<float>(RSPropertyType::ROTATION_Y, 0.0f);
    trans_->translateX_ = Getter<Vector2f>(RSPropertyType::TRANSLATE, { 0.0f, 0.0f })[0];
    trans_->translateY_ = Getter<Vector2f>(RSPropertyType::TRANSLATE, { 0.0f, 0.0f })[1];
    trans_->translateZ_ = Getter<float>(RSPropertyType::TRANSLATE_Z, 0.0f);
    trans_->cameraDistance_ = Getter<float>(RSPropertyType::CAMERA_DISTANCE, 0.0f);
    trans_->quaternion_ = Getter<Quaternion>(RSPropertyType::QUATERNION, Quaternion());
    isZApplicableCamera3D_ = Getter<bool>(RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D, false);
    parentPosition_=Getter<Vector2f>(RSPropertyType::SANDBOX, { 0.0f, 0.0f });
    positionZ_=Getter<float>(RSPropertyType::POSITION_Z, 0.0f);
    // If the view has no transformations or only 2D transformations, update the absolute matrix with 2D transformations
    if (!trans_ ||
        (ROSEN_EQ(trans_->translateZ_, 0.f) && ROSEN_EQ(trans_->rotationX_, 0.f) && ROSEN_EQ(trans_->rotationY_, 0.f) &&
            trans_->quaternion_.IsIdentity() && ROSEN_EQ(trans_->scaleZ_, 1.f))) {
        UpdateMatrix2D(context);
    } else {
        // Otherwise, update the absolute matrix with 3D transformations
        UpdateMatrix3D(context);
    }
}

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::onSync() {
    if (needSync_) {
        renderMatrix_ = stagingMatrix_;
    }
    needSync_ = false;
}

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) {
    canvas.SetMatrix(renderMatrix_);
}

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::UpdateMatrix2D(RSModifierContext& context)
{
    if (!trans_) {
        stagingMatrix_.PreTranslate(context.frame_.GetLeft(), context.frame_.GetTop());
    } else {
        // Persp
        if (!ROSEN_EQ(trans_->perspX_, 0.f, EPSILON) || !ROSEN_EQ(trans_->perspY_, 0.f, EPSILON) ||
            !ROSEN_EQ(trans_->perspW_, 1.f, EPSILON)) {
            stagingMatrix_.PreTranslate(trans_->pivotX_ * context.frame_.GetWidth(), trans_->pivotY_ * context.frame_.GetHeight());
            ApplyPerspToMatrix(trans_.value(), stagingMatrix_, true);
            stagingMatrix_.PreTranslate(-trans_->pivotX_ * context.frame_.GetWidth(), -trans_->pivotY_ * context.frame_.GetHeight());
        }

        // Local Translate
        if (!ROSEN_EQ(trans_->translateX_, 0.f, EPSILON) || !ROSEN_EQ(trans_->translateY_, 0.f, EPSILON)) {
            stagingMatrix_.PreTranslate(trans_->translateX_, trans_->translateY_);
        }

        // rotation
        if (!ROSEN_EQ(trans_->rotation_, 0.f, EPSILON)) {
            stagingMatrix_.PreRotate(trans_->rotation_, trans_->pivotX_ * context.frame_.GetWidth(), trans_->pivotY_ * context.frame_.GetHeight());
        }

        // Skew
        if (!ROSEN_EQ(trans_->skewX_, 0.f, EPSILON) || !ROSEN_EQ(trans_->skewY_, 0.f, EPSILON)) {
            stagingMatrix_.PreSkew(trans_->skewX_, trans_->skewY_, trans_->pivotX_ * context.frame_.GetWidth(), trans_->pivotY_ * context.frame_.GetHeight());
        }

        // Scale
        if (!ROSEN_EQ(trans_->scaleX_, 1.f) || !ROSEN_EQ(trans_->scaleY_, 1.f)) {
            stagingMatrix_.PreScale(
                trans_->scaleX_, trans_->scaleY_, trans_->pivotX_ * context.frame_.GetWidth(), trans_->pivotY_ * context.frame_.GetHeight());
        }

        // Global Translate
        if (!ROSEN_EQ(context.frame_.GetLeft(), 0.f, EPSILON) || !ROSEN_EQ(context.frame_.GetTop(), 0.f, EPSILON)) {
            stagingMatrix_.PostTranslate(context.frame_.GetLeft(), context.frame_.GetTop());
        }
    }
}

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::UpdateMatrix3D(RSModifierContext& context)
{
    // If the view has a non-identity quaternion, apply 3D transformations
    if (!trans_->quaternion_.IsIdentity()) {
        Drawing::Matrix44 matrix3D;
        // Pivot
        matrix3D.Translate(trans_->pivotX_ * context.frame_.GetWidth(), trans_->pivotY_ * context.frame_.GetHeight(), 0);

        // Persp
        ApplyPerspToMatrix44(trans_.value(), matrix3D, true);

        // Translate
        matrix3D.PreTranslate(trans_->translateX_, trans_->translateY_, trans_->translateZ_);

        // Rotate
        float x = trans_->quaternion_[0];
        float y = trans_->quaternion_[1];
        float z = trans_->quaternion_[2];
        float w = trans_->quaternion_[3];
        float magnitudeRecp = 1.0f / sqrt((x * x) + (y * y) + (z * z) + (w * w));
        x *= magnitudeRecp;
        y *= magnitudeRecp;
        z *= magnitudeRecp;
        w *= magnitudeRecp;
        Drawing::Matrix44::Buffer buffer = { 1.f - 2.f * (y * y + z * z), 2.f * (x * y + z * w), 2.f * (x * z - y * w),
            0,                                                                            // m00 ~ m30
            2.f * (x * y - z * w), 1.f - 2.f * (x * x + z * z), 2.f * (y * z + x * w), 0, // m01 ~ m31
            2.f * (x * z + y * w), 2.f * (y * z - x * w), 1.f - 2.f * (x * x + y * y), 0, // m02 ~ m32
            0, 0, 0, 1 };                                                                 // m03 ~ m33
        Drawing::Matrix44 matrix4;
        matrix4.SetMatrix44ColMajor(buffer);
        matrix3D = matrix3D * matrix4;

        // Skew
        ApplySkewToMatrix44(trans_.value(), matrix3D, true);

        // Scale
        if (!ROSEN_EQ(trans_->scaleX_, 1.f) || !ROSEN_EQ(trans_->scaleY_, 1.f) || !ROSEN_EQ(trans_->scaleZ_, 1.f)) {
            matrix3D.PreScale(trans_->scaleX_, trans_->scaleY_, trans_->scaleZ_);
        }

        // Translate
        matrix3D.PreTranslate(-trans_->pivotX_ * context.frame_.GetWidth(), -trans_->pivotY_ * context.frame_.GetHeight(), 0);

        matrix3D.PostTranslate(context.frame_.GetLeft(), context.frame_.GetTop());

        // Concatenate the 3D matrix with the 2D matrix
        stagingMatrix_.PreConcat(matrix3D);
    } else {
        Drawing::Matrix matrix3D;
        Drawing::Camera3D camera;
        // Z Position
        if (isZApplicableCamera3D_) {
            camera.Translate(0, 0, positionZ_ + trans_->translateZ_);
        } else {
            camera.Translate(0, 0, trans_->translateZ_);
        }

        // Set camera distance
        if (trans_->cameraDistance_ == 0) {
            float zOffSet = sqrt(context.frame_.GetWidth() * context.frame_.GetWidth() + context.frame_.GetHeight() * context.frame_.GetHeight()) / 2;
            camera.SetCameraPos(0, 0, camera.GetCameraPosZ() - zOffSet / INCH_TO_PIXEL);
        } else {
            camera.SetCameraPos(0, 0, trans_->cameraDistance_);
        }
        // Rotate
        if (!ROSEN_EQ(trans_->pivotZ_, 0.f, EPSILON)) {
            camera.Translate(-sin(trans_->rotationY_ * DEGREE_TO_RADIAN) * trans_->pivotZ_,
                -sin(trans_->rotationX_ * DEGREE_TO_RADIAN) * trans_->pivotZ_,
                (1 - cos(trans_->rotationX_ * DEGREE_TO_RADIAN) * cos(trans_->rotationY_ * DEGREE_TO_RADIAN)) *
                    trans_->pivotZ_);
        }
        camera.RotateXDegrees(-trans_->rotationX_);
        camera.RotateYDegrees(-trans_->rotationY_);
        camera.RotateZDegrees(-trans_->rotation_);
        camera.ApplyToMatrix(matrix3D);
        // Skew
        if (!ROSEN_EQ(trans_->skewX_, 0.f, EPSILON) || !ROSEN_EQ(trans_->skewY_, 0.f, EPSILON)) {
            matrix3D.PreSkew(trans_->skewX_, trans_->skewY_);
        }
        // Scale
        if (!ROSEN_EQ(trans_->scaleX_, 1.f) || !ROSEN_EQ(trans_->scaleY_, 1.f)) {
            matrix3D.PreScale(trans_->scaleX_, trans_->scaleY_);
        }
        // Pivot
        matrix3D.PreTranslate(trans_->pivotX_ * context.frame_.GetWidth(), -trans_->pivotY_ * context.frame_.GetHeight());

        // Translate
        matrix3D.PostTranslate(context.frame_.GetLeft() + trans_->translateX_, context.frame_.GetTop() + trans_->translateY_);
        // PostPersp
        ApplyPerspToMatrix(trans_.value(), matrix3D, false);
        // Pivot
        matrix3D.PostTranslate(trans_->pivotX_ * context.frame_.GetWidth(), trans_->pivotY_ * context.frame_.GetHeight());

        // Concatenate the 3D matrix with the 2D matrix
        stagingMatrix_.PreConcat(matrix3D);
    }
}

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::ApplyPerspToMatrix(
    const RSTransform& trans, Drawing::Matrix& m, bool preConcat)
{
    if (!ROSEN_EQ(trans.perspX_, 0.f, EPSILON) || !ROSEN_EQ(trans.perspY_, 0.f, EPSILON) ||
        !ROSEN_EQ(trans.perspW_, 1.f, EPSILON)) {
        Drawing::Matrix perspM {};
        perspM.SetMatrix(1.f, 0.f, 0.f, 0.f, 1.f, 0.f, trans.perspX_, trans.perspY_, trans.perspW_);
        if (preConcat) {
            m = m * perspM;
        } else {
            m = perspM * m;
        }
    }
}
void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::ApplyPerspToMatrix44(
    const RSTransform& trans, Drawing::Matrix44& m44, bool preConcat)
{
    if (!ROSEN_EQ(trans.perspX_, 0.f, EPSILON) || !ROSEN_EQ(trans.perspY_, 0.f, EPSILON) ||
        !ROSEN_EQ(trans.perspZ_, 0.f, EPSILON) || !ROSEN_EQ(trans.perspW_, 1.f, EPSILON)) {
        Drawing::Matrix44 perspM44 {};
        perspM44.SetMatrix44RowMajor({ 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, trans.perspX_,
            trans.perspY_, trans.perspZ_, trans.perspW_ });
        if (preConcat) {
            m44 = m44 * perspM44;
        } else {
            m44 = perspM44 * m44;
        }
    }
}

void OHOS::Rosen::ModifierNG::RSTransformRenderModifier::ApplySkewToMatrix44(
    const RSTransform& trans, Drawing::Matrix44& m44, bool preConcat)
{
    if (!ROSEN_EQ(trans.skewX_, 0.f, EPSILON) || !ROSEN_EQ(trans.skewY_, 0.f, EPSILON)) {
        Drawing::Matrix44 skewM44 {};
        skewM44.SetMatrix44RowMajor(
            { 1.f, trans.skewX_, 0.f, 0.f, trans.skewY_, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f });
        if (preConcat) {
            m44 = m44 * skewM44;
        } else {
            m44 = skewM44 * m44;
        }
    }
}

OHOS::Rosen::Drawing::Matrix OHOS::Rosen::ModifierNG::RSTransformRenderModifier::RotateByEulerAngle(
    RSModifierContext& context) const
{
    return Drawing::Matrix();
}

OHOS::Rosen::Drawing::Matrix44 OHOS::Rosen::ModifierNG::RSTransformRenderModifier::RotateByQuaternion() const
{
    return Drawing::Matrix44();
}

