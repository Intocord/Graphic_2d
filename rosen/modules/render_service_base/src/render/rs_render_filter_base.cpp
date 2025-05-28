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

#include "render/rs_render_filter_base.h"

namespace OHOS {
namespace Rosen {
    RSUIFilterType RSRenderFilterParaBase::GetType() const
    {
        return type_;
    }

    bool RSRenderFilterParaBase::IsValid() const
    {
        return type_ != RSUIFilterType::NONE;
    }

    void RSRenderFilterParaBase::Dump(std::string& out) const
    {
        GetDescription(out);
        out += ": [";
        std::string splitStr = "] ";
        char buffer[UINT8_MAX] = { 0 };
        for (const auto& [key, value] : properties_) {
            if (sprintf_s(buffer, UINT8_MAX, "[Type:%d Value:", static_cast<int>(key))) {
                out.append(buffer);
            }
            if (value) {
                value->Dump(out);
            } else {
                out += "nullptr";
            }
            out += splitStr;
        }
    }

 bool RSRenderFilterParaBase::WriteToParcel(Parcel& parcel)
    {
        ROSEN_LOGD("RSRenderFilterParaBase::WriteToParcel %{public}d %{public}d %{public}d",
            static_cast<int>(id_), static_cast<int>(type_), static_cast<int>(modifierType_));
        if (!RSMarshallingHelper::Marshalling(parcel, id_) ||
            !RSMarshallingHelper::Marshalling(parcel, type_) ||
            !RSMarshallingHelper::Marshalling(parcel, modifierType_)) {
            ROSEN_LOGE("RSRenderFilterParaBase::ReadFromParcel type Error");
            return false;
        }
        return RSMarshallingHelper::Marshalling(parcel, properties_);
    }

    bool RSRenderFilterParaBase::ReadFromParcel(Parcel& parcel)
    {
        if (!RSMarshallingHelper::Unmarshalling(parcel, id_) || !RSMarshallingHelper::Unmarshalling(parcel, type_) ||
            !RSMarshallingHelper::Unmarshalling(parcel, modifierType_)) {
            return false;
        }
        ROSEN_LOGD("RSRenderFilterParaBase::ReadFromParcel %{public}d %{public}d %{public}d", static_cast<int>(id_),
            static_cast<int>(type_), static_cast<int>(modifierType_));
        auto ret = RSMarshallingHelper::Unmarshalling(parcel, properties_);
        for (const auto& [key, value] : properties_) {
            if (value) {
                value->SetModifierType(modifierType_);
            }
        }
        std::string dumpInfo;
        Dump(dumpInfo);
        ROSEN_LOGI("%{public}s", dumpInfo.c_str());
        return true;
    }

    std::shared_ptr<RSRenderPropertyBase> RSRenderFilterParaBase::GetRenderPropert(RSUIFilterType type) const
    {
        auto it = properties_.find(type);
        if (it != properties_.end()) {
            return it->second;
        }
        return nullptr;
    }

    std::vector<std::shared_ptr<RSRenderPropertyBase>> RSRenderFilterParaBase::GetLeafRenderProperties()
    {
        std::vector<std::shared_ptr<RSRenderPropertyBase>> out;
        for (auto& [k, v] : properties_) {
            out.emplace_back(v);
        }
        return out;
    }

} // namespace Rosen
} // namespace OHOS