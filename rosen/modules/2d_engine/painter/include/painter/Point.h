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

#ifndef PAINTER_INCLUDE_PAINTER_POINT_H
#define PAINTER_INCLUDE_PAINTER_POINT_H

#include "Types.h"

enum class PointMode : uint32_t {
    POINTS = 0,
    LINES = 1,
    POLYGON = 2,
    MAX_VALUE = POLYGON,
    VALUE_NUM = MAX_VALUE + 1,
};

struct Point {
    Point() = default;
    Point(float x, float y) : mX(x), mY(y) {};

    bool IsZero() const;
    Point& Set(float x, float y);

    static void Offset(Point points[], size_t count, float dx, float dy);
    Point& Offset(float dx, float dy);
    bool operator==(const Point& v) const;
    bool operator!=(const Point& v) const;

    Point& operator-();
    Point& operator+=(const Point& v);
    Point& operator-=(const Point& v);
    Point& operator*=(float scale);

    Point operator*(float scale) const;
    friend Point operator*(float scale, const Point& obj);
    Point operator+(const Point& v) const;
    Point operator-(const Point& v) const;

    static float DotProduct(const Point& a, const Point& b);
    static float CrossProduct(const Point& a, const Point& b);
    static float EuclidDistance(const Point& a, const Point& b);
    float Cross(const Point& vec) const;
    float Dot(const Point& vec) const;

    float mX = 0;
    float mY = 0;
};

struct IPoint {
    IPoint() = default;
    IPoint(int x, int y) : mX(x), mY(y) {};

    bool IsZero() const;
    IPoint& Set(int x, int y);

    static void Offset(IPoint iPoints[], size_t count, int dx, int dy);
    IPoint& Offset(int dx, int dy);
    bool operator==(const IPoint& v) const;

    IPoint& operator-();
    IPoint& operator+=(const IPoint& v);
    IPoint& operator-=(const IPoint& v);

    IPoint operator+(const IPoint& v) const;
    IPoint operator-(const IPoint& v) const;
    Point ToPoint() const;

    int mX = 0;
    int mY = 0;
};
#endif // PAINTER_INCLUDE_PAINTER_POINT_H
