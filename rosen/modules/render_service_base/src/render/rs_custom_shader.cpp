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

#include "ge_visual_effect_impl.h"
#include "platform/common/rs_log.h"
#include "render/rs_custom_shader.h"

namespace OHOS {
namespace Rosen {

RSCustomShader::RSCustomShader(
    const std::unordered_map<std::string, std::vector<std::pair<float, float>>> &interpolatParams,
    const std::unordered_map<std::string, std::vector<float>> &customVecParams, const std::string &shaderString)
{
    interpolatParams_ = interpolatParams;
    customVecParams_ = customVecParams;
    shaderString_ = shaderString;
    type_ = ShaderType::CUSTOM_SHADER;
}

std::shared_ptr<Drawing::RuntimeShaderBuilder> RSCustomShader::GetCustomShaderBuilder()
{
    if (customShaderEffect_ == nullptr) {
        customShaderEffect_ = Drawing::RuntimeEffect::CreateForShader(shaderString_);
        if (customShaderEffect_ == nullptr) {
            return nullptr;
        }
    }
    return std::make_shared<Drawing::RuntimeShaderBuilder>(customShaderEffect_);
}

float RSCustomShader::UpdatePara(const std::vector<std::pair<float, float>> &parameters, float time)
{
    uint32_t n = parameters.size();
    float value = 0.f;
    if (n < 2) { // 2 means size of parameters is error.
        return value;
    }
    if (time <= 0.0f) {
        return parameters.front().second;
    }
    if (time >= 1.0f) {
        return parameters.back().second;
    }
    value = parameters.back().second;
    for (uint32_t i = 1; i < n; i++) {
        if ((time < parameters[i].first) && !ROSEN_EQ(parameters[i].first, parameters[i-1].first, EPSILON_VALUE)) {
            return parameters[i-1].second + ((time - parameters[i-1].first) *
                    ((parameters[i].second - parameters[i-1].second) / (parameters[i].first - parameters[i-1].first)));
        }
    }
    return value;
}

void RSCustomShader::MakeDrawingShader(const RectF& rect, float progress)
{
    auto builder = GetCustomShaderBuilder();
    if (builder == nullptr) {
        ROSEN_LOGE("RSCustomShader::GetCustomShaderBuilder fail");
        return;
    }
    for (auto iter = interpolatParams_.begin(); iter != interpolatParams_.end(); ++iter) {
        float paraValue = UpdatePara(iter->second, progress);
        builder->SetUniform(iter->first, paraValue);
    }

    for (auto iterVec = customVecParams_.begin(); iterVec != customVecParams_.end(); ++iterVec) {
        float firstValue = iterVec->second.size() < 1 ? 0. : iterVec->second[0]; // 1 means size
        float secondValue = iterVec->second.size() < 2 ? 0. : iterVec->second[1]; // 2 means size, 1 means index
        builder->SetUniform(iterVec->first, firstValue, secondValue);
    }

    if (customImage_ != nullptr) {
        std::shared_ptr<Drawing::ShaderEffect> imageShader = Rosen::Drawing::ShaderEffect::CreateImageShader(
            *customImage_, tileX_.value_or(Drawing::TileMode::CLAMP), tileY_.value_or(Drawing::TileMode::CLAMP),
            sampling_.value_or(Drawing::SamplingOptions(Drawing::FilterMode::LINEAR)),
            matrix_.value_or(Drawing::Matrix()));
        builder->SetChild(TEXTURE_NAME, imageShader);
    }

    drShader_ = builder->MakeShader(nullptr, false); // the global var of class RSShader
    return;
}

const std::shared_ptr<Drawing::ShaderEffect>& RSCustomShader::GetDrawingShader() const
{
    return RSShader::GetDrawingShader();
}

bool RSCustomShader::Marshalling(Parcel& parcel)
{
    return RSMarshallingHelper::Marshalling(parcel, shaderString_) &&
            RSMarshallingHelper::Marshalling(parcel, interpolatParams_) &&
            RSMarshallingHelper::Marshalling(parcel, customVecParams_) &&
            RSMarshallingHelper::Marshalling(parcel, customImage_) &&
            RSMarshallingHelper::Marshalling(parcel, tileX_) &&
            RSMarshallingHelper::Marshalling(parcel, tileY_) &&
            RSMarshallingHelper::Marshalling(parcel, sampling_) &&
            RSMarshallingHelper::Marshalling(parcel, matrix_);
}

bool RSCustomShader::Unmarshalling(Parcel& parcel, bool& needReset)
{
    needReset = false;
    return RSMarshallingHelper::Unmarshalling(parcel, shaderString_) &&
            RSMarshallingHelper::Unmarshalling(parcel, interpolatParams_) &&
            RSMarshallingHelper::Unmarshalling(parcel, customVecParams_) &&
            RSMarshallingHelper::Unmarshalling(parcel, customImage_) &&
            RSMarshallingHelper::Unmarshalling(parcel, tileX_) &&
            RSMarshallingHelper::Unmarshalling(parcel, tileY_) &&
            RSMarshallingHelper::Unmarshalling(parcel, sampling_)&&
            RSMarshallingHelper::Unmarshalling(parcel, matrix_);
}

} // namespace Rosen
} // namespace OHOS