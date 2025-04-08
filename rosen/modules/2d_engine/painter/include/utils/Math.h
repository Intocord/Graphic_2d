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

#ifndef PAINTER_INCLUDE_UTILS_MATH_H
#define PAINTER_INCLUDE_UTILS_MATH_H

#include <algorithm>
#include <cmath>
#include <limits>

class Math {
public:
    static constexpr float SQRT2 = 1.4142135623730951f;

    static constexpr float PI = 3.1415926535897932384626f;

    static constexpr float RADIAN_PER_DEGREE = 0.01745329252f;

    static constexpr float ROOT_2_OVER_2 = 0.707106781f;

    static constexpr float EPSILON = std::numeric_limits<float>::epsilon();

    static constexpr float MATRIX_EPS = 1e-6f;

    static constexpr int32_t NEGATE_XYZ_MASK[4] = {
        static_cast<int32_t>(0x80000000), static_cast<int32_t>(0x80000000),
        static_cast<int32_t>(0x80000000), static_cast<int32_t>(0x00000000)
    };

    static constexpr float FLOAT_NEARLY_ZERO = (1.0f / (1 << 12));
   
    static constexpr float Radian2Degree(float rad)
    {
        return rad / RADIAN_PER_DEGREE;
    }

    static constexpr float Degree2Radian(float deg)
    {
        return deg * RADIAN_PER_DEGREE;
    }

    static constexpr bool Equal(float lval, float rval, float eps = EPSILON)
    {
        auto delta = lval - rval;
        return (delta > 0 ? delta : -delta) < eps;
    }

    template <typename T> static constexpr T Sqr(const T &value)
    {
        return value * value;
    }

    template <typename T> static constexpr T Min(const T &lhs, const T &rhs)
    {
        return lhs < rhs ? lhs : rhs;
    }

    template <typename T> static constexpr T Max(const T &lhs, const T &rhs)
    {
        return lhs > rhs ? lhs : rhs;
    }

    template <typename T> static constexpr T Clamp(T value, T min, T max)
    {
        if (value < min) {
            return min;
        } else if (value > max) {
            return max;
        } else {
            return value;
        }
    }

    template <typename T> static constexpr T Lerp(T begin, T end, T step)
    {
        return begin + step * (end - begin);
    }

    template <typename T>
    static constexpr T CubicInterp(const std::pair<T, T> &pair0, const std::pair<T, T> &pair1, float step,
        float segmentLength)
    {
        T res;
        float a1 = step * step;
        float a2 = a1 * step;

        float s0 = (2.0f * a2) - (3.0f * a1) + 1.0f;
        float s1 = a2 - (2.0f * a1) + step;
        float s2 = (a2 - a1);
        float s3 = (-2.0f * a2) + (3.0f * a1);
        res =
            s0 * pair0.first + segmentLength * s1 * pair0.second + segmentLength * s2 * pair1.second + s3 * pair1.first;
        return res;
    }

    template <unsigned int Align>
    static constexpr unsigned int AlignBytes(unsigned int inputBytesCount)
    {
        return (inputBytesCount + Align - 1) & (~(Align - 1));
    }

    static constexpr int Portable(uint32_t x)
    {
        int n = 32; // 32 is mask
        uint32_t y = x >> 16; // 16 is bit num
        if (y != 0) {
            n -= 16; // 16 is value
            x = y;
        }
        y = x >>  8; // 8 is bit num
        if (y != 0) {
            n -=  8; // 8 is value
            x = y;
        }
        y = x >>  4; // 4 is bit num
        if (y != 0) {
            n -=  4; // 4 is value
            x = y;
        }
        y = x >>  2; // 2 is bit num
        if (y != 0) {
            n -=  2; // 2 is value
            x = y;
        }
        y = x >> 1;
        if (y != 0) {
            return n - 2;  // 2 is bit num
        }
        return n - x;
    }

    static int AlignPow2(int value)
    {
        return 1 << (32 - Portable(value - 1)); // 32 is bit num
    }
};
#endif // PAINTER_INCLUDE_UTILS_MATH_H
