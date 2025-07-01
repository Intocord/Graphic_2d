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
#include "effect/shader_effect_obj.h"
#include "draw/blend_mode.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

class DRAWING_API ShaderEffectLazy : public ShaderEffect {
public:
    static std::shared_ptr<ShaderEffectLazy> CreateBlendShader(const std::shared_ptr<ShaderEffect>& dst, 
        const std::shared_ptr<ShaderEffect>& src, BlendMode mode);
    static std::shared_ptr<ShaderEffectLazy> CreateLightUp(const float& lightUpDeg,
        const std::shared_ptr<ShaderEffect>& shaderEffect);
    static std::shared_ptr<ShaderEffectLazy> CreateFromShaderEffectObj(std::shared_ptr<ShaderEffectObj> object);

    virtual ~ShaderEffectLazy() = default;

    virtual bool IsLazy() const override { return true; };

    ShaderEffectLazy() noexcept {};

    std::shared_ptr<ShaderEffectObj> GetShaderEffectObj() { return shaderEffectObj_; }
    std::shared_ptr<ShaderEffect> Materialize();

    // WARNING: Do not call Serialize()/Deserialize() on Lazy objects!
    // Use ExtendObject Marshalling()/Unmarshalling() instead.
    // These methods will return nullptr/false and log errors.
    std::shared_ptr<Data> Serialize() const;
    bool Deserialize(std::shared_ptr<Data> data);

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
