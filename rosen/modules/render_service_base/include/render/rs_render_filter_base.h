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
#include "render/rs_filter.h"
#include "transaction/rs_marshalling_helper.h"
#include "render/rs_render_property_tag.h"
#include "render/rs_render_template.h"
namespace OHOS {
namespace Rosen {
class RSRenderNode;

namespace Drawing {
class GEVisualEffectContainer;
class GEVisualEffect;
} // namespace Drawing

constexpr auto END_OF_CHAIN = static_cast<RSUIFilterTypeUnderlying>(RSUIFilterType::INVALID); // -1
constexpr size_t FILTER_COUNT_LIMIT = 1000;

class RSB_EXPORT RSNGRenderFilterBase : public RSNGRenderBase<RSNGRenderFilterBase> {
public:
    static std::shared_ptr<RSNGRenderFilterBase> Create(RSUIFilterType type);

    [[nodiscard]] static bool Unmarshalling(Parcel& parcel, std::shared_ptr<RSNGRenderFilterBase>& val);

    void Dump(std::string& out) const;

    virtual void Attach(const std::shared_ptr<RSRenderNode>& node) = 0;

    virtual void Detach(const std::shared_ptr<RSRenderNode>& node) = 0;

    virtual void SetModifierType(RSModifierType inType) = 0;

    inline const std::shared_ptr<RSNGRenderFilterBase>& GetNextFilter() const
    {
        return nextFilter_;
    }

    size_t GetFilterCount() const;

protected:
    bool OnMarshalling(Parcel& parcel) const override;
    void OnAttach(const std::shared_ptr<RSRenderNode>& node) override;
    void OnDetach(const std::shared_ptr<RSRenderNode>& node) override;
    void OnSetModifierType(RSModifierType inType) override;

    std::shared_ptr<RSNGRenderFilterBase> nextFilter_ = nullptr;

private:
    void SetNextFilter(const std::shared_ptr<RSNGRenderFilterBase>& nextFilter);

    friend class RSNGFilterBase;
};

template<RSUIFilterType Type, typename... PropertyTags>
using RSNGRenderFilterTemplate = RSNGRenderTemplate<RSNGRenderFilterBase, Type, PropertyTags...>;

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
    ADD_PROPERTY_TAG(DispDistort, Mask)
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
    ADD_PROPERTY_TAG(EdgeLight, Mask)
);

DECLARE_FILTER(Dispersion, DISPERSION,
    ADD_PROPERTY_TAG(Dispersion, Opacity),
    ADD_PROPERTY_TAG(Dispersion, RedOffset),
    ADD_PROPERTY_TAG(Dispersion, GreenOffset),
    ADD_PROPERTY_TAG(Dispersion, BlueOffset)
    ADD_PROPERTY_TAG(Dispersion, Mask)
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
