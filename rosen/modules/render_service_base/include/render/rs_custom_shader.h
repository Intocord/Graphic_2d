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
#ifndef RENDER_SERVICE_BASE_CORE_RENDER_RS_CUSTOM_SHADER_H
#define RENDER_SERVICE_BASE_CORE_RENDER_RS_CUSTOM_SHADER_H

#include "render/rs_shader.h"
#include "effect/runtime_shader_builder.h"
#include "utils/extend_object.h"

namespace OHOS {
namespace Rosen {

class RSB_EXPORT RSCustomShader : public RSShader {
public:
    RSCustomShader() = default;
    RSCustomShader(const std::map<std::string, std::vector<std::pair<float, float>>> &interpolatParams,
        const std::map<std::string, std::vector<float>> &customVecParams, const std::string &shaderString);
    RSCustomShader(const RSCustomShader&) = delete;
    RSCustomShader operator=(const RSCustomShader&) = delete;
    ~RSCustomShader() override = default;

    void MakeDrawingShader(const RectF& rect, float progress) override;
    const std::shared_ptr<Drawing::ShaderEffect>& GetDrawingShader() const override;

    std::shared_ptr<Drawing::RuntimeShaderBuilder> GetCustomShaderBuilder();

    bool Marshalling(Parcel& parcel) override;
    bool Unmarshalling(Parcel& parcel, bool& needReset) override;

private:
    float UpdateByTime(const std::vector<std::pair<float, float>> &parameters, float time);
    std::map<std::string, std::vector<std::pair<float, float>>> interpolatParams_; // used for interpolator uniform para
    std::map<std::string, std::vector<float>> customVecParams_; // used for multidimension fixed para
    std::string shaderString_;
};
} // namespace Rosen
} // namespace OHOS

#endif