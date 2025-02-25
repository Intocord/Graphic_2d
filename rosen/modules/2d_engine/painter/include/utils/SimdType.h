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

#ifndef PAINTER_INCLUDE_UTILS_SIMDTYPE_H
#define PAINTER_INCLUDE_UTILS_SIMDTYPE_H

#include <cstdint>
#include <utils/Platform.h>

#ifdef PAINTER_USE_PLATFORM_SIMD_NEON
#include <arm_neon.h>
#endif

template <uint32_t D>
struct VecValue {
    float value[D];

    float &operator [] (size_t val)
    {
        return value[val];
    }

    const float &operator [] (size_t val) const
    {
        return value[val];
    }
};

#ifdef PAINTER_USE_PLATFORM_SIMD_NEON
using VEC2_TYPE = float32x2_t;
using VEC3_TYPE = float32x4_t;
using VEC4_TYPE = float32x4_t;
#else
constexpr uint32_t VEC_SIMD_2 = 2;
constexpr uint32_t VEC_SIMD_4 = 4;
using VEC2_TYPE = VecValue<VEC_SIMD_2>;
using VEC3_TYPE = VecValue<VEC_SIMD_4>;
using VEC4_TYPE = VecValue<VEC_SIMD_4>;
#endif

#endif // PAINTER_INCLUDE_UTILS_SIMDTYPE_H
