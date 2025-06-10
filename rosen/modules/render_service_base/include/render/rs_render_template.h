#ifndef RENDER_SERVICE_BASE_RENDER_TEMPLATE_H
#define RENDER_SERVICE_BASE_RENDER_TEMPLATE_H
#include <type_traits>

#include "transaction/rs_marshalling_helper.h"
#include "render/rs_render_property_tag.h"

namespace OHOS {
namespace Rosen {

template <typename Derived>
class RSNGRenderEffectBase : public std::enable_shared_from_this<Derived> {
public:
    virtual ~RSNGRenderEffectBase() = default;
    virtual RSUIFilterType GetType() const = 0;
    virtual bool Marshalling(Parcel& parcel) const = 0;
    virtual void Attach(const std::shared_ptr<RSRenderNode>& node) = 0;
    virtual void Detach(const std::shared_ptr<RSRenderNode>& node) = 0;
    virtual void SetModifierType(RSModifierType inType) = 0;

protected:
    [[nodiscard]] virtual bool OnMarshalling(Parcel& parcel) const = 0;
    [[nodiscard]] virtual bool OnUnmarshalling(Parcel& parcel) = 0;
    
    virtual void DumpProperty(std::string& out) const {}

    virtual void OnAttach(const std::shared_ptr<RSRenderNode>& node) {}
    virtual void OnDetach(const std::shared_ptr<RSRenderNode>& node) {}
    virtual void OnSetModifierType(RSModifierType inType) {}

    inline const std::shared_ptr<Derived>& GetNextEffect() const
    {
        return nextEffect_;
    }
    virtual size_t GetEffectCount() const = 0;
    virtual void SetNextEffect(const std::shared_ptr<Derived>& nextEffect) = 0;

    std::shared_ptr<Derived> nextEffect_ = nullptr;
};

constexpr size_t EFFECTS_COUNT_LIMIT_DEFAULT = 1000;
namespace {
    template <typename T>
    struct is_render_property_tag : std::false_type {};

    template <const char* Name, class PropertyType>
    struct is_render_property_tag<RenderPropertyTagBase<Name, PropertyType>> : std::true_type {};

    template <typename T>
    inline constexpr bool is_render_property_tag_v = is_render_property_tag<T>::value;
}

template <typename Base, RSUIFilterType Type, typename... PropertyTags>
class RSNGRenderTemplate: public Base {
    static_assert(std::is_base_of_v<RSNGRenderEffectBase<Base>, Base>, 
        "RSNGRenderTemplate: Base must be a subclass of RSNGRenderEffectBase<Base>");
    static_assert(Type != RSUIFilterType::INVALID,
        "RSNGRenderTemplate: Type cannot be INVALID");
public:
    RSNGRenderTemplate() = default;
    virtual ~RSNGRenderTemplate() override = default;
    RSNGRenderTemplate(const std::tuple<PropertyTags...>& properties) noexcept
        : properties_(std::move(properties)) {}
    RSUIFilterType GetType() const override
    {
        return Type;
    }

    template<typename Tag>
    static constexpr bool Contains()
    {
        static_assert(is_render_property_tag_v<Tag>, "Tag must be a render property tag");
        return (std::is_same_v<Tag, PropertyTags> || ...);
    };

    template<typename Tag>
    constexpr const auto& Getter() const
    {
        static_assert(is_render_property_tag_v<Tag>, "Tag must be a render property tag");
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Getter: No properties are defined in this group.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_;
    }

    template<typename Tag>
    constexpr void Setter(typename Tag::ValueType value)
    {
        static_assert(is_render_property_tag_v<Tag>, "Tag must be a render property tag");
        static_assert(sizeof...(PropertyTags) > 0, "Cannot call Setter: No properties are defined in this group.");
        static_assert(Contains<Tag>(), "Target property not registered.");
        return std::get<Tag>(properties_).value_->Set(value);
    }

    template<typename Tag>
    void Dump(std::string& out) const
    {
        static_assert(is_render_property_tag_v<Tag>, "Tag must be a render property tag");
        out += Tag::NAME;
        out += "[";
        Getter<Tag>()->Dump(out);
        out += "]";
    }

    bool Marshalling(Parcel& parcel) const override
    {
        if (!RSMarshallingHelper::Marshalling(parcel, static_cast<RSUIFilterTypeUnderlying>(Type))) {
            return false;
        }
        
        if (!std::apply(
            [&](const auto&... props) { return (props.value_->Marshalling(parcel) && ...); }, properties_)) {
            return false;
        }

        return Base::OnMarshalling(parcel);
    }

    [[nodiscard]] virtual bool OnUnmarshalling(Parcel& parcel) override
    {
        auto unmarshalFunc = [&](auto& parcel, auto& property) {
            // TODO 先Unmarshallingtype 比较Type再继续
            return RSMarshallingHelper::Unmarshalling(parcel, property.value_);
        };
        if (!std::apply(
            [&](auto&... props) { return (unmarshalFunc(parcel, props) && ...); }, properties_)) {
            return false;
        }
        return true;
    }

    void DumpProperty(std::string& out) const override
    {
        std::string startStr = "[";
        std::string splitStr = ", ";
        std::string endStr = "]";

        out += startStr;
        bool first = true;

        auto dumpFunc = [&](auto& out, const auto& tag) {
            if (!first) out += splitStr;
            first = false;
            Dump<std::decay_t<decltype(tag)>>(out);
        };
        std::apply([&](const auto&... props) { (dumpFunc(out, props), ...); }, properties_);
        
        out += endStr;
    }

    void Attach(const std::shared_ptr<RSRenderNode>& node) override
    {
        std::apply([&node](const auto&... props) { (props.value_->Attach(node), ...); }, properties_);
        if (Base::nextEffect_) {
            Base::nextEffect_->Attach(node);
        }
        Base::OnAttach(node);
    }

    void Detach(const std::shared_ptr<RSRenderNode>& node) override
    {
        std::apply([&node](const auto&... props) { (props.value_->Detach(node), ...); }, properties_);
        if (Base::nextEffect_) {
            Base::nextEffect_->Detach(node);
        }
        Base::OnDetach(node);
    }

    void SetModifierType(RSModifierType inType) override
    {
        std::apply(
            [&inType](const auto&... props) { (props.value_->SetModifierType(inType), ...); }, properties_);
        if (Base::nextEffect_) {
            Base::nextEffect_->SetModifierType(inType);
        }
        Base::OnSetModifierType(inType);
    }
private:
    std::tuple<PropertyTags...> properties_;
};

} 
}


#endif // RENDER_SERVICE_BASE_RENDER_TEMPLATE_H