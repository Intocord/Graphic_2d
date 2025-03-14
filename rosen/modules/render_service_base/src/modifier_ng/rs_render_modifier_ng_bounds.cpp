#include "modifier_ng/rs_render_modifier_ng_bounds.h"

// void OHOS::Rosen::ModifierNG::RSBoundsRenderModifier::onSync() {
//     if (needSync_) {
//         renderCornerRadius = cornerRadius;
//         renderBounds = bounds;
//     }
//     needSync_ = false;
// }

void OHOS::Rosen::ModifierNG::RSBoundsRenderModifier::onApply(RSModifierContext& context)
{
    bounds=Getter<Vector4f>(RSPropertyType::BOUNDS, {0.0f, 0.0f, 0.0f, 0.0f});
    cornerRadius=Getter<Vector4f>(RSPropertyType::CORNER_RADIUS, {0.0f, 0.0f, 0.0f, 0.0f});
    context.bounds_.SetLeft(bounds.x_);
    context.bounds_.SetTop(bounds.y_);
    context.bounds_.SetRight(bounds.z_);
    context.bounds_.SetBottom(bounds.w_);
    context.borderRadius_ = cornerRadius;
}