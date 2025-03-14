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

#include "platform/common/rs_log.h"
#include "drawable/rs_property_drawable_utils.h"
#include "modifier_ng/rs_render_modifier_ng_overlay.h"
#include "pipeline/rs_render_node.h"

#include "rs_profiler.h"

namespace OHOS::Rosen::ModifierNG {
const RSRenderModifier::LegacyPropertyApplierMap RSRenderModifier::emptyLegacyPropertyApplierMap_;

void RSDrawable::Sync()
{
    // if (needSync_) {
    //     onSync();
    //     needSync_ = false;
    // }
}

// void RSDrawable::Purge()
// {
//     needSync_ = true;
// }

// ==========================================================================
std::array<RSRenderModifier::Constructor, static_cast<uint8_t>(ModifierNG::RSModifierType::MAX)>
    RSRenderModifier::ConstructorLUT_ = {
        nullptr, // SAVE_ALL = 0,

        nullptr, // TRANSFORM,
        nullptr, // ALPHA

        // Bounds Geometry
        nullptr, // MASK,
        nullptr, // TRANSITION,
        nullptr, // ENV_FOREGROUND_COLOR,
        nullptr, // SHADOW,
        nullptr, // FOREGROUND_FILTER,
        nullptr, // OUTLINE,

        // BG properties in Bounds Clip
        nullptr, // BG_SAVE_BOUNDS,
        nullptr, // CLIP_TO_BOUNDS,
        nullptr, // BLENDER,
        nullptr, // BACKGROUND_COLOR,
        nullptr, // BACKGROUND_SHADER,
        nullptr, // BACKGROUND_IMAGE,
        nullptr, // BACKGROUND_FILTER,
        nullptr, // USE_EFFECT,
        nullptr, // BACKGROUND_STYLE,
        nullptr, // DYNAMIC_LIGHT_UP,
        nullptr, // ENV_FOREGROUND_COLOR_STRATEGY,
        nullptr, // BG_RESTORE_BOUNDS,

        // Frame Geometry
        nullptr, // SAVE_FRAME,
        nullptr, // FRAME_OFFSET,
        nullptr, // CLIP_TO_FRAME,
        nullptr, // CUSTOM_CLIP_TO_FRAME,
        nullptr, // CONTENT_STYLE,
        nullptr, // CHILDREN,
        nullptr, // FOREGROUND_STYLE,
        nullptr, // RESTORE_FRAME,

        // FG properties in Bounds clip
        nullptr, // FG_SAVE_BOUNDS,
        nullptr, // FG_CLIP_TO_BOUNDS,
        nullptr, // BINARIZATION,
        nullptr, // COLOR_FILTER,
        nullptr, // LIGHT_UP_EFFECT,
        nullptr, // DYNAMIC_DIM,
        nullptr, // COMPOSITING_FILTER,
        nullptr, // FOREGROUND_COLOR,
        nullptr, // FG_RESTORE_BOUNDS,

        // No clip (unless ClipToBounds is set)
        nullptr,                               // POINT_LIGHT,
        [] { return new RSBorderRenderModifier(); }, // BORDER,
        nullptr,                               // OVERLAY,
        nullptr,                               // PARTICLE_EFFECT,
        nullptr,                               // PIXEL_STRETCH,

        // Restore state
        nullptr, // RESTORE_BLENDER,
        nullptr, // RESTORE_FOREGROUND_FILTER,
        nullptr, // RESTORE_ALL,
    };

void RSRenderModifier::AttachProperty(RSPropertyType type, const std::shared_ptr<RSRenderPropertyBase>& property)
{
    auto [it, isInserted] = properties_.try_emplace(type, property);
    if (!isInserted) {
        //
        return;
    } 
    if (auto node = target_.lock()) {
        node->properties_.emplace(property->GetId(), property);
    }
}
void RSRenderModifier::DetachProperty(RSPropertyType type)
{
    auto it = properties_.find(type);
    if (it == properties_.end()) {
        return;
    }
    if (auto node = target_.lock()) {
        node->properties_.erase(it->second->GetId());
    }
    properties_.erase(it);
}
// void RSRenderModifier::Apply(RSModifierContext& context)
// {
//     if (!needApply_) {
//         return;
//     }
//     // onApply(context);
//     needApply_ = false;
//     // needSync_ = true;
// }

void RSRenderModifier::ApplyLegacyProperty(RSProperties& properties)
{
    if (!needApply_) {
        return;
    }
    needApply_ = false;
    const auto& map = GetLegacyPropertyApplierMap();
    for (auto& [type, property]: properties_) {
        auto it = map.find(type);
        if (it == map.end()) {
            RS_LOGE("apply legacy property failed, type: %{public}d", static_cast<int>(type));
            continue;
        }
        it->second(properties, *property);
    }
}

// void RSRenderModifier::Purge()
// {
//     needApply_ = true;
// }
bool RSRenderModifier::IsAttached() const
{
    return !target_.expired();
}
void RSRenderModifier::OnAttach(RSRenderNode& node)
{
    for (auto& [type, property]: properties_) {
        node.properties_.emplace(property->GetId(), property);
    }
    target_ = node.weak_from_this();
}
void RSRenderModifier::OnDetach() {
    auto target = target_.lock();
    if (target == nullptr) {
        return;
    }
    for (auto& [type, property]: properties_) {
        target->properties_.erase(property->GetId());
    }
    target_.reset();
}

// ===========================================================================
// void RSDisplayListRenderModifier::onSync()
// {
//     std::swap(stagingDrawCmd_, renderDrawCmd_);
//     stagingDrawCmd_.reset();
// }

// void RSDisplayListRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
// {
//     if (renderDrawCmd_ != nullptr) {
//         renderDrawCmd_->Playback(canvas, &rect);
//     }
// }

// void RSDisplayListRenderModifier::Purge()
// {
//     // stagingDrawCmd_.reset();
//     needApply_ = true;
//     needSync_ = true;
// }

bool RSRenderModifier::Marshalling(Parcel& parcel) const {
    return RSMarshallingHelper::Marshalling(parcel, GetType()) && RSMarshallingHelper::Marshalling(parcel, id_) && 
           RSMarshallingHelper::Marshalling(parcel, properties_);
}

RSRenderModifier* RSRenderModifier::Unmarshalling(Parcel& parcel) {
    RSModifierType type = RSModifierType::MAX;
    if (!RSMarshallingHelper::Unmarshalling(parcel, type)) {
        return nullptr;
    }
    auto constructor = ConstructorLUT_[static_cast<uint8_t>(type)];
    if (constructor == nullptr) {
        return nullptr;
    }
    RSRenderModifier* ret = constructor();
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
// template<RSModifierType type>
// void RSCustomRenderModifier<type>::onApply(RSModifierContext& context)
// {
//     // TODO: map RSModifierType to RSPropertyType
//     // auto drawCmdType = RSPropertyType::CONTENT_STYLE;

//     // stagingDrawCmd_ = Getter<std::shared_ptr<RSDrawable>>(drawCmdType, nullptr);
// }

// template<RSModifierType type>
// void RSCustomRenderModifier<type>::onApply(RSModifierContext& context)
// {
//     auto node = target_.lock();
//     if (node->GetType() == RSRenderNodeType::CANVAS_DRAWING_NODE) {
//         needClearOp_ = true;
//     }
//     stagingIsCanvasNode_ = node->IsInstanceOf<RSCanvasRenderNode>() &&
//         !node->IsInstanceOf<RSCanvasDrawingRenderNode>();
//     stagingGravity_ = context.frameGravity_;
//     switch (Type) {
//         case RSModifierType::TRANSITION:
//             stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::TRANSITION, nullptr);
//             break;
//         case RSModifierType::BACKGROUND_STYLE:
//             stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::BACKGROUND_STYLE, nullptr);
//             break;
//         case RSModifierType::CONTENT_STYLE:
//             stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::CONTENT_STYLE, nullptr);
//             break;
//         case RSModifierType::FOREGROUND_STYLE:
//             stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::FOREGROUND_STYLE, nullptr);
//             break;
//         case RSModifierType::OVERLAY_STYLE:
//             stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::OVERLAY_STYLE, nullptr);
//             break;
//         default:
//             break;
//     }
// }

template<RSModifierType T>
void RSCustomRenderModifier<T>::onSync()
{
    if (!needSync_) {
        return;
    }
    gravity_ = stagingGravity_;
    isCanvasNode_ = stagingIsCanvasNode_;
    std::swap(stagingDrawCmd_, renderDrawCmd_);
    stagingGravity_ = Gravity::DEFAULT;
    stagingIsCanvasNode_ = false;
    stagingDrawCmd_.reset();
    needSync_ = false;
}

template<RSModifierType T>
void RSCustomRenderModifier<T>::onDraw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{
    if (!renderDrawCmd_) {
        return;
    }
    Drawing::Matrix mat;
    if (isCanvasNode_ && 
            RSPropertyDrawableUtils::GetGravityMatrix(gravity_, rect, renderDrawCmd_->GetWidth(),
                renderDrawCmd_->GetHeight(), mat)) {
        canvas.ConcatMatrix(mat);
    }
    renderDrawCmd_->Playback(canvas, &rect);
    if (needClearOp_ && Type == RSModifierType::CONTENT_STYLE) {
        RS_PROFILER_DRAWING_NODE_ADD_CLEAROP(renderDrawCmd_);
    }
}

template<RSModifierType T>
void RSCustomRenderModifier<T>::onPurge()
{
    if (stagingDrawCmd_) {
        stagingDrawCmd_->Purge();
    }
    stagingDrawCmd_.reset();
    stagingGravity_ = Gravity::DEFAULT;
    stagingIsCanvasNode_ = false;
    needSync_ = true;
    onSync();
    needApply_ = true;
}

template class RSCustomRenderModifier<RSModifierType::TRANSITION>;
template class RSCustomRenderModifier<RSModifierType::BACKGROUND_STYLE>;
template class RSCustomRenderModifier<RSModifierType::CONTENT_STYLE>;
template class RSCustomRenderModifier<RSModifierType::FOREGROUND_STYLE>;
template class RSCustomRenderModifier<RSModifierType::OVERLAY_STYLE>;

} // namespace OHOS::Rosen::ModifierNG
