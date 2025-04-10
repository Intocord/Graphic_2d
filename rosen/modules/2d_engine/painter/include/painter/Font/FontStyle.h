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

#ifndef PAINTER_INCLUDE_PAINTER_FONT_FONTSTYLE_H
#define PAINTER_INCLUDE_PAINTER_FONT_FONTSTYLE_H

#include <algorithm>

#include "painter/Types.h"

class FontStyle {
public:
    // font weight reference to CSS font-weight number
    // https://bigelowandholmes.typepad.com/bigelow-holmes/2015/07/on-font-weight.html
    enum class Weight {
        E_INVISIBLE     =    0,
        E_THIN          =  100,
        E_EXTRA_LIGHT   =  200,
        E_LIGHT         =  300,
        E_NORMAL        =  400,
        E_MEDIUM        =  500,
        E_SEMI_BOLD     =  600,
        E_BOLD          =  700,
        E_EXTRA_BOLD    =  800,
        E_BLACK_WEIGHT  =  900,
        E_EXTRA_BLACK   = 1000
    };
   
    // font width reference to font-stretch CSS property
    // https://developer.mozilla.org/en-US/docs/Web/CSS/font-stretch
    enum class Width {
        ULTRA_CONDENSED  = 1,  // 50%
        EXTRA_CONDENSED  = 2,  // 62.5%
        CONDENSED        = 3,  // 75%
        SEMI_CONDENSED   = 4,  // 87.5%
        NORMAL           = 5,  // 100%
        SEMI_EXPANDED    = 6,  // 112.5%
        EXPANDED         = 7,  // 125%
        EXTRA_EXPANDED   = 8,  // 150%
        ULTRA_EXPANDED   = 9   // 200%
    };
   
    // reference to font-style CSS property
    enum class Slant {
        UPRIGHT,  // the text is upright
        ITALIC,   // italic characters
        OBLIQUE   // slanted version of the UPRIGHT style.
    };

    constexpr FontStyle(int weight, int width, Slant slant)
        : mWeight(std::clamp(weight, static_cast<int>(Weight::E_INVISIBLE), static_cast<int>(Weight::E_EXTRA_BLACK))),
          mWidth(std::clamp(width, static_cast<int>(Width::ULTRA_CONDENSED), static_cast<int>(Width::ULTRA_EXPANDED))),
          mSlant(slant) {}

    constexpr FontStyle(Weight weight, Width width, Slant slant)
        : mWeight(static_cast<int>(weight)), mWidth(static_cast<int>(width)), mSlant(slant) {}

    constexpr FontStyle() : mWeight(static_cast<int>(Weight::E_NORMAL)),
        mWidth(static_cast<int>(Width::NORMAL)), mSlant(Slant::UPRIGHT) {}

    bool operator==(const FontStyle& rhs) const {
        return mWeight == rhs.mWeight && mWidth == rhs.mWidth && mSlant == rhs.mSlant;
    }

    int GetWeight() const
    {
        return mWeight;
    }

    int GetWidth() const
    {
        return mWidth;
    }

    Slant GetSlant() const
    {
        return mSlant;
    }

    int32_t GetValue() const
    {
        // use different bits of value respectively represent Weight, Width and Slant three properties.
        return mWeight + (mWidth << 16) + (static_cast<int>(mSlant) << 24);
    }

    static constexpr FontStyle Normal()
    {
        return FontStyle(Weight::E_NORMAL, Width::NORMAL, Slant::UPRIGHT);
    }

    static constexpr FontStyle Bold()
    {
        return FontStyle(Weight::E_BOLD, Width::NORMAL, Slant::UPRIGHT);
    }

    static constexpr FontStyle Italic()
    {
        return FontStyle(Weight::E_NORMAL, Width::NORMAL, Slant::ITALIC);
    }

    static constexpr FontStyle BoldItalic()
    {
        return FontStyle(Weight::E_BOLD, Width::NORMAL, Slant::ITALIC);
    }

private:
    int mWeight;
    int mWidth;
    Slant mSlant;
};

#endif // PAINTER_INCLUDE_PAINTER_FONT_FONTSTYLE_H
