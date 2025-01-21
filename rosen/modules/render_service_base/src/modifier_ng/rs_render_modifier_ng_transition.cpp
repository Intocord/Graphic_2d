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

namespace OHOS::Rosen::ModifierNG {
// RSModifier::RSTransformRenderModifier
//
void RSTransformRenderModifier::onApply(RSModifierContext& context)
{
    stagingMatrix_.Reset();
    if ((HasProperty(RSPropertyType::TRANSLATE_Z) && !ROSEN_EQ(Getter<float>(RSPropertyType::TRANSLATE_Z), 0.0f)) ||
        (HasProperty(RSPropertyType::ROTATION_X) && !ROSEN_EQ(Getter<float>(RSPropertyType::ROTATION_X), 0.0f)) ||
        (HasProperty(RSPropertyType::ROTATION_Y) && !ROSEN_EQ(Getter<float>(RSPropertyType::ROTATION_Y), 0.0f)) ||
        (HasProperty(RSPropertyType::QUATERNION) && !Getter<Quaternion>(RSPropertyType::QUATERNION).IsIdentity())) {
        UpdateMatrix3D(context);
    } else {
        UpdateMatrix2D(context);
    }
    // concat with parent matrix/ context matrix, etc
}

void RSTransformRenderModifier::onSync()
{
    std::swap(stagingMatrix_, renderMatrix_);
}
void RSTransformRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    canvas.ConcatMatrix(renderMatrix_);
}

void RSTransformRenderModifier::UpdateMatrix2D(RSModifierContext& context)
{
    const auto & bounds = context.bounds_;
    auto pivot = Getter<Vector2f>(RSPropertyType::PIVOT, Vector2f(0.5f, 0.5f));
    auto mappedPivot = Vector2f(pivot.x_ * bounds.w, pivot.y_ * bounds.h);

    if (HasProperty(RSPropertyType::TRANSLATE)) {
        auto translate = Getter<Vector2f>(RSPropertyType::TRANSLATE);
        stagingMatrix_.PreTranslate(bounds.x + translate.x_, bounds.y + translate.y_);
    }
    if (HasProperty(RSPropertyType::PERSP)) {
        auto persp = Getter<Vector3f>(RSPropertyType::PERSP);
        stagingMatrix_.PreTranslate(mappedPivot.x_, mappedPivot.y_);
        // ApplyPerspToMatrix
        stagingMatrix_.PreTranslate(-mappedPivot.x_, -mappedPivot.y_);
    }
    if (HasProperty(RSPropertyType::ROTATION)) {
        auto rotation = Getter<float>(RSPropertyType::ROTATION);
        stagingMatrix_.PreRotate(rotation, mappedPivot.x_, mappedPivot.y_);
    }
    if (HasProperty(RSPropertyType::SKEW)) {
        auto skew = Getter<Vector2f>(RSPropertyType::SKEW);
        stagingMatrix_.PreSkew(skew.x_, skew.y_, mappedPivot.x_, mappedPivot.y_);
    }
    if (HasProperty(RSPropertyType::SCALE)) {
        auto scale = Getter<Vector2f>(RSPropertyType::SCALE);
        stagingMatrix_.PreScale(scale.x_, scale.y_, mappedPivot.x_, mappedPivot.y_);
    }
}

} // namespace OHOS::Rosen::ModifierNG
