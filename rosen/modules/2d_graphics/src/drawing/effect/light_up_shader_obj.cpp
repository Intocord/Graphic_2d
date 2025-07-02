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

#include "effect/light_up_shader_obj.h"
#include "effect/shader_effect_lazy.h"
#include "utils/data.h"
#include "utils/log.h"
#include <cstdio>

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {
LightUpShaderObj::LightUpShaderObj()
    : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP)),
      shaderEffect_(nullptr),
      lightUpDeg_(0.0f)
{
}

std::shared_ptr<LightUpShaderObj> LightUpShaderObj::CreateForUnmarshalling()
{
    return std::shared_ptr<LightUpShaderObj>(new LightUpShaderObj());
}

LightUpShaderObj::LightUpShaderObj(float lightUpDeg, const std::shared_ptr<ShaderEffect>& shaderEffect)
    : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP)),
      shaderEffect_(shaderEffect),
      lightUpDeg_(lightUpDeg)
{
}

std::shared_ptr<void> LightUpShaderObj::GenerateBaseObject()
{
    if (!shaderEffect_) {
        return nullptr;
    }

    // If shaderEffect_ is Lazy type, need to Materialize first
    std::shared_ptr<ShaderEffect> actualShader = shaderEffect_;
    if (shaderEffect_->IsLazy()) {
        auto lazyShader = std::static_pointer_cast<ShaderEffectLazy>(shaderEffect_);
        actualShader = lazyShader->Materialize();
        if (!actualShader) {
            return nullptr;
        }
    }

    // Use correct LightUp constructor
    auto lightUpShader = std::make_shared<ShaderEffect>(
        ShaderEffect::ShaderEffectType::LIGHT_UP, 
        lightUpDeg_, 
        *actualShader);

    return std::static_pointer_cast<void>(lightUpShader);
}


#ifdef ROSEN_OHOS
bool LightUpShaderObj::Marshalling(Parcel& parcel)
{
    // Serialize type and subType
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize lightUpDeg
    parcel.WriteFloat(lightUpDeg_);

    // Return failure if shaderEffect is null
    if (!shaderEffect_) {
        return false;
    }

    // Serialize whether it's Lazy type
    parcel.WriteBool(shaderEffect_->IsLazy());

    if (shaderEffect_->IsLazy()) {
        // Lazy type: recursively call its Marshalling
        return shaderEffect_->Marshalling(parcel);
    } else {
        // Non-Lazy type: use Serialize to convert to Data then serialize
        auto data = shaderEffect_->Serialize();
        if (!data) {
            return false;
        }

        // Use registered callback for Data marshalling
        auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
        if (!callback) {
            LOGE("LightUpShaderObj::Marshalling, DataMarshallingCallback is not registered for shader");
            return false;
        }
        if (!callback(parcel, data)) {
            LOGE("LightUpShaderObj::Marshalling, DataMarshallingCallback failed for shader");
            return false;
        }
        return true;
    }
}

bool LightUpShaderObj::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Check maximum nesting depth to prevent stack overflow
    if (depth >= ObjectHelper::MAX_NESTING_DEPTH) {
        LOGE("LightUpShaderObj::Unmarshalling, depth %d exceeds maximum limit %d", 
             depth, ObjectHelper::MAX_NESTING_DEPTH);
        return false;
    }
    
    // Read type and subType (already read by ObjectHelper before calling)
    // Here directly read LightUpShaderObj specific data
    lightUpDeg_ = parcel.ReadFloat();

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
        shaderEffect_ = lazyShader;
    } else {
        // Non-Lazy object: use Skia deserialization
        std::shared_ptr<Data> data = nullptr;

        // Use registered callback for Data unmarshalling
        auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
        if (!callback) {
            LOGE("LightUpShaderObj::Unmarshalling, DataUnmarshallingCallback is not registered for shader");
            return false;
        }
        data = callback(parcel);
        if (!data) {
            LOGE("LightUpShaderObj::Unmarshalling, DataUnmarshallingCallback failed for shader");
            return false;
        }

        auto shader = std::make_shared<ShaderEffect>();
        if (!shader->Deserialize(data)) {
            return false;
        }
        shaderEffect_ = shader;
    }

    // Ensure shaderEffect is not null
    return shaderEffect_ != nullptr;
}

// Register LightUpShaderObj to ObjectHelper using macro
OBJECT_UNMARSHALLING_REGISTER(LightUpShaderObj,
    static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT),
    static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
