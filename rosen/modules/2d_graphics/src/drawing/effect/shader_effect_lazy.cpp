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
#include "effect/blend_shader_obj.h"
#include "utils/log.h"
#include "utils/data.h"

#ifdef ROSEN_OHOS
#include <parcel.h>
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

std::shared_ptr<ShaderEffectLazy> ShaderEffectLazy::CreateBlendShader(const std::shared_ptr<ShaderEffect>& dst,
                                                                      const std::shared_ptr<ShaderEffect>& src,
                                                                      BlendMode mode)
{
    if (!dst || !src) {
        LOGE("ShaderEffectLazy::CreateBlendShader, dst or src shader is null");
        return nullptr;
    }
    
    auto blendShaderObj = std::make_shared<BlendShaderObj>(dst, src, mode);
    return std::shared_ptr<ShaderEffectLazy>(new ShaderEffectLazy(blendShaderObj));
}

std::shared_ptr<ShaderEffectLazy> ShaderEffectLazy::CreateLightUp(const float& lightUpDeg,
                                                                    const std::shared_ptr<ShaderEffect>& shaderEffect)
{
    if (!shaderEffect) {
        return nullptr;
    }
    
    auto shaderEffectObj_ = std::make_shared<LightUpShaderObj>(lightUpDeg, shaderEffect);
    return std::shared_ptr<ShaderEffectLazy>(new ShaderEffectLazy(shaderEffectObj_));
}

std::shared_ptr<ShaderEffectLazy> ShaderEffectLazy::CreateFromShaderEffectObj(
    std::shared_ptr<ShaderEffectObj> object)
{
    if (!object) {
        return nullptr;
    }
    return std::shared_ptr<ShaderEffectLazy>(new ShaderEffectLazy(object));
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
        if (baseObj) {
            shaderEffectCache_ = std::static_pointer_cast<ShaderEffect>(baseObj);
        }
    }
    return shaderEffectCache_;
}

std::shared_ptr<Data> ShaderEffectLazy::Serialize() const
{
    LOGE("ShaderEffectLazy::Serialize, should use Marshalling() instead. Check IsLazy() first.");
    LOGD("ShaderEffectObj type: %d, subType: %d",
         shaderEffectObj_ ? shaderEffectObj_->GetType() : -1,
         shaderEffectObj_ ? shaderEffectObj_->GetSubType() : -1);
    return nullptr;
}

bool ShaderEffectLazy::Deserialize(std::shared_ptr<Data> data)
{
    LOGE("ShaderEffectLazy::Deserialize, should use Unmarshalling() instead. Check IsLazy() first.");
    LOGD("Attempted to deserialize %zu bytes into Lazy object", data ? data->GetSize() : 0);
    return false;
}

#ifdef ROSEN_OHOS
bool ShaderEffectLazy::Marshalling(Parcel& parcel)
{
    if (!shaderEffectObj_) {
        return false;
    }
    
    // Write type information
    if (!parcel.WriteInt32(static_cast<int32_t>(type_))) {
        return false;
    }
    
    // Use ShaderEffectObj's custom Marshalling
    return shaderEffectObj_->Marshalling(parcel);
}

bool ShaderEffectLazy::Unmarshalling(Parcel& parcel)
{
    // Read type information
    int32_t typeValue;
    if (!parcel.ReadInt32(typeValue)) {
        return false;
    }
    type_ = static_cast<ShaderEffectType>(typeValue);
    
    // Need to create corresponding ShaderEffectObj based on type
    // Temporarily return false, needs further improvement
    return false;
}
#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
