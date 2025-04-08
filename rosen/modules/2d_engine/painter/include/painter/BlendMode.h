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

#ifndef PAINTER_INCLUDE_PAINTER_BLENDMODE_H
#define PAINTER_INCLUDE_PAINTER_BLENDMODE_H

#include <cstdint>

enum class BlendMode : uint32_t {
    E_CLEAR,      // r = 0
    E_SRC,        // r = s
    E_DST,        // r = d
    E_SRC_OVER,   // r = s + (1 - sa) * d
    E_DST_OVER,   // r = d + (1 - da) * s
    E_SRC_IN,     // r = s * da
    E_DST_IN,     // r = d * sa
    E_SRC_OUT,    // r = s * (1 - da)
    E_DST_OUT,    // r = d * (1 - sa)
    E_SRC_AT_TOP, // r = s * da + d * (1 - sa)
    E_DST_AT_TOP, // r = d * sa + s * (1 - da)
    E_XOR,        // r = s * (1 - da) + d * (1 - sa)
    E_PLUS,       // r = min(s + d, 1)
    E_MODULATE,   // r = s * d
    E_SCREEN,     // r = s + d - s * d

    E_OVERLAY,     // multiply or screen, depending on destination
    E_DARKEN,      // rc = s + d - max(s * da, d * sa), ra = SrcOver(sa, da)
    E_LIGHTEN,     // rc = s + d - min(s * da, d * sa), ra = SrcOver(sa, da)
    E_COLOR_DODGE, // brighten destination to reflect source
    E_COLOR_BURN,  // darken destination to reflect source
    E_HARD_LIGHT,  // multiply or screen, depending on source
    E_SOFT_LIGHT,  // lighten or darken, depending on source
    E_DIFFERENCE,  // rc = s + d - 2 * min(s * da, d * sa), ra = SrcOver(sa, da)
    E_EXCLUSION,   // rc = s + d - two(s * d), ra = SrcOver(sa, da)
    E_MULTIPLY,    // r = s * (1 - da) + d * (1 - sa) + s*d

    E_HUE,        // hue of source with saturation and luminosity of destination
    E_SATURATION, // saturation of source with hue and luminosity of destination
    E_COLOR,      // hue and saturation of source with luminosity of destination
    E_LUMINOSITY, // luminosity of source with hue and saturation of destination

    E_LAST_COEFF_MODE = E_SCREEN,       // last porter duff blend mode
    E_LAST_SEPARABLE_MODE = E_MULTIPLY, // last blend mode operating separately on components
    E_LAST_MODE = E_LUMINOSITY,         // last valid value

    E_LAST_SUPPORTED_BLENDMODE = E_SCREEN,
    E_BLEND_MODE_NUM = E_LAST_MODE + 1,
};

#endif // PAINTER_INCLUDE_PAINTER_BLENDMODE_H
