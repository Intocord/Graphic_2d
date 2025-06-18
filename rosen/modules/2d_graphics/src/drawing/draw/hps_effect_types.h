/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.. All rights reserved.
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

#ifndef HPS_EFFECT_TYPES_H
#define HPS_EFFECT_TYPES_H

#include "common/rs_macros.h"
#include "drawing/engine_adapter/impl_interface/core_canvas_impl.h"
#include "utils/drawing_macros.h"
#include "utils/rect.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
typedef enum HpsEffect {
    BLUR,
    GREY,
    AIBAR,
    STRETCH,
    LINEAR_GRADIENT_BLUR,
    MESA,
} HpsEffect;
class HpsEffectParameter {
public:
    Rect src;
    Rect dst;
    HpsEffectParameter(const Rect& s, const Rect& d)
        : src(s), dst(d) {}
    virtual ~HpsEffectParameter() = default;
    virtual HpsEffect GetEffectType() = 0;
};
class HpsBlurEffectParameter : public HpsEffectParameter {
public:
    scalar sigma { 1E-6 };
    float saturation { 1.0 };
    float brightness { 1.0 };
    HpsBlurEffectParameter(const Rect& s, const Rect& d, const scalar& sgm,
        float satura, float bright)
        : HpsEffectParameter(s, d), sigma(sgm), saturation(satura), brightness(bright) {}
    HpsEffect GetEffectType()
    {
        return HpsEffect::BLUR;
    }
};
class HpsGreyParameter : public HpsEffectParameter {
public:
    float greyCoefLow { 1E-6 };
    float greyCoefHigh { 1E-6 };
    HpsGreyParameter(const Rect& s, const Rect& d, float gcl, float gch)
        : HpsEffectParameter(s, d), greyCoefLow(gcl), greyCoefHigh(gch) {}
    HpsEffect GetEffectType()
    {
        return HpsEffect::GREY;
    }
};
class HpsMesaParameter : public HpsEffectParameter {
public:
    scalar sigma { 1E-6 };
    float greyCoefLow { 1E-6 };
    float greyCoefHigh { 1E-6 };
    float offsetX { 1E-6 };
    float offsetY { 1E-6 };
    float offsetZ { 1E-6 };
    float offsetW { 1E-6 };
    int tileMode { 0 };
    float width { 1E-6 };
    float height { 1E-6 };
    HpsMesaParameter(const Rect& s, const Rect& d, const scalar& sgm,
       float gcl, float gch, float offX, float offY, float offZ, float offW,
       int tMode, float w, float h) : HpsEffectParameter(s, d)
       {
           this->sigma = sgm;
           this->greyCoefLow = gcl;
           this->greyCoefHigh = gch;
           this->offsetX = offX;
           this->offsetY = offY;
           this->offsetZ = offZ;
           this->offsetW = offW;
           this->tileMode = tMode;
           this->width = w;
           this->height = h;
       }
    HpsEffect GetEffectType()
    {
        return HpsEffect::MESA;
    }
};
class HpsAiBarParameter : public HpsEffectParameter {
public:
    float low { 1E-6 };
    float high { 1E-6 };
    float threshold { 1E-6 };
    float opacity { 1E-6 };
    float saturation { 1E-6 };
    HpsAiBarParameter(const Rect& s, const Rect& d, float low, float high, float threshold,
       float opacity, float saturation) : HpsEffectParameter(s, d)
       {
           this->low = low;
           this->high = high;
           this->threshold = threshold;
           this->opacity = opacity;
           this->saturation = saturation;
       }
    HpsEffect GetEffectType()
    {
        return HpsEffect::AIBAR;
    }
};
class HpsStretchParameter : public HpsEffectParameter {
public:
    float offsetX { 1E-6 };
    float offsetY { 1E-6 };
    float offsetZ { 1E-6 };
    float offsetW { 1E-6 };
    int tileMode { 0 };
    float width { 1E-6 };
    float height { 1E-6 };
    HpsStretchParameter(const Rect& s, const Rect& d, float offsetX, float offsetY, float offsetZ,
       float offsetW, int tileMode, float width, float height) : HpsEffectParameter(s, d)
       {
           this->offsetX = offsetX;
           this->offsetY = offsetY;
           this->offsetZ = offsetZ;
           this->offsetW = offsetW;
           this->tileMode = tileMode;
           this->width = width;
           this->height = height;
       }
    HpsEffect GetEffectType()
    {
        return HpsEffect::STRETCH;
    }
};
class HpsGradientBlurParameter : public HpsEffectParameter {
public:
    scalar blurRadius { 1E-6 };
    std::shared_ptr<std::vector<float>> fractionStops;
    uint32_t fractionStopsCount { 0 };
    int direction { 0 };
    float geoWidth { 1E-6 };
    float geoHeight { 1E-6 };
    std::shared_ptr<std::vector<float>> mat;
    uint32_t matSize { 0 };
    float tranX { 1E-6 };
    float tranY { 1E-6 };
    bool isOffscreenCanvas { false };
    HpsGradientBlurParameter(const Rect& s, const Rect& d, const scalar& sgm,
       std::shared_ptr<std::vector<float>> fractionStops, uint32_t fractionStopsCount, int direction,
       float geoWidth, float geoHeight, std::shared_ptr<std::vector<float>> mat, uint32_t matSize,
       float tranX, float tranY, bool isOffscreenCanvas) : HpsEffectParameter(s, d)
       {
           this->blurRadius = sgm;
           this->fractionStops = fractionStops;
           this->fractionStopsCount = fractionStopsCount;
           this->direction = direction;
           this->geoWidth = geoWidth;
           this->geoHeight = geoHeight;
           this->mat = mat;
           this->matSize = matSize;
           this->tranX = tranX;
           this->tranY = tranY;
           this->isOffscreenCanvas = isOffscreenCanvas;
       }
    HpsEffect GetEffectType()
    {
        return HpsEffect::LINEAR_GRADIENT_BLUR;
    }
};
}
}
}

#endif