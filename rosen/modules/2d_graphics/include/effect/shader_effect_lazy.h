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

#ifndef SHADER_EFFECT_LAZY_H
#define SHADER_EFFECT_LAZY_H

#include "effect/shader_effect.h"
#include "utils/drawing_macros.h"
#include "utils/extend_object.h"
#include "effect/shader_effect_obj.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

class DRAWING_API ShaderEffectLazy : public ShaderEffect {
public:

    static std::shared_ptr<ShaderEffect> CreateBlendShader(ShaderEffect& dst, ShaderEffect& src, BlendMode mode) {return nullptr;};

    static std::shared_ptr<ShaderEffect> CreateLightUpLazy(const float& lightUpDeg, std::shared_ptr<ShaderEffect>& shaderEffect);
    static std::shared_ptr<ShaderEffect> CreateShaderEffectObj(std::shared_ptr<ShaderEffectObj> object) { return nullptr; };


    virtual ~ShaderEffectLazy() = default;

    virtual bool IsLazy() const override { return true; };

    ShaderEffectLazy() noexcept {};

    std::shared_ptr<ShaderEffectObj> GetShaderEffectObj() { return shaderEffectObj_; }
    std::shared_ptr<ShaderEffect> GetShaderEffectCache() { return shaderEffectCache_; }
    std::shared_ptr<ShaderEffect> Materialize();
    
    void SetShaderEffectObj(std::shared_ptr<ShaderEffectObj> obj) {
        shaderEffectObj_ = obj;
        shaderEffectCache_ = nullptr;  // 清空缓存，等待重新Materialize
    }

#ifdef ROSEN_OHOS
    virtual bool Marshalling(Parcel& parcel) override;
    virtual bool Unmarshalling(Parcel& parcel) override;
#endif
private:
    ShaderEffectLazy(std::shared_ptr<ShaderEffectObj> shaderEffectObj) noexcept;

    std::shared_ptr<ShaderEffectObj> shaderEffectObj_ = nullptr;
    std::shared_ptr<ShaderEffect> shaderEffectCache_ = nullptr; // not lazy
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif
