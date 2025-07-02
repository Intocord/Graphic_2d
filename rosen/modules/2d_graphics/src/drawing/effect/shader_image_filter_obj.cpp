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

#include "effect/shader_image_filter_obj.h"
#include "effect/image_filter_lazy.h"
#include "effect/shader_effect_lazy.h"
#include "utils/data.h"
#include "utils/log.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {
ShaderImageFilterObj::ShaderImageFilterObj()
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::SHADER)),
      shader_(nullptr),
      cropRect_(Rect())
{
}

std::shared_ptr<ShaderImageFilterObj> ShaderImageFilterObj::CreateForUnmarshalling()
{
    return std::shared_ptr<ShaderImageFilterObj>(new ShaderImageFilterObj());
}

std::shared_ptr<ShaderImageFilterObj> ShaderImageFilterObj::Create(const std::shared_ptr<ShaderEffect>& shader, const Rect& cropRect)
{
    return std::shared_ptr<ShaderImageFilterObj>(new ShaderImageFilterObj(shader, cropRect));
}

ShaderImageFilterObj::ShaderImageFilterObj(const std::shared_ptr<ShaderEffect>& shader, const Rect& cropRect)
    : ImageFilterObj(static_cast<int32_t>(ImageFilter::FilterType::SHADER)),
      shader_(shader),
      cropRect_(cropRect)
{
}

std::shared_ptr<void> ShaderImageFilterObj::GenerateBaseObject()
{
    if (!shader_) {
        return nullptr;
    }

    // If shader is Lazy type, need to Materialize first
    std::shared_ptr<ShaderEffect> actualShader = shader_;
    if (shader_->IsLazy()) {
        auto lazyShader = std::static_pointer_cast<ShaderEffectLazy>(shader_);
        actualShader = lazyShader->Materialize();
        if (!actualShader) {
            return nullptr;
        }
    }

    // Use correct CreateShaderImageFilter
    auto shaderImageFilter = ImageFilter::CreateShaderImageFilter(actualShader, cropRect_);

    return std::static_pointer_cast<void>(shaderImageFilter);
}

#ifdef ROSEN_OHOS
bool ShaderImageFilterObj::Marshalling(Parcel& parcel)
{
    // Serialize type and subType
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize cropRect
    parcel.WriteFloat(cropRect_.GetLeft());
    parcel.WriteFloat(cropRect_.GetTop());
    parcel.WriteFloat(cropRect_.GetRight());
    parcel.WriteFloat(cropRect_.GetBottom());

    // Return failure if shader is null
    if (!shader_) {
        return false;
    }

    // Serialize whether it's Lazy type
    parcel.WriteBool(shader_->IsLazy());

    if (shader_->IsLazy()) {
        // Lazy type: recursively call its Marshalling
        return shader_->Marshalling(parcel);
    } else {
        // Non-Lazy type: use Serialize to convert to Data then serialize
        auto data = shader_->Serialize();
        if (!data) {
            return false;
        }

        // Use registered callback for Data marshalling
        auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
        if (!callback) {
            LOGE("ShaderImageFilterObj::Marshalling, DataMarshallingCallback is not registered for shader");
            return false;
        }
        if (!callback(parcel, data)) {
            LOGE("ShaderImageFilterObj::Marshalling, DataMarshallingCallback failed for shader");
            return false;
        }
        return true;
    }
}

bool ShaderImageFilterObj::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Check maximum nesting depth to prevent stack overflow
    if (depth >= ObjectHelper::MAX_NESTING_DEPTH) {
        LOGE("ShaderImageFilterObj::Unmarshalling, depth %d exceeds maximum limit %d", 
             depth, ObjectHelper::MAX_NESTING_DEPTH);
        return false;
    }
    
    // Read type and subType (already read by ObjectHelper before calling)
    // Here directly read ShaderImageFilterObj specific data

    // Deserialize cropRect
    float left = parcel.ReadFloat();
    float top = parcel.ReadFloat();
    float right = parcel.ReadFloat();
    float bottom = parcel.ReadFloat();
    cropRect_ = Rect(left, top, right, bottom);

    // Deserialize whether it's Lazy type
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

        // Create ShaderEffectLazy to wrap ExtendObject
        auto shaderEffectObj = std::static_pointer_cast<ShaderEffectObj>(extendObj);
        auto lazyShader = ShaderEffectLazy::CreateFromShaderEffectObj(shaderEffectObj);
        if (!lazyShader) {
            return false;
        }
        shader_ = lazyShader;
    } else {
        // Non-Lazy object: use Skia deserialization
        std::shared_ptr<Data> data = nullptr;

        // Use registered callback for Data unmarshalling
        auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
        if (!callback) {
            LOGE("ShaderImageFilterObj::Unmarshalling, DataUnmarshallingCallback is not registered for shader");
            return false;
        }
        data = callback(parcel);
        if (!data) {
            LOGE("ShaderImageFilterObj::Unmarshalling, DataUnmarshallingCallback failed for shader");
            return false;
        }

        auto shader = std::make_shared<ShaderEffect>();
        if (!shader->Deserialize(data)) {
            return false;
        }
        shader_ = shader;
    }

    // Ensure shader is not null
    return shader_ != nullptr;
}

// Register ShaderImageFilterObj to ObjectHelper using macro
OBJECT_UNMARSHALLING_REGISTER(ShaderImageFilterObj,
    static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER),
    static_cast<int32_t>(ImageFilter::FilterType::SHADER));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS