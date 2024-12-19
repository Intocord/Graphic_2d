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
#include "skia_path_iterator.h"

#include "draw/path.h"
#include "draw/path_iterator.h"
#include "utils/performanceCaculate.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

static PathVerb ConvertToPathVerb(const SkPath::Verb& verb)
{
    switch (verb) {
        case SkPath::Verb::kMove_Verb:
            return PathVerb::Move;
        case SkPath::Verb::kLine_Verb:
            return PathVerb::Line;
        case SkPath::Verb::kQuad_Verb:
            return PathVerb::Quad;
        case SkPath::Verb::kConic_Verb:
            return PathVerb::Conic;
        case SkPath::Verb::kCubic_Verb:
            return PathVerb::Cubic;
        case SkPath::Verb::kClose_Verb:
            return PathVerb::Close;
        case SkPath::Verb::kDone_Verb:
            return PathVerb::Done;
    }
}

SkiaPathIterator::SkiaPathIterator(const Path& path) noexcept : skPathIterator_(path.GetImpl<SkiaPath>()->GetPath()) {}

void SkiaPathIterator::Clone(const PathIterator& other)
{
    skPathIterator_ = other.GetImpl<SkiaPathIterator>()->ExportSkiaPathIterator();
}

const SkPath::RawIter& SkiaPathIterator::ExportSkiaPathIterator() const
{
    return skPathIterator_;
}

PathVerb SkiaPathIterator::Next(Point* points, int offset)
{
    std::vector<SkPoint> pt;
    for (auto i = 0; i < 4; ++i) {
        pt.emplace_back(SkPoint::Make(points[i].GetX(), points[i].GetY()));
    }
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(PathVerb::Done);
    SkPath::Verb verb = static_cast<SkPath::Verb>(skPathIterator_.next(&pt[0]));
    if (verb == SkPath::kConic_Verb) {
        float weight = skPathIterator_.conicWeight();
        pt[3].fX = weight;
    }

    for (auto i = 0; i < 4; ++i) {
        points[offset + i].Set(pt[i].fX, pt[i].fY);
    }

    return ConvertToPathVerb(verb);
}

PathVerb SkiaPathIterator::Peek()
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(PathVerb::Done);
    return ConvertToPathVerb(skPathIterator_.peek());
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
