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

#include "effect/runtime_shader_builder.h"
#include "render/rs_shader.h"
#include "utils/extend_object.h"

namespace OHOS {
namespace Rosen {

constexpr float EPSILON_VALUE = 0.000001f;
const std::string TEXTURE_NAME = "imageShader";

class RSB_EXPORT RSCustomShader : public RSShader {
public:
    RSCustomShader() = default;
    RSCustomShader(const std::unordered_map<std::string, std::vector<std::pair<float, float>>> &interpolatParams,
        const std::unordered_map<std::string, std::vector<float>> &customVecParams, const std::string &shaderString);
    RSCustomShader(const RSCustomShader&) = delete;
    RSCustomShader operator=(const RSCustomShader&) = delete;
    ~RSCustomShader() override = default;

    void MakeDrawingShader(const RectF& rect, float progress) override;
    const std::shared_ptr<Drawing::ShaderEffect>& GetDrawingShader() const override;

    std::shared_ptr<Drawing::RuntimeShaderBuilder> GetCustomShaderBuilder();

    bool Marshalling(Parcel& parcel) override;
    bool Unmarshalling(Parcel& parcel, bool& needReset) override;

    void SetDrawingImage(std::shared_ptr<Drawing::Image> customImage)
    {
        customImage_ = customImage;
    }
    void SetTileModeX(Drawing::TileMode tileX)
    {
        tileX_ = tileX;
    }
    void SetTileModeY(Drawing::TileMode tileY)
    {
        tileY_ = tileY;
    }
    void SetMatrix(const Drawing::Matrix &matrix)
    {
        matrix_ = matrix;
    }
    void SetSamplingOptions(const Drawing::SamplingOptions &sampling)
    {
        sampling_ = sampling;
    }

private:
    float UpdatePara(const std::vector<std::pair<float, float>> &parameters, float time);
    std::unordered_map<std::string, std::vector<std::pair<float, float>>> interpolatParams_; // interpolator para
    std::unordered_map<std::string, std::vector<float>> customVecParams_; // used for multidimension fixed para
    std::string shaderString_;
    std::shared_ptr<Drawing::RuntimeEffect> customShaderEffect_ = nullptr; // used for cache
    std::shared_ptr<Drawing::Image> customImage_ = nullptr;
    std::optional<Drawing::TileMode> tileX_;
    std::optional<Drawing::TileMode> tileY_;
    std::optional<Drawing::SamplingOptions> sampling_;
    std::optional<Drawing::Matrix> matrix_;
};
} // namespace Rosen
} // namespace OHOS

#endif