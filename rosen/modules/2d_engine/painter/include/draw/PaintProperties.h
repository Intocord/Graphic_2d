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

#ifndef PAINTER_INCLUDE_DRAW_PAINTPROPERTIES_H
#define PAINTER_INCLUDE_DRAW_PAINTPROPERTIES_H

#include <cstdint>

enum class PathFillRule : uint32_t {
    NON_ZERO = 0,
    EVEN_ODD = 1,
    INVERSE_NON_ZERO = 2,
    INVERSE_EVEN_ODD = 3,

    MAX_VALUE = INVERSE_EVEN_ODD,
    VALUE_NUM = MAX_VALUE + 1,
};

enum class PaintStyle : uint32_t {
    FILL = 0,
    STROKE = 1,
    FILL_AND_STROKE = 2,

    MAX_VALUE = FILL_AND_STROKE,
    VALUE_NUM = MAX_VALUE + 1,
};

enum class FillType : uint32_t {
    SOLID = 0,
    IMAGE = 1,
    OPAQUE_IMAGE = 2,
    IMAGE_ONLY = 3,
    USER_DEFINED_EFFECT = 4,

    MAX_VALUE = USER_DEFINED_EFFECT,
    VALUE_NUM = MAX_VALUE + 1,
};

enum class StrokeJoin : uint32_t {
    MITER = 0,
    ROUND = 1,
    BEVEL = 2,

    MAX_VALUE = BEVEL,
    VALUE_NUM = MAX_VALUE + 1,
};

enum class StrokeCap : uint32_t {
    BUTT = 0,
    ROUND = 1,
    SQUARE = 2,

    MAX_VALUE = SQUARE,
    VALUE_NUM = MAX_VALUE + 1,
};

enum class FilterMode : uint32_t {
    NEAREST = 0,
    LINEAR = 1,
    CUBIC = 2,
};
#endif // PAINTER_INCLUDE_DRAW_PAINTPROPERTIES_H