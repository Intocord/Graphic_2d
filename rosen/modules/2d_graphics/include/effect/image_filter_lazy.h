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

#ifndef IMAGE_FILTER_LAZY_H
#define IMAGE_FILTER_LAZY_H

#include "effect/image_filter.h"
#include "utils/drawing_macros.h"
#include "utils/extend_object.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

// 简化版本，仅保证编译通过，后续基于ShaderEffect Lazy架构完善后再扩展
class DRAWING_API ImageFilterLazy : public ImageFilter {
public:
    virtual ~ImageFilterLazy() = default;
    virtual bool IsLazy() const override { return true; };

    ImageFilterLazy() noexcept;

#ifdef ROSEN_OHOS
    virtual bool Marshalling(Parcel&) { return false; };
    virtual bool Unmarshalling(Parcel&) { return false; };
#endif
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif // IMAGE_FILTER_LAZY_H