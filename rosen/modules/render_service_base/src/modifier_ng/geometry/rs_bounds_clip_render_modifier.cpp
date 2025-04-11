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
#include "modifier_ng/geometry/rs_bounds_clip_render_modifier.h"

#include "gfx/performance/rs_perfmonitor_reporter.h"
#include "rs_trace.h"

#include "common/rs_optional_trace.h"
#include "drawable/rs_property_drawable_utils.h"
#include "modifier_ng/rs_render_modifier_utils.h"
#include "pipeline/rs_recording_canvas.h"
#include "pipeline/rs_render_node.h"
#include "pipeline/rs_surface_render_node.h"
#include "platform/common/rs_log.h"
#include "property/rs_filter_cache_manager.h"
#include "render/rs_drawing_filter.h"
#include "render/rs_linear_gradient_blur_shader_filter.h"

namespace OHOS::Rosen::ModifierNG {
const RSBoundsClipRenderModifier::LegacyPropertyApplierMap RSBoundsClipRenderModifier::LegacyPropertyApplierMap_ = {
    { RSPropertyType::CLIP_RRECT, RSRenderModifier::PropertyApplyHelper<RRect, &RSProperties::SetClipRRect> },
    { RSPropertyType::CLIP_BOUNDS,
        RSRenderModifier::PropertyApplyHelper<std::shared_ptr<RSPath>, &RSProperties::SetClipBounds> },
    { RSPropertyType::CLIP_TO_BOUNDS, RSRenderModifier::PropertyApplyHelper<bool, &RSProperties::SetClipToBounds> },
};

void RSBoundsClipRenderModifier::OnSync()
{
    if (needSync_) {
        renderRrect_ = std::move(rrect_);
        renderClipBounds_ = std::move(clipBounds_);
        renderClipToBounds_ = clipToBounds_;
    }
    needSync_ = false;
}

void RSBoundsClipRenderModifier::OnApply(RSModifierContext& context)
{
    rrect_ = Getter<std::shared_ptr<RRect>>(RSPropertyType::CLIP_RRECT, nullptr);
    clipBounds_ = Getter<std::shared_ptr<RSPath>>(RSPropertyType::CLIP_BOUNDS, nullptr);
    clipToBounds_ = Getter<bool>(RSPropertyType::CLIP_TO_BOUNDS, false);

    auto node = target_.lock();
    RSDisplayListModifierUpdater updater(this);
    auto& canvas = *updater.GetRecordingCanvas();
    if (clipBounds_ != nullptr) {
        canvas.ClipPath(clipBounds_->GetDrawingPath(), Drawing::ClipOp::INTERSECT, true);

    } else if (GetClipToRRect()) {
        canvas.ClipRoundRect(RSPropertyDrawableUtils::RRect2DrawingRRect(*rrect_), Drawing::ClipOp::INTERSECT, true);

    } else if (context.clipBounds_.borderRadius_.IsZero()) {
        canvas.ClipRoundRect(
            RSPropertyDrawableUtils::RRect2DrawingRRect(context.GetRRect()), Drawing::ClipOp::INTERSECT, true);

    } else if (node->GetType() == RSRenderNodeType::SURFACE_NODE && RSSystemProperties::GetCacheEnabledForRotation() &&
               node->ReinterpretCastTo<RSSurfaceRenderNode>()->IsAppWindow()) {
        Drawing::Rect rect = RSPropertyDrawableUtils::Rect2DrawingRect(context.GetBoundsRect());
        Drawing::RectI iRect(rect.GetLeft(), rect.GetTop(), rect.GetRight(), rect.GetBottom());
        canvas.ClipIRect(iRect, Drawing::ClipOp::INTERSECT);

    } else {
        canvas.ClipRect(
            RSPropertyDrawableUtils::Rect2DrawingRect(context.GetBoundsRect()), Drawing::ClipOp::INTERSECT, false);
    }
    context.clipBounds_.clipToBounds_ = clipBounds_;
    context.clipBounds_.clipRRect_ = *rrect_;
    needSync_ = true;
}

bool RSBoundsClipRenderModifier::GetClipToRRect()
{
    return rrect_ && !rrect_->rect_.IsEmpty();
}
} // namespace OHOS::Rosen::ModifierNG
