// /*
//  * Copyright (c) 2025 Huawei Device Co., Ltd.
//  * Licensed under the Apache License, Version 2.0 (the "License");
//  * you may not use this file except in compliance with the License.
//  * You may obtain a copy of the License at
//  *
//  *     http://www.apache.org/licenses/LICENSE-2.0
//  *
//  * Unless required by applicable law or agreed to in writing, software
//  * distributed under the License is distributed on an "AS IS" BASIS,
//  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  * See the License for the specific language governing permissions and
//  * limitations under the License.
//  */

// #ifndef UTIL_POINT_H
// #define UTIL_POINT_H
// #include <vector>

// #include "draw/path.h"
// #include "draw/path_iter.h"
// // #include "impl_interface/utils_point_impl.h"
// #include "utils/scalar.h"

// namespace OHOS {
// namespace Rosen {
// namespace Drawing {
// class UtilsPoint {
// public:
//     using BezierCalculation = Point (*)(float, const Point*); 
//     static scalar Distance(const Point& p1, const Point& p2);
//     static void AddMove(std::vector<Point>& segmentPoints, std::vector<float>& lengths, const Point& toPoint);
//     static void AddLine(std::vector<Point>& segmentPoints, std::vector<float>& lengths, const Point& toPoint);
//     static float QuadraticCoordinateCalculation(float t, float p0, float p1, float p2);
//     static Point QuadraticBezierCalculation(float t, const Point* points);
//     static float CubicCoordinateCalculation(float t, float p0, float p1, float p2, float p3);
//     static Point CubicBezierCalculation(float t, const Point* points);
//     static bool SubdividePoints(const Point* points, BezierCalculation bezierFunction,
//                             float t0, const Point& p0, float t1, const Point& p1,
//                             float& midT, Point& midPoint, float errorSquared);
//     static void AddBezier(const Point* points, BezierCalculation bezierFunction,
//                       std::vector<Point>& segmentPoints, std::vector<float>& lengths,
//                       float errorSquared, bool doubleCheckDivision);
//     static void HandleConicVerb(const Point* points, PathIter& pathIter,
//                             std::vector<Point>& segmentPoints, std::vector<float>& lengths,
//                             float errorConic);
// };
// } // namespace Drawing
// } // namespace Rosen
// } // namespace OHOS
// #endif
