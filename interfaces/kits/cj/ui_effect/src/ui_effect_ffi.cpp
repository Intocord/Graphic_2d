/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <hilog/log.h>
#include <iostream>
#include <cstdint>
#include <vector>
#include "cj_common_ffi.h"
#include "ffi_remote_data.h"
#include "cj_visual_effect.h"
#include "cj_filter.h"

extern "C" {
    const int32_t CJ_ERR_ILLEGAL_INSTANCE = -1;

    FFI_EXPORT int64_t FfiOHOSUiEffectCreateEffect(int32_t* errcode)
    {
        auto instance = OHOS::FFI::FFIData::Create<OHOS::Rosen::CJVisualEffect>(errcode);
        if (instance == nullptr) {
            *errcode = CJ_ERR_ILLEGAL_INSTANCE;
            return 0;
        }
        return instance->GetID();
    }

    FFI_EXPORT int64_t FfiOHOSUiEffectCreateFilter(int32_t* errcode)
    {
        auto instance = OHOS::FFI::FFIData::Create<OHOS::Rosen::CJFilter>(errcode);
        if (instance == nullptr) {
            *errcode = CJ_ERR_ILLEGAL_INSTANCE;
            return 0;
        }
        return instance->GetID();
    }

    FFI_EXPORT void FfiOHOSUiEffectSetBlur(int64_t id, float blur, int32_t*errcode)
    {
        auto instance = OHOS::FFI::FFIData::GetData<OHOS::Rosen::CJFilter>(id);
        if (instance == nullptr) {
            *errcode = CJ_ERR_ILLEGAL_INSTANCE;
            return;
        }
        instance->SetBlur(blur, errcode);
    }
}
