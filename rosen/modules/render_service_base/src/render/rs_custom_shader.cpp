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
#include "render/rs_custom_shader.h"
#include "platform/common/rs_log.h"
#include "ge_visual_effect_impl.h"
#include "transaction/rs_marshalling_helper.h"

namespace OHOS {
namespace Rosen {

// constexpr uint32_t MARSHALLING_SIZE_MAX_LIMIT = 100;  // 100 max length

RSCustomShader::RSCustomShader(const std::map<std::string, std::vector<std::pair<float, float>>> &customParams,
        std::map<std::string, std::vector<float>> &customVecParams, std::string &customShader)
{
    customParams_ = customParams;
    customVecParams_ = customVecParams;
    customShader_ = customShader;
    type_ = ShaderType::CUSTOM_SHADER;
}

std::shared_ptr<Drawing::RuntimeShaderBuilder> RSCustomShader::GetCustomShaderBuilder()
{
    thread_local std::shared_ptr<Drawing::RuntimeEffect> customShaderEffect_ = nullptr;
    if (customShaderEffect_ == nullptr) {
        ROSEN_LOGE("GetCustomShaderBuilder first enter");
        // consider the customShader_ is nullptr ?
        customShaderEffect_ = Drawing::RuntimeEffect::CreateForShader(customShader_);
        if (customShaderEffect_ == nullptr) {
            ROSEN_LOGE("GEXDotMatrixShaderImpl::GetCustomShaderBuilder effect error\n");
            return nullptr;
        }
    }
    return std::make_shared<Drawing::RuntimeShaderBuilder>(customShaderEffect_);
}

// update para value
float UpdatePara(std::vector<std::pair<float, float>> para, float time)
{
    uint32_t n = para.size();
    float value = 0.0;
    if (n < 2) { // 2 means size of para is error.
        ROSEN_LOGE("sdf animatepara num is error, please check");
        return value;
    }
    if (time <= 0.0) {
        value = para[0].second;
        return value;
    }
    if (time >= 1.0) {
        value = para[n-1].second;
        return value;
    }
    value = para[n-1].second;
    for (uint32_t i = 1; i < n; i++) {
        if ((time < para[i].first) && (para[i].first != para[i-1].first)) {
            value = para[i-1].second + ((time - para[i-1].first) *
                    ((para[i].second - para[i-1].second) / (para[i].first - para[i-1].first)));
            break;
        }
    }
    return value;
}

void RSCustomShader::MakeDrawingShader(const RectF& rect, float progress)
{
    ROSEN_LOGE("RSCustomShader::MakeDrawingShader progress :%{public}f", progress);
    auto builder = GetCustomShaderBuilder();
    std::map<std::string, std::vector<std::pair<float, float>>>::iterator iter;
    for (iter = customParams_.begin(); iter != customParams_.end(); ++iter) {
        float paraValue = UpdatePara(iter->second, progress);
        builder->SetUniform(iter->first, paraValue);
        std::string paraName = iter->first;
        ROSEN_LOGE("RSCustomShader::MakeDrawingShader name :%{public}s, value :%{public}f,", paraName.c_str(), paraValue);
    }

    std::map<std::string, std::vector<float>>::iterator iterVec;
    for (iterVec = customVecParams_.begin(); iterVec != customVecParams_.end(); ++iterVec) {
        float firstValue = iterVec->second.size() < 1 ? 0. : iterVec->second[0]; // 1 means size
        float secondValue = iterVec->second.size() < 2 ? 0. : iterVec->second[1]; // 2 means size, 1 means index
        builder->SetUniform(iterVec->first, firstValue, secondValue);
        std::string paraName = iterVec->first;
        // ROSEN_LOGE("RSCustomShader::MakeDrawingShader name :%{public}s, value :%{public}f,", paraName.c_str(), paraValue);
    }

    drShader_ = builder->MakeShader(nullptr, false); // the global var of class RSShader
    if (drShader_ == nullptr) {
        ROSEN_LOGE("RSCustomShader::MakeRotateEffectShader effect error");
    }
    return;
}

const std::shared_ptr<Drawing::ShaderEffect>& RSCustomShader::GetDrawingShader() const
{
    ROSEN_LOGE("RSCustomShader::GetDrawingShader enter");
    return RSShader::GetDrawingShader();
}

bool MarshallMapOfVecPair(Parcel &parcel, std::map<std::string, std::vector<std::pair<float, float>>> &map)
{
    std::map<std::string, std::vector<std::pair<float, float>>>::iterator iter;
    for (iter = map.begin(); iter != map.end(); ++iter) {
        if (!parcel.WriteString(iter->first)) {
            return false;
        }
        auto values = iter->second;
        auto valueSize = values.size();
        if (!parcel.WriteUint32(valueSize)) {
            return false;
        }
        ROSEN_LOGE("RSCustomShader::Marshalling vector size :%{public}d", (int)valueSize);
        for (auto value : values) {
            if (!(parcel.WriteFloat(value.first) && parcel.WriteFloat(value.second))) {
                ROSEN_LOGE("RSCustomShader::Marshalling first fail");
                return false;
            }
            ROSEN_LOGE("RSCustomShader::Marshalling vector first :%{public}f, second :%{public}f", value.first, value.second);
        }
    }
    return true;
}

bool MarshallMapOfVec(Parcel &parcel, std::map<std::string, std::vector<float>> &map)
{
    std::map<std::string, std::vector<float>>::iterator iter;
    for (iter = map.begin(); iter != map.end(); ++iter) {
        if (!parcel.WriteString(iter->first)) {
            return false;
        }
        auto values = iter->second;
        auto valueSize = values.size();
        if (!parcel.WriteUint32(valueSize)) {
            return false;
        }
        for (auto value : values) {
            if (!parcel.WriteFloat(value)) {
                return false;
            }
        }
    }
    return true;
}

bool RSCustomShader::Marshalling(Parcel& parcel)
{
    ROSEN_LOGE("RSCustomShader::Marshalling enter");
    if (!parcel.WriteString(customShader_)) {
        ROSEN_LOGE("RSCustomShader::Marshalling customShader_ fail");
        return false;
    }

    auto size = (uint32_t)customParams_.size();
    if (!parcel.WriteUint32(size)) {
        return false;
    }

    ROSEN_LOGE("RSCustomShader::Marshalling map size :%{public}d", size);

    if (!MarshallMapOfVecPair(parcel, customParams_)) {
        return false;
    }

    ROSEN_LOGE("RSCustomShader::Marshalling vecmap size :%{public}d", size);
    auto vecSize = (uint32_t)customVecParams_.size();
    if (!parcel.WriteUint32(vecSize)) {
        return false;
    }

    if(!MarshallMapOfVec(parcel, customVecParams_)) {
        return false;
    }

    ROSEN_LOGE("RSCustomShader::Marshalling success");
    return true;
}

bool UnMarshallMapOfVecPair(Parcel &parcel, std::map<std::string, std::vector<std::pair<float, float>>> &map)
{
    uint32_t paraSize = 0;
    if (!parcel.ReadUint32(paraSize)) {
        return false;
    }

    ROSEN_LOGE("RSCustomShader::Unmarshalling map size :%{public}d", (int)paraSize);

    for (size_t i = 0; i < paraSize; i++) {
        std::string paramName;
        if (!parcel.ReadString(paramName)) {
            return false;
        }

        uint32_t paraValueSize = 0;
        if (!parcel.ReadUint32(paraValueSize)) {
            return false;
        }

        ROSEN_LOGE("RSCustomShader::Unmarshalling vector size :%{public}d", (int)paraValueSize);

        std::vector<std::pair<float, float>> paravalues;
        for (uint32_t j = 0; j < paraValueSize; j++) {
            float firstValue = 0.f;
            float secondValue = 0.f;
            if (!(parcel.ReadFloat(firstValue)) || !(parcel.ReadFloat(secondValue))) {
                ROSEN_LOGE("RSCustomShader::Unmarshalling vector fail");
                return false;
            }
            ROSEN_LOGE("RSCustomShader::Unmarshalling vector first :%{public}f, second :%{public}f", firstValue, secondValue);
            paravalues.emplace_back(std::make_pair(firstValue, secondValue));
        }
        map[paramName] = paravalues;
    }
    return true;
}

bool UnMarshallMapOfVec(Parcel &parcel, std::map<std::string, std::vector<float>> &map)
{
    uint32_t paraSize = 0;
    if (!parcel.ReadUint32(paraSize)) {
        return false;
    }

    ROSEN_LOGE("RSCustomShader::Unmarshalling vecmap size :%{public}d", (int)paraSize);

    for (size_t i = 0; i < paraSize; i++) {
        std::string paramName;
        if (!parcel.ReadString(paramName)) {
            return false;
        }

        uint32_t paraValueSize = 0;
        if (!parcel.ReadUint32(paraValueSize)) {
            return false;
        }

        ROSEN_LOGE("RSCustomShader::Unmarshalling vector size :%{public}d", (int)paraValueSize);

        std::vector<float> paravalues;
        for (uint32_t j = 0; j < paraValueSize; j++) {
            float firstValue = 0.f;
            if (!parcel.ReadFloat(firstValue)) {
                ROSEN_LOGE("RSCustomShader::Unmarshalling vector fail");
                return false;
            }
            ROSEN_LOGE("RSCustomShader::Unmarshalling vector first :%{public}f", firstValue);
            paravalues.emplace_back((firstValue));
        }
        map[paramName] = paravalues;
    }
    return true;
}

bool RSCustomShader::Unmarshalling(Parcel& parcel, bool& needReset)
{
    ROSEN_LOGE("RSCustomShader::Unmarshalling enter");
    needReset = false;

    std::string customShader;
    if (!parcel.ReadString(customShader)) {
            return false;
    }
    customShader_ = customShader;

    customParams_.clear();
    if (!UnMarshallMapOfVecPair(parcel, customParams_)) {
        return false;
    }

    customVecParams_.clear();
    if (!UnMarshallMapOfVec(parcel, customVecParams_)) {
        return false;
    }

    ROSEN_LOGE("RSCustomShader::Unmarshalling success");
    return true;
}

} // namespace Rosen
} // namespace OHOS