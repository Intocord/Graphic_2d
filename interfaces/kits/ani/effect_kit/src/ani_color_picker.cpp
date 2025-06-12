// 忽略了注释。
#include "ani_color_picker.h"

#include <string>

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
        //不知道怎么写
        env->Class_CallStaticMethod_Ref(env, nullptr, callback, 2, result, &retVal);
        
        env->GlobalReference_Delete(asyncContext->callbackRef);
    }
    //不知道如何实现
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