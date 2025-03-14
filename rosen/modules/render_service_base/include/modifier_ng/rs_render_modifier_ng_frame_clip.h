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

#ifndef RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_FRAME_CLIP_H
#define RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_FRAME_CLIP_H
#include "modifier_ng/rs_render_modifier_ng.h"

namespace OHOS::Rosen::ModifierNG {
class RSB_EXPORT RSFrameClipRenderModifier : public RSRenderModifier {
public:
    RSFrameClipRenderModifier() = default;
    ~RSFrameClipRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::CLIP_TO_FRAME;
    ModifierNG::RSModifierType GetType() const override
    {
        return Type;
    };

    void Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) override;

protected:
    void onSync() override;

private:
    bool isFrameClipValid();
    void onApply(RSModifierContext& context) override;

    Drawing::Rect stagingClipRect_;
    Drawing::Rect renderClipRect_;
    bool clipToFrame = false;
    Vector4f customClipToFrame= { 0.0f, 0.0f, 0.0f, 0.0f };

    // Vector4f renderCustomClipToFrame = { 0.0f, 0.0f, 0.0f, 0.0f };
    // bool renderClipToFrame = false;
};

} // namespace OHOS::Rosen::ModifierNG

#endif // RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_FRAME_H
