/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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
#include "ani_color_space_manager.h"
#include "ani_color_space_utils.h"
#include <iostream>

using namespace std;
using namespace OHOS::ColorManager;

ANI_EXPORT ani_status ANI_Constructor(ani_vm *vm, uint32_t *result)
{
    cout << "wjc ANI_Constructors bind to colorSpaceManager begin" << endl;
    CMLOGI("wjc ANI_Constructors bind to colorSpaceManager begin");
    ani_status status = ANI_ERROR;
    ani_env *env;
    if (ANI_OK != vm->GetEnv(ANI_VERSION_1, &env)) {
        CMLOGE("wjc Unsupported %{public}d", ANI_VERSION_1);
    }

    static const char *staticNsName = "L@ohos/graphics/colorSpaceManager/colorSpaceManager;";
    ani_namespace kitNs;
    status = env->FindNamespace(staticNsName, &kitNs);
    if (status != ANI_OK) {
        CMLOGE("wjc FindNamespace err");
        cout << "wjc FindNamespace err" << endl;
    }

    std::array kitFunctions = {
        ani_native_function {"create", "I:L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpaceManager;",
            reinterpret_cast<void *>(AniColorSpaceManager::CreateColorSpace)},
        ani_native_function {"create", "L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpacePrimaries;I:L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpaceManager;",
            reinterpret_cast<void *>(AniColorSpaceManager::CreateColorSpaceByGamma)},
    };

    if (ANI_OK != env->Namespace_BindNativeFunctions(kitNs, kitFunctions.data(), kitFunctions.size())) {
        CMLOGE("wjc Cannot bind native methods to %{public}s", staticNsName);
        cout << "wjc Namespace_BindNativeFunctions err" << endl;
    };

    // static const char *staticClassName = "L@ohos/graphics/colorSpaceManager/colorSpaceManager;";
    // ani_class staticCls;
    // if (ANI_OK != env->FindClass(staticClassName, &staticCls)) {
    //     CMLOGI("Not found %{public}s", staticClassName);
    //     return ANI_ERROR;
    // }

    // std::array staticMethods = {
    //     ani_native_function {"create", nullptr,
    //         reinterpret_cast<void *>(AniColorSpaceManager::CreateColorSpace)},
    //     // ani_native_function {"create", "I:L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpaceManager;",
    //     //     reinterpret_cast<void *>(AniColorSpaceManager::CreateColorSpace)},
    //     // ani_native_function {"create", "L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpacePrimaries;I:L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpaceManager;",
    //     //     reinterpret_cast<void *>(AniColorSpaceManager::CreateColorSpaceByGamma)},
    // };

    // if (ANI_OK != env->Class_BindNativeMethods(staticCls, staticMethods.data(), staticMethods.size())) {
    //     CMLOGI("Cannot bind native methods to %{public}s", staticClassName);
    //     return ANI_ERROR;
    // };

    if (ANI_OK != AniColorSpaceManager::AniColorSpaceManagerInit(env)) {
        CMLOGI("AniColorSpaceManager init fail");
        return ANI_ERROR;
    }

    CMLOGI("wjc ANI_Constructors bind to colorSpaceManager succ");
    cout << "wjc ANI_Constructors bind to colorSpaceManager succ" << endl;
    *result = ANI_VERSION_1;
    return ANI_OK;
}
