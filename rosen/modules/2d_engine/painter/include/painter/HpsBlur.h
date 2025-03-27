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

#ifndef PAINTER_INCLUDE_PAINTER_HPSBLUR_H
#define PAINTER_INCLUDE_PAINTER_HPSBLUR_H

#include "painter/geometry/Rect.h"

struct HpsBlurArgs {
    Rect src;
    Rect dst;
    float sigma = 1E-6;
    float saturation = 1.0;
    float brightness = 1.0;
    HpsBlurArgs(const Rect& s, const Rect& d, const float& sig,
        float sat, float bright)
        : src(s), dst(d), sigma(sig), saturation(sat), brightness(bright) {}
};
#endif // PAINTER_INCLUDE_PAINTER_HPSBLUR_H
