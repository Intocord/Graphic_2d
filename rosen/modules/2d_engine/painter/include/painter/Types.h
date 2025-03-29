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

#ifndef PAINTER_INCLUDE_PAINTER_TYPES_H
#define PAINTER_INCLUDE_PAINTER_TYPES_H

#include <cstdint>

// Flag bits
enum class SaveLayerFlag : uint32_t {
    E_NONE = 0,
    E_INIT_PREVIOUS = 1 << 0,
};

enum class SrcRectConstraint : uint32_t {
    E_STRICT,
    E_FAST,
};

enum class Origin : uint32_t {
    E_TOP_LEFT,
    E_BOTTOM_LEFT,
};

using Unichar = int32_t;
using GlyphID = uint16_t;
using FontID = uint32_t;
using FontTableID = uint32_t;
#endif // PAINTER_INCLUDE_PAINTER_TYPES_H