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
 
#ifndef PAINTER_INCLUDE_PAINTER_FONT_FONTTYPES_H
#define PAINTER_INCLUDE_PAINTER_FONT_FONTTYPES_H

enum class TextEncodingType {
    UTF8 = 0,  // ASCII or UTF8 is represented by UTF8
    UTF16,     // Unicode are represented by two byte words
    UTF32,     // Unicode are represented by four byte words
    GLYPH_ID   // Glyph indices are represented by two byte words.
};

enum class FontHintingType {
    NONE = 0,  // glyph outline unchanged
    SLIGHT,    // minimal moification of glyph outline to improve constrast
    NORMAL,    // normal modification of glyph outline to improve contrast
    FULL       // maximum modification of glyph outline for maximum contrast
};

#endif // PAINTER_INCLUDE_PAINTER_FONT_FONTTYPES_H
