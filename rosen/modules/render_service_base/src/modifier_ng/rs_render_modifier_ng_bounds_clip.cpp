#include "modifier_ng/rs_render_modifier_ng_bounds_clip.h"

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

// void OHOS::Rosen::ModifierNG::RSBoundsClipRenderModifier::onSync() {
//     if (needSync_) {
//         renderRrect = std::move(rrect);
//         renderClipBounds = std::move(clipBounds);
//         renderClipToBounds = clipToBounds;
//     }
//     needSync_ = false;
// }

void OHOS::Rosen::ModifierNG::RSBoundsClipRenderModifier::onApply(RSModifierContext& context)
{
    rrect = (*Getter<std::shared_ptr<RRect>>(RSPropertyType::CLIP_RRECT, nullptr));
    clipBounds = Getter<std::shared_ptr<RSPath>>(RSPropertyType::CLIP_BOUNDS, nullptr);
    clipToBounds = Getter<bool>(RSPropertyType::CLIP_TO_BOUNDS, false);

    auto node = target_.lock();
    // RSProperties& properties = node.GetRenderProperties();
    RSDisplayListModifierUpdater updater(0, 0, this);
    auto& canvas = *updater.GetRecordingCanvas();
    if (clipBounds != nullptr) {
        canvas.ClipPath(clipBounds->GetDrawingPath(), Drawing::ClipOp::INTERSECT, true);

    } else if (GetClipToRRect()) {
        canvas.ClipRoundRect(RSPropertyDrawableUtils::RRect2DrawingRRect(rrect.value()), Drawing::ClipOp::INTERSECT, true);

    } else if (context.borderRadius_.IsZero()) {
        canvas.ClipRoundRect(
            RSPropertyDrawableUtils::RRect2DrawingRRect(context.GetRRect()), Drawing::ClipOp::INTERSECT, true);

    } else if (node->GetType() == RSRenderNodeType::SURFACE_NODE &&
               RSSystemProperties::GetCacheEnabledForRotation() &&
               node->ReinterpretCastTo<RSSurfaceRenderNode>()->IsAppWindow()) {
        Drawing::Rect rect = RSPropertyDrawableUtils::Rect2DrawingRect(context.GetBoundsRect());
        Drawing::RectI iRect(rect.GetLeft(), rect.GetTop(), rect.GetRight(), rect.GetBottom());
        canvas.ClipIRect(iRect, Drawing::ClipOp::INTERSECT);

    } else {
        canvas.ClipRect(
            RSPropertyDrawableUtils::Rect2DrawingRect(context.GetBoundsRect()), Drawing::ClipOp::INTERSECT, false);
    }
    context.clipBounds = clipBounds->GetDrawingPath();
    needSync_ = true;
}

bool OHOS::Rosen::ModifierNG::RSBoundsClipRenderModifier::GetClipToRRect()
{
    return rrect.has_value() && !rrect->rect_.IsEmpty();
}
