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

#include "skia_path.h"
#include "skia_path_iter.h"

#include <map>

#include "include/core/SkPoint.h"
#include "src/core/SkGeometry.h"
#include "src/core/SkReadBuffer.h"
#include "src/core/SkWriteBuffer.h"

#include "draw/path.h"
#include "draw/path_iter.h"
#include "draw/path_iterator.h"
#include "utils/log.h"
#include "utils/point.h"
#include "utils_adapter/utils_point.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
static constexpr int FRACTION_DIM = 3;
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

static void HandlePathVerbSegments(PathVerb verb, PathIter& pathIter, const Point* points,
    std::vector<Point>& approxPoints, std::vector<float>& approxLengths, float errorSquared, float errorConic)
{
    switch (verb) {
        case PathVerb::MOVE:
            UtilsPoint::AddMove(points[0], approxPoints, approxLengths);
            break;
        case PathVerb::CLOSE:
            UtilsPoint::AddLine(points[0], approxPoints, approxLengths);
            break;
        case PathVerb::LINE:
            UtilsPoint::AddLine(points[1], approxPoints, approxLengths);
            break;
        case PathVerb::QUAD:
            UtilsPoint::AddBezier(points, UtilsPoint::CalculateQuadraticBezier, approxPoints, approxLengths,
                errorSquared, false);
            break;
        case PathVerb::CUBIC:
            UtilsPoint::AddBezier(points, UtilsPoint::CalculationCubicBezier, approxPoints, approxLengths,
                errorSquared, true);
            break;
        case PathVerb::CONIC:
            UtilsPoint::AddConic(pathIter, points, approxPoints, approxLengths, errorConic);
            break;
        default:
            break;
    }
}

void SkiaPathIter::Approximate(Path* path, scalar acceptableError, std::vector<scalar>& outApproxVals)
{
    std::vector<Point> approxPoints;
    std::vector<float> approxLengths;
    float errorSquared = acceptableError * acceptableError;
    float errorConic = acceptableError / 2; // 2 Conic error is half of the quadratic error
    PathIter pathIter(*path, false);
    Point tpoints[4]; // 4 points for cubic and quad
    PathVerb verb;
    while ((verb = pathIter.Next(tpoints)) != PathVerb::DONE) {
        HandlePathVerbSegments(verb, pathIter, tpoints, approxPoints, approxLengths, errorSquared, errorConic);
    }
    if (approxPoints.empty()) {
        const SkPath& skPath = path->GetImpl<SkiaPath>()->GetPath();
        size_t verbCount = skPath.countVerbs();
        if (verbCount == 1) {
            SkPoint pt =skPath.getPoint(0);
            UtilsPoint::AddMove(Point(pt.x(), pt.y()), approxPoints, approxLengths);
        }else{
            UtilsPoint::AddMove(Point(0, 0), approxPoints, approxLengths);
        }
    }

    float totalLength = approxLengths.empty() ? 1.0f : approxLengths.back();
    if (totalLength <= 0.0f) {
        totalLength = 1.0f;
        approxPoints.push_back(approxPoints.empty() ? Point(0, 0) : approxPoints.back());
        approxLengths.push_back(totalLength);
    }

    size_t numPoints = approxPoints.size();
    outApproxVals.resize(numPoints * FRACTION_DIM);
    for (size_t i = 0; i < numPoints; i++) {
        outApproxVals[i * FRACTION_DIM] = approxLengths[i] / totalLength;
        outApproxVals[i * FRACTION_DIM + 1] = approxPoints[i].GetX();
        outApproxVals[i * FRACTION_DIM + 2] = approxPoints[i].GetY(); // 2 is y coordinate
    }
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
