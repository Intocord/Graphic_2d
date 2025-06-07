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

#ifndef RENDER_SERVICE_BASE_RENDER_FILTER_BASE_H
#define RENDER_SERVICE_BASE_RENDER_FILTER_BASE_H
#include "draw/canvas.h"
#include "effect/runtime_shader_builder.h"
#include "modifier/rs_render_property.h"
#include "render/rs_filter.h"
#include "transaction/rs_marshalling_helper.h"
namespace OHOS {
namespace Rosen {
class RSRenderNode;

namespace Drawing {
class GEVisualEffectContainer;
class GEVisualEffect;
} // namespace Drawing

template<const char* Name, class PropertyType>
struct RenderPropertyTagBase {
    using ValueType = typename PropertyType::ValueType;
    static constexpr const char* NAME = Name;
    std::shared_ptr<PropertyType> value_ = std::make_shared<PropertyType>();
};

template<typename T, const char* Name>
using RSRenderPropertyTag = RenderPropertyTagBase<Name, RSRenderProperty<T>>;
template<typename T, const char* Name>
using RSRenderAnimatablePropertyTag  = RenderPropertyTagBase<Name, RSRenderAnimatableProperty<T>>;

// TODO fix后用 .in文件把宏在两处展开
#define DECLARE_ANIM_PROPERTY_TAG(EffectName, PropName, Type) \
    inline static constexpr char EffectName##PropName##Name[] = #EffectName "_" #PropName; \
    using EffectName##PropName##RenderTag = RSRenderAnimatablePropertyTag<Type, EffectName##PropName##Name>

#define DECLARE_NOANIM_PROPERTY_TAG(EffectName, PropName, Type) \
    inline static constexpr char EffectName##PropName##Name[] = #EffectName "_" #PropName; \
    using EffectName##PropName##RenderTag = RSRenderPropertyTag<Type, EffectName##PropName##Name>

DECLARE_ANIM_PROPERTY_TAG(Blur, RadiusX, float);
DECLARE_ANIM_PROPERTY_TAG(Blur, RadiusY, float);
DECLARE_ANIM_PROPERTY_TAG(DispDistort, Factor, Vector2f);
// DECLARE_ANIM_PROPERTY_TAG(DispDistort, Mask, std::shared_ptr<RSRenderMask>);
DECLARE_NOANIM_PROPERTY_TAG(SoundWave, ColorA, Vector4f);
DECLARE_NOANIM_PROPERTY_TAG(SoundWave, ColorB, Vector4f);
DECLARE_NOANIM_PROPERTY_TAG(SoundWave, ColorC, Vector4f);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, ColorProgress, float);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, CenterBrightness, float);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, Intensity, float);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, AlphaA, float);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, AlphaB, float);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, ProgressA, float);
DECLARE_ANIM_PROPERTY_TAG(SoundWave, ProgressB, float);
DECLARE_ANIM_PROPERTY_TAG(EdgeLight, Color, Vector4f);
DECLARE_ANIM_PROPERTY_TAG(EdgeLight, Alpha, float);
DECLARE_ANIM_PROPERTY_TAG(ColorGradient, Color, Vector4f);
DECLARE_ANIM_PROPERTY_TAG(ColorGradient, Position, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(ColorGradient, Strength, float);
// DECLARE_NOANIM_PROPERTY_TAG(EdgeLight, Mask, std::shared_ptr<RSMaskBase>);
DECLARE_ANIM_PROPERTY_TAG(Dispersion, Opacity, float);
DECLARE_ANIM_PROPERTY_TAG(Dispersion, RedOffset, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(Dispersion, GreenOffset, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(Dispersion, BlueOffset, Vector2f);
// DECLARE_NOANIM_PROPERTY_TAG(Dispersion, Mask, std::shared_ptr<RSNGMaskBase>);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint0, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint1, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint2, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint3, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint4, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint5, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint6, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint7, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint8, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint9, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint10, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(BezierWarp, ControlPoint11, Vector2f);

#undef DECLARE_ANIM_PROPERTY_TAG
#undef DECLARE_NOANIM_PROPERTY_TAG
// ===========================================================================

enum class RSUIFilterType : int16_t {
    INVALID = -1,
    NONE = 0,
    // filter type
    BLUR,
    PIXEL_STRETCH,
    WATER_RIPPLE,
    FLY_OUT,
    DISTORT,
    RADIUS_GRADIENT_BLUR,
    COLOR_GRADIENT,
    DISPLACEMENT_DISTORT,
    SOUND_WAVE,
    EDGE_LIGHT,
    BEZIER_WARP,
    DISPERSION,

    AIBAR,
    GREY,
    MATERIAL,
    MAGNIFIER,
    MESA,
    MASK_COLOR,
    KAWASE,
    LIGHT_BLUR,
    LINEAR_GRADIENT_BLUR,
    ALWAYS_SNAPSHOT,
    // mask type
    RIPPLE_MASK,
    RADIAL_GRADIENT_MASK,
    PIXEL_MAP_MASK,

    // value type
    BLUR_RADIUS_X,  // float
    BLUR_RADIUS_Y,  // float

    // value type
    RIPPLE_MASK_CENTER, // Vector2f
    RIPPLE_MASK_RADIUS, // float
    RIPPLE_MASK_WIDTH, // float
    RIPPLE_MASK_WIDTH_CENTER_OFFSET, // float
    DISPLACEMENT_DISTORT_FACTOR, // Vector2f

    // value type
    COLOR_GRADIENT_COLOR, // vector<float>
    COLOR_GRADIENT_POSITION, // vector<float>
    COLOR_GRADIENT_STRENGTH, // vector<float>

    //value type
    SOUND_WAVE_COLOR_A, //RSCOLOR
    SOUND_WAVE_COLOR_B, //RSCOLOR
    SOUND_WAVE_COLOR_C, //RSCOLOR
    SOUND_WAVE_COLOR_PROGRESS, //float
    SOUND_INTENSITY, //float
    SHOCK_WAVE_ALPHA_A, //float
    SHOCK_WAVE_ALPHA_B, //float
    SHOCK_WAVE_PROGRESS_A, //float
    SHOCK_WAVE_PROGRESS_B, //float
    SHOCK_WAVE_TOTAL_ALPHA, //float

    // edge light value type
    EDGE_LIGHT_ALPHA, // float
    EDGE_LIGHT_COLOR, // Vector4f

    // bezier warp value type
    BEZIER_CONTROL_POINT0, // Vector2f
    BEZIER_CONTROL_POINT1, // Vector2f
    BEZIER_CONTROL_POINT2, // Vector2f
    BEZIER_CONTROL_POINT3, // Vector2f
    BEZIER_CONTROL_POINT4, // Vector2f
    BEZIER_CONTROL_POINT5, // Vector2f
    BEZIER_CONTROL_POINT6, // Vector2f
    BEZIER_CONTROL_POINT7, // Vector2f
    BEZIER_CONTROL_POINT8, // Vector2f
    BEZIER_CONTROL_POINT9, // Vector2f
    BEZIER_CONTROL_POINT10, // Vector2f
    BEZIER_CONTROL_POINT11, // Vector2f
    
    // pixel map mask value type
    PIXEL_MAP_MASK_PIXEL_MAP, // Media::PixelMap
    PIXEL_MAP_MASK_SRC, // Vector4f
    PIXEL_MAP_MASK_DST, // Vector4f
    PIXEL_MAP_MASK_FILL_COLOR, // Vector4f

    // dispersion value type
    DISPERSION_OPACITY, // float
    DISPERSION_RED_OFFSET, // Vector2f
    DISPERSION_GREEN_OFFSET, // Vector2f
    DISPERSION_BLUE_OFFSET, // Vector2f
};

using RSUIFilterTypeUnderlying = std::underlying_type<RSUIFilterType>::type;
constexpr auto END_OF_CHAIN = static_cast<RSUIFilterTypeUnderlying>(RSUIFilterType::INVALID); // -1
constexpr size_t FILTER_COUNT_LIMIT = 100;

class RSB_EXPORT RSNGRenderFilterBase : std::enable_shared_from_this<RSNGRenderFilterBase> {
public:
    virtual ~RSNGRenderFilterBase() = default;

    static std::shared_ptr<RSNGRenderFilterBase> Create(RSUIFilterType type);

    virtual RSUIFilterType GetType() const = 0;

    virtual bool Marshalling(Parcel& parcel) const = 0;

    [[nodiscard]] static bool Unmarshalling(Parcel& parcel, std::shared_ptr<RSNGRenderFilterBase>& val);

    void Dump(std::string& out) const;

    virtual void Attach(const std::shared_ptr<RSRenderNode>& node) = 0;

    virtual void Detach(const std::shared_ptr<RSRenderNode>& node) = 0;

    virtual void SetModifierType(RSModifierType inType) = 0;

    void SetNextFilter(const std::shared_ptr<RSNGRenderFilterBase>& nextFilter)
    {
        nextFilter_ = nextFilter;
    }

    inline const std::shared_ptr<RSNGRenderFilterBase>& GetNextFilter() const
    {
        return nextFilter_;
    }

    void Append(const std::shared_ptr<RSNGRenderFilterBase>& nextFilter);

    size_t GetFilterCount() const;

protected:
    [[nodiscard]] virtual bool OnUnmarshalling(Parcel& parcel) = 0;
    virtual void DumpProperty(std::string& out) const {}

    std::shared_ptr<RSNGRenderFilterBase> nextFilter_ = nullptr;
};

template<RSUIFilterType Type, typename... PropertyTags>
class RSB_EXPORT_TMP RSNGRenderFilterTemplate : public RSNGRenderFilterBase {
    static_assert(Type != RSUIFilterType::INVALID);
public:
    RSNGRenderFilterTemplate() = default;
    ~RSNGRenderFilterTemplate() override = default;
    RSNGRenderFilterTemplate(const std::tuple<PropertyTags...>& properties) noexcept
        : properties_(std::move(properties)) {}
    RSUIFilterType GetType() const override
    {
        return Type;
    }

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

    template<typename Tag>
    void Dump(std::string& out) const
    {
        out += Tag::NAME;
        out += "[";
        Getter<Tag>()->Dump(out);
        out += "]";
    }

    bool Marshalling(Parcel& parcel) const override
    {
        auto count = GetFilterCount();
        if (count > FILTER_COUNT_LIMIT) {
            // ROSEN_LOGE("RSNGRenderFilterBase: Marshalling filter count(%{public}d) exceed limit(%{public}d)",
            //     count, FILTER_COUNT_LIMIT);
            return false;
        }
    
        if (!RSMarshallingHelper::Marshalling(parcel, static_cast<RSUIFilterTypeUnderlying>(Type))) {
            // ROSEN_LOGE("RSNGRenderFilterTemplate: Marshalling type failed");
            return false;
        }

        if (!std::apply(
            [&](const auto&... props) { return (props.value_->Marshalling(parcel) && ...); }, properties_)) {
            // ROSEN_LOGE("RSNGRenderFilterTemplate: OnMarshalling properties failed with type %{public}d",
            //     static_cast<RSUIFilterTypeUnderlying>(Type));
            return false;
        }

        if (nextFilter_) {
            return nextFilter_->Marshalling(parcel);
        }
    
        return RSMarshallingHelper::Marshalling(parcel, END_OF_CHAIN);
    }

    [[nodiscard]] bool OnUnmarshalling(Parcel& parcel) override
    {
        auto unmarshalFunc = [&](auto& parcel, auto& property) {
                // TODO 先Unmarshallingtype 比较Type再继续
                // using PropertyTag = std::decay_t<decltype(property)>;
                return RSMarshallingHelper::Unmarshalling(parcel, property.value_);
            };
        if (!std::apply(
            [&](auto&... props) { return (unmarshalFunc(parcel, props) && ...); }, properties_)) {
            // ROSEN_LOGE("RSNGRenderFilterTemplate: OnUnmarshalling properties failed with type %{public}d",
            //     static_cast<RSUIFilterTypeUnderlying>(Type));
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
        if (nextFilter_) {
            nextFilter_->Attach(node);
        }
    }

    void Detach(const std::shared_ptr<RSRenderNode>& node) override
    {
        std::apply([&node](const auto&... props) { (props.value_->Detach(node), ...); }, properties_);
        if (nextFilter_) {
            nextFilter_->Detach(node);
        }
    }

    void SetModifierType(RSModifierType inType) override
    {
        std::apply(
            [&inType](const auto&... props) { (props.value_->SetModifierType(inType), ...); }, properties_);
        if (nextFilter_) {
            nextFilter_->SetModifierType(inType);
        }
    }

private:
    std::tuple<PropertyTags...> properties_;
};

class RSUIFilterHelper {
public:
    template<RSUIFilterType Type, typename... PropertyTags>
    static std::shared_ptr<RSNGRenderFilterTemplate<Type, PropertyTags...>> CreateRenderFilterByTuple(
        const std::tuple<PropertyTags...>& properties)
    {
        return std::make_shared<RSNGRenderFilterTemplate<Type, PropertyTags...>>(properties);
    }

    static std::string GetFilterTypeString(RSUIFilterType type)
    {
        switch (type) {
            case RSUIFilterType::INVALID: return "Invalid";
            case RSUIFilterType::NONE: return "None";
            case RSUIFilterType::BLUR: return "Blur";
            case RSUIFilterType::DISPLACEMENT_DISTORT: return "DisplacementDistort";
            case RSUIFilterType::SOUND_WAVE: return "SoundWave";
            case RSUIFilterType::EDGE_LIGHT: return "EdgeLight";
            case RSUIFilterType::DISPERSION: return "Dispersion";
            case RSUIFilterType::BEZIER_WARP: return "BezierWarp";
            case RSUIFilterType::COLOR_GRADIENT: return "ColorGradient";
            default:
                return "UNKNOWN";
        }
    }
};

#define ADD_PROPERTY_TAG(Effect, Prop) Effect##Prop##RenderTag

#define DECLARE_FILTER(FilterName, FilterType, ...) \
    using RSNGRender##FilterName##Filter = RSNGRenderFilterTemplate<RSUIFilterType::FilterType, __VA_ARGS__>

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

DECLARE_FILTER(BezierWarp, SOUND_WAVE,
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

// =============================================================================

class RSB_EXPORT RSRenderFilterParaBase : public RSRenderPropertyBase,
    public std::enable_shared_from_this<RSRenderFilterParaBase> {
public:
    RSRenderFilterParaBase() = default;
    RSRenderFilterParaBase(RSUIFilterType type) : type_(type) {}
    virtual ~RSRenderFilterParaBase() = default;

    RSUIFilterType GetType() const;

    virtual bool IsValid() const;

    inline void Setter(RSUIFilterType type, const std::shared_ptr<RSRenderPropertyBase>& property)
    {
        properties_[type] = property;
        if (properties_[type]) {
            properties_[type]->SetModifierType(RSModifierType::BACKGROUND_UI_FILTER);
        }
    }

    virtual void GetDescription(std::string& out) const {}

    void Dump(std::string& out) const override;

    virtual bool WriteToParcel(Parcel& parcel);

    virtual bool ReadFromParcel(Parcel& parcel);

    std::shared_ptr<RSRenderPropertyBase> GetRenderPropert(RSUIFilterType type) const;

    virtual std::vector<std::shared_ptr<RSRenderPropertyBase>> GetLeafRenderProperties();

    virtual bool ParseFilterValues()
    {
        return false;
    }

    virtual void PreProcess(std::shared_ptr<Drawing::Image>& image) {};
    virtual std::shared_ptr<Drawing::Image> ProcessImage(Drawing::Canvas& canvas,
        const std::shared_ptr<Drawing::Image> image, const Drawing::Rect& src, const Drawing::Rect& dst)
    {
        return image;
    }

    virtual void GenerateGEVisualEffect(std::shared_ptr<Drawing::GEVisualEffectContainer> visualEffectContainer) {};
    virtual void PostProcess(Drawing::Canvas& canvas) {};

    uint32_t Hash() const
    {
        return hash_;
    }
    RSPropertyType GetPropertyType() const override {return RSPropertyType::INVALID;}
    size_t GetSize() const override {return sizeof(*this);}
    bool RSB_EXPORT Marshalling(Parcel& parcel) override {return false;}

protected:
    RSUIFilterType type_;
    std::map<RSUIFilterType, std::shared_ptr<RSRenderPropertyBase>> properties_;
    uint32_t hash_ = 0;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_RENDER_FILTER_BASE_H
