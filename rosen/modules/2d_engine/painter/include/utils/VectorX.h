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

#ifndef PAINTER_INCLUDE_UTILS_VECTORX_H
#define PAINTER_INCLUDE_UTILS_VECTORX_H

#include <cmath>
#include "SimdType.h"
#include "Math.h"
#include "utils/utils.h"

enum class VectorEnum {
    VEC_X = 0,
    VEC_Y,
    VEC_Z,
    VEC_W
};

struct Vector4;

struct Vector2 {
    using MemType = VEC2_TYPE;

    union {
        struct {
            float x;
            float y;
        };
        MemType value;
    };

    inline Vector2();

    inline explicit Vector2(float v);

    inline Vector2(float tx, float ty);
    inline Vector2(const Vector2 &v);
    inline explicit Vector2(MemType value);

    inline float &operator [] (size_t index);
    inline float operator [] (size_t index) const;

    inline Vector2 &operator += (const Vector2 &v);
    inline Vector2 &operator -= (const Vector2 &v);
    inline Vector2 &operator *= (const Vector2 &v);
    inline Vector2 &operator /= (const Vector2 &v);
    inline Vector2 &operator += (float v);
    inline Vector2 &operator -= (float v);
    inline Vector2 &operator *= (float v);
    inline Vector2 &operator /= (float v);
    inline Vector2 &operator = (const Vector2 &v);
    inline Vector2 operator - () const;

    [[nodiscard]] inline float Cross(const Vector2 &v) const;
    [[nodiscard]] inline float Dot(const Vector2 &v) const;
    [[nodiscard]] inline float Length() const;
    [[nodiscard]] inline Vector2 ComponentMin(const Vector2 &v) const;
    [[nodiscard]] inline Vector2 ComponentMax(const Vector2 &v) const;
    [[nodiscard]] inline bool IsEqual(const Vector2 &rhs) const;
    [[nodiscard]] inline bool IsLessThan(const Vector2 &rhs) const;
    [[nodiscard]] inline bool IsLessEqualThan(const Vector2 &rhs) const;
    [[nodiscard]] inline bool IsGreaterThan(const Vector2 &rhs) const;
    [[nodiscard]] inline bool IsGreaterEqualThan(const Vector2 &rhs) const;
    [[nodiscard]] inline float GetMaxElement() const;
    [[nodiscard]] inline float GetMinElement() const;
    inline Vector2& Normalize();

    inline void SetX(float tx)
    {
        x = tx;
    }

    inline void SetY(float ty)
    {
        y = ty;
    }
};

inline Vector2 operator + (const Vector2 &lhs, const Vector2 &rhs)
{
    return Vector2(lhs) += rhs;
}

inline Vector2 operator - (const Vector2 &lhs, const Vector2 &rhs)
{
    return Vector2(lhs) -= rhs;
}

inline Vector2 operator * (const Vector2 &lhs, float rhs)
{
    return Vector2(lhs) *= rhs;
}

inline Vector2 operator * (float rhs, const Vector2 &lhs)
{
    return Vector2(lhs) *= rhs;
}

inline Vector2 operator * (const Vector2 &lhs, const Vector2 &rhs)
{
    return Vector2(lhs) *= rhs;
}

inline Vector2 operator / (const Vector2 &lhs, const Vector2 &rhs)
{
    return Vector2(lhs) /= rhs;
}

inline Vector2 operator / (const Vector2 &lhs, float rhs)
{
    return Vector2(lhs) /= rhs;
}

inline bool operator == (const Vector2 &lhs, const Vector2 &rhs)
{
    return lhs.IsEqual(rhs);
}

inline bool operator!=(const Vector2& lhs, const Vector2& rhs)
{
    return !lhs.IsEqual(rhs);
}

struct Vector3 {
    using MemType = VEC3_TYPE; // simd requires 4byte memory

    union {
        struct {
            float x;
            float y;
            float z;
        };
        MemType value;
    };

    inline Vector3();

    inline explicit Vector3(float v);

    inline Vector3(float tx, float ty, float tz);

    inline Vector3(const Vector3 &v);

    inline explicit Vector3(MemType v);

    inline explicit Vector3(const Vector4 &v);

    inline Vector3 &operator = (const Vector3 &v);
    inline Vector3 &operator += (const Vector3 &v);
    inline Vector3 &operator -= (const Vector3 &v);
    inline Vector3 &operator *= (const Vector3 &v);
    inline Vector3 &operator /= (const Vector3 &v);
    inline Vector3 &operator += (float v);
    inline Vector3 &operator -= (float v);
    inline Vector3 &operator *= (float v);
    inline Vector3 &operator /= (float v);
    inline bool operator == (const Vector3 &v) const;
    inline bool operator != (const Vector3 &v) const;

    inline bool IsValid() const;
    inline Vector3 &Normalize();
    inline float &operator [] (size_t index);
    inline float operator [] (size_t index) const;
    [[nodiscard]] inline float Dot(const Vector3 &v) const;
    [[nodiscard]] inline Vector3 Cross(const Vector3 &v) const;
    [[nodiscard]] inline float Length() const;
    [[nodiscard]] inline Vector3 ComponentMin(const Vector3 &v) const;
    [[nodiscard]] inline Vector3 ComponentMax(const Vector3 &v) const;
    [[nodiscard]] inline bool IsLessThan(const Vector3 &rhs) const;
    [[nodiscard]] inline bool IsLessEqualThan(const Vector3 &rhs) const;
    [[nodiscard]] inline bool IsGreaterThan(const Vector3 &rhs) const;
    [[nodiscard]] inline bool IsGreaterEqualThan(const Vector3 &rhs) const;
    [[nodiscard]] inline bool IsEqual(const Vector3 &rhs) const;
    [[nodiscard]] inline float GetMaxElement() const;
    [[nodiscard]] inline float GetMinElement() const;

    [[nodiscard]] inline Vector3 GetMax(const Vector3 &v) const;
    [[nodiscard]] inline Vector3 GetMin(const Vector3 &v) const;

    [[nodiscard]] inline bool HasPerspective() const;

    inline Vector3 operator - () const
    {
        return Vector3(-x, -y, -z);
    }
};

inline Vector3 operator + (const Vector3 &lhs, const Vector3 &rhs)
{
    return Vector3(lhs) += rhs;
}

inline Vector3 operator - (const Vector3 &lhs, const Vector3 &rhs)
{
    return Vector3(lhs) -= rhs;
}

inline Vector3 operator + (const Vector3 &lhs, float rhs)
{
    return Vector3(lhs) += rhs;
}

inline Vector3 operator - (const Vector3 &lhs, float rhs)
{
    return Vector3(lhs) -= rhs;
}

inline Vector3 operator * (const Vector3 &lhs, const Vector3 &rhs)
{
    return Vector3(lhs) *= rhs;
}

inline Vector3 operator / (const Vector3 &lhs, const Vector3 &rhs)
{
    return Vector3(lhs) /= rhs;
}

inline Vector3 operator * (const Vector3 &lhs, float rhs)
{
    return Vector3(lhs) *= rhs;
}

inline Vector3 operator * (float lhs, const Vector3 &rhs)
{
    return Vector3(lhs) *= rhs;
}

inline Vector3 operator / (const Vector3 &lhs, float rhs)
{
    return Vector3(lhs) /= rhs;
}

inline Vector3 Vector3::GetMin(const Vector3 &v) const
{
    return Vector3(Math::Min(x, v.x), Math::Min(y, v.y), Math::Min(z, v.z));
}

inline Vector3 Vector3::GetMax(const Vector3 &v) const
{
    return Vector3(Math::Max(x, v.x), Math::Max(y, v.y), Math::Max(z, v.z));
}

inline bool Vector3::HasPerspective() const
{
    return !(Math::Equal(x, 0.0f, Math::MATRIX_EPS) &&
        Math::Equal(y, 0.0f, Math::MATRIX_EPS) &&
        Math::Equal(z, 1.0f, Math::MATRIX_EPS));
}

struct Vector4 {
    using MemType = VEC4_TYPE;
    union {
        struct {
            float x, y, z, w;
        };
        struct {
            float r, g, b, a;
        };
        MemType value;
    };

    inline Vector4();

    inline explicit Vector4(float v);

    inline Vector4(float tx, float ty, float tz, float tw);

    inline explicit Vector4(const Vector3 &v, float w = 1.0f);

    inline Vector4(const Vector2 &v1, const Vector2 &v2);

    inline Vector4(const Vector4 &v);
    inline Vector4 &operator = (const Vector4 &v);

    inline explicit Vector4(MemType v);

    inline Vector4 &operator += (const Vector4 &v);
    inline Vector4 &operator -= (const Vector4 &v);
    inline Vector4 &operator *= (const Vector4 &v);
    inline Vector4 &operator /= (const Vector4 &v);
    inline Vector4 &operator += (float v);
    inline Vector4 &operator -= (float v);
    inline Vector4 &operator *= (float v);
    inline Vector4 &operator /= (float v);
    inline bool operator == (const Vector4 &v) const;
    inline bool operator != (const Vector4 &v) const;

    inline Vector4 &Normalize();
    inline float &operator [] (size_t index);
    inline float operator [] (size_t index) const;
    [[nodiscard]] inline float Dot(const Vector4 &v) const;
    [[nodiscard]] inline float Length() const;
    [[nodiscard]] inline float Distance(const Vector4 &v) const;
    [[nodiscard]] inline Vector4 ComponentMin(const Vector4 &v) const;
    [[nodiscard]] inline Vector4 ComponentMax(const Vector4 &v) const;
    [[nodiscard]] inline bool IsLessThan(const Vector4 &rhs) const;
    [[nodiscard]] inline bool IsLessEqualThan(const Vector4 &rhs) const;
    [[nodiscard]] inline bool IsGreaterThan(const Vector4 &rhs) const;
    [[nodiscard]] inline bool IsGreaterEqualThan(const Vector4 &rhs) const;
    [[nodiscard]] inline bool IsEqual(const Vector4 &rhs) const;
};

inline Vector4 operator + (const Vector4 &lhs, const Vector4 &rhs)
{
    return Vector4(lhs) += rhs;
}

inline Vector4 operator - (const Vector4 &lhs, const Vector4 &rhs)
{
    return Vector4(lhs) -= rhs;
}

inline Vector4 operator * (const Vector4 &lhs, const Vector4 &rhs)
{
    return Vector4(lhs) *= rhs;
}

inline Vector4 operator / (const Vector4 &lhs, const Vector4 &rhs)
{
    return Vector4(lhs) /= rhs;
}

inline Vector4 operator * (const Vector4 &lhs, float rhs)
{
    return Vector4(lhs) *= rhs;
}

inline Vector4 operator * (float lhs, const Vector4 &rhs)
{
    return Vector4(lhs) *= rhs;
}

inline Vector4 operator / (const Vector4 &lhs, float rhs)
{
    return Vector4(lhs) /= rhs;
}

template <typename T, typename = std::enable_if<std::is_same<T, Vector3>::value || std::is_same<T, Vector4>::value>>
inline float Dot(const T &lhs, const T &rhs)
{
    return lhs.Dot(rhs);
}

template <typename T, typename = std::enable_if<std::is_same<T, Vector3>::value || std::is_same<T, Vector4>::value>>
inline T Normalize(const T &lhs)
{
    return T(lhs).Normalize();
}

#include "VectorX.inl"
#endif // PAINTER_INCLUDE_UTILS_VECTORX_H
