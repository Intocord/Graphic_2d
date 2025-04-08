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

#ifndef PAINTER_INCLUDE_PAINTER_CLIPOP_H
#define PAINTER_INCLUDE_PAINTER_CLIPOP_H

#include <cstdint>

enum class ClipOp : uint32_t {
    CLIP_IN = 0,
    CLIP_OUT = 1,

    MAX_VALUE = CLIP_OUT,
    VALUE_NUM = MAX_VALUE + 1,
    DEFAULT_OP = CLIP_IN, // used when enum overflows
};
#endif // PAINTER_INCLUDE_PAINTER_CLIPOP_H
