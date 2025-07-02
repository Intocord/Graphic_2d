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
    : ImageFilter(), imageFilterObj_(imageFilterObj)
{
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateBlur(scalar sigmaX, scalar sigmaY,
    TileMode tileMode, const std::shared_ptr<ImageFilter>& input)
{
    // Validate parameters
    if (sigmaX < 0.0f || sigmaY < 0.0f) {
        LOGE("ImageFilterLazy::CreateBlur, invalid sigma values: sigmaX=%f, sigmaY=%f", sigmaX, sigmaY);
        return nullptr;
    }
    
    auto blurImageFilterObj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input);
    if (!blurImageFilterObj) {
        LOGE("ImageFilterLazy::CreateBlur, failed to create BlurImageFilterObj");
        return nullptr;
    }
    return CreateFromImageFilterObj(blurImageFilterObj);
}

std::shared_ptr<ImageFilterLazy> ImageFilterLazy::CreateColorFilter(const std::shared_ptr<ColorFilter>& colorFilter,
    const std::shared_ptr<ImageFilter>& input)
{
    if (!colorFilter) {
        LOGE("ImageFilterLazy::CreateColorFilter, colorFilter is null");
        return nullptr;
    }
    
    auto colorFilterImageFilterObj = ColorFilterImageFilterObj::Create(colorFilter, input);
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

bool ImageFilterLazy::Unmarshalling(Parcel& parcel)
{
    // Read type and subType first
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();

    // Create corresponding ImageFilterObj
    auto func = ObjectHelper::Instance().GetFunc(type, subType);
    auto obj = func ? func(parcel, 0) : nullptr;
    if (!obj) {
        return false;
    }

    imageFilterObj_ = std::static_pointer_cast<ImageFilterObj>(obj);
    return imageFilterObj_ != nullptr;
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS