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
#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_RECT_H