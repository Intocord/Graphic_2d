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

#ifndef PAINTER_INCLUDE_PAINTER_FONT_TEXTBLOB_H
#define PAINTER_INCLUDE_PAINTER_FONT_TEXTBLOB_H

#include "data_stream/DataRef.h"
#include "painter/geometry/Rect.h"
#include "painter/Paint.h"
#include "painter/Point.h"
#include "utils/RSXform.h"
#include "Font.h"
#include "FontTypes.h"
#include "Typeface.h"

class TextBlob {
public:
    virtual ~TextBlob() = default;

    virtual Rect GetBounds() const = 0;
    virtual uint32_t GetUniqueID() const = 0;
    static std::shared_ptr<TextBlob> MakeFromText(const void* text, size_t byteLength, std::shared_ptr<Font> font,
        TextEncodingType encoding = TextEncodingType::UTF8);

    /**
     * @brief build a textblob by specifying the font and text positions.
     * @param text text content using some encode type
     * @param byteLength the size of text
     * @param pos positions of every single text
     * @param font the textblob corresponding font
     * @param encoding Text encode type, such as utf8
     * @return A pointer of TextBlob
     * @version 1.0
     */
    static std::shared_ptr<TextBlob> MakeFromPosText(const void* text, size_t byteLength,
        const std::vector<Point>& pos, std::shared_ptr<Font> font,
        TextEncodingType encoding = TextEncodingType::UTF8);

    static std::shared_ptr<TextBlob> MakeFromString(const std::string& string, std::shared_ptr<Font> font,
        TextEncodingType encoding = TextEncodingType::UTF8);
   
    /**
     * @brief build a textblob by specifying the font and rsxform info.
     * @param text text content using some encode type
     * @param byteLength the size of text
     * @param xform rsxform of every single text
     * @param font the textblob corresponding font
     * @param encoding Text encode type, such as utf8
     * @return A pointer of TextBlob
     * @version 1.0
     */
    static std::shared_ptr<TextBlob> MakeFromRSXform(const void* text, size_t byteLength, const RSXform xform[],
        std::shared_ptr<Font> font, TextEncodingType encoding = TextEncodingType::UTF8);
    virtual std::shared_ptr<DataRef> Serialize(void* ctx) const = 0;
    static std::shared_ptr<TextBlob> Deserialize(const void* data, size_t size, void* ctx);
    virtual int GetIntercepts(const float bounds[], float intervals[], const Paint* paint) const = 0;
    virtual const TextBlob* AsTextBlobAdapter() const
    {
        return nullptr;
    }

    /**
     * @brief Writes text representation of Textblob to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into Textblob's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const = 0;

protected:
    TextBlob() = default;
}; // TextBlob

class TextBlobBuilder {
public:
    static std::shared_ptr<TextBlobBuilder> MakeDefault();
    virtual ~TextBlobBuilder() = default;
    struct GlyphBuffer {
        GlyphID*  glyphs {};   // glyph indexes
        float*    pos {};      // glyph position
        char*     utf8text {}; // UTF-8 code units
        uint32_t* clusters {}; // UTF8 cluster (index of UTF-8 code unit)

        /**
         * @brief Get coverted pos type from float to Point. (One specific case for pos field)
         * @return Point Type of pos.
         * @version 1.0
         */
        Point* Points() const
        {
            return reinterpret_cast<Point *>(pos);
        }
    };
    virtual const TextBlobBuilder::GlyphBuffer& AllocRunPos(std::shared_ptr<Font> font, int count,
        Rect* bounds = nullptr) = 0;
    virtual const TextBlobBuilder::GlyphBuffer& AllocRunRSXform(std::shared_ptr<Font> font, int count) = 0;
    virtual std::shared_ptr<TextBlob> MakeTextBlob() = 0;

protected:
    TextBlobBuilder() = default;
}; // TextBlobBuilder

class TextBlobContext {
public:
    explicit TextBlobContext(std::shared_ptr<Typeface> typeface, bool isCustomTypeface) noexcept
        : typeface_(typeface), isCustomTypeface_(isCustomTypeface) {}
 
    std::shared_ptr<Typeface> GetTypeface()
    {
        return typeface_;
    }
 
    void SetTypeface(std::shared_ptr<Typeface> typeface)
    {
        typeface_ = typeface;
    }
 
    bool IsCustomTypeface() const
    {
        return isCustomTypeface_;
    }
 
    void SetIsCustomTypeface(bool isCustomTypeface)
    {
        isCustomTypeface_ = isCustomTypeface;
    }
private:
    std::shared_ptr<Typeface> typeface_ = nullptr;
    bool isCustomTypeface_ = false;
}; // TextBlobContext
 
#endif // PAINTER_INCLUDE_PAINTER_FONT_TEXTBLOB_H
