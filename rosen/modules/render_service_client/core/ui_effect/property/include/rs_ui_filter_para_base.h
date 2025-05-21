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

// ===========================================================================
// Property 相关
// ===========================================================================
template<const char* Name, class PropertyType>
struct PropertyTagBase {
    static constexpr const char* Tag = Name;
    std::shared_ptr<PropertyType> value_;
};

template<typename T, const char* Name>
using RSPropertyTag = PropertyTagBase<Name, RSProperty<T>>;

template<typename T, const char* Name>
using RSAnimatablePropertyTag  = PropertyTagBase<Name, RSAnimatableProperty<T>>;

// ===========================================================================
// Define Filter base class and template
// ===========================================================================
enum RSNGFilterType : uint16_t {
    INVALID = 0,
    BLUR,
    DISTORTION
};

class RSNGFilterBase {
public:
    virtual ~RSNGFilterBase() = default;
    RSNGFilterBase(const RSNGFilterBase&) = delete;
    RSNGFilterBase& operator=(const RSNGFilterBase&) = delete;

    virtual RSNGFilterType GetType() const = 0;

    virtual bool Marshalling(Parcel& parcel) const = 0;

    // 查表找到对应的Unmarshalling函数，调用
    [[nodiscard]] static std::shared_ptr<RSNGFilterBase> Unmarshalling(Parcel& parcel)
    {
        RSNGFilterType type = static_cast<RSNGFilterType>(parcel.ReadUint16());
        switch (type) {
            case RSNGFilterType::BLUR:
                return RSNGBlurFilter::Unmarshalling(parcel);
            case RSNGFilterType::DISTORTION:
                return RSNGDispDistortFilter::Unmarshalling(parcel);
            default:
                return nullptr;
        }
    }

    // 向尾部添加一个filter
    void Append(const std::shared_ptr<RSNGFilterBase>& nextFilter)
    {
        auto current = this;
        while (current->nextFilter_) {
            current = current->nextFilter_.get();
        }
        current->nextFilter_ = nextFilter;
    }

    // 设置下一个filter
    void SetNextFilter(const std::shared_ptr<RSNGFilterBase>& nextFilter)
    {
        nextFilter_ = nextFilter;
    }

    // 获取下一个filter
    std::shared_ptr<RSNGFilterBase> GetNextFilter() const
    {
        return nextFilter_;
    }

    // 获取过滤器数量
    uint8_t GetFilterCount() const
    {
    uint8_t count = 1;
    auto current = nextFilter_;
    while (current) {
        count++;
        current = current->GetNextFilter();
    }
    return count;
    }

private:
    std::shared_ptr<RSNGFilterBase> nextFilter_ = nullptr;
};

template<RSNGFilterType type, typename... PropertyTags>
class RSNGFilterTemplate : public RSNGFilterBase {
public:
    RSNGFilterTemplate() = default;
    ~RSNGFilterTemplate() override = default;

    RSNGFilterType GetType() const override
    {
        return type;
    }

    template<typename Tag>
    static constexpr bool Contains()
    {
        return (std::is_same_v<Tag, PropertyTags> || ...);
    };

    template<typename Tag>
    constexpr const auto& Getter() const
    {
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Getter: No properties are defined in this filter.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_;
    }

    template<typename Tag>
    constexpr void Setter(typename Tag::PropertyType value)
    {
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Setter: No properties are defined in this filter.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        // 存在空指针解引用问题，取消constexpr声明or考虑PropertyTagBase里面支持值类型是否可行
        return std::get<Tag>(properties_).value_->Set(value);
    }

    bool Marshalling(Parcel& parcel) const override
    {
        return RSMarshallingHelper::Marshalling(parcel, type) &&
               std::apply([&parcel](const auto&... args) { return RSMarshallingHelper::Marshalling(parcel, args...); },
                   properties_);
    };

    [[nodiscard]] static std::shared_ptr<RSNGFilterTemplate<type, PropertyTags...>> Unmarshalling(Parcel& parcel)
    {
        std::tuple<PropertyTags...> properties;
        if (!std::apply(
            [&parcel](auto&... args) { return RSMarshallingHelper::Unmarshalling(parcel, args...); }, properties)) {
            return nullptr;
        }
        return std::make_shared<RSNGFilterTemplate<type, PropertyTags...>>(std::move(properties));
    }

private:
    RSNGFilterTemplate(std::tuple<PropertyTags...>&& properties) : properties_(std::move(properties)) {}
    std::tuple<PropertyTags...> properties_;
};

// ===========================================================================
// Define the specific filters
// ===========================================================================
// Define the property tag names, these should be unique
inline static constexpr char BLUR_RADIUS_X_NAME[] = "BLUR_RADIUS_X";
inline static constexpr char BLUR_RADIUS_Y_NAME[] = "BLUR_RADIUS_Y";
inline static constexpr char DISP_DISTORT_FACTOR_NAME[] = "DISP_DISTORT_FACTOR";
inline static constexpr char DISP_DISTORT_STYLE_NAME[] = "DISP_DISTORT_STYLE";

// Blur filter properties
using RadiusXTag = RSAnimatablePropertyTag<float, BLUR_RADIUS_X_NAME>;
using RadiusYTag = RSAnimatablePropertyTag<float, BLUR_RADIUS_Y_NAME>;
using RSNGBlurFilter = RSNGFilterTemplate<RSNGFilterType::BLUR, RadiusXTag, RadiusYTag>;

// Distortion filter properties
using FactorTag = RSAnimatablePropertyTag<Vector2f, DISP_DISTORT_FACTOR_NAME>;
using StyleTag = RSPropertyTag<uint32_t, DISP_DISTORT_STYLE_NAME>;
class RSNGDispDistortFilter : public RSNGFilterTemplate<RSNGFilterType::DISTORTION, FactorTag, StyleTag>
{
public:
    RSNGDispDistortFilter() = default;
    ~RSNGDispDistortFilter() override = default;

    // Add any additional methods or properties specific to the distortion filter here
};
// ===========================================================================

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