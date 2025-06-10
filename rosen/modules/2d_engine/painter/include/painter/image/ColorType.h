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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_COLORTYPE_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_COLORTYPE_H

#include <cstdint>

enum class ColorType : uint32_t {
    E_UNKNOWN,
    E_RGBA_8888,
    E_ENUM_COUNT,
    E_ENUM_MAX = E_ENUM_COUNT,

    // N32 currently is equal to RGBA8888
    E_N32 = E_RGBA_8888,
};

enum class AlphaType : uint32_t {
    E_UNKNOWN,
    E_OPAQUE,         // Note: this is NOT reliable, use ImageInfo::IsOpaque() instead
    E_PREMUL,
    E_UNPREMUL,
    E_ENUM_COUNT,
    E_ENUM_MAX = E_ENUM_COUNT,
};

enum class CompressedType {
    E_NONE,
    E_ETC,
    E_BC1_OPAQUE,
    E_BC1,
    E_ASTC_4X4,
    E_ASTC_6X6,
    E_ASTC_8X8,
    E_UNKNOWN,
    E_ENUM_COUNT,
    E_ENUM_MAX = E_ENUM_COUNT,
};

enum class EncodedImageFormat {
    E_JPEG = 3, // kJPEG = 3
    E_PNG = 4, // kPNG = 4
    E_WEBP = 6, // kWEBP = 6
    E_UNKNOWN,
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_COLORTYPE_H