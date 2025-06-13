/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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


#include "ani_color_picker.h"

#include <string>

#include "ani_effect_kit_utils.h"
namespace OHOS {
namespace Rosen {

static const std::string ANI_CLASS_COLOR_PICKER = "L@ohos/effectKit/effectKit/ColorPickerInternal;";


struct AniColorPickerAsyncContext {
    AniColorPicker* colorPicker;
    ColorManager::Color color;
    uint32_t status;
    ani_object errorMsg;
    ani_deferred deferred;
    ani_ref callback;
    ani_object thisObj;
    std::shared_ptr<AniColorPicker> rColorPicker = {nullptr};
}

static void GetMainColorExecute(ani_env* env, ani_status status, void* data){
    ani_object context = static_cast<AniColorPickerAsyncContext*>(data);

    if (context->errorMsg != nullptr) {
        context->status = ERROR;
        EFFECT_LOG_E("GetMainColorExecute mismatch args");
        return;
    }

    if (context->colorPicker == nullptr) {
        context->status = ERROR;
        EFFECT_LOG_E("GetMainColorExecute colorPicker is nullptr");
        return;
    }
    
    uint32_t errorCode = context->rColorPicker->GetMainColor(context->color);
    context->status = errorCode == SUCCESS ? SUCCESS : ERROR;
}

static void GetMainColorComplete(ani_env* env, ani_status status, void* data) {
    ani_object res {};
    env->GetUndefined(&res);
    ani_object context = static_cast<AniColorPickerAsyncContext*>(data);
    if (context->errorMsg != nullptr) {
        context->status = ERROR;
        EFFECT_LOG_E("GetMainColorComplete mismatch args");
        return;
    }
    if (context->status == SUCCESS) {
        res = BuildColor(env, context->color);
    }
    CommonCallbackRoutine(env, context, res);
}

void AniColorPicker::CommonCallbackRoutine(ani_env* env, ColorPickerAsyncContext*& asyncContext, const ani_object& valueParam)
{
    UIEFFECT_NAPI_CHECK_RET_VOID_D(asyncContext != nullptr,
        UIEFFECT_LOG_E("CommonCallbackRoutine ColorPickerAsyncContext is nullptr"));
    
    ani_object result[2] = {nullptr, nullptr};
    ani_object callback {};
    ani_object retVal {};

    env->GetUndefined(&result[0]);
    env->GetUndefined(&result[1]);

    if (asyncContext->status == SUCCESS) {
        result[1] = valueParam;
    } else if (asyncContext->errorMsg != nullptr) {
        result[0] = asyncContext->errorMsg;
    } else {
        env->napi_create_string_utf8("Internal error", 14U, &result[0]);
    }

    if (asyncContext->deferred != nullptr) {
        if (asyncContext->status == SUCCESS) {
            env->PromiseResolver_Resolve(asyncContext->deferred, result[1]);
        } else {
            env->PromiseResolver_Reject(asyncContext->deferred, reinterpret_cast<ani_error>(result[0]));
        }
    } else {
        env->WeakReference_Create(asyncContext->callbackRef, &callback);

        env->Class_CallStaticMethod_Ref(env, nullptr, callback, NUM_2, result, &retVal);
        
        env->GlobalReference_Delete(asyncContext->callbackRef);
    }
    //TODO: The corresponding ani for this napi is under design and planning.
    env->DeleteAsyncWork(env, asyncContext->work);

    delete asyncContext;
    asyncContext = nullptr;
}

static void GetMainColorExecute(ani_env* env, ani_status status, void* data){
    ani_object context = static_cast<AniColorPickerAsyncContext*>(data);

    if (context->errorMsg != nullptr) {
        context->status = ERROR;
        EFFECT_LOG_E("GetMainColorExecute mismatch args");
        return;
    }

    if (context->colorPicker == nullptr) {
        context->status = ERROR;
        EFFECT_LOG_E("GetMainColorExecute colorPicker is nullptr");
        return;
    }
    
    uint32_t errorCode = context->rColorPicker->GetMainColor(context->color);
    context->status = errorCode == SUCCESS ? SUCCESS : ERROR;
}

static void GetMainColorComplete(ani_env* env, ani_status status, void* data) {
    ani_object res {};
    env->GetUndefined(&res);
    ani_object context = static_cast<AniColorPickerAsyncContext*>(data);
    if (context->errorMsg != nullptr) {
        context->status = ERROR;
        EFFECT_LOG_E("GetMainColorComplete mismatch args");
        return;
    }
    if (context->status == SUCCESS) {
        res = BuildColor(env, context->color);
    }
    CommonCallbackRoutine(env, context, res);
}


ani_object AniColorPicker::GetMainColor(ani_env* env, const ani_callback_info& info)
{
    ani_object result {};
    ani_int refCount = 1;
    ani_status status;
    ani_object thisVar {};
    ani_object argValue[1] = {nullptr};
    size_t argCount = 1;
    
    std::unique_ptr<AniColorPickerAsyncContext> asyncContext = std::make_unique<AniColorPickerAsyncContext>();
    
    status = env->Object_GetField_Long(env, thisVar, reinterpret_cast<void**>(&asyncContext->nConstructor));
    
    asyncContext->rColorPicker = asyncContext->nConstructor->nativeColorPicker_;
   
    status = env->CreateAsyncWork(
        env, "GetMainColor", GetMainColorExecute, GetMainColorComplete, asyncContext.get(), &(asyncContext->work));
    
    if (status != ANI_OK) {
        // 错误处理
        if (asyncContext->callbackRef != nullptr) {
            env->GlobalReference_Delete(asyncContext->callbackRef);
        }
        if (asyncContext->deferred != nullptr) {
            env->String_NewUTF8("fail to create async work", &result);
            env->PromiseResolver_Reject(asyncContext->deferred, result);
        }
    }

    asyncContext.release();
    
    return result;
}

static ani_object BuildColor(ani_env* env, ani_object color);
ani_object AniColorPicker::GetMainColorSync(ani_env* env, ani_object obj)
{
    ani_object retVal {};
    
    AniColorPicker* colorPicker = nullptr;
    ani_long nativePtr;
    if (ANI_OK != env->Object_GetField_Long(obj, "nativeColorPicker", &nativePtr)) {
        UIEFFECT_LOG_E("GetMainColorSync: 获取 nativeColorPicker 失败");
        return retVal;
    }
    colorPicker = reinterpret_cast<AniColorPicker*>(nativePtr);
    
    if (colorPicker == nullptr) {
        UIEFFECT_LOG_E("GetMainColorSync: nativeColorPicker 为空");
        return retVal;
    }
    
    uint32_t errorCode = ERR_EFFECT_INVALID_VALUE;
    ColorManager::Color color;
    errorCode = colorPicker->GetMainColor(color);

    if (errorCode == SUCCESS) {
        retVal = BuildColor(env, color);
    } else {
        env->GetUndefined(&retVal);
    }
    
    return retVal;
}

ani_object AniColorPicker::GetLargestProportionColor(ani_env* env, ani_object obj)
{
    // 从 ANI 对象中获取 C++ 实例指针
    AniColorPicker* thisColorPicker = AniEffectKitUtils::GetColorPickerFromEnv(env, obj);
    if (!thisColorPicker) {
        EFFECT_LOG_E("Failed to retrieve native ColorPicker instance");
        return AniEffectKitUtils::CreateAniUndefined(env);
    }

    // 调用原生方法获取占比最大的颜色
    uint32_t errorCode = ERR_EFFECT_INVALID_VALUE;
    ColorManager::Color color;
    errorCode = thisColorPicker->GetLargestProportionColor(color);
    
    // 根据结果返回对应值
    if (errorCode == SUCCESS) {
        return BuildColor(env, color);  // 创建并返回 Color 对象
    } else {
        EFFECT_LOG_E("Failed to get largest proportion color (error code: %u)", errorCode);
        return AniEffectKitUtils::CreateAniUndefined(env);  // 失败时返回 undefined
    }
}

ani_object AniColorPicker::GetTopProportionColors(ani_env* env, ani_object obj, ani_double param)
{
    // 获取实例（使用已实现的 GetColorPickerFromEnv）
    AniColorPicker* thisColorPicker = AniEffectKitUtils::GetColorPickerFromEnv(env, obj);
    if (!thisColorPicker) {
        EFFECT_LOG_E("Failed to retrieve native ColorPicker instance");
        return nullptr;
    }

    // 处理颜色数量（限制范围）
    unsigned int colorsNum = static_cast<unsigned int>(std::clamp(param, 0.0, PROPORTION_COLORS_NUM_LIMIT));
    
    // 获取颜色列表
    std::vector<ColorManager::Color> colors = thisColorPicker->GetTopProportionColors(colorsNum);
    
    // 创建数组（允许空数组）
    ani_object arrayValue = nullptr;
    if (env->Array_New(static_cast<ani_uint>(colors.size()), &arrayValue) != ANI_OK) {
        EFFECT_LOG_E("Failed to create array");
        return nullptr;
    }
    
    // 填充数组
    for (ani_uint i = 0; i < static_cast<ani_uint>(colors.size()); ++i) {
        ani_object colorValue = BuildColor(env, colors[i]);
        if (env->Array_SetElement(arrayValue, i, colorValue) != ANI_OK) {
            EFFECT_LOG_W("Failed to set array element at index %u", i);
        }
    }
    
    return arrayValue;
}

ani_object AniColorPicker::GetHighestSaturationColor(ani_env* env, ani_object obj)
{
    // 从 ANI 对象中获取 C++ 实例指针
    AniColorPicker* thisColorPicker = AniEffectKitUtils::GetColorPickerFromEnv(env, obj);
    if (!thisColorPicker) {
        EFFECT_LOG_E("Failed to retrieve native ColorPicker instance");
        return AniEffectKitUtils::CreateAniUndefined(env);
    }

    // 调用原生方法获取饱和度最高的颜色
    uint32_t errorCode = ERR_EFFECT_INVALID_VALUE;
    ColorManager::Color color;
    errorCode = thisColorPicker->GetHighestSaturationColor(color);
    
    // 根据结果返回对应值
    if (errorCode == SUCCESS) {
        return BuildColor(env, color);  // 创建并返回 Color 对象
    } else {
        EFFECT_LOG_E("Failed to get highest saturation color (error code: %u)", errorCode);
        return AniEffectKitUtils::CreateAniUndefined(env);  // 失败时返回 undefined
    }
}

ani_object BuildColor(ani_env* env, ani_object color){
    ani_object result {};
    ani_object clrRed {};
    ani_object clrGreen {};
    ani_object clrBlue {};
    ani_object clrAlpha {};

    static const char* className = ANI_CLASS_COLOR_PICKER.c_str();

    AniEffectKitUtils::CreateAniObject(env, className, nullptr, reinterpret_cast<ani_long>(AniColorPicker));
    
    ani_int colorRed = static_cast<ani_int>(color.r * 255.0f);
    ani_int colorGreen = static_cast<ani_int>(color.g * 255.0f);
    ani_int colorBlue = static_cast<ani_int>(color.b * 255.0f);
    ani_int colorAlpha = static_cast<ani_int>(color.a * 255.0f);

    env_->Variable_SetValue_Int(clrRed, colorRed);
    env_->Object_SetFieldByName_Int(result, "red", clrRed);

    env_->Variable_SetValue_Int(clrGreen, colorGreen);
    env_->Object_SetFieldByName_Int(result, "green", clrGreen);

    env_->Variable_SetValue_Int(clrBlue, colorBlue);
    env_->Object_SetFieldByName_Int(result, "blue", clrBlue);

    env_->Variable_SetValue_Int(clrAlpha, colorAlpha);
    env_->Object_SetFieldByName_Int(result, "alpha", clrAlpha);

    return result;
}


ani_object AniColorPicker::GetMainColorSync(ani_env* env, ani_object obj)
{
    ani_object retVal {};
    
    AniColorPicker* colorPicker = nullptr;
    ani_long nativePtr;
    if (ANI_OK != env->Object_GetField_Long(obj, "nativeColorPicker", &nativePtr)) {
        UIEFFECT_LOG_E("GetMainColorSync: 获取 nativeColorPicker 失败");
        return retVal;
    }
    colorPicker = reinterpret_cast<AniColorPicker*>(nativePtr);
    
    if (colorPicker == nullptr) {
        UIEFFECT_LOG_E("GetMainColorSync: nativeColorPicker 为空");
        return retVal;
    }
    
    uint32_t errorCode = ERR_EFFECT_INVALID_VALUE;
    ColorManager::Color color;
    errorCode = colorPicker->GetMainColor(color);

    if (errorCode == SUCCESS) {
        retVal = BuildColor(env, color);
    } else {
        env->GetUndefined(&retVal);
    }
    
    return retVal;
}



ani_object AniColorPicker::GetAverageColor(ani_env* env, ani_object obj)
{
    // 从 ANI 对象中获取 C++ 实例指针
    AniColorPicker* thisColorPicker = AniEffectKitUtils::GetColorPickerFromEnv(env, obj);
    if (!thisColorPicker) {
        EFFECT_LOG_E("Failed to retrieve native ColorPicker instance");
        return AniEffectKitUtils::CreateAniUndefined(env);
    }

    // 调用原生方法计算平均颜色
    uint32_t errorCode = ERR_EFFECT_INVALID_VALUE;
    ColorManager::Color color;
    errorCode = thisColorPicker->GetAverageColor(color);
    
    // 根据结果返回对应值
    if (errorCode == SUCCESS) {
        return BuildColor(env, color);  // 创建并返回 Color 对象
    } else {
        EFFECT_LOG_E("Failed to calculate average color (error code: %u)", errorCode);
        return AniEffectKitUtils::CreateAniUndefined(env);  // 失败时返回 undefined
    }
}

ani_boolean AniColorPicker::IsBlackOrWhiteOrGrayColor(ani_env* env, ani_object obj, ani_double colorValue)
{
    AniColorPicker* colorPicker {};
    ani_long nativePtr;
    if (ANI_OK != env->Object_GetField_Long(obj, "nativeColorPicker", &nativePtr)) {
        UIEFFECT_LOG_E("IsBlackOrWhiteOrGrayColor: 获取 nativeColorPicker 失败");
        ani_boolean res = false;
        return res;
    }
    colorPicker = reinterpret_cast<AniColorPicker*>(nativePtr);

    if (colorPicker == nullptr) {
        UIEFFECT_LOG_E("IsBlackOrWhiteOrGrayColor: nativeColorPicker 为空");
        ani_boolean res = false;
        return res;
    }
    uint32_t color = static_cast<uint32_t>(colorValue);
  
    ani_boolean rst = AniColorPicker->IsBlackOrWhiteOrGrayColor(color);
    
    return rst;
}

ani_object AniColorPicker::GetLargestProportionColor(ani_env* env, ani_object obj)
{
    
}

ani_object AniColorPicker::GetTopProportionColors(ani_env* env, ani_object obj, ani_double param)
{

}

ani_object AniColorPicker::GetHighestSaturationColor(ani_env* env, ani_object obj)
{
    
}

ani_object AniColorPicker::GetAverageColor(ani_env* env, ani_object obj)
{
    
}



ani_object AniColorPicker::createColorPicker1(ani_env* env, ani_object para)
{
    auto colorPicker = std::make_unique<AniColorPicker>();
    if (!thisColorPicker || !thisColorPicker->nativeColorPicker_) {
        EFFECT_LOG_E("Failed to retrieve native ColorPicker instance");
        return AniEffectKitUtils::CreateAniUndefined(env);
    }

    std::shared_ptr<Media::PixelMap> pixelMap = AniEffectKitUtils::GetPixelMapFromEnv(env, para);
    if (!pixelMap) {
        EFFECT_LOG_E("AniColorPicker: pixelMap is null");
        return AniEffectKitUtils::CreateAniUndefined(env); // 返回 undefined 给 ETS 层
    }

    thisColorPicker->srcPixelMap_ = pixelMap;

    static const char* className = ANI_CLASS_COLOR_PICKER.c_str(); // 根据 ETS 层 className 填写
    const char* methodSig = "J:V";  

    return AniEffectKitUtils::CreateAniObject(
        env, className, methodSig, reinterpret_cast<ani_long>(colorPicker.release()));
}

ani_object AniColorPicker::createColorPicker2(ani_env* env, ani_object para, ani_object region)
{
    auto colorPicker = std::make_unique<AniColorPicker>();
    std::shared_ptr<Media::PixelMap> pixelMap = AniEffectKitUtils::GetPixelMapFromEnv(env, para);
    if (!pixelMap) {
        EFFECT_LOG_E("AniColorPicker::createColorPicker2: pixelMap is null");
        return AniEffectKitUtils::CreateAniUndefined(env);
    }
    colorPicker->srcPixelMap_ = pixelMap;

    ani_double length = 0;
    if (ANI_OK != env->Object_GetPropertyByName_Double(region, "length", &length)) {
        EFFECT_LOG_E("AniColorPicker::createColorPicker2: get region length failed");
        return AniEffectKitUtils::CreateAniUndefined(env);
    }

    // 读取 region 数组值并赋值到 coordinatesBuffer
    double coordinatesBuffer[length];
    int matrixLen = 4;
    for (int i = 0;  i < int(length) && i < matrixLen; ++i) {
        ani_float floatValue = 0.0;
        if (ANI_OK != env->Object_CallMethodByName_Float(region, "$_get", "I:F", &floatValue, (ani_int)i)) {
            EFFECT_LOG_E("AniColorPicker::createColorPicker2: region[$_get] failed at index %d", i);
            return AniEffectKitUtils::CreateAniUndefined(env);
        }
        coordinatesBuffer[i] = std::clamp<double>(floatValue, 0.0, 1.0);  // 限制在合法范围
    }
    colorPicker->coordinatesBuffer = coordinatesBuffer;
    
    bool coordinatesValid = 
        colorPicker->coordinatesBuffer[2] > colorPicker->coordinatesBuffer[0] &&
        colorPicker->coordinatesBuffer[3] > colorPicker->coordinatesBuffer[1];
    EFFECT_NAPI_CHECK_RET_D(coordinatesValid, AniEffectKitUtils::CreateAniUndefined(env),
        EFFECT_LOG_E("AniColorPicker::createColorPicker2: region must satisfy right > left && bottom > top"));
    static const char* className = ANI_CLASS_COLOR_PICKER.c_str();
    const char* methodSig = "J:V";
    return AniEffectKitUtils::CreateAniObject(env, className, methodSig,reinterpret_cast<ani_long>(colorPicker.release()));
}

ani_status AniColorPicker::Init(ani_env* env)
{
    static const char* className = ANI_CLASS_COLOR_PICKER.c_str();
    ani_class cls;
    if (env->FindClass(className, &cls) != ANI_OK) {
        EFFECT_LOG_E("Not found L@ohos/effectKit/effectKit/ColorPickerInternal");
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "getMainColorNative", ":L@ohos/effectKit/effectKit/Color;",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::GetMainColorNative) },
        ani_native_function { "getMainColorSyncNative", ":L@ohos/effectKit/effectKit/Color;",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::GetMainColorSyncNative) },
        ani_native_function { "getLargestProportionColorNative", ":L@ohos/effectKit/effectKit/Color;",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::GetLargestProportionColorNative) },
        ani_native_function { "getTopProportionColorsNative", "D:[Lstd/core/Object;",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::GetTopProportionColorsNative) },
        ani_native_function { "getHighestSaturationColorNative", ":L@ohos/effectKit/effectKit/Color;",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::GetHighestSaturationColorNative) },
        ani_native_function { "getAverageColorNative", ":L@ohos/effectKit/effectKit/Color;",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::GetAverageColorNative) },
        ani_native_function { "isBlackOrWhiteOrGrayColorNative", "D:Z",
            reinterpret_cast<void*>(OHOS::Rosen::AniColorPicker::IsBlackOrWhiteOrGrayColorNative) },
    };
    ani_status ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        EFFECT_LOG_I("Class_BindNativeMethods failed: %{public}d", ret);
        return ANI_ERROR;
    }
    return ANI_OK;
}
} // namespace Rosen
} // namespace OHOS