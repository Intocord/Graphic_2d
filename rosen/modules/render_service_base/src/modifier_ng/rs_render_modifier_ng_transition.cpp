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

const RSTransformRenderModifier::LegacyPropertyApplierMap RSTransformRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::TRANSLATE, PropertyApplyHelperAdd<Vector2f, &RSProperties::SetTranslate, &RSProperties::GetTranslate> },
    { RSPropertyType::TRANSLATE_Z, PropertyApplyHelperAdd<float, &RSProperties::SetTranslateZ, &RSProperties::GetTranslateZ> },
    { RSPropertyType::SCALE, RSRenderModifier::PropertyApplyHelperMultiply<Vector2f, &RSProperties::SetScale, &RSProperties::GetScale> },
    { RSPropertyType::ROTATION, RSRenderModifier::PropertyApplyHelperMultiply<float, &RSProperties::SetRotation, &RSProperties::GetRotation> },
    { RSPropertyType::ROTATION_X, RSRenderModifier::PropertyApplyHelperAdd<float, &RSProperties::SetRotationX, &RSProperties::GetRotationX> },
    { RSPropertyType::ROTATION_Y, RSRenderModifier::PropertyApplyHelperAdd<float, &RSProperties::SetRotationY, &RSProperties::GetRotationY> },
    { RSPropertyType::QUATERNION, RSRenderModifier::PropertyApplyHelper<Quaternion, &RSProperties::SetQuaternion> },
    { RSPropertyType::SKEW, RSRenderModifier::PropertyApplyHelperAdd<Vector3f, &RSProperties::SetSkew, &RSProperties::GetSkew> },
    { RSPropertyType::PIVOT, RSRenderModifier::PropertyApplyHelper<Vector2f, &RSProperties::SetPivot> },
    { RSPropertyType::PIVOT_Z, RSRenderModifier::PropertyApplyHelper<float, &RSProperties::SetPivotZ> },
    { RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D, RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetPositionZApplicableCamera3D> },
    { RSPropertyType::PERSP, RSRenderModifier::PropertyApplyHelper<Vector4f, &RSProperties::SetPersp> },
};

} // namespace OHOS::Rosen::ModifierNG
