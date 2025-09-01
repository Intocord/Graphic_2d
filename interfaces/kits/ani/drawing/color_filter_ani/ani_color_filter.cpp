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

#include "ani_color_filter.h"
#include "draw/color.h"
#include "interop_js/arkts_esvalue.h"
#include "interop_js/arkts_interop_js_api.h"
#include "interop_js/hybridgref_ani.h"
#include "interop_js/hybridgref_napi.h"
#include "drawing/color_filter_napi/js_color_filter.h"

namespace OHOS::Rosen {
namespace Drawing {

const char* ANI_CLASS_COLORFILTER_NAME = "L@ohos/graphics/drawing/drawing/ColorFilter;";

ani_status AniColorFilter::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_COLORFILTER_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_COLORFILTER_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "createBlendModeColorFilter", "C{@ohos/graphics/common2D/common2D/Color}"
            "C{@ohos/graphics/drawing/drawing/BlendMode}:C{@ohos/graphics/drawing/drawing/ColorFilter}",
            reinterpret_cast<void*>(CreateBlendModeColorFilter) },
        ani_native_function { "createBlendModeColorFilter",
            "X{C{@ohos/graphics/common2D/common2D/Color}C{std.core.Int}}"
            "C{@ohos/graphics/drawing/drawing/BlendMode}:C{@ohos/graphics/drawing/drawing/ColorFilter}",
            reinterpret_cast<void*>(CreateBlendModeColorFilterWithNumber) },
        ani_native_function { "colorFilterTransferStaticNative", nullptr,
            reinterpret_cast<void*>(ColorFilterTransferStatic) },
        ani_native_function { "getColorFilterAddr", nullptr, reinterpret_cast<void*>(GetColorFilterAddr) },
        ani_native_function { "createMatrixColorFilter", nullptr, reinterpret_cast<void*>(CreateMatrixColorFilter) },
        ani_native_function { "createComposeColorFilter", nullptr, reinterpret_cast<void*>(CreateComposeColorFilter) },
        ani_native_function { "createLinearToSRGBGamma", nullptr, reinterpret_cast<void*>(CreateLinearToSRGBGamma) },
        ani_native_function { "createLumaColorFilter", nullptr, reinterpret_cast<void*>(CreateLumaColorFilter) },
        ani_native_function { "createSRGBGammaToLinear", nullptr, reinterpret_cast<void*>(CreateSRGBGammaToLinear) },
        // ani_native_function { "createLightingColorFilter",
        //     "L@ohos/graphics/common2D/common2D/Color;L@ohos/graphics/common2D/common2D/Color;:"
        //     "L@ohos/graphics/drawing/drawing/ColorFilter;",
        //     reinterpret_cast<void*>(CreateLightingColorFilterWithColor) },
        // ani_native_function { "createLightingColorFilter", "DD:L@ohos/graphics/drawing/drawing/ColorFilter;",
        //     reinterpret_cast<void*>(CreateLightingColorFilter) },
    };

    ret = env->Class_BindStaticNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s ret: %{public}d", ANI_CLASS_COLORFILTER_NAME, ret);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}


AniColorFilter::~AniColorFilter()
{
    colorFilter_ = nullptr;
}

ani_object AniColorFilter::CreateBlendModeColorFilter(
    ani_env* env, [[maybe_unused]] ani_object obj, ani_object objColor, ani_enum_item aniBlendMode)
{
    ColorQuad color;
    if (!GetColorQuadFromColorObj(env, objColor, color)) {
        ROSEN_LOGE("AniColorFilter::CreateBlendModeColorFilter failed cause by colorObj");
        // message length must be a multiple of 4, for example 16, 20, etc
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid objColor params.");
        return CreateAniUndefined(env);
    }

    ani_int blendMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniBlendMode, &blendMode)) {
        ROSEN_LOGE("AniColorFilter::CreateBlendModeColorFilter failed cause by blendMode");
        // message length must be a multiple of 4, for example 16, 20, etc
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid blendMode params.");
        return CreateAniUndefined(env);
    }

    AniColorFilter* colorFilter = new AniColorFilter(
        ColorFilter::CreateBlendModeColorFilter(color, static_cast<BlendMode>(blendMode)));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateBlendModeColorFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateBlendModeColorFilterWithNumber(
    ani_env* env, [[maybe_unused]] ani_object obj, ani_object objColor, ani_enum_item aniBlendMode)
{
    ColorQuad color;
    if (!GetColorQuadFromParam(env, objColor, color)) {
        ROSEN_LOGE("AniColorFilter::CreateBlendModeColorFilterWithNumber failed cause by colorObj");
        // message length must be a multiple of 4, for example 16, 20, etc
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid params.");
        return CreateAniUndefined(env);
    }

    ani_int blendMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniBlendMode, &blendMode)) {
        ROSEN_LOGE("AniColorFilter::CreateBlendModeColorFilterWithNumber failed cause by blendMode");
        // message length must be a multiple of 4, for example 16, 20, etc
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid params.");
        return CreateAniUndefined(env);
    }

    AniColorFilter* colorFilter = new AniColorFilter(
        ColorFilter::CreateBlendModeColorFilter(color, static_cast<BlendMode>(blendMode)));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateBlendModeColorFilterWithNumber failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::ColorFilterTransferStatic(ani_env* env, [[maybe_unused]]ani_object obj, ani_object input)
{
    void* unwrapResult = nullptr;
    bool success = arkts_esvalue_unwrap(env, input, &unwrapResult);
    if (!success) {
        ROSEN_LOGE("AniColorFilter::ColorFilterTransferStatic failed to unwrap");
        return nullptr;
    }
    if (unwrapResult == nullptr) {
        ROSEN_LOGE("AniColorFilter::ColorFilterTransferStatic unwrapResult is null");
        return nullptr;
    }
    auto jsColorFilter = reinterpret_cast<JsColorFilter*>(unwrapResult);
    if (jsColorFilter->GetColorFilterPtr() == nullptr) {
        ROSEN_LOGE("AniColorFilter::ColorFilterTransferStatic jsColorFilter is null");
        return nullptr;
    }

    auto aniColorFilter = new AniColorFilter(jsColorFilter->GetColorFilterPtr());
    ani_object aniColorFilterObj = CreateAniObject(env, ANI_CLASS_COLORFILTER_NAME, nullptr);
    if (ANI_OK != env->Object_SetFieldByName_Long(aniColorFilterObj,
        NATIVE_OBJ, reinterpret_cast<ani_long>(aniColorFilter))) {
        ROSEN_LOGE("AniColorFilter::ColorFilterTransferStatic failed create aniColorFilter");
        delete aniColorFilter;
        return nullptr;
    }
    return aniColorFilterObj;
}

ani_long AniColorFilter::GetColorFilterAddr(ani_env* env, [[maybe_unused]]ani_object obj, ani_object input)
{
    auto aniColorFilter = GetNativeFromObj<AniColorFilter>(env, input);
    if (aniColorFilter == nullptr || aniColorFilter->GetColorFilter() == nullptr) {
        ROSEN_LOGE("AniColorFilter::GetColorFilterAddr aniColorFilter is null");
        return 0;
    }
    
    return reinterpret_cast<ani_long>(aniColorFilter->GetColorFilterPtrAddr());
}

std::shared_ptr<ColorFilter>* AniColorFilter::GetColorFilterPtrAddr()
{
    return &colorFilter_;
}

ani_object AniColorFilter::CreateLightingColorFilterWithColor(
    ani_env* env, [[maybe_unused]]ani_object obj, ani_object aniMultiplyColorObj, ani_object aniAddColorObj)
{
    Drawing::ColorQuad multiplyColor;
    if (!GetColorQuadFromColorObj(env, aniMultiplyColorObj, multiplyColor)) {
        ROSEN_LOGE("AniColorFilter::CreateLightingColorFilterWithColor failed cause by aniMultiplyColorObj");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }

    Drawing::ColorQuad addColor;
    if (!GetColorQuadFromColorObj(env, aniAddColorObj, addColor)) {
        ROSEN_LOGE("AniColorFilter::CreateLightingColorFilterWithColor failed cause by aniAddColorObj");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    AniColorFilter* colorFilter = new AniColorFilter(
        ColorFilter::CreateLightingColorFilter(multiplyColor, addColor));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniImageFilter::CreateLightingColorFilterWithColor failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateLightingColorFilter(
    ani_env* env, [[maybe_unused]]ani_object obj, ani_double multiplyColor, ani_double addColor)
{
    AniColorFilter* colorFilter = new AniColorFilter(
        ColorFilter::CreateLightingColorFilter(multiplyColor, addColor));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateLightingColorFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateMatrixColorFilter(
    ani_env* env, [[maybe_unused]]ani_object obj, ani_object aniMatrixArrayObj)
{
    ani_int aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Int(aniMatrixArrayObj, "length", &aniLength)) {
        ROSEN_LOGE("AniColorFilter::CreateMatrixColorFilter aniMatrixArrayObj are invalid");
        AniThrowError(env, "Invalid param.");
        return CreateAniUndefined(env);
    }
    uint32_t arraySize = aniLength;
    if (arraySize == 0) {
        ROSEN_LOGD("AniColorFilter::CreateMatrixColorFilter aniMatrixArrayObj size is empty.");
        AniThrowError(env, "Invalid param.");
        return CreateAniUndefined(env);
    }
    auto matrixArray = new (std::nothrow) float[arraySize];
    if (!matrixArray) {
        ROSEN_LOGE("AniColorFilter::CreateMatrixColorFilter create array with size of matrixArray failed");
        AniThrowError(env, "Size of matrixArray exceed memory limit.");
        return CreateAniUndefined(env);
    }
    for (uint32_t i = 0; i < arraySize; i++) {
        ani_double value;
        ani_ref valueRef;
        if (ANI_OK !=  env->Object_CallMethodByName_Ref(
            aniMatrixArrayObj, "$_get", "I:Lstd/core/Object;", &valueRef, (ani_int)i) ||
            ANI_OK !=  env->Object_CallMethodByName_Double(
                static_cast<ani_object>(valueRef), "unboxed", ":D", &value)) {
            delete []matrixArray;
            AniThrowError(env, "Incorrect DrawPixelMapMesh parameter vertex type.");
            return CreateAniUndefined(env);
        }
        matrixArray[i] = value;
    }
    Drawing::ColorMatrix matrix;
    matrix.SetArray(matrixArray);
    AniColorFilter* colorFilter = new AniColorFilter(ColorFilter::CreateMatrixColorFilter(matrix));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateMatrixColorFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateComposeColorFilter(
    ani_env* env, [[maybe_unused]] ani_object obj, ani_object aniOuterColorFilterObj, ani_object aniInnerColorFilterObj)
{
    auto aniOuterColorFilter = GetNativeFromObj<AniColorFilter>(env, aniOuterColorFilterObj);
    if (aniOuterColorFilter == nullptr) {
        AniThrowError(env, "AniColorFilter::CreateComposeColorFilter aniOuterColorFilterObj invalid params.");
        return CreateAniUndefined(env);
    }
    auto aniInnerColorFilter = GetNativeFromObj<AniColorFilter>(env, aniInnerColorFilterObj);
    if (aniOuterColorFilter == nullptr) {
        AniThrowError(env, "AniColorFilter::CreateComposeColorFilter aniInnerColorFilterObj invalid params.");
        return CreateAniUndefined(env);
    }
    AniColorFilter* colorFilter = new AniColorFilter(ColorFilter::CreateComposeColorFilter(
        *(aniOuterColorFilter->GetColorFilter()), *(aniInnerColorFilter->GetColorFilter())));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateMatrixColorFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateLinearToSRGBGamma(ani_env* env, [[maybe_unused]] ani_object obj)
{
    AniColorFilter* colorFilter = new AniColorFilter(ColorFilter::CreateLinearToSrgbGamma());
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateLinearToSRGBGamma failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateLumaColorFilter(ani_env* env, [[maybe_unused]] ani_object obj)
{
    AniColorFilter* colorFilter = new AniColorFilter(ColorFilter::CreateLumaColorFilter());
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateLinearToSRGBGamma failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniColorFilter::CreateSRGBGammaToLinear(ani_env* env, [[maybe_unused]] ani_object obj)
{
    AniColorFilter* colorFilter = new AniColorFilter(ColorFilter::CreateSrgbGammaToLinear());
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_COLORFILTER_NAME, colorFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete colorFilter;
        ROSEN_LOGE("AniColorFilter::CreateSRGBGammaToLinear failed cause aniObj is undefined");
    }
    return aniObj;
}

std::shared_ptr<ColorFilter> AniColorFilter::GetColorFilter()
{
    return colorFilter_;
}
} // namespace Drawing
} // namespace OHOS::Rosen
