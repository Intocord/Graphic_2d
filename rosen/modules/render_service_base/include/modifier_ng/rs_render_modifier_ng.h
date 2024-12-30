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

#ifndef RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_H
#define RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_H

#include "recording/draw_cmd_list.h"

#include "common/rs_macros.h"
#include "common/rs_vector4.h"
#include "modifier/rs_render_property.h"
#include "pipeline/rs_paint_filter_canvas.h"

namespace OHOS::Rosen::ModifierNG {
struct RSModifierContext;

class RSB_EXPORT RSDrawable {
public:
    // move staging value to render value
    void Sync();
    // use render value to draw on canvas
    virtual void Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) = 0;

    // clear staging values, and clear render value via a sync
    virtual void Purge();

protected:
    RSDrawable() = default;
    virtual ~RSDrawable() = default;
    bool needSync_ = true; // need call sync

    virtual void onSync() = 0;
};

// =============================================
// life cycle of RSRenderModifier 
// 1. Create & animate
//   Create instance of RSRenderModifier and attach RSRenderProperty(s) to it, animate may change RSRenderProperty's value
// 2. Apply
//   Apply RSRenderProperty(s) to staging value
// 3. Sync
//   Move staging value to render value
// 4. Draw
//   Use render value to draw on canvas
// 5. Purge
//   Clear staging values, and clear render value via a sync
class RSB_EXPORT RSRenderModifier : public RSDrawable {
public:
    // RSRenderProperty(s) to staging value
    void Apply(RSModifierContext& context);
    void Purge() override;

    void AttachProperty(RSModifierType type, const std::shared_ptr<RSRenderPropertyBase>& property);
    void DetachProperty(RSModifierType type);

protected:
    RSRenderModifier() = default;
    ~RSRenderModifier() override = default;

    // only accept properties on white list ?
    std::map<RSModifierType, std::shared_ptr<RSRenderPropertyBase>> properties_;

    virtual void onApply(RSModifierContext& context) = 0;
    ModifierId id_;

    bool needApply_ = true;
};

// =============================================
// modifiers that can be recorded as display list
class RSB_EXPORT RSDisplayListRenderModifier : public RSRenderModifier {
public:
    void Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) override;
    void Purge() override;

protected:
    RSDisplayListRenderModifier() = default;
    ~RSDisplayListRenderModifier() override = default;

    void onSync() override;

    // Staging Value
    Drawing::DrawCmdListPtr stagingDrawCmd_;
    // Render Value
    Drawing::DrawCmdListPtr renderDrawCmd_;
    friend class RSDisplayListModifierUpdater;
};

// =============================================
// matrix
class RSB_EXPORT RSTransformModifier : public RSRenderModifier {
public:
    RSTransformModifier() = default;
    ~RSTransformModifier() override = default;

    void Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) override;

private:
    void onApply(RSModifierContext& context) override;
    void onSync() override;

    // Staging Value
    Drawing::Matrix stagingMatrix_;
    // Render Value
    Drawing::Matrix renderMatrix_;
};

class RSB_EXPORT RSBorderRenderModifier : public RSDisplayListRenderModifier {
public:
    RSBorderRenderModifier() = default;

private:
    void onApply(RSModifierContext& context) override;
};

// Holds DrawCmdList
class RSB_EXPORT RSCustomRenderModifier : public RSDisplayListRenderModifier {
public:
    RSCustomRenderModifier(std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>> cmdList)
    {}

private:
    void onApply(RSModifierContext& context) override;
};
} // namespace OHOS::Rosen::ModifierNG
#endif // RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_H
