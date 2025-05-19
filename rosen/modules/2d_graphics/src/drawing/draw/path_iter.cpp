/*PathIter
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

#include "draw/path_iter.h"

#include "impl_factory.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
PathIter::PathIter(const Path& path, bool forceClose) noexcept
    : impl_(ImplFactory::CreatePathIterImpl(path, forceClose)) {}

scalar PathIter::ConicWeight() const
{
    return impl_->ConicWeight();
}

PathVerb PathIter::Next(Point* points)
{
    return impl_->Next(points);
}

bool PathIter::IsCloseLine() const
{
    return impl_->IsCloseLine();
}

bool PathIter::IsClosedContour() const
{
    return impl_->IsClosedContour();
}

void PathIter::Approximate(Path* path, scalar acceptableError, std::vector<scalar>& points){
    impl_->Approximate(path, acceptableError, points);
}

PathIter::~PathIter() {}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
