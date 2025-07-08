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

#include "effect/image_filter_lazy.h"
#include "effect/blur_image_filter_obj.h"
#include "effect/color_filter_image_filter_obj.h"
#include "effect/offset_image_filter_obj.h"
#include "effect/shader_image_filter_obj.h"
#include "utils/data.h"
#include "utils/log.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

ImageFilterLazy::ImageFilterLazy(std::shared_ptr<ImageFilterObj> imageFilterObj) noexcept
    : ImageFilter(FilterType::LAZY_IMAGE_FILTER), imageFilterObj_(imageFilterObj)
{
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateBlur(scalar sigmaX, scalar sigmaY,
    TileMode tileMode, const std::shared_ptr<ImageFilter>& input, ImageBlurType blurType, const Rect& cropRect)
{
    auto blurImageFilterObj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input, blurType, cropRect);
    if (!blurImageFilterObj) {
        LOGE("ImageFilterLazy::CreateBlur, failed to create BlurImageFilterObj");
        return nullptr;
    }
    return CreateFromImageFilterObj(blurImageFilterObj);
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateColorFilter(const std::shared_ptr<ColorFilter>& colorFilter,
    const std::shared_ptr<ImageFilter>& input, const Rect& cropRect)
{
    if (!colorFilter) {
        LOGE("ImageFilterLazy::CreateColorFilter, colorFilter is null");
        return nullptr;
    }

    auto colorFilterImageFilterObj = ColorFilterImageFilterObj::Create(colorFilter, input, cropRect);
    if (!colorFilterImageFilterObj) {
        LOGE("ImageFilterLazy::CreateColorFilter, failed to create ColorFilterImageFilterObj");
        return nullptr;
    }
    return CreateFromImageFilterObj(colorFilterImageFilterObj);
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateOffset(scalar dx, scalar dy,
    const std::shared_ptr<ImageFilter>& input, const Rect& cropRect)
{
    auto offsetImageFilterObj = OffsetImageFilterObj::Create(dx, dy, input, cropRect);
    if (!offsetImageFilterObj) {
        LOGE("ImageFilterLazy::CreateOffset, failed to create OffsetImageFilterObj");
        return nullptr;
    }
    return CreateFromImageFilterObj(offsetImageFilterObj);
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateShader(const std::shared_ptr<ShaderEffect>& shader,
    const Rect& cropRect)
{
    if (!shader) {
        LOGE("ImageFilterLazy::CreateShader, shader is null");
        return nullptr;
    }

    auto shaderImageFilterObj = ShaderImageFilterObj::Create(shader, cropRect);
    if (!shaderImageFilterObj) {
        LOGE("ImageFilterLazy::CreateShader, failed to create ShaderImageFilterObj");
        return nullptr;
    }
    return CreateFromImageFilterObj(shaderImageFilterObj);
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateFromImageFilterObj(std::shared_ptr<ImageFilterObj> object)
{
    if (!object) {
        LOGE("ImageFilterLazy::CreateFromImageFilterObj, object is null");
        return nullptr;
    }
    return std::shared_ptr<ImageFilterLazy>(new ImageFilterLazy(object));
}

std::shared_ptr<ImageFilter> ImageFilterLazy::Materialize()
{
    if (imageFilterCache_) {
        return imageFilterCache_;
    }

    if (!imageFilterObj_) {
        return nullptr;
    }

    auto baseObject = imageFilterObj_->GenerateBaseObject();
    if (!baseObject) {
        return nullptr;
    }

    imageFilterCache_ = std::static_pointer_cast<ImageFilter>(baseObject);
    return imageFilterCache_;
}

std::shared_ptr<Data> ImageFilterLazy::Serialize() const
{
    LOGE("ImageFilterLazy::Serialize should not be called! Use Marshalling() instead.");
    return nullptr;
}

bool ImageFilterLazy::Deserialize(std::shared_ptr<Data> data)
{
    LOGE("ImageFilterLazy::Deserialize should not be called! Use Unmarshalling() instead.");
    return false;
}

#ifdef ROSEN_OHOS
bool ImageFilterLazy::Marshalling(Parcel& parcel)
{
    if (!imageFilterObj_) {
        return false;
    }
    return imageFilterObj_->Marshalling(parcel);
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Read type and subType with safety checks
    int32_t type;
    if (!parcel.ReadInt32(type)) {
        LOGE("ImageFilterLazy::Unmarshalling, failed to read type");
        return nullptr;
    }
    int32_t subType;
    if (!parcel.ReadInt32(subType)) {
        LOGE("ImageFilterLazy::Unmarshalling, failed to read subType");
        return nullptr;
    }

    // Create corresponding ImageFilterObj (depth check is done inside func)
    auto func = ObjectHelper::Instance().GetFunc(type, subType);
    auto obj = func ? func(parcel, depth + 1) : nullptr;
    if (!obj) {
        LOGE("ImageFilterLazy::Unmarshalling, failed to create ImageFilterObj for type=%{public}d, subType=%{public}d",
             type, subType);
        return nullptr;
    }

    // Create ImageFilterLazy to wrap ExtendObject
    auto imageFilterObj = std::static_pointer_cast<ImageFilterObj>(obj);
    auto lazyFilter = CreateFromImageFilterObj(imageFilterObj);
    if (!lazyFilter) {
        LOGE("ImageFilterLazy::Unmarshalling, failed to create ImageFilterLazy");
        return nullptr;
    }

    return lazyFilter;
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS