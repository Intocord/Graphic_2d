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

#ifndef PAINTER_INCLUDE_PAINTER_FONT_FONT_H
#define PAINTER_INCLUDE_PAINTER_FONT_FONT_H

#include <tuple>

#include "painter/geometry/Path.h"
#include "painter/geometry/Rect.h"
#include "FontMetrics.h"
#include "FontStyle.h"
#include "FontTypes.h"
#include "Typeface.h"

class Font {
public:
    enum class Edging {
        ALIAS = 0,
        ANTIALIAS,
        SUBPIXELANTIALIAS
    };

    virtual ~Font() = default;

    static std::shared_ptr<Font> Make();
    static std::shared_ptr<Font> Make(std::shared_ptr<Typeface> typeface, float size);
    static std::shared_ptr<Font> Make(std::shared_ptr<Typeface> typeface, float size, float scaleX, float skewX);

    virtual bool IsEqual(std::shared_ptr<Font> font) const;
    virtual void SetForceAutoHinting(bool forceAutoHinting);
    virtual bool IsForceAutoHinting() const;
    virtual void SetEmbeddedBitmaps(bool embeddedBitmaps);
    virtual bool IsEmbeddedBitmaps() const;
    virtual void SetSubpixel(bool subpixel);
    virtual bool IsSubpixel() const;
    virtual void SetLinearMetrics(bool linearMetrics);
    virtual bool IsLinearMetrics() const;
    virtual void SetEmbolden(bool embolden);
    virtual bool IsEmbolden() const;
    virtual void SetEdging(Font::Edging edging);
    virtual Font::Edging GetEdging() const;
    virtual void SetHintingType(FontHintingType hintingLevel);
    virtual FontHintingType GetHintingType() const;
    virtual void SetBaselineSnap(bool baselineSnap);
    virtual bool IsBaselineSnap() const;
    virtual void SetSize(float size);
    virtual float GetSize() const;
    virtual void SetScaleX(float scaleX);
    virtual float GetScaleX() const;
    virtual void SetSkewX(float skewX);
    virtual float GetSkewX() const;
    virtual float MeasureText(const void* text, size_t byteLength, TextEncodingType encoding,
        Rect* bounds = nullptr) const;
    virtual int CountText(const void* text, size_t byteLength, TextEncodingType encoding) const
    {
        return this->TextToGlyphs(text, byteLength, encoding, nullptr, 0);
    }
    virtual void GetWidths(GlyphID glyphs[], int count, float widths[]) const;
    virtual void GetWidths(GlyphID glyphs[], int count, float widths[], Rect bounds[]) const;
    virtual std::tuple<FontMetrics, float> GetMetrics() const;
    virtual void SetTypeface(std::shared_ptr<Typeface> typeface);
    std::shared_ptr<Typeface> GetTypeface() const;

    /**
     * @brief Modifies path to be the outline of the glyph.
              If the glyph has an outline, modifies path to be the glyph's outline and returns true.
              The glyph outline may be empty. Degenerate contours in the glyph outline will be skipped.
              If glyph is described by a bitmap, returns false and ignores path parameter.
     * @param glyphID  index of glyph
     * @param path     pointer to existing Path
     * @return true if glyphID is described by path
     * @version 1.0
     */
    virtual bool GetPath(GlyphID glyphID, Path* path) const;

    /**
     * @brief Generate PAINTER Font with default values with Template Font.
     * @param font  font as template to construct
     * @return initialized PAINTER Font
     * @version 1.0
     */
    std::shared_ptr<Font> Clone() const;

    virtual uint16_t UnicharToGlyph(int32_t uni) const;
    virtual int TextToGlyphs(const void* text, size_t byteLength, TextEncodingType encoding,
        uint16_t glyphs[], int maxGlyphCount) const;

    virtual const Font* AsFontAdapter() const
    {
        return nullptr;
    }

protected:
    Font() = default;
    Font(std::shared_ptr<Typeface> typeface, float size);
    Font(std::shared_ptr<Typeface> typeface, float size, float scaleX, float skewX);

    /**
     * @brief Construct PAINTER Font with default values with Source Font.
     * @param font  font as template to construct
     * @return initialized PAINTER Font
     * @version 1.0
     */
    explicit Font(const Font& font);

    /**
     * @brief Copy Assignment Operator with Source Font.
     * @param font  font as template to construct
     * @return Font itself with same value as template
     * @version 1.0
     */
    Font& operator=(const Font& font);
private:
    enum PrivFlags {
        FORCE_AUTO_HINTING  = 1 << 0,
        EMBEDDED_BITMAPS    = 1 << 1,
        SUBPIXEL            = 1 << 2,
        LINEAR_METRICS      = 1 << 3,
        EMBOLDEN            = 1 << 4,
        BASELINE_SNAP       = 1 << 5
    };

    std::shared_ptr<Typeface> mTypeface;
    float mSize;
    float mScaleX;
    float mSkewX;
    uint8_t mFlags;
    uint8_t mEdging;
    uint8_t mHinting;
};

#endif // PAINTER_INCLUDE_PAINTER_FONT_FONT_H
