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

#ifndef RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_BACKGROUND_H
#define RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_BACKGROUND_H

#include "modifier_ng/rs_render_modifier_ng.h"

namespace OHOS::Rosen::ModifierNG {
class RSB_EXPORT RSBackgroundColorRenderModifier : public RSDisplayListRenderModifier {
public:
    RSBackgroundColorRenderModifier() = default;
    ~RSBackgroundColorRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::BACKGROUND_COLOR;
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

class RSB_EXPORT RSBackgroundShaderRenderModifier : public RSDisplayListRenderModifier {
public:
    RSBackgroundShaderRenderModifier() = default;
    ~RSBackgroundShaderRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::BACKGROUND_SHADER;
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

class RSB_EXPORT RSBackgroundImageRenderModifier : public RSDisplayListRenderModifier {
public:
    RSBackgroundImageRenderModifier() = default;
    ~RSBackgroundImageRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::BACKGROUND_IMAGE;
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

class RSB_EXPORT RSBackgroundFilterRenderModifier : public RSDisplayListRenderModifier {
public:
    RSBackgroundFilterRenderModifier() = default;
    ~RSBackgroundFilterRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::BACKGROUND_FILTER;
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

class RSB_EXPORT RSUseEffectRenderModifier : public RSDisplayListRenderModifier {
public:
    RSUseEffectRenderModifier() = default;
    ~RSUseEffectRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::USE_EFFECT;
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

class RSB_EXPORT RSDynamicLightUpRenderModifier : public RSDisplayListRenderModifier {
public:
    RSDynamicLightUpRenderModifier() = default;
    ~RSDynamicLightUpRenderModifier() override = default;

    static inline constexpr auto Type = ModifierNG::RSModifierType::DYNAMIC_LIGHT_UP;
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

// class RSB_EXPORT RSBackgroundStyleRenderModifier : public RSDisplayListRenderModifier {
class RSB_EXPORT RSBackgroundStyleRenderModifier : public RSCustomRenderModifier<RSModifierType::BACKGROUND_STYLE> {
public:
    RSBackgroundStyleRenderModifier() = default;
    RSBackgroundStyleRenderModifier(const std::shared_ptr<RSRenderProperty<Drawing::DrawCmdListPtr>>& properties) 
    {
        if (properties) {
            properties_.emplace(std::make_pair(RSPropertyType::BACKGROUND_STYLE, properties));
        }
    }
    ~RSBackgroundStyleRenderModifier() override = default;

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
#endif // RENDER_SERVICE_BASE_MODIFIER_NG_RS_RENDER_MODIFIER_NG_BACKGROUND_H
