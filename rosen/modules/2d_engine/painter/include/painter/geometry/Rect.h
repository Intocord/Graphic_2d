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

#ifndef PAINTER_INCLUDE_PAINTER_GEOMETRY_RECT_H
#define PAINTER_INCLUDE_PAINTER_GEOMETRY_RECT_H

#include <cstdint>
#include "dstl/Vector.h"
#include "utils/MatrixX.h"

struct IRect {
    int32_t x1; // smaller x-axis bounds
    int32_t y1; // smaller y-axis bounds
    int32_t x2; // larger x-axis bounds
    int32_t y2; // larger y-axis bounds

    void SetWH(int32_t w, int32_t h); // x1 = 0, y1 = 0, x2 = w, y2 = h
    void SetLTRB(int32_t l, int32_t t, int32_t r, int32_t b); // ltrb -> left, top, right, bottom -> x1, y1, x2, y2

    static IRect MakeLTRB(int32_t left, int32_t top, int32_t right, int32_t bottom);
    static IRect MakeLTRBWithCheck(int32_t left, int32_t top, int32_t right, int32_t bottom);
    static IRect MakeRegularizedLTRB(int32_t l, int32_t t, int32_t r, int32_t b);
    static IRect MakeWH(uint32_t width, uint32_t height);

    uint32_t Width() const;
    uint32_t Height() const;

    Rect ToRect() const;
    bool IsEmpty() const;
    /**
     * @brief Check if *this contains oth. Having overlapped edges (e.g. x2 == oth.x2) is allowed.
     * @param oth           other regularized IRect.
     * @return              true if oth is empty, false if *this is empty. Otherwise returns whether *this contains oth.
     * @version 1.0
     */
    bool Contains(const IRect& oth) const;

    /**
     * @brief Check if *this and oth have overlapped pixel. Having overlapped edges (e.g. x2 == oth.x1)
     *        doesn't count as overlapped.
     * @param oth           other regularized IRect.
     * @return              true if *this and oth have overlapped pixel.
     * @version 1.0
     */
    bool Overlaps(const IRect& oth) const;

    void OutSet(int32_t dx, int32_t dy);
    void InSet(int32_t dx, int32_t dy);
    void Offset(int32_t dx, int32_t dy);

    /**
     * @brief Generate float vertices of four corners of *this.
     * @return              A vector of four vertices (as Vector2)
     * @version 1.0
     */
    DSTL::Vector<Vector2> GetVertices() const;
    static IRect Intersect(const IRect &rect1, const IRect &rect2);
    static IRect Union(const IRect &rect1, const IRect &rect2, bool ignoreEmpty = true);

    bool operator==(const IRect &rhs) const;
};

struct Rect {
    float x1 = 0.f;
    float y1 = 0.f;
    float x2 = 0.f;
    float y2 = 0.f;

    void SetWH(float w, float h);
    void SetLTRB(float l, float t, float r, float b);
    void Translate(const Vector2 &translate);

    float Width() const
    {
        return x2 - x1;
    }

    float Height() const
    {
        return y2 - y1;
    }

    float Area() const
    {
        return (x2 - x1) * (y2 - y1);
    }

    Vector2 GetLT() const
    {
        return { x1, y1 };
    }

    Vector2 GetRB() const
    {
        return { x2, y2 };
    }

    bool operator==(const Rect &oth) const;
    bool operator!=(const Rect &oth) const;

    static Rect MakeWH(float w, float h)
    {
        return Rect { 0, 0, w, h };
    }

    static Rect MakeXYWH(float x, float y, float w, float h)
    {
        return Rect { x, y, x + w, y + h };
    }

    static Rect MakeLTRB(float l, float t, float r, float b)
    {
        return Rect { l, t, r, b };
    }

    static Rect MakeRegularizedLTRB(float l, float t, float r, float b)
    {
        return Rect { std::min(l, r), std::min(t, b), std::max(l, r), std::max(t, b) };
    }

    Vector2 GetCenter() const;

    IRect ToIRectRound() const
    {
        return IRect::MakeLTRBWithCheck(
            static_cast<int32_t>(std::round(x1)),
            static_cast<int32_t>(std::round(y1)),
            static_cast<int32_t>(std::round(x2)),
            static_cast<int32_t>(std::round(y2)));
    }

    IRect ToIRectRoundOut() const
    {
        return IRect::MakeLTRBWithCheck(
            static_cast<int32_t>(std::floor(x1)),
            static_cast<int32_t>(std::floor(y1)),
            static_cast<int32_t>(std::ceil(x2)),
            static_cast<int32_t>(std::ceil(y2)));
    }

    IRect ToIRectRoundIn() const
    {
        return IRect::MakeLTRBWithCheck(
            static_cast<int32_t>(std::ceil(x1)),
            static_cast<int32_t>(std::ceil(y1)),
            static_cast<int32_t>(std::floor(x2)),
            static_cast<int32_t>(std::floor(y2)));
    }

    Rect OutSetOne()
    {
        return { x1 - 1, y1 - 1, x2 + 1, y2 + 1 };
    }

    void OutSet(float dx, float dy);
    void InSet(float dx, float dy);
    void Offset(float dx, float dy);

    Rect Round() const
    {
        return Rect {roundf(x1), roundf(y1), roundf(x2), roundf(y2)};
    }

    Rect RoundOut() const
    {
        return Rect {floorf(x1), floorf(y1), ceilf(x2), ceilf(y2)};
    }

    Rect RoundIn() const
    {
        return Rect {ceilf(x1), ceilf(y1), floorf(x2), floorf(y2)};
    }

    bool IsEmpty() const;

    bool IsFinite() const
    {
        return std::isfinite(x1) && std::isfinite(y1) && std::isfinite(x2) && std::isfinite(y2);
    }

    bool IsNan() const
    {
        return std::isnan(x1) || std::isnan(x2) || std::isnan(y1) || std::isnan(y2);
    }
    bool IsPixelAlign() const;
    /**
     * @brief Returns true when *this contains oth, allowing discrepancy smaller than EPS.
     *        e.g. left <= oth.left + EPS
     * @param oth           other Rect.
     * @return              true if oth is empty, false if *this is empty. Otherwise returns whether *this contains oth.
     * @version 1.0
     */
    bool Contains(const Rect &oth) const;
    bool Overlaps(const Rect &oth) const;

    bool OverlapsStrong(const Rect &oth) const;
    bool CoversPoint(float x, float y) const;
    bool BoundaryIntersects(const Rect &oth) const;

    Rect ApplyAxisAlignedTransform(const Matrix3 &transform) const;
    Rect ApplyAxisAlignedTransform(const Matrix2 &jacobian, const Vector2 &translate) const;
    Rect ApplyTranslate(const Vector2 &translate) const;
    Rect Transform(const Matrix3 &transform) const;
    Rect Sort() const;

    /**
     * @brief Generate vertices of four corners of *this.
     * @return              A vector of four vertices (as Vector2)
     */
    DSTL::Vector<Vector2> GetVertices() const;
    static Rect ExtendMiterStroke(const Rect &raw, float width);
    static Rect Intersect(const Rect &rect1, const Rect &rect2);
    static Rect Union(const Rect &rect1, const Rect &rect2, bool ignoreEmpty = true);
    static bool Subtract(const Rect& a, const Rect& b, Rect* out);
    /**
     * @brief Set rect to bounds of points.
     * @param pts           The points to be computed.
     */
    void SetPointsBounds(const DSTL::Vector<Point>& pts);
};
#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_RECT_H