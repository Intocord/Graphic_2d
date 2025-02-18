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

struct IRect {
    int32_t x1; // smaller x-axis bounds
    int32_t y1; // smaller y-axis bounds
    int32_t x2; // larger x-axis bounds
    int32_t y2; // larger y-axis bounds

    void SetWH(int32_t w, int32_t h); // x1 = 0, y1 = 0, x2 = w, y2 = h
    void SetLTRB(int32_t l, int32_t t, int32_t r, int32_t b); // ltrb -> left, top, right, bottom -> x1, y1, x2, y2

    static IRect MakeLTRB(int32_t left, int32_t top, int32_t right, int32_t bottom);
    static IRect MakeWH(uint32_t width, uint32_t height);

    uint32_t Width() const;
    uint32_t Height() const;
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

    /**
     * @brief Writes text representation of Rect to string.
     * @param indentNum     The number of spaces preceding each line.
     * @param name          The name of Rect.
     * @return              A string that has already been written into Rect's information.
     */
    std::string DumpInfo(uint32_t indentNum = 0, const std::string& name = "Rect") const;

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
};
#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_RECT_H