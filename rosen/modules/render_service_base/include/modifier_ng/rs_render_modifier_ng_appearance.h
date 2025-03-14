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

#ifndef RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_APPEARANCE_H
#define RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_APPEARANCE_H

#include "modifier_ng/rs_render_modifier_ng.h"

namespace OHOS::Rosen::ModifierNG {

class RSB_EXPORT RSMaskRenderModifier : public RSDisplayListRenderModifier {
public:
    RSMaskRenderModifier() = default;
    ~RSMaskRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::MASK;
    ModifierNG::RSModifierType GetType() const override
    {
        return Type;
    };

private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;
    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
    // void onApply(RSModifierContext& context) override;
};

// class RSB_EXPORT RSTransitionStyleRenderModifier : public RSDisplayListRenderModifier {
class RSB_EXPORT RSTransitionStyleRenderModifier : public RSCustomRenderModifier<RSModifierType::TRANSITION> {
public:
    RSTransitionStyleRenderModifier() = default;
    RSTransitionStyleRenderModifier(const std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>>& properties)
    {
        if (properties) {
            properties_.emplace(std::make_pair(RSPropertyType::TRANSITION, properties));
        }
    }
    ~RSTransitionStyleRenderModifier() override = default;

protected:
    void onApply(RSModifierContext& context) override;

private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;
    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
};

class RSB_EXPORT RSOutlineRenderModifier : public RSDisplayListRenderModifier {
public:
    RSOutlineRenderModifier() = default;
    ~RSOutlineRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::OUTLINE;
    ModifierNG::RSModifierType GetType() const override
    {
        return Type;
    };

private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;
    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
    // void onApply(RSModifierContext& context) override;
};

class RSB_EXPORT RSShadowRenderModifier : public RSDisplayListRenderModifier {
public:
    RSShadowRenderModifier() = default;
    ~RSShadowRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::SHADOW;
    ModifierNG::RSModifierType GetType() const override
    {
        return Type;
    };

private:
    static const LegacyPropertyApplierMap LegacyPropertyApplierMap_;
    const LegacyPropertyApplierMap& GetLegacyPropertyApplierMap() const override
    {
        return LegacyPropertyApplierMap_;
    }
    // void onApply(RSModifierContext& context) override;
};

} // namespace OHOS::Rosen::ModifierNG
#endif // RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_APPEARANCE_H
