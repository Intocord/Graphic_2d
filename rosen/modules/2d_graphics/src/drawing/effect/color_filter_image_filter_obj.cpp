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

#include "effect/color_filter_image_filter_obj.h"
#include "effect/image_filter_lazy.h"
#include "utils/data.h"
#include "utils/log.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

ColorFilterImageFilterObj::ColorFilterImageFilterObj()
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER)),
      colorFilter_(nullptr),
      input_(nullptr)
{
}

std::shared_ptr<ColorFilterImageFilterObj> ColorFilterImageFilterObj::CreateForUnmarshalling()
{
    return std::shared_ptr<ColorFilterImageFilterObj>(new ColorFilterImageFilterObj());
}

std::shared_ptr<ColorFilterImageFilterObj> ColorFilterImageFilterObj::Create(
    const std::shared_ptr<ColorFilter>& colorFilter, const std::shared_ptr<ImageFilter>& input)
{
    return std::shared_ptr<ColorFilterImageFilterObj>(new ColorFilterImageFilterObj(colorFilter, input));
}

ColorFilterImageFilterObj::ColorFilterImageFilterObj(const std::shared_ptr<ColorFilter>& colorFilter,
    const std::shared_ptr<ImageFilter>& input)
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER)),
      colorFilter_(colorFilter),
      input_(input)
{
}

std::shared_ptr<void> ColorFilterImageFilterObj::GenerateBaseObject()
{
    if (!colorFilter_) {
        return nullptr;
    }

    // Handle lazy input if needed
    std::shared_ptr<ImageFilter> actualInput = input_;
    if (input_ && input_->IsLazy()) {
        auto lazyInput = std::static_pointer_cast<ImageFilterLazy>(input_);
        actualInput = lazyInput->Materialize();
    }

    auto colorFilterImageFilter = ImageFilter::CreateColorFilterImageFilter(*colorFilter_, actualInput);
    return std::static_pointer_cast<void>(colorFilterImageFilter);
}

#ifdef ROSEN_OHOS
bool ColorFilterImageFilterObj::Marshalling(Parcel& parcel)
{
    // Serialize type and subType
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize ColorFilter
    if (!colorFilter_) {
        return false;
    }
    auto colorFilterData = colorFilter_->Serialize();
    if (!colorFilterData) {
        return false;
    }
    
    auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
    if (!callback) {
        LOGE("ColorFilterImageFilterObj::Marshalling, DataMarshallingCallback is not registered for color filter");
        return false;
    }
    if (!callback(parcel, colorFilterData)) {
        LOGE("ColorFilterImageFilterObj::Marshalling, DataMarshallingCallback failed for color filter");
        return false;
    }

    // Serialize input ImageFilter
    parcel.WriteBool(input_ != nullptr);
    if (input_) {
        parcel.WriteBool(input_->IsLazy());
        if (input_->IsLazy()) {
            return input_->Marshalling(parcel);
        } else {
            auto data = input_->Serialize();
            if (!data) {
                return false;
            }
            if (!callback(parcel, data)) {
                LOGE("ColorFilterImageFilterObj::Marshalling, DataMarshallingCallback failed for input filter");
                return false;
            }
            return true;
        }
    }
    return true;
}

bool ColorFilterImageFilterObj::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Check maximum nesting depth to prevent stack overflow
    if (depth >= ObjectHelper::MAX_NESTING_DEPTH) {
        LOGE("ColorFilterImageFilterObj::Unmarshalling, depth %d exceeds maximum limit %d", 
             depth, ObjectHelper::MAX_NESTING_DEPTH);
        return false;
    }
    
    // Deserialize ColorFilter
    auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
    if (!callback) {
        LOGE("ColorFilterImageFilterObj::Unmarshalling, DataUnmarshallingCallback is not registered for color filter");
        return false;
    }
    auto colorFilterData = callback(parcel);
    if (!colorFilterData) {
        LOGE("ColorFilterImageFilterObj::Unmarshalling, DataUnmarshallingCallback failed for color filter");
        return false;
    }
    
    // Create ColorFilter using FilterType::NO_TYPE and deserialize
    colorFilter_ = std::shared_ptr<ColorFilter>(new ColorFilter(ColorFilter::FilterType::NO_TYPE));
    if (!colorFilter_->Deserialize(colorFilterData)) {
        return false;
    }

    // Deserialize input ImageFilter
    bool hasInput = parcel.ReadBool();
    if (hasInput) {
        bool isLazy = parcel.ReadBool();
        
        if (isLazy) {
            int32_t nestedType = parcel.ReadInt32();
            int32_t nestedSubType = parcel.ReadInt32();
            auto func = ObjectHelper::Instance().GetFunc(nestedType, nestedSubType);
            auto extendObj = func ? func(parcel, depth + 1) : nullptr;
            if (!extendObj) {
                return false;
            }

            auto imageFilterObj = std::static_pointer_cast<ImageFilterObj>(extendObj);
            auto lazyImageFilter = ImageFilterLazy::CreateFromImageFilterObj(imageFilterObj);
            if (!lazyImageFilter) {
                return false;
            }
            input_ = lazyImageFilter;
        } else {
            auto data = callback(parcel);
            if (!data) {
                LOGE("ColorFilterImageFilterObj::Unmarshalling, DataUnmarshallingCallback failed for input filter");
                return false;
            }

            // Create ImageFilter using FilterType::NO_TYPE to enable deserialization
            auto imageFilter = std::shared_ptr<ImageFilter>(new ImageFilter(ImageFilter::FilterType::NO_TYPE));
            if (!imageFilter->Deserialize(data)) {
                return false;
            }
            input_ = imageFilter;
        }
    }

    return colorFilter_ != nullptr;
}

// Register ColorFilterImageFilterObj to ObjectHelper using macro
OBJECT_UNMARSHALLING_REGISTER(ColorFilterImageFilterObj,
    static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER),
    static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS