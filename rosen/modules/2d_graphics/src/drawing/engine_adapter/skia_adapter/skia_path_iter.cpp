/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "skia_path.h"
#include "skia_path_iter.h"
// #include "utils_adapter/utils_point.h"
#include <map>
#include "src/core/SkGeometry.h"
#include "draw/path.h"
#include "draw/path_iterator.h"
#include "draw/path_iter.h"
#include "utils/log.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
// using BezierCalculation = Point (*)(float, const Point*); 
using BezierCalculation = SkPoint (*)(float t, const SkPoint* points);
static PathVerb ConvertToPathVerb(const SkPath::Verb& verb)
{
    switch (verb) {
        case SkPath::Verb::kMove_Verb:
            return PathVerb::MOVE;
        case SkPath::Verb::kLine_Verb:
            return PathVerb::LINE;
        case SkPath::Verb::kQuad_Verb:
            return PathVerb::QUAD;
        case SkPath::Verb::kConic_Verb:
            return PathVerb::CONIC;
        case SkPath::Verb::kCubic_Verb:
            return PathVerb::CUBIC;
        case SkPath::Verb::kClose_Verb:
            return PathVerb::CLOSE;
        case SkPath::Verb::kDone_Verb:
            return PathVerb::DONE;
        default:
            return PathVerb::DONE;
    }
}

// static SkPoint PointToSkpoint(const Point& point)
// {
//     return SkPoint::Make(point.GetX(), point.GetY());
// }

// // static Point SkpointToPoint(const SkPoint& skPoint)
// // {
// //     return Point(skPoint.x(), skPoint.y());
// // }

// static float QuadraticCoordinateCalculation(float t, float p0, float p1, float p2)
// {
//     float oneMinusT = 1 - t;
//     return oneMinusT * ((oneMinusT * p0) + (t * p1)) + t * ((oneMinusT * p1) + (t * p2));
// }

// static Point QuadraticBezierCalculation(float t, const Point* points)
// {
//     float x = QuadraticCoordinateCalculation(t, points[0].GetX(), points[1].GetX(), points[2].GetX());
//     float y = QuadraticCoordinateCalculation(t, points[0].GetY(), points[1].GetY(), points[2].GetY());
//     return Point(x, y);
// }

// static float CubicCoordinateCalculation(float t, float p0, float p1, float p2, float p3)
// {
//     float oneMinusT = 1 - t;
//     float oneMinusTSquared = oneMinusT * oneMinusT;
//     float oneMinusTCubed = oneMinusTSquared * oneMinusT;
//     float tSquared = t * t;
//     float tCubed = tSquared * t;
//     return (oneMinusTCubed * p0) + (3 * oneMinusTSquared * t * p1) +
//            (3 * oneMinusT * tSquared * p2) + (tCubed * p3);
// }

// static Point CubicBezierCalculation(float t, const Point* points)
// {
//     float x = CubicCoordinateCalculation(t, points[0].GetX(), points[1].GetX(), points[2].GetX(), points[3].GetX());
//     float y = CubicCoordinateCalculation(t, points[0].GetY(), points[1].GetY(), points[2].GetY(), points[3].GetY());
//     return Point(x, y);
// }

// static bool SubdividePoints(const Point* points, BezierCalculation bezierFunction,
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

// static scalar Distance(const Point& p1, const Point& p2)
// {
//     return SkPoint::Distance(PointToSkpoint(p1), PointToSkpoint(p2));
// }

// static void AddMove(std::vector<Point>& segmentPoints, std::vector<float>& lengths, const Point& point)
// {
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddMove1");
//     float length = lengths.empty() ? 0.0f : lengths.back();
//     segmentPoints.push_back(point);
//     lengths.push_back(length);
//     LOGE("SkiaPath::Approximate, UtilsPoint::AddMove1");
// }

// static void AddLine(std::vector<Point>& segmentPoints, std::vector<float>& lengths, const Point& toPoint)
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

// static void AddBezier(const Point* points, BezierCalculation bezierFunction,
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

// static void HandleConicVerb(const Point* points, PathIter& pathIter,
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
//     int quadCount = converter.countQuads();
//     for (int i = 0; i < quadCount; ++i) {
//         // 每个二次贝塞尔有3个点
//         Point quad[3];
//         for (int j = 0; j < 3; ++j) {
//             quad[j] = Point(quads[i * 2 + j].x(), quads[i * 2 + j].y());
//         }
//         AddBezier(quad, QuadraticBezierCalculation, segmentPoints, lengths, errorConic, false);
//     }
//     LOGE("SkiaPath::Approximate, UtilsPoint::HandleConicVerb2");
// }

SkiaPathIter::SkiaPathIter(const Path& path, bool forceClose) noexcept: PathIterImpl(path, forceClose)
{
    auto skiaPath = path.GetImpl<SkiaPath>();
    if (!skiaPath) {
        LOGD("skiaPath nullptr, %{public}s, %{public}d", __FUNCTION__, __LINE__);
        return;
    }
    skPathIter_ = SkPath::Iter(skiaPath->GetPath(), forceClose);
}

const SkPath::Iter& SkiaPathIter::ExportSkiaPathIter() const
{
    return skPathIter_;
}

scalar SkiaPathIter::ConicWeight() const
{
    return skPathIter_.conicWeight();
}

PathVerb SkiaPathIter::Next(Point* points)
{
    SkPoint* skPoints = reinterpret_cast<SkPoint*>(points);
    SkPath::Verb verb = static_cast<SkPath::Verb>(skPathIter_.next(skPoints));
    return ConvertToPathVerb(verb);
}

bool SkiaPathIter::IsCloseLine() const
{
    return skPathIter_.isCloseLine();
}

bool SkiaPathIter::IsClosedContour() const
{
    return skPathIter_.isClosedContour();
}

// static void HandlePathVerb(PathVerb verb, const Point* points, PathIter& pathIter,
//                            std::vector<Point>& segmentPoints, std::vector<float>& lengths,
//                            float errorSquared, float errorConic)
// {
//     switch (verb) {
//         case PathVerb::MOVE:
//             LOGE("SkiaPath::Approximate, HandlePathVerb MOVE UtilsPoint::AddMove");
//             AddMove(segmentPoints, lengths, points[0]);
//             break;
//         case PathVerb::CLOSE:
//             LOGE("SkiaPath::Approximate, HandlePathVerb CLOSE UtilsPoint::AddLine");
//             AddLine(segmentPoints, lengths, points[0]);
//             break;
//         case PathVerb::LINE:
//             LOGE("SkiaPath::Approximate, HandlePathVerb LINE UtilsPoint::AddLine");
//             AddLine(segmentPoints, lengths, points[1]);
//             break;
//         case PathVerb::QUAD:
//             LOGE("SkiaPath::Approximate, HandlePathVerb QUAD UtilsPoint::AddBezier");
//             AddBezier(points, QuadraticBezierCalculation, segmentPoints, lengths, errorSquared, false);
//             break;
//         case PathVerb::CUBIC:
//             LOGE("SkiaPath::Approximate, HandlePathVerb CUBIC UtilsPoint::AddBezier");
//             AddBezier(points, CubicBezierCalculation, segmentPoints, lengths, errorSquared, true);
//             break;
//         case PathVerb::CONIC:
//             LOGE("SkiaPath::Approximate, HandlePathVerb CONIC UtilsPoint::HandleConicVerb");
//             HandleConicVerb(points, pathIter, segmentPoints, lengths, errorConic);
//             break;
//         default:
//             break;
//     }
// }
static void AddMove(std::vector<SkPoint>& segmentPoints, std::vector<float>& lengths, const SkPoint& point)
{
    float length = lengths.empty() ? 0.0f : lengths.back();
    segmentPoints.push_back(point);
    lengths.push_back(length);
}

static void AddLine(std::vector<SkPoint>& segmentPoints, std::vector<float>& lengths, const SkPoint& toPoint)
{
    if (segmentPoints.empty()) {
        segmentPoints.push_back(SkPoint::Make(0, 0));
        lengths.push_back(0);
    } else if (segmentPoints.back() == toPoint) {
        return; // Empty line
    }
    float length = lengths.back() + SkPoint::Distance(segmentPoints.back(), toPoint);
    segmentPoints.push_back(toPoint);
    lengths.push_back(length);
}

static float QuadraticCoordinateCalculation(float t, float p0, float p1, float p2)
{
    float oneMinusT = 1 - t;
    return oneMinusT * ((oneMinusT * p0) + (t * p1)) + t * ((oneMinusT * p1) + (t * p2));
}

static SkPoint QuadraticBezierCalculation(float t, const SkPoint* points)
{
    float x = QuadraticCoordinateCalculation(t, points[0].x(), points[1].x(), points[2].x());
    float y = QuadraticCoordinateCalculation(t, points[0].y(), points[1].y(), points[2].y());
    return SkPoint::Make(x, y);
}

static float CubicCoordinateCalculation(float t, float p0, float p1, float p2, float p3)
{
    float oneMinusT = 1 - t;
    float oneMinusTSquared = oneMinusT * oneMinusT;
    float oneMinusTCubed = oneMinusTSquared * oneMinusT;
    float tSquared = t * t;
    float tCubed = tSquared * t;
    return (oneMinusTCubed * p0) + (3 * oneMinusTSquared * t * p1) +
           (3 * oneMinusT * tSquared * p2) + (tCubed * p3);
}

static SkPoint CubicBezierCalculation(float t, const SkPoint* points)
{
    float x = CubicCoordinateCalculation(t, points[0].x(), points[1].x(), points[2].x(), points[3].x());
    float y = CubicCoordinateCalculation(t, points[0].y(), points[1].y(), points[2].y(), points[3].y());
    return SkPoint::Make(x, y);
}

static bool SubdividePoints(const SkPoint* points, BezierCalculation bezierFunction,
                            float t0, const SkPoint& p0, float t1, const SkPoint& p1,
                            float& midT, SkPoint& midPoint, float errorSquared)
{
    midT = (t1 + t0) / 2;
    float midX = (p1.x() + p0.x()) / 2;
    float midY = (p1.y() + p0.y()) / 2;

    midPoint = bezierFunction(midT, points);
    float xError = midPoint.x() - midX;
    float yError = midPoint.y() - midY;
    float midErrorSquared = (xError * xError) + (yError * yError);
    return midErrorSquared > errorSquared;
}

static void AddBezier(const SkPoint* points, BezierCalculation bezierFunction,
                      std::vector<SkPoint>& segmentPoints, std::vector<float>& lengths,
                      float errorSquared, bool doubleCheckDivision)
{
    using PointMap = std::map<float, SkPoint>;
    PointMap tToPoint;

    tToPoint[0] = bezierFunction(0, points);
    tToPoint[1] = bezierFunction(1, points);

    auto iter = tToPoint.begin();
    auto next = std::next(iter);
    while (next != tToPoint.end()) {
        bool needsSubdivision = true;
        SkPoint midPoint;
        do {
            float midT;
            needsSubdivision = SubdividePoints(points, bezierFunction, iter->first, iter->second,
                                               next->first, next->second, midT, midPoint, errorSquared);
            if (!needsSubdivision && doubleCheckDivision) {
                SkPoint quarterPoint;
                float quarterT;
                needsSubdivision = SubdividePoints(points, bezierFunction, iter->first, iter->second,
                                                   midT, midPoint, quarterT, quarterPoint, errorSquared);
                if (needsSubdivision) {
                    doubleCheckDivision = false;
                }
            }
            if (needsSubdivision) {
                next = tToPoint.insert(iter, {midT, midPoint});
            }
        } while (needsSubdivision);
        iter = next++;
    }

    for (const auto& [_, point] : tToPoint) {
        AddLine(segmentPoints, lengths, point);
    }
}
static void CreateVerbSegments(SkPath::Iter& pathIter, SkPath::Verb verb, const SkPoint* points,
    std::vector<SkPoint>& segmentPoints, std::vector<float>& lengths, float errorSquared, float errorConic)
{
    switch (verb) {
        case SkPath::Verb::kMove_Verb:
            AddMove(segmentPoints, lengths, points[0]);
            break;
        case SkPath::Verb::kClose_Verb:
            AddLine(segmentPoints, lengths, points[0]);
            break;
        case SkPath::Verb::kLine_Verb:
            AddLine(segmentPoints, lengths, points[1]);
            break;
        case SkPath::Verb::kQuad_Verb:
            AddBezier(points, QuadraticBezierCalculation, segmentPoints, lengths, errorSquared, false);
            break;
        case SkPath::Verb::kCubic_Verb:
            AddBezier(points, CubicBezierCalculation, segmentPoints, lengths, errorSquared, true);
            break;
        case SkPath::Verb::kConic_Verb: {
            SkAutoConicToQuads converter;
            const SkPoint* quads = converter.computeQuads(points, pathIter.conicWeight(), errorConic);
            for (int i = 0; i < converter.countQuads(); ++i) {
                const SkPoint* quad = quads + i * 2;
                AddBezier(quad, QuadraticBezierCalculation, segmentPoints, lengths, errorConic, false);
            }
            break;
        }
        default:
            break;
    }
}

void SkiaPathIter::Approximate(Path* path, scalar acceptableError, std::vector<scalar>& points)
{
    std::vector<SkPoint> segmentPoints;
    std::vector<float> lengths;
    float errorSquared = acceptableError * acceptableError;
    float errorConic = acceptableError / 2;
    SkPath skPath = path->GetImpl<SkiaPath>()->GetPath();
    SkPath::Iter pathIter(skPath, false);
    SkPoint skPoints[4];
    SkPath::Verb verb;
    while ((verb = pathIter.next(skPoints)) != SkPath::Verb::kDone_Verb) {
        CreateVerbSegments(pathIter, verb, skPoints, segmentPoints, lengths, errorSquared, errorConic);
    }

    if (segmentPoints.empty()) {
        AddMove(segmentPoints, lengths, SkPoint::Make(0, 0));
    }

    float totalLength = lengths.back();
    if (totalLength == 0) {
        segmentPoints.push_back(segmentPoints.back());
        lengths.push_back(1);
        totalLength = 1;
    }

    size_t numPoints = segmentPoints.size();
    points.resize(numPoints * 3);
    for (size_t i = 0; i < numPoints; i++) {
        points[i * 3] = lengths[i] / totalLength;
        printf("points[%zu * 3] = %f\n", i, points[i * 3]);
        points[i * 3 + 1] = segmentPoints[i].x();
        points[i * 3 + 2] = segmentPoints[i].y();
    }
}
// static void ProcessPathSegments(const Path& path, std::vector<Point>& segmentPoints,
//                                 std::vector<float>& lengths, float errorSquared, float errorConic)
// {
//     PathIter pathIter(path, false);
//     Point points[4];
//     PathVerb verb;

//     while ((verb = pathIter.Next(points)) != PathVerb::DONE) {
//         HandlePathVerb(verb, points, pathIter, segmentPoints, lengths, errorSquared, errorConic);
//     }
// }

// static void NormalizePathLengths(const std::vector<Point>& segmentPoints,
//                                  const std::vector<float>& lengths, std::vector<scalar>& points)
// {
//     float totalLength = lengths.back();
//     if (totalLength == 0) {
//         totalLength = 1;
//     }

//     size_t numPoints = segmentPoints.size();
//     points.resize(numPoints * 3);
//     for (size_t i = 0; i < numPoints; i++) {
//         points[i * 3] = lengths[i] / totalLength; // Fraction
//         points[i * 3 + 1] = segmentPoints[i].GetX(); // X 坐标
//         points[i * 3 + 2] = segmentPoints[i].GetY(); // Y 坐标
//     }
// }

// void SkiaPathIter::Approximate(Path* path, scalar acceptableError, std::vector<scalar>& points)
// {
//     if (path == nullptr) {
//         return;
//     }
//     // SkPath& skPath = srcPath.GetImpl<SkiaPath>()->GetPath();
//     // auto skiaPath = path->GetImpl<SkiaPath>();
//     std::vector<Point> segmentPoints;
//     std::vector<float> lengths;
//     float errorSquared = acceptableError * acceptableError;
//     float errorConic = acceptableError / 2;
//     // 遍历路径段并生成点
//     ProcessPathSegments(*path, segmentPoints, lengths, errorSquared, errorConic);
//     // LOGE("SkiaPath::Approximate, Points.size = %{public}d", segmentPoints.size());
//     // // 如果路径为空，添加一个默认点
//     // if (segmentPoints.empty()) {
//     //     int numVerbs = path_.countVerbs();
//     //     LOGE("SkiaPath::Approximate, numVerbs = %{public}d", numVerbs);
//     //     if (numVerbs == 1) {
//     //         AddMove(segmentPoints, lengths, path_.getPoint(0));
//     //         LOGE("SkiaPath::Approximate, Point(0) = %f", path_.getPoint(0).x());
//     //     } else {
//     //         AddMove(segmentPoints, lengths, SkPoint());
//     //     }
//     // }
//     // 如果路径为空，添加一个默认点
//     if (segmentPoints.empty()) {
//         AddMove(segmentPoints, lengths, Point(0, 0));
//     }

//     // 归一化路径长度
//     NormalizePathLengths(segmentPoints, lengths, points);
   
// }

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
