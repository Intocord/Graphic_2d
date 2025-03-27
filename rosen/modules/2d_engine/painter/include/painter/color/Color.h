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

#ifndef PAINTER_INCLUDE_PAINTER_COLOR_COLOR_H
#define PAINTER_INCLUDE_PAINTER_COLOR_COLOR_H

#include <algorithm>

using ColorQuad = uint32_t;

class Color {
public:
    friend class PMColor;
    Color() = default;
    Color(const Color& that) = default;
    Color(Color&& that) = default;

    /**
     * @brief The constructor of Color.
     * @param inr The red component of the color.
     * @param ing The green component of the color.
     * @param inb The blue component of the color.
     * @param ina The alpha component of the color.
     * @version 1.0
     */
    Color(float inr, float ing, float inb, float ina)
        : r(std::clamp(inr, 0.0f, 1.0f)),
          g(std::clamp(ing, 0.0f, 1.0f)),
          b(std::clamp(inb, 0.0f, 1.0f)),
          a(std::clamp(ina, 0.0f, 1.0f)) {}

    /**
     * @brief The constructor of Color.
     * @param color A ColorQuad object, a color type represented in rgba format using uint32_t form.
     * @version 1.0
     */
    explicit Color(const ColorQuad& color);
    ~Color() = default;

    Color& operator=(const Color& that) = default;
    Color& operator=(Color&& that) = default;
    bool operator==(const Color& that) const;
    bool operator!=(const Color& that) const;

// private:
    float r;
    float g;
    float b;
    float a;
};


inline bool Color::operator==(const Color& that) const
{
    return r == that.r && g == that.g && b == that.b && a == that.a;
}

inline bool Color::operator!=(const Color& that) const
{
    return !operator==(that);
}

inline const Color COLOR_BLACK { 0.0f, 0.0f, 0.0f, 1.0f };
inline const Color COLOR_WHITE { 1.0f, 1.0f, 1.0f, 1.0f };
inline const Color COLOR_RED { 1.0f, 0.0f, 0.0f, 1.0f };
inline const Color COLOR_GREEN { 0.0f, 1.0f, 0.0f, 1.0f };
inline const Color COLOR_BLUE { 0.0f, 0.0f, 1.0f, 1.0f };
inline const Color COLOR_YELLOW { 1.0f, 1.0f, 0.0f, 1.0f };
inline const Color COLOR_TRANSPARENT { 0.0f, 0.0f, 0.0f, 0.0f };
#endif // PAINTER_INCLUDE_PAINTER_COLOR_COLOR_H