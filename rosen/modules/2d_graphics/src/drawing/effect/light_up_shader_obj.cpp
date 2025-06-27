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

#ifdef ROSEN_OHOS
#include "utils/extend_object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {
LightUpShaderObj::LightUpShaderObj(float lightUpDeg, std::shared_ptr<ShaderEffect>& shaderEffect)
    : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP))
{
    lightUpDeg_ = lightUpDeg;
    shaderEffect_ = shaderEffect;
}

std::shared_ptr<void> LightUpShaderObj::GenerateBaseObject()
{
    if (!shaderEffect_) {
        return nullptr;
    }
    
    // 如果shaderEffect_是Lazy类型，需要先Materialize
    std::shared_ptr<ShaderEffect> actualShader = shaderEffect_;
    if (shaderEffect_->IsLazy()) {
        auto lazyShader = std::static_pointer_cast<ShaderEffectLazy>(shaderEffect_);
        actualShader = lazyShader->Materialize();
        if (!actualShader) {
            return nullptr;
        }
    }
    
    // 使用正确的LightUp构造函数
    auto lightUpShader = std::make_shared<ShaderEffect>(
        ShaderEffect::ShaderEffectType::LIGHT_UP, 
        lightUpDeg_, 
        *actualShader);
    
    return std::static_pointer_cast<void>(lightUpShader);
}

#ifdef ROSEN_OHOS
bool LightUpShaderObj::Marshalling(Parcel& parcel)
{
    // 序列化type_/subType_
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);
    
    // 序列化lightUpDeg_
    parcel.WriteFloat(lightUpDeg_);
    
    // shaderEffect_为空则返回失败
    if (!shaderEffect_) {
        return false;
    }
    
    // 序列化是否为Lazy
    parcel.WriteBool(shaderEffect_->IsLazy());
    
    if (shaderEffect_->IsLazy()) {
        // Lazy类型：递归调用其Marshalling
        return shaderEffect_->Marshalling(parcel);
    } else {
        // 非Lazy类型：使用Serialize转为Data再序列化
        auto data = shaderEffect_->Serialize();
        if (!data) {
            return false;
        }
        return data->Marshalling(parcel);
    }
}

bool LightUpShaderObj::Unmarshalling(Parcel& parcel)
{
    lightUpDeg_ = parcel.ReadFloat();
    
    // 反序列化是否为Lazy
    bool isLazy = parcel.ReadBool();
    
    if (isLazy) {
        // 嵌套Lazy对象：递归使用注册机制
        int32_t nestedType = parcel.ReadInt32();
        int32_t nestedSubType = parcel.ReadInt32();
        auto extendObj = ExtendObjectHelper::Instance().CreateExtendObject(parcel, nestedType, nestedSubType);
        if (!extendObj) {
            return false;
        }
        
        // 创建ShaderEffectLazy来包装ExtendObject
        auto lazyShader = std::make_shared<ShaderEffectLazy>();
        lazyShader->SetShaderEffectObj(std::static_pointer_cast<ShaderEffectObj>(extendObj));
        shaderEffect_ = lazyShader;
    } else {
        // 非Lazy对象：使用Skia反序列化
        auto data = Data::CreateFromParcel(parcel);
        if (!data) {
            return false;
        }
        
        auto shader = std::make_shared<ShaderEffect>();
        if (!shader->Deserialize(data)) {
            return false;
        }
        shaderEffect_ = shader;
    }
    
    // 确保shaderEffect_不为空
    return shaderEffect_ != nullptr;
}

// 注册LightUpShaderObj到ExtendObjectHelper
EXTEND_OBJECT_UNMARSHALLING_REGISTER(LightUpShaderObj, 
    static_cast<int32_t>(ExtendObject::ObjectType::SHADER_EFFECT),
    static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
