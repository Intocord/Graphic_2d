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

// #include "utils_point.h"

// #include <map>

// #include "include/core/SkPoint.h"
// #include "src/core/SkGeometry.h"
// #include "src/core/SkReadBuffer.h"
// #include "src/core/SkWriteBuffer.h"

// #include "draw/path.h"
// #include "draw/path_iterator.h"
// #include "utils/log.h"
// #include "utils/point.h"

// namespace OHOS {
// namespace Rosen {
// namespace Drawing {

// static SkPoint PointToSkpoint(const Point& point)
// {
//     return SkPoint::Make(point.GetX(), point.GetY());
// }

// // static Point SkpointToPoint(const SkPoint& skPoint)
// // {
// //     return Point(skPoint.x(), skPoint.y());
// // }

// float UtilsPoint::QuadraticCoordinateCalculation(float t, float p0, float p1, float p2)
// {
//     float oneMinusT = 1 - t;
//     return oneMinusT * ((oneMinusT * p0) + (t * p1)) + t * ((oneMinusT * p1) + (t * p2));
// }

// Point UtilsPoint::QuadraticBezierCalculation(float t, const Point* points)
// {
//     float x = QuadraticCoordinateCalculation(t, points[0].GetX(), points[1].GetX(), points[2].GetX());
//     float y = QuadraticCoordinateCalculation(t, points[0].GetY(), points[1].GetY(), points[2].GetY());
//     return Point(x, y);
// }

// float UtilsPoint::CubicCoordinateCalculation(float t, float p0, float p1, float p2, float p3)
// {
//     float oneMinusT = 1 - t;
//     float oneMinusTSquared = oneMinusT * oneMinusT;
//     float oneMinusTCubed = oneMinusTSquared * oneMinusT;
//     float tSquared = t * t;
//     float tCubed = tSquared * t;
//     return (oneMinusTCubed * p0) + (3 * oneMinusTSquared * t * p1) +
//            (3 * oneMinusT * tSquared * p2) + (tCubed * p3);
// }

// Point UtilsPoint::CubicBezierCalculation(float t, const Point* points)
// {
//     float x = CubicCoordinateCalculation(t, points[0].GetX(), points[1].GetX(), points[2].GetX(), points[3].GetX());
//     float y = CubicCoordinateCalculation(t, points[0].GetY(), points[1].GetY(), points[2].GetY(), points[3].GetY());
//     return Point(x, y);
// }

// bool UtilsPoint::SubdividePoints(const Point* points, UtilsPoint::BezierCalculation bezierFunction,
//                             float t0, const Point& p0, float t1, const Point& p1,
//                             float& midT, Point& midPoint, float errorSquared)
// {
//     midT = (t1 + t0) / 2;
//     float midX = (p1.GetX() + p0.GetX()) / 2;
//     float midY = (p1.GetY() + p0.GetY()) / 2;

//     midPoint = bezierFunction(midT, points);
//     float xError = midPoint.GetX() - midX;
//     float yError = midPoint.GetY() - midY;
//     float midErrorSquared = (xError * xError) + (yError * yError);
//     return midErrorSquared > errorSquared;
// }

// scalar UtilsPoint::Distance(const Point& p1, const Point& p2)
// {
//     return SkPoint::Distance(PointToSkpoint(p1), PointToSkpoint(p2));
// }

// void UtilsPoint::AddMove(std::vector<Point>& segmentPoints, std::vector<float>& lengths, const Point& point)
// {
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddMove1");
//     float length = lengths.empty() ? 0.0f : lengths.back();
//     segmentPoints.push_back(point);
//     lengths.push_back(length);
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddMove1");
// }

// void UtilsPoint::AddLine(std::vector<Point>& segmentPoints, std::vector<float>& lengths, const Point& toPoint)
// {
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddLine1");
//     if (segmentPoints.empty()) {
//         segmentPoints.push_back(Point(0, 0));
//         lengths.push_back(0);
//     } else if (segmentPoints.back() == toPoint) {
//         return; // 空线段
//     }
//     float length = lengths.back() + Distance(segmentPoints.back(), toPoint);
//     segmentPoints.push_back(toPoint);
//     lengths.push_back(length);
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddLine1");
// }

// void UtilsPoint::AddBezier(const Point* points, UtilsPoint::BezierCalculation bezierFunction,
//                       std::vector<Point>& segmentPoints, std::vector<float>& lengths,
//                       float errorSquared, bool doubleCheckDivision)
// {
//     using PointMap = std::map<float, Point>;
//     PointMap tToPoint;
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddBezier1");
//     tToPoint[0] = bezierFunction(0, points);
//     tToPoint[1] = bezierFunction(1, points);

//     auto iter = tToPoint.begin();
//     auto next = std::next(iter);
//     while (next != tToPoint.end()) {
//         LOGE("SkiaPath::Approximate, UtilsPoint::AddBezier-1");
//         float midT;
//         Point midPoint;
//         if (SubdividePoints(points, bezierFunction, iter->first, iter->second,
//                             next->first, next->second, midT, midPoint, errorSquared)) {
//                                 LOGE("SkiaPath::Approximate, UtilsPoint::AddBezier-2");
//             next = tToPoint.insert(iter, {midT, midPoint});
//         } else {
//             ++iter;
//             LOGE("SkiaPath::Approximate, UtilsPoint::AddBezier-3");
//         }
//     }
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddBezier2");
//     for (const auto& [_, point] : tToPoint) {
//         AddLine(segmentPoints, lengths, point);
//     }
// }

// void UtilsPoint::HandleConicVerb(const Point* points, PathIter& pathIter,
//                             std::vector<Point>& segmentPoints, std::vector<float>& lengths,
//                             float errorConic)
// {
//     LOGE("SkiaPath::Approximate, UtilsPoint::HandleConicVerb1");
//     SkPoint skPoints[4];
//     for (int i = 0; i < 4; ++i) {
//         skPoints[i] = PointToSkpoint(points[i]);
//     }
//     SkAutoConicToQuads converter;
//     const SkPoint* quads = converter.computeQuads(skPoints, pathIter.ConicWeight(), errorConic);
//     const Point* quadPoints = reinterpret_cast<const Point*>(quads);
//     for (int i = 0; i < converter.countQuads(); ++i) {
//         const Point* quad = quadPoints + i * 2;
//         AddBezier(quad, QuadraticBezierCalculation, segmentPoints, lengths, errorConic, false);
//     }
//     LOGE("SkiaPath::Approximate, UtilsPoint::HandleConicVerb2");
// }
// } // namespace Drawing
// } // namespace Rosen
// } // namespace OHOS
