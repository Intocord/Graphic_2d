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

#include "effect/shader_effect_lazy.h"
#include "effect/light_up_shader_obj.h"

#ifdef ROSEN_OHOS
#include <parcel.h>
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {
std::shared_ptr<ShaderEffect> ShaderEffectLazy::CreateLightUpLazy(const float& lightUpDeg, std::shared_ptr<ShaderEffect>& shaderEffect)
{
    auto shaderEffectObj_ = std::make_shared<LightUpShaderObj>(lightUpDeg, shaderEffect);
    // auto shaderEffectLazy = std::make_shared<ShaderEffectLazy>(shaderEffectObj_);
    return std::shared_ptr<ShaderEffectLazy>(new ShaderEffectLazy(shaderEffectObj_));
    // return shaderEffectLazy;
}

ShaderEffectLazy::ShaderEffectLazy(std::shared_ptr<ShaderEffectObj> shaderEffectObj) noexcept
{
    shaderEffectObj_ = shaderEffectObj;
    type_ = static_cast<ShaderEffectType>(shaderEffectObj->GetSubType());
}

std::shared_ptr<ShaderEffect> ShaderEffectLazy::Materialize()
{
    if (!shaderEffectCache_ && shaderEffectObj_) {
        auto baseObj = shaderEffectObj_->GenerateBaseObject();
        shaderEffectCache_ = std::static_pointer_cast<ShaderEffect>(baseObj);
    }
    return shaderEffectCache_;
}

#ifdef ROSEN_OHOS
bool ShaderEffectLazy::Marshalling(Parcel& parcel)
{
    if (!shaderEffectObj_) {
        return false;
    }
    
    // 写入类型信息
    if (!parcel.WriteInt32(static_cast<int32_t>(type_))) {
        return false;
    }
    
    // 使用ShaderEffectObj的自定义Marshalling
    return shaderEffectObj_->Marshalling(parcel);
}

bool ShaderEffectLazy::Unmarshalling(Parcel& parcel)
{
    // 读取类型信息
    int32_t typeValue;
    if (!parcel.ReadInt32(typeValue)) {
        return false;
    }
    type_ = static_cast<ShaderEffectType>(typeValue);
    
    // 这里需要根据类型创建对应的ShaderEffectObj
    // 暂时返回false，需要进一步完善
    return false;
}
#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
