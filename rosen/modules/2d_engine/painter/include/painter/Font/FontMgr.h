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

#ifndef PAINTER_INCLUDE_PAINTER_FONT_FONTMGR_H
#define PAINTER_INCLUDE_PAINTER_FONT_FONTMGR_H

#include <vector>

#include "FontStyle.h"
#include "Typeface.h"

class FontStyleSet {
public:
    virtual ~FontStyleSet() = default;

    virtual int Count() = 0;
    virtual void GetStyle(int index, FontStyle* fontStyle, std::string* styleName) const = 0;
    virtual std::shared_ptr<Typeface> CreateTypeface(int index) = 0;
    virtual std::shared_ptr<Typeface> MatchStyle(const FontStyle& style) = 0;
    // need drawing confirmation whether use?
    static std::shared_ptr<FontStyleSet> CreateEmpty();

protected:
    virtual std::shared_ptr<Typeface> MatchStyleCSS3(const FontStyle& style) = 0;
};

#ifndef _MSC_VER
enum FontCheckCode {
    SUCCEEDED                  = 0,  /** no error */
    ERROR_FILE_NOT_EXISTS      = 1,  /** the file does not exist */
    ERROR_OPEN_FILE_FAILED     = 2,  /** the file failed to open */
    ERROR_READ_FILE_FAILED     = 3,  /** file read failed */
    ERROR_SEEK_FAILED          = 4,  /** seek failed */
    ERROR_GET_SIZE_FAILED      = 5,  /** get size failed */
    ERROR_TYPE_OTHER           = 10, /** other reasons, such as empty input parameters or other internal reasons */
    ERROR_PARSE_CONFIG_FAILED  = 11, /** failed to parse the JSON configuration file */
};

struct ByteArray {
    std::unique_ptr<uint8_t[]> strData; // A byte array in UTF-16BE encoding
    uint32_t strLen;
};
#endif

class FontMgr {
public:
    virtual ~FontMgr() = default;

    static std::shared_ptr<FontMgr> MakeDefault();
    int FamiliesCount() const;
    std::string GetFamilyName(int familyIndex) const;
    std::shared_ptr<FontStyleSet> CreateStyleSet(int index) const;
    std::shared_ptr<FontStyleSet> MatchFamily(const char familyName[]) const;
    std::shared_ptr<Typeface> MatchFamilyStyleCharacter(const char familyName[],
        const FontStyle& style, const char* bcp47[], int bcp47Count, int32_t character) const;
    std::shared_ptr<Typeface> MatchFamilyStyle(const char familyName[], const FontStyle& fontStyle) const;
#ifndef _MSC_VER
    /**
     * @brief             Get the fullname of font.
     * @param fontFd      The file descriptor for the font file
     * @param fullnameVec Read the font fullname list
     * @return            Returns Whether the fullnameVec was successfully obtained, 0 means success,
                          see FontCheckCode for details
     * @version 1.0
     */
    int GetFontFullName(const int fontFd, std::vector<ByteArray>& fullnameVec) const;
    /**
     * @brief             Parse the Installed font configuration file and get the font path list
     * @param configPath  The path to the configuration file
     * @param fontPathVec Read a list of font file paths
     * @return            Returns Whether the configuration file is parsed successfully, 0 means success,
     *                    see FontCheckCode for details
     * @version 1.0
     */
    int ParseInstallFontConfig(const std::string& configPath, std::vector<std::string>& fontPathVec) const;
#endif
    /**
     * @brief        Create a typeface for the specified stream and fontarguments
     * @param stream The input stream for the font data
     * @param args   The font arguments
     * @return       A new typeface
     * @version 1.0
    */
    std::shared_ptr<Typeface> MakeFromStream(std::unique_ptr<StreamAsset> stream, const FontArguments& args) const;
#ifndef USE_TEXGINE
    static std::shared_ptr<FontMgr> MakeDynamic();
    virtual void RegisterTypeface(std::shared_ptr<Typeface> typeface);
    virtual void RegisterTypeface(std::shared_ptr<Typeface> typeface, const std::string& alias);
#endif

protected:
    FontMgr() = default;
    virtual int OnFamiliesCount() const = 0;
    virtual std::string OnGetFamilyName(int familyIndex) const = 0;
    virtual std::shared_ptr<FontStyleSet> OnCreateStyleSet(int index) const = 0;
    virtual std::shared_ptr<FontStyleSet> OnMatchFamily(const char familyName[]) const = 0;
    virtual std::shared_ptr<Typeface> OnMatchFamilyStyleCharacter(const char familyName[],
        const FontStyle& style, const char* bcp47[], int bcp47Count, int32_t character) const = 0;
    virtual std::shared_ptr<Typeface> OnMatchFamilyStyle(const char familyName[],
        const FontStyle& fontStyle) const = 0;
#ifndef _MSC_VER
    /**
     * @brief             Get the fullname of font.
     * @param fontFd      The file descriptor for the font file
     * @param fullnameVec Read the font fullname list
     * @return            Returns Whether the fullnameVec was successfully obtained, 0 means success,
                          see FontCheckCode for details
     * @version 1.0
     */
    virtual int OnGetFontFullName(const int fontFd, std::vector<ByteArray>& fullnameVec) const = 0;
    /**
     * @brief             Parse the Installed font configuration file and get the font path list
     * @param configPath  The path to the configuration file
     * @param fontPathVec Read a list of font file paths
     * @return            Returns Whether the configuration file is parsed successfully, 0 means success,
     *                    see FontCheckCode for details
     * @version 1.0
     */
    virtual int OnParseInstallFontConfig(const std::string& configPath,
        std::vector<std::string>& fontPathVec) const = 0;
#endif
    /**
     * @brief        Create a typeface for the specified stream and fontarguments
     * @param stream The input stream for the font data
     * @param args   The font arguments
     * @return       A new typeface
     * @version 1.0
    */
    virtual std::shared_ptr<Typeface> OnMakeFromStream(
        std::unique_ptr<StreamAsset> stream, const FontArguments& args) const = 0;
};

#endif // PAINTER_INCLUDE_PAINTER_FONT_FONTMGR_H