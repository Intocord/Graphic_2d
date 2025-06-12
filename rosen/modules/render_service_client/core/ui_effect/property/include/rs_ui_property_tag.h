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

#ifndef ROSEN_ENGINE_CORE_RENDER_UI_PROPERTY_TAG_H
#define ROSEN_ENGINE_CORE_RENDER_UI_PROPERTY_TAG_H

#include "modifier/rs_property.h"
#include "render/rs_render_property_tag.h"

namespace OHOS {
namespace Rosen {

class RSUIFilterUtils {
public:
    template<class PropertyType>
    static std::shared_ptr<typename PropertyType::RenderPropertyType> GetRenderProperty(
        const std::shared_ptr<PropertyType>& value)
    {
        return std::static_pointer_cast<typename PropertyType::RenderPropertyType>(value->GetRenderProperty());
    }

    template<class PropertyType>
    static void Attach(const std::shared_ptr<PropertyType>& value, const std::shared_ptr<RSNode>& node)
    {
        return value->Attach(node);
    }

    template<class PropertyType>
    static void Detach(const std::shared_ptr<PropertyType>& value)
    {
        return value->Detach();
    }
};

template<const char* Name, class PropertyType>
struct PropertyTagBase {
    using ValueType = typename PropertyType::ValueType;
    static constexpr const char* Tag = Name;
    std::shared_ptr<PropertyType> value_ = std::make_shared<PropertyType>();

    auto CreateRenderPropertyTag() const
    {
        return RenderPropertyTagBase<Name, typename PropertyType::RenderPropertyType> {
            RSUIFilterUtils::GetRenderProperty<PropertyType>(value_) };
    }
};

template<typename T, const char* Name>
using RSPropertyTag = PropertyTagBase<Name, RSProperty<T>>;

template<typename T, const char* Name>
using RSAnimatablePropertyTag  = PropertyTagBase<Name, RSAnimatableProperty<T>>;

#define DECLARE_ANIM_PROPERTY_TAG(EffectName, PropName, Type) \
    using EffectName##PropName##Tag = RSAnimatablePropertyTag<Type, EffectName##PropName##Name>

#define DECLARE_NOANIM_PROPERTY_TAG(EffectName, PropName, Type) \
    using EffectName##PropName##Tag = RSPropertyTag<Type, EffectName##PropName##Name>

class RSNGMaskBase;
#define MaskPtr std::shared_ptr<RSNGMaskBase>

DECLARE_ANIM_PROPERTY_TAG(Blur, RadiusX, float);
DECLARE_ANIM_PROPERTY_TAG(Blur, RadiusY, float);
DECLARE_ANIM_PROPERTY_TAG(DispDistort, Factor, Vector2f);
DECLARE_NOANIM_PROPERTY_TAG(DispDistort, Mask, MaskPtr);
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
DECLARE_NOANIM_PROPERTY_TAG(ColorGradient, Mask, MaskPtr);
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
DECLARE_ANIM_PROPERTY_TAG(RippleMask, Radius, float);
DECLARE_ANIM_PROPERTY_TAG(RippleMask, Width, float);
DECLARE_ANIM_PROPERTY_TAG(RippleMask, Center, Vector2f);
DECLARE_ANIM_PROPERTY_TAG(RippleMask, WidthCenterOffset, float);
// DECLARE_NOANIM_PROPERTY_TAG(PixelMapMask, PixelMap, std::shared_ptr<Media::PixelMap>);
DECLARE_ANIM_PROPERTY_TAG(PixelMapMask, Src, Vector4f);
DECLARE_ANIM_PROPERTY_TAG(PixelMapMask, Dst, Vector4f);
DECLARE_ANIM_PROPERTY_TAG(PixelMapMask, FillColor, Vector4f);
// DECLARE_ANIM_PROPERTY_TAG(RadialGradientMask, Center, Vector2f);
// DECLARE_ANIM_PROPERTY_TAG(RadialGradientMask, RadiusX, float);
// DECLARE_ANIM_PROPERTY_TAG(RadialGradientMask, RadiusY, float);
// DECLARE_ANIM_PROPERTY_TAG(RadialGradientMask, Width, float);
// DECLARE_NOANIM_PROPERTY_TAG(RadialGradientMask, Values, std::vector<Vector2f>);

#undef MaskPtr
#undef DECLARE_ANIM_PROPERTY_TAG
#undef DECLARE_NOANIM_PROPERTY_TAG

} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_ENGINE_CORE_RENDER_UI_PROPERTY_TAG_H
