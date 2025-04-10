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

#ifndef PAINTER_INCLUDE_PAINTER_FONT_FONTMETRICS_H
#define PAINTER_INCLUDE_PAINTER_FONT_FONTMETRICS_H

#include <stdint.h>


struct FontMetrics {
    uint32_t flags {0};                // store FontMetricsFlags
    float    top {0.f};                // distance to above of glyph bounding box origin, by default, negative
    float    ascent {0.f};             // distance above baseline, by default, negative
    float    descent {0.f};            // distance below baseline, by default, positive
    float    bottom {0.f};             // distance to below of glyph bounding box origin, by default, positive
    float    leading {0.f};            // line spacing, by default, positive or zero
    float    avgCharWidth {0.f};       // average character width, zero if unknown
    float    maxCharWidth {0.f};       // maximum character width, zero if unknown
    float    xMin {0.f};               // distnce to left of glyph bounding box origin, by default, negative
    float    xMax {0.f};               // distnce to right of glyph bounding box origin, by default, positive
    float    xHeight {0.f};            // height of lower-case 'x', by default, negative
    float    capHeight {0.f};          // height of an upper-case letter, by default, negative
    float    underlineThickness {0.f}; // underline thickness
    float    underlinePosition {0.f};  // distance from baseline to top of stroke, by default, positive
    float    strikeoutThickness {0.f}; // strikeout thickness
    float    strikeoutPosition {0.f};  // distance from baseline to bottom of stroke, by default, negative

    enum FontMetricsFlags {
        UNDERLINE_THICKNESS_FLAG          = 1 << 0,
        UNDERLINE_THICKNESS_POSITION_FLAG = 1 << 1,
        STRIKE_OUT_THICKNESS_FLAG         = 1 << 2,
        STRIKE_OUT_POSITION_FLAG          = 1 << 3,
        BOUNDS_INVALID_FLAG               = 1 << 4
    };

    bool IsUnderlineThicknessFlagValid()
    {
        return (flags & FontMetricsFlags::UNDERLINE_THICKNESS_FLAG) != 0;
    }
   
    bool IsUnderlinePositionFlagValid()
    {
        return (flags & FontMetricsFlags::UNDERLINE_THICKNESS_POSITION_FLAG) != 0;
    }

    bool IsStrikeoutThicknessFlagValid()
    {
        return (flags & FontMetricsFlags::STRIKE_OUT_THICKNESS_FLAG) != 0;
    }

    bool IsStrikeoutPositionFlagValid()
    {
        return (flags & FontMetricsFlags::STRIKE_OUT_POSITION_FLAG) != 0;
    }

    /**
     * @brief Returns true if FontMetrics has valid top, bottom, xMin, and xMax.
              If the bounds are not valid, return false.
     * @return true if font specifies maximum glyph bounds.
     * @version 1.0
     */
    bool HasBounds()
    {
        return (flags & FontMetricsFlags::BOUNDS_INVALID_FLAG) == 0;
    }

    bool operator==(const FontMetrics& rhs)
    {
        return this->flags == rhs.flags &&
            Math::Equal(this->top, rhs.top) &&
            Math::Equal(this->ascent, rhs.ascent) &&
            Math::Equal(this->descent, rhs.descent) &&
            Math::Equal(this->bottom, rhs.bottom) &&
            Math::Equal(this->leading, rhs.leading) &&
            Math::Equal(this->avgCharWidth, rhs.avgCharWidth) &&
            Math::Equal(this->maxCharWidth, rhs.maxCharWidth) &&
            Math::Equal(this->xMin, rhs.xMin) &&
            Math::Equal(this->xMax, rhs.xMax) &&
            Math::Equal(this->xHeight, rhs.xHeight) &&
            Math::Equal(this->capHeight, rhs.capHeight) &&
            Math::Equal(this->underlineThickness, rhs.underlineThickness) &&
            Math::Equal(this->underlinePosition, rhs.underlinePosition) &&
            Math::Equal(this->strikeoutThickness, rhs.strikeoutThickness) &&
            Math::Equal(this->strikeoutPosition, rhs.strikeoutPosition);
    }
};

#endif // PAINTER_INCLUDE_PAINTER_FONT_FONTMETRICS_H
