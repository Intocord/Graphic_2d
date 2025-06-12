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

#ifndef ROSEN_ENGINE_CORE_RENDER_UI_FILTER_BASE_H
#define ROSEN_ENGINE_CORE_RENDER_UI_FILTER_BASE_H

#include "modifier/rs_property.h"
#include "render/rs_render_filter_base.h"
#include "ui_effect/filter/include/filter_para.h"
#include "ui_effect/property/include/rs_ui_property_tag.h"
#include "ui_effect/property/include/rs_ui_template.h"

namespace OHOS {
namespace Rosen {

class RSNGFilterBase : std::enable_shared_from_this<RSNGFilterBase>  {
public:
    virtual ~RSNGFilterBase() = default;

    static std::shared_ptr<RSNGFilterBase> Create(RSUIFilterType type);

    static std::shared_ptr<RSNGFilterBase> Create(std::shared_ptr<FilterPara> filterPara);

    virtual RSUIFilterType GetType() const = 0;

    virtual std::shared_ptr<RSNGRenderFilterBase> GetRenderFilter() = 0;

    virtual bool SetValue(const std::shared_ptr<RSNGFilterBase>& other, std::shared_ptr<RSNode> node) = 0;

    virtual void Attach(const std::shared_ptr<RSNode>& node) = 0;

    virtual void Detach() = 0;

    bool Append(const std::shared_ptr<RSNGFilterBase>& filter);

    std::shared_ptr<RSNGFilterBase> GetNextEffect() const
    {
        return nextFilter_;
    }

    size_t GetEffectCount() const
    {
        size_t count = 1;
        auto current = nextFilter_;
        while (current) {
            count++;
            current = current->GetNextEffect();
        }
        return count;
    }

protected:
    void SetNextEffect(const std::shared_ptr<RSNGFilterBase>& nextFilter, std::shared_ptr<RSNode> node)
    {
        if (nextFilter_) {
            nextFilter_->Detach();
        }
        nextFilter_ = nextFilter;
        if (nextFilter_) {
            nextFilter_->Attach(node);
        }
    }

    void ConcatRenderFilter(std::shared_ptr<RSNGRenderFilterBase> front,
        std::shared_ptr<RSNGRenderFilterBase> back)
    {
        front->SetNextEffect(back);
    }

    std::shared_ptr<RSNGFilterBase> nextFilter_ = nullptr;
};

template<RSUIFilterType Type, typename... PropertyTags>
class RSNGFilterTemplate : public RSNGFilterBase {
public:
    RSNGFilterTemplate() = default;
    virtual ~RSNGFilterTemplate() override = default;

    RSUIFilterType GetType() const override
    {
        return Type;
    }

    std::shared_ptr<RSNGRenderFilterBase> GetRenderFilter() override
    {
        // 1. fill render filter's properties
        auto renderProperties = std::apply(
            [](auto&&... elems) { return std::make_tuple(elems.CreateRenderPropertyTag()...); }, properties_);

        // 2. Create render filter by type and fill properties
        auto current = RSUIFilterHelper::CreateRenderFilterByTuple<Type>(renderProperties);
        if (nextFilter_) {
            auto nextfilter = nextFilter_->GetRenderFilter();
            ConcatRenderFilter(current, nextfilter);
        }
        return current;
    }

    bool SetValue(const std::shared_ptr<RSNGFilterBase>& other, std::shared_ptr<RSNode> node) override
    {
        if (other == nullptr || GetType() != other->GetType()) {
            return false;
        }

        auto otherDown = std::static_pointer_cast<RSNGFilterTemplate<Type, PropertyTags...>>(other);
        auto& otherProps = otherDown->GetProperties();
        std::apply([&otherProps](const auto&... args) {
            (args.value_->Set(std::get<std::decay_t<decltype(args)>>(otherProps).value_->Get()), ...);}, properties_);

        auto otherNextFilter = other->GetNextEffect();
        if (!nextFilter_ || !nextFilter_->SetValue(otherNextFilter, node)) {
            SetNextEffect(otherNextFilter, node);
        }

        return true;
    }

    void Attach(const std::shared_ptr<RSNode>& node) override
    {
        std::apply([&node](const auto&... args) { (RSUIFilterUtils::Attach(args.value_, node), ...); }, properties_);
        if (nextFilter_) {
            nextFilter_->Attach(node);
        }
    };

    void Detach() override
    {
        std::apply([](const auto&... args) { (RSUIFilterUtils::Detach(args.value_), ...); }, properties_);
        if (nextFilter_) {
            nextFilter_->Detach();
        }
    };

    template<typename Tag>
    static constexpr bool Contains()
    {
        return (std::is_same_v<Tag, PropertyTags> || ...);
    };

    template<typename Tag>
    constexpr const auto& Getter() const
    {
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Getter: No properties are defined in this group.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_;
    }

    template<typename Tag>
    constexpr void Setter(typename Tag::ValueType value)
    {
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Setter: No properties are defined in this group.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_->Set(value);
    }

    const std::tuple<PropertyTags...>& GetProperties() const
    {
        return properties_;
    }

private:
    RSNGFilterTemplate(std::tuple<PropertyTags...>&& properties) : properties_(std::move(properties)) {}
    std::tuple<PropertyTags...> properties_;
};

#define ADD_PROPERTY_TAG(Effect, Prop) Effect##Prop##Tag

#define DECLARE_FILTER(FilterName, FilterType, ...) \
    using RSNG##FilterName##Filter = RSNGFilterTemplate<RSUIFilterType::FilterType, __VA_ARGS__>

DECLARE_FILTER(Blur, BLUR,
    ADD_PROPERTY_TAG(Blur, RadiusX),
    ADD_PROPERTY_TAG(Blur, RadiusY)
);

DECLARE_FILTER(DispDistort, DISPLACEMENT_DISTORT,
    ADD_PROPERTY_TAG(DispDistort, Factor)
);

DECLARE_FILTER(SoundWave, SOUND_WAVE,
    ADD_PROPERTY_TAG(SoundWave, ColorA),
    ADD_PROPERTY_TAG(SoundWave, ColorB),
    ADD_PROPERTY_TAG(SoundWave, ColorC),
    ADD_PROPERTY_TAG(SoundWave, ColorProgress),
    ADD_PROPERTY_TAG(SoundWave, CenterBrightness),
    ADD_PROPERTY_TAG(SoundWave, Intensity),
    ADD_PROPERTY_TAG(SoundWave, AlphaA),
    ADD_PROPERTY_TAG(SoundWave, AlphaB),
    ADD_PROPERTY_TAG(SoundWave, ProgressA),
    ADD_PROPERTY_TAG(SoundWave, ProgressB)
);

DECLARE_FILTER(EdgeLight, EDGE_LIGHT,
    ADD_PROPERTY_TAG(EdgeLight, Color),
    ADD_PROPERTY_TAG(EdgeLight, Alpha)
);

DECLARE_FILTER(Dispersion, DISPERSION,
    ADD_PROPERTY_TAG(Dispersion, Opacity),
    ADD_PROPERTY_TAG(Dispersion, RedOffset),
    ADD_PROPERTY_TAG(Dispersion, GreenOffset),
    ADD_PROPERTY_TAG(Dispersion, BlueOffset)
);

DECLARE_FILTER(BezierWarp, BEZIER_WARP,
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint0),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint1),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint2),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint3),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint4),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint5),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint6),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint7),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint8),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint9),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint10),
    ADD_PROPERTY_TAG(BezierWarp, ControlPoint11)
);

#undef ADD_PROPERTY_TAG
#undef DECLARE_FILTER

} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_ENGINE_CORE_RENDER_UI_FILTER_BASE_H
