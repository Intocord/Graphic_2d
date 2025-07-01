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

#ifndef LIGHT_UP_SHADER_OBJ_H
#define LIGHT_UP_SHADER_OBJ_H

#include "utils/drawing_macros.h"
#include "effect/shader_effect_obj.h"
#include "effect/shader_effect.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
/*
 * This is an abstract class. The class used by drawing, but must depend Class in rs, should extend this class.
 */
class LightUpShaderObj final : public ShaderEffectObj {
public:
    static std::shared_ptr<LightUpShaderObj> CreateForUnmarshalling();
    LightUpShaderObj(float lightUpDeg, const std::shared_ptr<ShaderEffect>& shaderEffect);
    virtual ~LightUpShaderObj() = default;
#ifdef ROSEN_OHOS
    virtual bool Marshalling(Parcel& parcel) override;
    virtual bool Unmarshalling(Parcel& parcel, int32_t depth = 0) override;
#endif
    virtual std::shared_ptr<void> GenerateBaseObject() override;
private:
    LightUpShaderObj();
    std::shared_ptr<ShaderEffect> shaderEffect_;
    float lightUpDeg_ = 0.0f;
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif  // LIGHT_UP_SHADER_OBJ_H