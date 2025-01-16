/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

std::map<RSModifierType, RSRenderModifier::Constructor> RSRenderModifier::ConstructorLUT_;

void RSRenderModifier::AttachProperty(RSPropertyType type, const std::shared_ptr<RSRenderPropertyBase>& property)
{
    auto [it, isInserted] = properties_.try_emplace(type, property);
    if (!isInserted) {
        //
    }
}
void RSRenderModifier::DetachProperty(RSPropertyType type)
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


bool RSRenderModifier::Marshalling(Parcel& parcel) const {
    return RSMarshallingHelper::Marshalling(parcel, GetType()) && RSMarshallingHelper::Marshalling(parcel, id_) && 
           RSMarshallingHelper::Marshalling(parcel, properties_);
}

RSRenderModifier* RSRenderModifier::Unmarshalling(Parcel& parcel) {
    RSModifierType type = RSModifierType::INVALID;
    if (!RSMarshallingHelper::Unmarshalling(parcel, type)) {
        return nullptr;
    }
    auto it = ConstructorLUT_.find(type);
    if (it == ConstructorLUT_.end()) {
        return nullptr;
    }
    RSRenderModifier* ret = it->second();
    if (!RSMarshallingHelper::Unmarshalling(parcel, ret->id_) || !RSMarshallingHelper::Unmarshalling(parcel, ret->properties_)) {
        delete ret;
        return nullptr;
    }
    for (auto& [type, property]: ret->properties_) {
        // Attach property to RSRenderModifier
        (void)type;
        // property->Attach(ret)
    }
    return ret;
}

// ===========================================================================
template<RSModifierType type>
void RSCustomRenderModifier<type>::onApply(RSModifierContext& context)
{
    // TODO: map RSModifierType to RSPropertyType
    auto drawCmdType = RSPropertyType::CONTENT_STYLE;

    stagingDrawCmd_ = Getter<std::shared_ptr<RSDrawable>>(drawCmdType, nullptr);
}
} // namespace OHOS::Rosen::ModifierNG
