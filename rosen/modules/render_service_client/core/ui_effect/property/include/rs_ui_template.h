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

#ifndef ROSEN_ENGINE_CORE_RENDER_UI_TEMPLATE_H
#define ROSEN_ENGINE_CORE_RENDER_UI_TEMPLATE_H
#include <type_traits>

#include "modifier/rs_property.h"
#include "ui_effect/property/include/rs_ui_property_tag.h"

namespace OHOS {
namespace Rosen {

template <typename Derived, typename ServerType>
class RSNGRenderEffectClientBase: public std::enable_shared_from_this<Derived> {
public:
    virtual ~RSNGRenderEffectClientBase();
    virtual RSUIFilterType GetType() const = 0;
    // TODO: Give a better name for the generalization of GetRenderFilter(),
    //       then refactor RSNGFilterBase and RSNGFilterTemplate
    // virtual std::shared_ptr<ServerType> GetServerType() = 0; 
    virtual bool SetValue(const std::shared_ptr<Derived>& other, std::shared_ptr<RSNode> node) = 0;
    virtual bool Attach(const std::shared_ptr<RSNode>& node) = 0;
    virtual void Detach() = 0;

protected:
    [[nodiscard]] virtual bool OnSetValue(const std::shared_ptr<Derived>& other, std::shared_ptr<RSNode> node) = 0;
    [[nodiscard]] virtual bool OnAttach(const std::shared_ptr<RSNode>& node) = 0;
    virtual void OnDetach() = 0;
};

namespace {
    template <typename T>
    struct is_property_tag : std::false_type {};
    
    template <const char* Name, class PropertyType>
    struct is_property_tag<PropertyTagBase<Name, PropertyType>> : std::true_type {};

    template <typename T>
    inline constexpr bool is_property_tag_v = is_property_tag<T>::value;
}

template <typename Base, typename ServerType, RSUIFilterType Type, typename... PropertyTags>
class RSNGRenderClientTemplate: public Base {
    static_assert(std::is_base_of_v<RSNGRenderEffectClientBase<Base, ServerType>, Base>,
        "RSNGRenderClientTemplate: Base must be a subclass of RSNGRenderEffectClientBase<Base>");
    static_assert(Type != RSUIFilterType::INVALID,
        "RSNGRenderClientTemplate: Type cannot be INVALID");
public:
    RSNGRenderClientTemplate() = default;
    virtual ~RSNGRenderClientTemplate() override = default;

    RSUIFilterType GetType() const override
    {
        return Type;
    }

    bool SetValue(const std::shared_ptr<Base>& other, std::shared_ptr<RSNode> node) override
    {
        if (other == nullptr || GetType() != other->GetType()) {
            return false;
        }

        auto otherDown = std::static_pointer_cast<Base>(other);
        auto& otherProps = otherDown->GetProperties();
        std::apply([&otherProps](const auto&... args) {
            (args.value_->Set(std::get<std::decay_t<decltype(args)>>(otherProps).value_->Get()), ...);}, properties_);
        
        return Base::OnSetValue(other, node);
    }

    void Attach(const std::shared_ptr<RSNode>& node) override
    {
        std::apply([&node](const auto&... args) { (RSUIFilterUtils::Attach(args.value_, node), ...); }, properties_);
        Base::OnAttach(node);
    }

    void Detach() override
    {
        std::apply([](const auto&... args) { (RSUIFilterUtils::Detach(args.value_), ...); }, properties_);
        Base::OnDetach();
    }

    template<typename Tag>
    static constexpr bool Contains()
    {
        static_assert(is_property_tag_v<Tag>, "Tag must be a property tag.");
        return (std::is_same_v<Tag, PropertyTags> || ...);
    };

    template<typename Tag>
    constexpr const auto& Getter() const
    {
        static_assert(is_property_tag_v<Tag>, "Tag must be a property tag.");
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Getter: No properties are defined in this group.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_;
    }

    template<typename Tag>
    constexpr void Setter(typename Tag::ValueType value)
    {
        static_assert(is_property_tag_v<Tag>, "Tag must be a property tag.");
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Setter: No properties are defined in this group.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_->Set(value);
    }

    const std::tuple<PropertyTags...>& GetProperties() const
    {
        return properties_;
    }

private:
    RSNGRenderClientTemplate(std::tuple<PropertyTags...>&& properties) : properties_(std::move(properties)) {}
    std::tuple<PropertyTags...> properties_;
};

} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_ENGINE_CORE_RENDER_UI_TEMPLATE_H

