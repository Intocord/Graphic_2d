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

#include "effect/blend_shader_obj.h"
#include "effect/shader_effect_lazy.h"
#include "utils/log.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

BlendShaderObj::BlendShaderObj()
    : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND)),
      dstShader_(nullptr),
      srcShader_(nullptr),
      blendMode_(BlendMode::SRC_OVER)
{
}

std::shared_ptr<BlendShaderObj> BlendShaderObj::CreateForUnmarshalling()
{
    return std::shared_ptr<BlendShaderObj>(new BlendShaderObj());
}

std::shared_ptr<BlendShaderObj> BlendShaderObj::Create(const std::shared_ptr<ShaderEffect>& dst,
                                                       const std::shared_ptr<ShaderEffect>& src,
                                                       BlendMode mode)
{
    if (!dst || !src) {
        LOGE("BlendShaderObj::Create, dst or src shader is null");
        return nullptr;
    }
    return std::shared_ptr<BlendShaderObj>(new BlendShaderObj(dst, src, mode));
}

BlendShaderObj::BlendShaderObj(const std::shared_ptr<ShaderEffect>& dst,
                               const std::shared_ptr<ShaderEffect>& src,
                               BlendMode mode)
    : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND)),
      dstShader_(dst),
      srcShader_(src),
      blendMode_(mode)
{
}

std::shared_ptr<void> BlendShaderObj::GenerateBaseObject()
{
    if (!dstShader_ || !srcShader_) {
        return nullptr;
    }

    // If shaders are Lazy type, need to Materialize first
    std::shared_ptr<ShaderEffect> actualDst = dstShader_;
    std::shared_ptr<ShaderEffect> actualSrc = srcShader_;

    if (dstShader_->IsLazy()) {
        auto lazyDst = std::static_pointer_cast<ShaderEffectLazy>(dstShader_);
        actualDst = lazyDst->Materialize();
        if (!actualDst) {
            return nullptr;
        }
    }

    if (srcShader_->IsLazy()) {
        auto lazySrc = std::static_pointer_cast<ShaderEffectLazy>(srcShader_);
        actualSrc = lazySrc->Materialize();
        if (!actualSrc) {
            return nullptr;
        }
    }

    // Use correct BlendShader constructor
    auto blendShader = ShaderEffect::CreateBlendShader(*actualDst, *actualSrc, blendMode_);

    return std::static_pointer_cast<void>(blendShader);
}

#ifdef ROSEN_OHOS
bool BlendShaderObj::Marshalling(Parcel& parcel)
{
    // Return failure if either shader is null
    if (!dstShader_ || !srcShader_) {
        return false;
    }

    // Serialize type and subType
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize BlendMode
    parcel.WriteInt32(static_cast<int32_t>(blendMode_));

    // Serialize dst shader - check if it's Lazy
    parcel.WriteBool(dstShader_->IsLazy());
    if (dstShader_->IsLazy()) {
        // Lazy type: recursively call its Marshalling
        if (!dstShader_->Marshalling(parcel)) {
            return false;
        }
    } else {
        // Non-Lazy type: use Serialize to convert to Data then serialize
        auto dstData = dstShader_->Serialize();
        if (!dstData) {
            LOGE("BlendShaderObj::Marshalling, dst shader Serialize failed");
            return false;
        }
        
        // Use registered callback for Data marshalling
        auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
        if (!callback) {
            LOGE("BlendShaderObj::Marshalling, DataMarshallingCallback is not registered for dst shader");
            return false;
        }
        if (!callback(parcel, dstData)) {
            LOGE("BlendShaderObj::Marshalling, DataMarshallingCallback failed for dst shader");
            return false;
        }
    }

    // Serialize src shader - check if it's Lazy
    parcel.WriteBool(srcShader_->IsLazy());
    if (srcShader_->IsLazy()) {
        // Lazy type: recursively call its Marshalling
        return srcShader_->Marshalling(parcel);
    } else {
        // Non-Lazy type: use Serialize to convert to Data then serialize
        auto srcData = srcShader_->Serialize();
        if (!srcData) {
            return false;
        }
        
        // Use registered callback for Data marshalling
        auto callback = ObjectHelper::Instance().GetDataMarshallingCallback();
        if (!callback) {
            LOGE("BlendShaderObj::Marshalling, DataMarshallingCallback is not registered for src shader");
            return false;
        }
        if (!callback(parcel, srcData)) {
            LOGE("BlendShaderObj::Marshalling, DataMarshallingCallback failed for src shader");
            return false;
        }
        return true;
    }
}

bool BlendShaderObj::Unmarshalling(Parcel& parcel, int32_t depth)
{
    // Check maximum nesting depth to prevent stack overflow
    if (depth >= ObjectHelper::MAX_NESTING_DEPTH) {
        LOGE("BlendShaderObj::Unmarshalling, depth %d exceeds maximum limit %d", 
             depth, ObjectHelper::MAX_NESTING_DEPTH);
        return false;
    }
    
    // Read BlendMode
    blendMode_ = static_cast<BlendMode>(parcel.ReadInt32());

    // Deserialize dst shader
    bool isDstLazy = parcel.ReadBool();
    if (isDstLazy) {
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
        dstShader_ = lazyShader;
    } else {
        // Non-Lazy object: use Skia deserialization
        std::shared_ptr<Data> data = nullptr;

        // Use registered callback for Data unmarshalling
        auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
        if (!callback) {
            LOGE("BlendShaderObj::Unmarshalling, DataUnmarshallingCallback is not registered for dst shader");
            return false;
        }
        data = callback(parcel);
        if (!data) {
            LOGE("BlendShaderObj::Unmarshalling, DataUnmarshallingCallback failed for dst shader");
            return false;
        }

        auto shader = std::make_shared<ShaderEffect>();
        if (!shader->Deserialize(data)) {
            LOGE("BlendShaderObj::Unmarshalling, dst shader Deserialize failed");
            return false;
        }
        dstShader_ = shader;
    }

    // Deserialize src shader
    bool isSrcLazy = parcel.ReadBool();
    if (isSrcLazy) {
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
        srcShader_ = lazyShader;
    } else {
        // Non-Lazy object: use Skia deserialization
        std::shared_ptr<Data> data = nullptr;

        // Use registered callback for Data unmarshalling
        auto callback = ObjectHelper::Instance().GetDataUnmarshallingCallback();
        if (!callback) {
            LOGE("BlendShaderObj::Unmarshalling, DataUnmarshallingCallback is not registered for src shader");
            return false;
        }
        data = callback(parcel);
        if (!data) {
            LOGE("BlendShaderObj::Unmarshalling, DataUnmarshallingCallback failed for src shader");
            return false;
        }

        auto shader = std::make_shared<ShaderEffect>();
        if (!shader->Deserialize(data)) {
            LOGE("BlendShaderObj::Unmarshalling, src shader Deserialize failed");
            return false;
        }
        srcShader_ = shader;
    }

    // Ensure both shaders are not null
    return dstShader_ != nullptr && srcShader_ != nullptr;
}

// Register BlendShaderObj to ObjectHelper using macro
OBJECT_UNMARSHALLING_REGISTER(BlendShaderObj,
    static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT),
    static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));

#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS