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

#ifndef PATH_ITERATOR_H
#define PATH_ITERATOR_H

#include <memory>
#include <vector>

#include "common/rs_macros.h"
#include "draw/path.h"
#include "drawing/engine_adapter/impl_interface/path_iterator_impl.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
enum class PathVerb {
    Move,
    Line,
    Quad,
    Conic,
    Cubic,
    Close,
    Done  = Close + 1
};

class DRAWING_API PathIterator {
public:
    PathIterator() noexcept;
    PathIterator(const Path &path) noexcept;
    PathIterator& operator=(const PathIterator& other);
    virtual ~PathIterator();
    PathVerb Next(Point* points, int offset);
    PathVerb Peek();
    PathVerb GetVerb();

    template<typename T>
    T* GetImpl() const
    {
        return impl_->DowncastingTo<T>();
    }
private:
    std::shared_ptr<PathIteratorImpl> impl_;
    PathVerb verb_ = PathVerb::Move;
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif
