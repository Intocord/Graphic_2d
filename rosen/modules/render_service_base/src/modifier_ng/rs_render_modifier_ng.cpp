/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "modifier_ng/rs_render_modifier_ng.h"

namespace OHOS::Rosen::ModifierNG {

void RSDrawable::Sync()
{
    if (needSync_) {
        onSync();
        needSync_ = false;
    }
}

void RSDrawable::Purge()
{
    needSync_ = true;
}

// ==========================================================================

void RSRenderModifier::AttachProperty(RSModifierType type, const std::shared_ptr<RSRenderPropertyBase>& property)
{
    auto [it, isInserted] = properties_.try_emplace(type, property);
    if (!isInserted) {
        //
    }
}
void RSRenderModifier::DetachProperty(RSModifierType type)
{
    properties_.erase(type);
}
void RSRenderModifier::Apply(RSModifierContext& context)
{
    if (needApply_) {
        onApply(context);
        needApply_ = false;
        needSync_ = true;
    }
}

void RSRenderModifier::Purge()
{
    needApply_ = true;
}

// ===========================================================================

//
void RSTransformModifier::onApply(RSModifierContext& context)
{
    if (!needApply_) {
        return;
    }
    needApply_ = false;
    needSync_ = true;
    // collect transform from properties to staging matrix
}
void RSTransformModifier::onSync()
{
    std::swap(stagingMatrix_, renderMatrix_);
}
void RSTransformModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    canvas.ConcatMatrix(renderMatrix_);
}

// ===========================================================================
void RSDisplayListRenderModifier::onSync()
{
    std::swap(stagingDrawCmd_, renderDrawCmd_);
    stagingDrawCmd_.reset();
}

void RSDisplayListRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    if (renderDrawCmd_ != nullptr) {
        renderDrawCmd_->Playback(canvas, &rect);
    }
}

void RSDisplayListRenderModifier::Purge()
{
    stagingDrawCmd_.reset();
    needApply_ = true;
    needSync_ = true;
}
// ===========================================================================
void RSBorderRenderModifier::onApply(RSModifierContext& context) {}
// ===========================================================================

void RSCustomRenderModifier::onApply(RSModifierContext& context)
{
    stagingDrawCmd_ = std::make_shared<Drawing::DrawCmdList>();
}

} // namespace OHOS::Rosen::ModifierNG
