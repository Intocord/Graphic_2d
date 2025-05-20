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
#include <tuple>

#include "modifier/rs_property.h"
#include "render/rs_render_filter_base.h"

namespace OHOS {
namespace Rosen {

// Property 相关
template<typename T, const char* Name, template<typename> class PropertyType>
struct PropertyTagBase {
    using ValueType = T;
    static constexpr const char* Tag = Name;
    std::shared_ptr<PropertyType<T>> value_;
};

template<typename T, const char* Name>
using RSPropertyTag = PropertyTagBase<T, Name, RSProperty>;

template<typename T, const char* Name>
using RSAnimatablePropertyTag  = PropertyTagBase<T, Name, RSAnimatableProperty>;

template<template<typename> class PropertyType, typename... PropertyTags>
class RSPropertyGroupTemplate {
public:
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

private:
    std::tuple<PropertyTags...> properties_;
};

template<typename... PropertyTags>
using RSPropertyGroup = RSPropertyGroupTemplate<RSProperty, PropertyTags...>;

template<typename... PropertyTags>
using RSAnimatablePropertyGroup = RSPropertyGroupTemplate<RSAnimatableProperty, PropertyTags...>;

// Filter 相关
class RSNGFilterBase {
public:
    virtual ~RSNGFilterBase() = default;
};

template<typename AnimatablePropertyGroup, typename PropertyGroup>
class RSNGFilterTemplate : public RSNGFilterBase {
public:
    RSNGFilterTemplate() = default;
    virtual ~RSNGFilterTemplate() = default;

    template<typename Tag>
    const auto& Getter() const
    {
        static_assert(
            (AnimatablePropertyGroup::template Contains<Tag>() || PropertyGroup::template Contains<Tag>()),
            "Tag not found in any property group."
        );
        static_assert(
            !(AnimatablePropertyGroup::template Contains<Tag>() && PropertyGroup::template Contains<Tag>()),
            "Target Property tag cannot exist in both groups"
        );
        if constexpr (AnimatablePropertyGroup::template Contains<Tag>()) {
            return animatableProperties_.template Getter<Tag>();
        } else { (PropertyGroup::template Contains<Tag>()) {
            return properties_.template Getter<Tag>();
        }
    }

    template<typename Tag>
    void Setter(typename Tag::ValueType value)
    {
        static_assert(
            (AnimatablePropertyGroup::template Contains<Tag>() || PropertyGroup::template Contains<Tag>()),
            "Tag not found in any property group."
        );
        static_assert(
            !(AnimatablePropertyGroup::template Contains<Tag>() && PropertyGroup::template Contains<Tag>()),
            "Target Property tag cannot exist in both groups"
        );
        if constexpr (AnimatablePropertyGroup::template Contains<Tag>()) {
            animatableProperties_.template Setter<Tag>(value);
        } else (PropertyGroup::template Contains<Tag>()) {
            properties_.template Setter<Tag>(value);
        }

protected:
    // 用组合的方式管理可动画属性和不可动画属性，避免继承的复杂性
    AnimatablePropertyGroup animatableProperties_;
    PropertyGroup properties_;
};


// Define the property tag names, these should be unique
inline constexpr char BLUR_RADIUS_X_NAME[] = "BLUR_RADIUS_X";
inline constexpr char BLUR_RADIUS_Y_NAME[] = "BLUR_RADIUS_Y";
inline constexpr char DISP_DISTORT_FACTOR_NAME[] = "DISP_DISTORT_FACTOR";
inline constexpr char DISP_DISTORT_STYLE_NAME[] = "DISP_DISTORT_STYLE";

class RSNGBlurFilter : public RSNGFilterTemplate<
    RSAnimatablePropertyGroup<RSNGBlurFilter::RadiusXTag, RSNGBlurFilter::RadiusYTag>, // 可动画属性集合
    RSPropertyGroup<> // 不可动画属性集合，支持空集合
> {
public:
    using RadiusXTag = RSAnimatablePropertyTag<float, BLUR_RADIUS_X_NAME>;
    using RadiusYTag = RSAnimatablePropertyTag<float, BLUR_RADIUS_Y_NAME>;

    RSNGBlurFilter() = default;
    ~RSNGBlurFilter() override = default;
};

class RSNGDispDistortFilter : public RSNGFilterTemplate<
    RSAnimatablePropertyGroup<RSNGDispDistortFilter::FactorTag>, // 可动画属性集合
    RSPropertyGroup<RSNGDispDistortFilter::StyleTag> // 不可动画属性集合
> {
public:
    using FactorTag = RSAnimatablePropertyTag<Vector2f, DISP_DISTORT_FACTOR_NAME>;
    using StyleTag = RSPropertyTag<uint32_t, DISP_DISTORT_STYLE_NAME>;

    RSNGDispDistortFilter() = default;
    ~RSNGDispDistortFilter() override = default;
};

class RSC_EXPORT RSUIFilterParaBase : public RSPropertyBase, public std::enable_shared_from_this<RSUIFilterParaBase> {
public:
    RSUIFilterParaBase(RSUIFilterType type) : type_(type) {}
    virtual ~RSUIFilterParaBase() = default;

    RSUIFilterType GetType() const;

    RSUIFilterType GetMaskType() const;

    virtual bool IsValid() const;

    virtual void GetDescription(std::string& out) const {}

    virtual void Dump(std::string& out) const;

    virtual bool Equals(const std::shared_ptr<RSUIFilterParaBase>& other) = 0;

    virtual void SetProperty(const std::shared_ptr<RSUIFilterParaBase>& other) = 0;

    void OnAttach(RSNode& node);

    virtual std::shared_ptr<RSRenderFilterParaBase> CreateRSRenderFilter()
    {
        return nullptr;
    }

    std::map<RSUIFilterType, std::shared_ptr<RSPropertyBase>> GetFilterProperties() const;

    template<typename PropertyType, typename T>
    inline void Setter(RSUIFilterType type, const T& value)
    {
        auto it = properties_.find(type);
        if (it != properties_.end()) {
            auto property = std::static_pointer_cast<PropertyType>(it->second);
            if (property) {
                property->Set(value);
            }
        } else {
            std::shared_ptr<RSPropertyBase> property = std::make_shared<PropertyType>(value);
            properties_[type] = property;
        }
    }

    std::shared_ptr<RSRenderPropertyBase> GetRSRenderProperty(RSUIFilterType type) const;

    inline std::shared_ptr<RSPropertyBase> GetRSProperty(RSUIFilterType type) const
    {
        auto it = properties_.find(type);
        if (it == properties_.end()) {
            return nullptr;
        }
        return it->second;
    }

    void Clear();

    virtual std::vector<std::shared_ptr<RSPropertyBase>> GetLeafProperties();

protected:
    std::weak_ptr<RSNode> node_;
    RSUIFilterType type_;
    RSUIFilterType maskType_ = RSUIFilterType::NONE;
    std::map<RSUIFilterType, std::shared_ptr<RSPropertyBase>> properties_;
};
} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_ENGINE_CORE_RENDER_UI_FILTER_BASE_H