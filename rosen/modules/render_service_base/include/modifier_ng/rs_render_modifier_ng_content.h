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

#ifndef RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_CONTENT_H
#define RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_CONTENT_H

#include "modifier_ng/rs_render_modifier_ng.h"
#include "drawable/rs_render_node_drawable_adapter.h"

namespace OHOS::Rosen::ModifierNG {

class RSB_EXPORT RSChildrenDrawable : public RSDrawable {
public:
    RSChildrenDrawable() = default;
    ~RSChildrenDrawable() override = default;

    // bool IsAttached() const;
    // void OnAttach(RSRenderNode& node);
    // void OnDetach();

    // TBD
    static inline constexpr auto Type = ModifierNG::RSModifierType::CHILDREN;
    ModifierNG::RSModifierType GetType() const { return Type; };

    // void Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect) override
    // {
    //     onDraw(canvas, rect);
    // }

    // void Purge() override
    // {
    //     onPurge();
    //     onSync();
    // }

protected:
    // void onApply(RSModifierContext& context);
    void onSync() override;
    void onDraw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect);
    void onPurge();

    // bool needApply_ = true;
    // std::weak_ptr<RSRenderNode> target_;
    
private:
    bool needSync_ = false;
    std::vector<std::shared_ptr<DrawableV2::RSRenderNodeDrawableAdapter>> childrenDrawableVec_;
    std::vector<std::shared_ptr<DrawableV2::RSRenderNodeDrawableAdapter>> stagingChildrenDrawableVec_;

    // Shared Transition related
    // bool childrenHasSharedTransition_ = false;
    // bool OnSharedTransition(const std::shared_ptr<RSRenderNode>& node);
};

// class RSB_EXPORT RSContentStyleRenderModifier : public RSDisplayListRenderModifier {
class RSB_EXPORT RSContentStyleRenderModifier : public RSCustomRenderModifier<RSModifierType::CONTENT_STYLE> {
public:
    RSContentStyleRenderModifier() = default;
    RSContentStyleRenderModifier(const std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>>& properties) 
    {
        if (properties) {
            properties_.emplace(std::make_pair(RSPropertyType::CONTENT_STYLE, properties));
        }
    }
    ~RSContentStyleRenderModifier() override = default;

protected:
    void onApply(RSModifierContext& context) override;
    
private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;
    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
};

// class RSB_EXPORT RSForegroundStyleRenderModifier : public RSDisplayListRenderModifier {
class RSB_EXPORT RSForegroundStyleRenderModifier : public RSCustomRenderModifier<RSModifierType::FOREGROUND_STYLE> {
public:
    RSForegroundStyleRenderModifier() = default;
    RSForegroundStyleRenderModifier(const std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>>& properties) 
    {
        if (properties) {
            properties_.emplace(std::make_pair(RSPropertyType::FOREGROUND_STYLE, properties));
        }
    }
    ~RSForegroundStyleRenderModifier() override = default;

protected:
    void onApply(RSModifierContext& context) override;
    
private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;
    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
};

} // namespace OHOS::Rosen::ModifierNG
#endif // RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_CONTENT_H
