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

#include "effect/blur_image_filter_obj.h"
#include "effect/image_filter_lazy.h"
#include "utils/data.h"
#include "utils/log.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

BlurImageFilterObj::BlurImageFilterObj()
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::BLUR)),
      sigmaX_(0.0f),
      sigmaY_(0.0f),
      tileMode_(TileMode::DECAL),
      input_(nullptr)
{
}

std::shared_ptr<BlurImageFilterObj> BlurImageFilterObj::CreateForUnmarshalling()
{
    return std::shared_ptr<BlurImageFilterObj>(new BlurImageFilterObj());
}

std::shared_ptr<BlurImageFilterObj> BlurImageFilterObj::Create(scalar sigmaX, scalar sigmaY,
    TileMode tileMode, const std::shared_ptr<ImageFilter>& input)
{
    return std::shared_ptr<BlurImageFilterObj>(new BlurImageFilterObj(sigmaX, sigmaY, tileMode, input));
}

BlurImageFilterObj::BlurImageFilterObj(scalar sigmaX, scalar sigmaY,
    TileMode tileMode, const std::shared_ptr<ImageFilter>& input)
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::BLUR)),
      sigmaX_(sigmaX),
      sigmaY_(sigmaY),
      tileMode_(tileMode),
      input_(input)
{
}

std::shared_ptr<void> BlurImageFilterObj::GenerateBaseObject()
{
    // Handle lazy input if needed
    std::shared_ptr<ImageFilter> actualInput = input_;
    if (input_ && input_->IsLazy()) {
        auto lazyInput = std::static_pointer_cast<ImageFilterLazy>(input_);
        actualInput = lazyInput->Materialize();
    }

    auto blurImageFilter = ImageFilter::CreateBlurImageFilter(sigmaX_, sigmaY_, tileMode_, actualInput);
    return std::static_pointer_cast<void>(blurImageFilter);
}

#ifdef ROSEN_OHOS
bool BlurImageFilterObj::Marshalling(Parcel& parcel)
{
    // Serialize type and subType
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize blur parameters
    parcel.WriteFloat(sigmaX_);
    parcel.WriteFloat(sigmaY_);
    parcel.WriteInt32(static_cast<int32_t>(tileMode_));

    // Serialize input ImageFilter
    parcel.WriteBool(input_ != nullptr);
    if (input_) {
        parcel.WriteBool(input_->IsLazy());
        if (input_->IsLazy()) {
            // Lazy type: recursively call its Marshalling
            return input_->Marshalling(parcel);
        } else {
            // Non-Lazy type: use Serialize to convert to Data then serialize
            auto data = input_->Serialize();
            if (!data) {
                return false;
            }

            // Use registered callback for Data marshalling
            auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
            if (!callback) {
                LOGE("BlurImageFilterObj::Marshalling, DataMarshallingCallback is not registered for input filter");
                return false;
            }
            if (!callback(parcel, data)) {
                LOGE("BlurImageFilterObj::Marshalling, DataMarshallingCallback failed for input filter");
                return false;
            }
            return true;
        }
    }
    return true;
}

bool BlurImageFilterObj::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Check maximum nesting depth to prevent stack overflow
    if (depth >= ObjectHelper::MAX_NESTING_DEPTH) {
        LOGE("BlurImageFilterObj::Unmarshalling, depth %d exceeds maximum limit %d", 
             depth, ObjectHelper::MAX_NESTING_DEPTH);
        return false;
    }
    
    // Deserialize blur parameters
    sigmaX_ = parcel.ReadFloat();
    sigmaY_ = parcel.ReadFloat();
    tileMode_ = static_cast<TileMode>(parcel.ReadInt32());

    // Deserialize input ImageFilter
    bool hasInput = parcel.ReadBool();
    if (hasInput) {
        bool isLazy = parcel.ReadBool();
        
        if (isLazy) {
            // Nested Lazy object: recursively use registration mechanism
            int32_t nestedType = parcel.ReadInt32();
            int32_t nestedSubType = parcel.ReadInt32();
            auto func = ObjectHelper::Instance().GetFunc(nestedType, nestedSubType);
            auto extendObj = func ? func(parcel, depth + 1) : nullptr;
            if (!extendObj) {
                return false;
            }

            // Create ImageFilterLazy to wrap ImageFilterObj
            auto imageFilterObj = std::static_pointer_cast<ImageFilterObj>(extendObj);
            auto lazyImageFilter = ImageFilterLazy::CreateFromImageFilterObj(imageFilterObj);
            if (!lazyImageFilter) {
                return false;
            }
            input_ = lazyImageFilter;
        } else {
            // Non-Lazy object: use Skia deserialization
            std::shared_ptr<Data> data = nullptr;

            // Use registered callback for Data unmarshalling
            auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
            if (!callback) {
                LOGE("BlurImageFilterObj::Unmarshalling, DataUnmarshallingCallback is not registered for input filter");
                return false;
            }
            data = callback(parcel);
            if (!data) {
                LOGE("BlurImageFilterObj::Unmarshalling, DataUnmarshallingCallback failed for input filter");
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

    return true;
}

// Register BlurImageFilterObj to ObjectHelper using macro
OBJECT_UNMARSHALLING_REGISTER(BlurImageFilterObj,
    static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER),
    static_cast<int32_t>(ImageFilter::FilterType::BLUR));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS