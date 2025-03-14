#include "modifier_ng/rs_render_modifier_ng_frame.h"

#include "pipeline/rs_recording_canvas.h"

#include "drawable/rs_property_drawable.h"
#include "modifier_ng/rs_render_modifier_utils.h"

void OHOS::Rosen::ModifierNG::RSFrameRenderModifier::onApply(RSModifierContext& context)
{
    if (!isFrameValid()) {
        return;
    }

    frame = Getter<Vector4f>(RSPropertyType::FRAME);
    frameGravity = Getter<Gravity>(RSPropertyType::FRAME_GRAVITY, Gravity{});
    context.frame_.SetLeft(frame.x_);
    context.frame_.SetTop(frame.y_);
    context.frame_.SetRight(frame.z_);
    context.frame_.SetBottom(frame.w_);
    context.frameGravity_ = frameGravity;
    RSDisplayListModifierUpdater updater(0, 0, this);
    CalculateFrameOffset(context);
    updater.GetRecordingCanvas()->Translate(frameOffsetX_, frameOffsetY_);
    needSync_ = true;
}

bool OHOS::Rosen::ModifierNG::RSFrameRenderModifier::isFrameValid()
{
    return HasProperty(RSPropertyType::FRAME);
}

void OHOS::Rosen::ModifierNG::RSFrameRenderModifier::CalculateFrameOffset(RSModifierContext& context) {
    frameOffsetX_ = context.frame_.GetLeft() - context.bounds_.GetLeft();
    frameOffsetY_ = context.frame_.GetTop() - context.bounds_.GetTop();
    if (isinf(frameOffsetX_)) {
        frameOffsetX_ = 0.;
    }
    if (isinf(frameOffsetY_)) {
        frameOffsetY_ = 0.;
    }
    if (frameOffsetX_ != 0. || frameOffsetY_ != 0.) {
        isDrawn_ = true;
    }
}
