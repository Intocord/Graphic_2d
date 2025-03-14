#include "modifier_ng/rs_render_modifier_ng_frame_clip.h"

#include "drawable/rs_property_drawable_utils.h"
#include "drawable/rs_render_node_drawable_adapter.h"

#include "drawable/rs_property_drawable.h"
#include "modifier_ng/rs_render_modifier_utils.h"
#include "pipeline/rs_recording_canvas.h"

void OHOS::Rosen::ModifierNG::RSFrameClipRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) {
    if(clipToFrame)
    {
        canvas.ClipRect(renderClipRect_, Drawing::ClipOp::INTERSECT, false);
    }
    else{
        canvas.ClipRect(renderClipRect_);
    }

}
void OHOS::Rosen::ModifierNG::RSFrameClipRenderModifier::onSync() {
    if (needSync_) {
        renderClipRect_ = stagingClipRect_;
        }
    needSync_ = false;
}

bool OHOS::Rosen::ModifierNG::RSFrameClipRenderModifier::isFrameClipValid()
{
    return (HasProperty(RSPropertyType::CLIP_TO_FRAME) || HasProperty(RSPropertyType::CUSTOM_CLIP_TO_FRAME));
}

void OHOS::Rosen::ModifierNG::RSFrameClipRenderModifier::onApply(RSModifierContext& context) {
    if (!isFrameClipValid()) {
        return;
    }
    clipToFrame = Getter<bool>(RSPropertyType::CLIP_TO_FRAME);
    customClipToFrame = Getter<Vector4f>(RSPropertyType::CUSTOM_CLIP_TO_FRAME);
    
    if (clipToFrame) {
         stagingClipRect_ = RSPropertyDrawableUtils::Rect2DrawingRect({ context.frame_.GetLeft(),
             context.frame_.GetTop(), context.frame_.GetWidth(), context.frame_.GetHeight() });
    } else {
        stagingClipRect_ =
            Drawing::Rect(customClipToFrame.x_, customClipToFrame.y_, customClipToFrame.z_, customClipToFrame.w_);
    }
    context.clipToFrame_=stagingClipRect_;
    needSync_ = true;
}
