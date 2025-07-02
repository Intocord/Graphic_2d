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

#include "effect/offset_image_filter_obj.h"
#include "effect/image_filter_lazy.h"
#include "utils/data.h"
#include "utils/log.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

OffsetImageFilterObj::OffsetImageFilterObj()
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::OFFSET)),
      dx_(0.0f),
      dy_(0.0f),
      input_(nullptr),
      cropRect_(Rect())
{
}

std::shared_ptr<OffsetImageFilterObj> OffsetImageFilterObj::CreateForUnmarshalling()
{
    return std::shared_ptr<OffsetImageFilterObj>(new OffsetImageFilterObj());
}

std::shared_ptr<OffsetImageFilterObj> OffsetImageFilterObj::Create(scalar dx, scalar dy,
    const std::shared_ptr<ImageFilter>& input, const Rect& cropRect)
{
    return std::shared_ptr<OffsetImageFilterObj>(new OffsetImageFilterObj(dx, dy, input, cropRect));
}

OffsetImageFilterObj::OffsetImageFilterObj(scalar dx, scalar dy,
    const std::shared_ptr<ImageFilter>& input, const Rect& cropRect)
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::OFFSET)),
      dx_(dx),
      dy_(dy),
      input_(input),
      cropRect_(cropRect)
{
}

std::shared_ptr<void> OffsetImageFilterObj::GenerateBaseObject()
{
    // Handle lazy input if needed
    std::shared_ptr<ImageFilter> actualInput = input_;
    if (input_ && input_->IsLazy()) {
        auto lazyInput = std::static_pointer_cast<ImageFilterLazy>(input_);
        actualInput = lazyInput->Materialize();
    }

    auto offsetImageFilter = ImageFilter::CreateOffsetImageFilter(dx_, dy_, actualInput, cropRect_);
    return std::static_pointer_cast<void>(offsetImageFilter);
}

#ifdef ROSEN_OHOS
bool OffsetImageFilterObj::Marshalling(Parcel& parcel)
{
    // Serialize type and subType
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize offset parameters
    parcel.WriteFloat(dx_);
    parcel.WriteFloat(dy_);

    // Serialize cropRect
    parcel.WriteFloat(cropRect_.GetLeft());
    parcel.WriteFloat(cropRect_.GetTop());
    parcel.WriteFloat(cropRect_.GetRight());
    parcel.WriteFloat(cropRect_.GetBottom());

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

            auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
            if (!callback) {
                LOGE("OffsetImageFilterObj::Marshalling, DataMarshallingCallback is not registered for input filter");
                return false;
            }
            if (!callback(parcel, data)) {
                LOGE("OffsetImageFilterObj::Marshalling, DataMarshallingCallback failed for input filter");
                return false;
            }
            return true;
        }
    }
    return true;
}

bool OffsetImageFilterObj::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Check maximum nesting depth to prevent stack overflow
    if (depth >= ObjectHelper::MAX_NESTING_DEPTH) {
        LOGE("OffsetImageFilterObj::Unmarshalling, depth %d exceeds maximum limit %d", 
             depth, ObjectHelper::MAX_NESTING_DEPTH);
        return false;
    }
    
    // Deserialize offset parameters
    dx_ = parcel.ReadFloat();
    dy_ = parcel.ReadFloat();

    // Deserialize cropRect
    float left = parcel.ReadFloat();
    float top = parcel.ReadFloat();
    float right = parcel.ReadFloat();
    float bottom = parcel.ReadFloat();
    cropRect_ = Rect(left, top, right, bottom);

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
            auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
            if (!callback) {
                LOGE("OffsetImageFilterObj::Unmarshalling, DataUnmarshallingCallback is not registered for input filter");
                return false;
            }
            auto data = callback(parcel);
            if (!data) {
                LOGE("OffsetImageFilterObj::Unmarshalling, DataUnmarshallingCallback failed for input filter");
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

// Register OffsetImageFilterObj to ObjectHelper using macro
OBJECT_UNMARSHALLING_REGISTER(OffsetImageFilterObj,
    static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER),
    static_cast<int32_t>(ImageFilter::FilterType::OFFSET));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS