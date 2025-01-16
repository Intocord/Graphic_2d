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
RSRenderModifier::ConstructorRegister RSTransformRenderModifier::constructorRegister_(
    RSTransformRenderModifier::Type, []() -> RSRenderModifier* { return new RSTransformRenderModifier(); });
//
void RSTransformRenderModifier::onApply(RSModifierContext& context)
{
    if (!needApply_) {
        return;
    }
    needApply_ = false;
    needSync_ = true;
    // collect transform from properties to staging matrix
}
void RSTransformRenderModifier::onSync()
{
    std::swap(stagingMatrix_, renderMatrix_);
}
void RSTransformRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    canvas.ConcatMatrix(renderMatrix_);
}
} // namespace OHOS::Rosen::ModifierNG
