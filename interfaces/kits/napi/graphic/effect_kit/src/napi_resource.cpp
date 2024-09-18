/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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
 
#include "napi_resource.h"

#include <iostream>

#include "color_picker_napi.h"
#include "effect_utils.h"
#include "filter_napi.h"

namespace OHOS {
namespace Rosen {
NapiResource &NapiResource::GetInstance()
{
    static NapiResource instance;
    return instance;
}

NapiResource::NapiResource()
{
    EFFECT_LOG_D("NapiResource constructed.");
}

NapiResource::~NapiResource()
{
    EFFECT_LOG_D("NapiResource destructed.");
}

void NapiResource::AddResource(std::shared_ptr<FilterNapi> resource)
{
    std::lock_guard<std::mutex> lock(mutex_);
    resourcesFilterNapi_[resource.get()] = resource;
    EFFECT_LOG_D("Resource FilterNapi added to NapiResource.");
}

void NapiResource::AddResource(std::shared_ptr<ColorPickerNapi> resource)
{
    std::lock_guard<std::mutex> lock(mutex_);
    resourcesColorPickerNapi_[resource.get()] = resource;
    EFFECT_LOG_D("Resource ColorPickerNapi added to NapiResource.");
}

void NapiResource::ReleaseResource(FilterNapi *resource)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = resourcesFilterNapi_[resource];
    if (it != nullptr) {
        resourcesFilterNapi_.erase(resource);
        it = nullptr;
        EFFECT_LOG_D("Resource FilterNapi released from NapiResource.");
    } else {
        EFFECT_LOG_D("Resource FilterNapi not found in NapiResource.");
    }
}

void NapiResource::ReleaseResource(ColorPickerNapi *resource)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = resourcesColorPickerNapi_[resource];
    if (it != nullptr) {
        resourcesColorPickerNapi_.erase(resource);
        it = nullptr;
        EFFECT_LOG_D("Resource ColorPickerNapi released from NapiResource.");
    } else {
        EFFECT_LOG_D("Resource ColorPickerNapi not found in NapiResource.");
    }
}

}  // namespace Rosen
}  // namespace OHOS
