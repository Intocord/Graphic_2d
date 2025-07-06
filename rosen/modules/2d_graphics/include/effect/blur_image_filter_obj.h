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

#ifndef BLUR_IMAGE_FILTER_OBJ_H
#define BLUR_IMAGE_FILTER_OBJ_H

#include "effect/image_filter.h"
#include "effect/image_filter_obj.h"
#include "utils/rect.h"
#include "utils/scalar.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

class BlurImageFilterObj final : public ImageFilterObj {
public:
    static std::shared_ptr<BlurImageFilterObj> CreateForUnmarshalling();
    static std::shared_ptr<BlurImageFilterObj> Create(scalar sigmaX, scalar sigmaY,
        TileMode tileMode, const std::shared_ptr<ImageFilter>& input, 
        ImageBlurType blurType = ImageBlurType::GAUSS, const Rect& cropRect = noCropRect);
    virtual ~BlurImageFilterObj() = default;

#ifdef ROSEN_OHOS
    virtual bool Marshalling(Parcel& parcel) override;
    virtual bool Unmarshalling(Parcel& parcel, int32_t depth = 0) override;
#endif
    virtual std::shared_ptr<void> GenerateBaseObject() final override;

private:
    BlurImageFilterObj();
    BlurImageFilterObj(scalar sigmaX, scalar sigmaY, TileMode tileMode, const std::shared_ptr<ImageFilter>& input,
        ImageBlurType blurType = ImageBlurType::GAUSS, const Rect& cropRect = noCropRect);
    scalar sigmaX_;
    scalar sigmaY_;
    TileMode tileMode_;
    std::shared_ptr<ImageFilter> input_;
    ImageBlurType blurType_;
    Rect cropRect_;
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif  // BLUR_IMAGE_FILTER_OBJ_H