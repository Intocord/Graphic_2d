/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include <memory>

// #include "color_space_object_convertor.h"
// #include "ani_color_space.h"
#include "ani_color_space_utils.h"

namespace OHOS {
namespace ColorManager {
namespace {
// constexpr size_t ARGC_ONE = 1;
// constexpr size_t PRIMARIES_PARAMS_NUM = 8;
}

bool CheckColorSpaceTypeRange(ani_env *env, const ApiColorSpaceType csType)
{
    if (csType >= ApiColorSpaceType::TYPE_END) {
        CMLOGE("[NAPI]ColorSpaceType is invalid: %{public}u", csType);
        // AniError::ThrowError(env,
        //     CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_PARAM)),
        //     "BusinessError 401: Parameter error, csType value is out of range."));
        return false;
    }
    if (csType == ApiColorSpaceType::UNKNOWN || csType == ApiColorSpaceType::CUSTOM) {
        CMLOGE("[NAPI]ColorSpaceType is invalid: %{public}u", csType);
        // std::string errMsg = "Parameter value is abnormal. Cannot create color"
        //     " manager object using ApiColorSpaceType " +
        //     std::to_string(static_cast<int32_t>(ApiColorSpaceType::CUSTOM));
        // AniError::ThrowError(env,
        //     CreateJsError(env, static_cast<int>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_ENUM_USAGE)),
        //     errMsg));
        return false;
    }
    return true;
}

ani_object AniColorSpaceManager::CreateColorSpace([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_class clazz,
    ani_int enumIndex)
{
    ani_object result = nullptr;

    // nativeHandle->env_ = env;

    ani_enum enumType;
    if(ANI_OK != env->FindEnum("L@ohos/graphics/colorSpaceManager/colorSpaceManager/#ColorSpace;", &enumType)) {
        CMLOGE("Find Enum Faild");
        return result;
    }
    
    ani_enum_item enumItem;
    if(ANI_OK != env->Enum_GetEnumItemByIndex(enumType, enumIndex, &enumItem)){
        CMLOGE("Enum_GetEnumItemByIndex FAILD");
        return result;
    }

    ani_int intValue;
    if(ANI_OK != env->EnumItem_GetValue_Int(enumItem, &intValue)) {
        CMLOGE("Enum_GetEnumItemByIndex FAILD");
        return result;
    }
    
    ApiColorSpaceType csType = ApiColorSpaceType(intValue);

    if (!CheckColorSpaceTypeRange(env, csType)) {
        return result;
    }
    auto colorSpace = std::make_shared<ColorSpace>(JS_TO_NATIVE_COLOR_SPACE_NAME_MAP.at(csType));
    
    // else {
    //     ColorSpacePrimaries primaries;
    //     double gamma = 0.0;
    //     napi_value nativePrimaries = argvArr[0];
    //     if (!ParseColorSpacePrimaries(env, nativePrimaries, primaries)) {
    //         AniError::ThrowError(env,
    //             CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_PARAM)),
    //             "BusinessError 401: Parameter error, the first parameter cannot be convert to ColorSpacePrimaries."));
    //         return object;
    //     }
    //     if (!ConvertFromJsValue(env, argvArr[1], gamma)) {
    //         AniError::ThrowError(env,
    //             CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_PARAM)),
    //             "BusinessError 401: Parameter error, the second parameter cannot be convert to gamma(float)."));
    //         return object;
    //     }
    //     colorSpace = std::make_shared<ColorSpace>(primaries, static_cast<float>(gamma));
    // }

    // std::unique_ptr<JsColorSpace> jsColorSpace = std::make_unique<JsColorSpace>(colorSpace);
    std::unique_ptr<AniColorSpaceManager> nativeHandle = std::make_unique<AniColorSpaceManager>(colorSpace);
    static const char *className = "L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpaceManagerInner";
    ani_class cls;
    if (ANI_OK != env->FindClass(className, &cls)) {
        CMLOGI("Failed to find class: %{public}s", className);
        return result;
    }

    ani_method ctor;
    if (ANI_OK != env->Class_FindMethod(cls, "<ctor>", "J:V", &ctor)) {
        CMLOGI("Failed to find method: %{public}s", "ctor");
        return result;
    }

    if (ANI_OK !=env->Object_New(cls, ctor, &result, reinterpret_cast<ani_long>(nativeHandle.release()))) {
        CMLOGI("New PhotoAccessHelper Fail");
    }
    return result;
}

ani_object AniColorSpaceManager::CreateColorSpaceByGamma([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_class clazz,
    ani_object primaries, ani_int gamma)
{
    return nullptr;
}

ani_status AniColorSpaceManager::AniColorSpaceManagerInit(ani_env *env)
{
    CMLOGI("AniColorSpaceManagerInit begin");
    static const char *className = "L@ohos/graphics/colorSpaceManager/colorSpaceManager/ColorSpaceManagerInner;";
    ani_class cls;
    ani_status status = env->FindClass(className, &cls);
    if (status != ANI_OK) {
        CMLOGI("Failed to find class: %{public}s", className);
        return status;
    }

    std::array methods = {
        // native function getColorSpaceName(): ColorSpace
        // native function getWhitePoint(): Array<number>
        // native function getGamma(): number
        ani_native_function {"getColorSpaceName", nullptr, reinterpret_cast<void *>(GetColorSpaceName)},
        ani_native_function {"getWhitePoint", nullptr, reinterpret_cast<void *>(GetWhitePoint)},
        ani_native_function {"getGamma", nullptr, reinterpret_cast<void *>(GetGamma)},
    };

    status = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (status != ANI_OK) {
        CMLOGI("Failed to bind native methods to: %{public}s", className);
        return status;
    }
    return ANI_OK;
}

ani_enum AniColorSpaceManager::GetColorSpaceName([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_object obj)
{
    CMLOGI("GetColorSpaceName begin");
    return 0;
}

ani_object AniColorSpaceManager::GetWhitePoint([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_object obj)
{
    CMLOGI("GetWhitePoint begin");
    return nullptr;
}

ani_int AniColorSpaceManager::GetGamma([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_object obj)
{
    CMLOGI("GetGamma begin");
    return 0;
}

// void AniColorSpaceManager::Finalizer(napi_env env, void* data, void* hint)
// {
//     std::unique_ptr<AniColorSpaceManager>(static_cast<AniColorSpaceManager*>(data));
// }

// napi_value AniColorSpaceManager::CreateColorSpace(napi_env env, napi_callback_info info)
// {
//     AniColorSpaceManager* me = CheckParamsAndGetThis<AniColorSpaceManager>(env, info);
//     return (me != nullptr) ? me->OnCreateColorSpace(env, info) : nullptr;
// }

// napi_value AniColorSpaceManager::OnCreateColorSpace(napi_env env, napi_callback_info info)
// {
//     size_t argvSize = 2;
//     std::vector<napi_value> argvArr(argvSize);
//     NAPI_CALL_WITH_ERRCODE_DEFAULT(env, napi_get_cb_info(env, info, &argvSize, argvArr.data(), nullptr, nullptr));
//     if (!CheckParamMinimumValid(env, argvSize, 0)) {
//         return nullptr;
//     }
//     std::shared_ptr<ColorSpace> colorSpace;
//     ApiColorSpaceType csType = ApiColorSpaceType::UNKNOWN;
//     napi_value object = nullptr;
//     NAPI_CALL_WITH_ERRCODE_DEFAULT(env, napi_get_undefined(env, &object));

//     if (ConvertFromJsValue(env, argvArr[0], csType)) {
//         if (!CheckColorSpaceTypeRange(env, csType)) {
//             return object;
//         }
//         colorSpace = std::make_shared<ColorSpace>(JS_TO_NATIVE_COLOR_SPACE_NAME_MAP.at(csType));
//     } else {
//         if (argvSize == ARGC_ONE) {
//             AniError::ThrowError(env,
//                 CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_PARAM)),
//                 "BusinessError 401: Parameter error, the type of info must be ApiColorSpaceType"));
//             return object;
//         }
//         ColorSpacePrimaries primaries;
//         double gamma = 0.0;
//         napi_value nativePrimaries = argvArr[0];
//         if (!ParseColorSpacePrimaries(env, nativePrimaries, primaries)) {
//             AniError::ThrowError(env,
//                 CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_PARAM)),
//                 "BusinessError 401: Parameter error, the first parameter cannot be convert to ColorSpacePrimaries."));
//             return object;
//         }
//         if (!ConvertFromJsValue(env, argvArr[1], gamma)) {
//             AniError::ThrowError(env,
//                 CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_INVALID_PARAM)),
//                 "BusinessError 401: Parameter error, the second parameter cannot be convert to gamma(float)."));
//             return object;
//         }
//         colorSpace = std::make_shared<ColorSpace>(primaries, static_cast<float>(gamma));
//     }

//     if (colorSpace != nullptr) {
//         CMLOGI("[NAPI]OnCreateColorSpace CreateJsColorSpaceObject is called");
//         return CreateJsColorSpaceObject(env, colorSpace);
//     }
//     AniError::ThrowError(env,
//         CreateJsError(env, static_cast<int32_t>(JS_TO_ERROR_CODE_MAP.at(CMError::CM_ERROR_NULLPTR)),.
//         "Parameter value is abnormal. Fail to create JsColorSpaceObject with input parameter(s)."));
    
//     return object;
// }

// bool AniColorSpaceManager::ParseColorSpacePrimaries(
//     napi_env env, napi_value jsObject, ColorSpacePrimaries& primaries)
// {
//     double val;
//     int parseTimes = 0;
//     if (ParseJsDoubleValue(jsObject, env, "redX", val)) {
//         primaries.rX = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "redY", val)) {
//         primaries.rY = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "greenX", val)) {
//         primaries.gX = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "greenY", val)) {
//         primaries.gY = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "blueX", val)) {
//         primaries.bX = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "blueY", val)) {
//         primaries.bY = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "whitePointX", val)) {
//         primaries.wX = static_cast<float>(val);
//         parseTimes++;
//     }
//     if (ParseJsDoubleValue(jsObject, env, "whitePointY", val)) {
//         primaries.wY = static_cast<float>(val);
//         parseTimes++;
//     }
//     return (parseTimes == PRIMARIES_PARAMS_NUM);
// }

// napi_value AniColorSpaceManagerInit(napi_env env, napi_value exportObj)
// {
//     if (env == nullptr || exportObj == nullptr) {
//         CMLOGE("[NAPI]AniColorSpaceManagerInit engine or exportObj is nullptr");
//         return nullptr;
//     }

//     std::unique_ptr<AniColorSpaceManager> jsColorSpaceManager = std::make_unique<AniColorSpaceManager>();
//     NAPI_CALL_DEFAULT(
//         napi_wrap(env, exportObj, jsColorSpaceManager.release(), AniColorSpaceManager::Finalizer, nullptr, nullptr));
//     auto valueColorSpace = ColorSpaceTypeInit(env);
//     auto valueCmError = CMErrorInit(env);
//     auto valueCmErrorCode = CMErrorCodeInit(env);
//     NAPI_CALL_DEFAULT(napi_set_named_property(env, exportObj, "ColorSpace", valueColorSpace));
//     NAPI_CALL_DEFAULT(napi_set_named_property(env, exportObj, "CMError", valueCmError));
//     NAPI_CALL_DEFAULT(napi_set_named_property(env, exportObj, "CMErrorCode", valueCmErrorCode));
//     if (BindNativeFunction(env, exportObj, "create", nullptr, AniColorSpaceManager::CreateColorSpace) != napi_ok) {
//         return nullptr;
//     }
//     return exportObj;
// }
}  // namespace ColorManager
}  // namespace OHOS