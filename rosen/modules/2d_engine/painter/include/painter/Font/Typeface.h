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

#ifndef PAINTER_INCLUDE_PAINTER_FONT_TYPEFACE_H
#define PAINTER_INCLUDE_PAINTER_FONT_TYPEFACE_H

#include <vector>
#include "data_stream/DataRef.h"
#include "data_stream/StreamAsset.h"
#include "painter/font/FontArguments.h"
#include "painter/geometry/Rect.h"
#include "painter/Types.h"
#include "FontStyle.h"

class Typeface {
public:
    virtual ~Typeface() = default;

    static std::shared_ptr<Typeface> MakeDefault();
    static std::shared_ptr<Typeface> MakeFromFile(std::string& path, int index);
    // for user-defined font
    static std::shared_ptr<Typeface> MakeFromStream(std::unique_ptr<StreamAsset> stream, int index = 0);
    static std::shared_ptr<Typeface> MakeFromName(const char familyName[], FontStyle fontStyle);
    static std::shared_ptr<Typeface> MakeFromData(std::shared_ptr<DataRef> data, int index = 0);

#ifndef _MSC_VER
    /**
     * @brief Get the vector of system typefaces.
     * @return the vector of system typefaces.
     * @version 1.0
     */
    static std::vector<std::shared_ptr<Typeface>> GetSystemFonts();
#endif

    virtual FontStyle GetFontStyle() const = 0;
    virtual bool IsBold() const = 0;
    virtual bool IsItalic() const = 0;

    virtual FontID GetUniqueID() const = 0;
    virtual bool Equal(std::shared_ptr<Typeface> face) = 0;

    // for font test, delete after drawing test
    virtual void UnicharsToGlyphs(Unichar uni[], int count, GlyphID glyphs[]) const = 0;
    // for font test, delete after drawing test
    virtual GlyphID UnicharToGlyph(Unichar unichar) const = 0;
    virtual size_t GetTableSize(FontTableID tableID) const = 0;
    virtual size_t GetTableData(FontTableID tableID, size_t offset, size_t length, void* data) const = 0;
    virtual int GetUnitsPerEm() const = 0;
    virtual std::string GetFamilyName() const = 0;

#ifndef _MSC_VER
    /**
     * @brief Get description of font file path.
     * @return font file path
     * @version 1.0
     */
    virtual std::string GetFontPath() const = 0;
#endif

    virtual Rect GetBounds() const = 0;
    virtual bool IsCustomTypeface() const = 0;
    virtual void SetIsCustomTypeface(bool isCustom) = 0;

    /**
     * @brief Judgement of if typeface is themetypeface
     * @return if typeface is themetypeface
     * @version 1.0
     */
    virtual bool IsThemeTypeface() const = 0;
    /**
     * @brief Set typeface to be themetypeface
     * @param isTheme if set typeface to be themetypeface
     * @return void
     * @version 1.0
     */
    virtual void SetIsThemeTypeface(bool isTheme) = 0;

    virtual std::shared_ptr<Typeface> MakeClone(const FontArguments&) const = 0;

    /**
     * @brief A typeface can serialize just a descriptor (names, etc.), or it can also include the
     *        actual font data (which can be large). This enum controls how Serialize() decides what
     *        to serialize.
     * @version 1.0
     */
    enum class SerializeBehavior {
        E_DO_INCLUDE_DATA,
        E_DONT_INCLUDE_DATA,
        E_INCLUDE_DATA_IF_LOCAL,
    };

    /**
     * @brief returns the serialized data in Data.
     * @param behavior  see SerializeBehavior
     * @version 1.0
     */
    virtual std::shared_ptr<DataRef> Serialize(
        SerializeBehavior behavior = SerializeBehavior::E_DO_INCLUDE_DATA) const = 0;

    static std::shared_ptr<Typeface> Deserialize(const void* data, size_t size);
    virtual Typeface* AsTypefaceAdapter()
    {
        return nullptr;
    }
#ifndef _MSC_VER
    /**
     * @brief   Get a 32bit hash for this typeface, unique for the underlying font data.
     * @return  process independent hash
     */
    virtual uint32_t GetHash() const = 0;
    /**
     * @brief Set a 32bit hash for this typeface, unique for the underlying font data.
     */
    virtual void SetHash(uint32_t hash) = 0;
#endif
protected:
    Typeface() = default;
};
#endif // PAINTER_INCLUDE_PAINTER_FONT_TYPEFACE_H
