/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "ndk_color_space.h"
#include "native_color_space_manager.h"
#include "platform/common/rs_log.h"
#include "color_manager_common.h"

using namespace OHOS;
using namespace ColorManager;

static NativeColorSpaceManager* OHNativeColorSpaceManagerToNativeColorSpaceManager(
    OH_NativeColorSpaceManager* ohNativeColorSpaceManager)
{
    return reinterpret_cast<NativeColorSpaceManager*>(ohNativeColorSpaceManager);
}

static OH_NativeColorSpaceManager* NativeColorSpaceManagerToOHNativeColorSpaceManager(
    NativeColorSpaceManager* nativeColorSpaceManager)
{
    return reinterpret_cast<OH_NativeColorSpaceManager*>(nativeColorSpaceManager);
}

OH_NativeColorSpaceManager* OH_NativeColorSpaceManager_CreateFromName(
    OHOS::ColorManager::ColorSpaceName colorSpaceName)
{
    NativeColorSpaceManager* nativeColorSpaceManager = new(std::nothrow) NativeColorSpaceManager(colorSpaceName);
    if(!nativeColorSpaceManager) {
        RS_LOGE("create colorspace error");
        delete nativeColorSpaceManager;
        return nullptr;
    }
    return NativeColorSpaceManagerToOHNativeColorSpaceManager(nativeColorSpaceManager);
}

OH_NativeColorSpaceManager* OH_NativeColorSpaceManager_CreateFromPrimariesAndGamma(
    OHOS::ColorManager::ColorSpacePrimaries primaries, float gamma)
{
    NativeColorSpaceManager* nativeColorSpaceManager = new(std::nothrow)  NativeColorSpaceManager(primaries, gamma);
    if(!nativeColorSpaceManager) {
        RS_LOGE("create colorspace error");
        delete nativeColorSpaceManager;
        return nullptr;
    }
    return NativeColorSpaceManagerToOHNativeColorSpaceManager(nativeColorSpaceManager);
}

void OH_NativeColorSpaceManager_Destroy(OH_NativeColorSpaceManager* ohNativeColorSpaceManager)
{
    if (!ohNativeColorSpaceManager) {
        RS_LOGE("Parameter is nullptr, please check");
        return;
    }
    delete OHNativeColorSpaceManagerToNativeColorSpaceManager(ohNativeColorSpaceManager);
}

int OH_NativeColorSpaceManager_GetColorSpaceName(
    OH_NativeColorSpaceManager* ohNativeColorSpaceManager)
{
    NativeColorSpaceManager* nativeColorSpaceManager = OHNativeColorSpaceManagerToNativeColorSpaceManager(
        ohNativeColorSpaceManager);
    if (!nativeColorSpaceManager) {
        RS_LOGE("Parameter is nullptr, please check %{pubilc}d", CMErrorCode::CM_ERROR_INVALID_PARAM);
        return 0;
    }
    return nativeColorSpaceManager->GetInnerColorSpace().GetColorSpaceName();
}

WhitePointArray OH_NativeColorSpaceManager_GetWhitePoint(
    OH_NativeColorSpaceManager* ohNativeColorSpaceManager)
{
    NativeColorSpaceManager* nativeColorSpaceManager = OHNativeColorSpaceManagerToNativeColorSpaceManager(
        ohNativeColorSpaceManager);
    if (nativeColorSpaceManager == nullptr) {
        RS_LOGE("Parameter is nullptr, please check %{pubilc}d", CMErrorCode::CM_ERROR_INVALID_PARAM);
        return WhitePointArray();
    }
    WhitePointArray whitePointArray;
    whitePointArray.arr[0] = nativeColorSpaceManager->GetInnerColorSpace().GetWhitePoint()[0];
    whitePointArray.arr[1] = nativeColorSpaceManager->GetInnerColorSpace().GetWhitePoint()[1];
    return whitePointArray;
}

float OH_NativeColorSpaceManager_GetGamma(
    OH_NativeColorSpaceManager* ohNativeColorSpaceManager)
{
    NativeColorSpaceManager* nativeColorSpaceManager = OHNativeColorSpaceManagerToNativeColorSpaceManager(
        ohNativeColorSpaceManager);
    if (nativeColorSpaceManager == nullptr) {
        RS_LOGE("Parameter is nullptr, please check %{pubilc}d", CMErrorCode::CM_ERROR_INVALID_PARAM);
        return 0.f;
    }
    return nativeColorSpaceManager->GetInnerColorSpace().GetGamma();
}
