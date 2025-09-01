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

#include "ani_image_filter.h"
#include "effect/color_filter.h"
#include "color_filter_ani/ani_color_filter.h"

namespace OHOS::Rosen {
namespace Drawing {

const char* ANI_CLASS_IMAGEFILTER_NAME = "L@ohos/graphics/drawing/drawing/ImageFilter;";

ani_status AniImageFilter::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_IMAGEFILTER_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_IMAGEFILTER_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "createBlendModeImageFilter", nullptr,
            reinterpret_cast<void*>(CreateBlendModeImageFilter) },
        ani_native_function { "createComposeImageFilter", nullptr, reinterpret_cast<void*>(CreateComposeImageFilter) },
        ani_native_function { "createOffsetImageFilter", nullptr, reinterpret_cast<void*>(CreateOffsetImageFilter) },
        // ani_native_function { "createShaderImageFilter", nullptr, reinterpret_cast<void*>(CreateShaderImageFilter) },
        ani_native_function { "createFromColorFilter", nullptr, reinterpret_cast<void*>(CreateFromColorFilter) },
        ani_native_function { "createBlurImageFilter", nullptr, reinterpret_cast<void*>(CreateBlurImageFilter) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_IMAGEFILTER_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

ani_object AniImageFilter::CreateBlendModeImageFilter(ani_env* env, [[maybe_unused]]ani_object obj,
    ani_enum_item aniBlendMode, ani_object aniSrcImageFilterObj, ani_object aniForegroundImageFilterObj)
{
    ani_int blendMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniBlendMode, &blendMode)) {
        ROSEN_LOGE("AniImageFilter::CreateBlendModeImageFilter failed cause by aniBlendMode");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    auto aniSrcImageFilter = GetNativeFromObj<AniImageFilter>(env, aniSrcImageFilterObj);
    if (aniSrcImageFilter == nullptr) {
        ROSEN_LOGE("AniImageFilter::CreateBlendModeImageFilter failed cause by aniSrcImageFilterObj");
        AniThrowError(env, "aniSrcImageFilterObj invalid params.");
        return CreateAniUndefined(env);
    }
    auto aniForegroundImageFilter = GetNativeFromObj<AniImageFilter>(env, aniForegroundImageFilterObj);
    if (aniForegroundImageFilter == nullptr) {
        ROSEN_LOGE("AniImageFilter::CreateBlendModeImageFilter failed cause by aniForegroundImageFilterObj");
        AniThrowError(env, "aniForegroundImageFilterObj invalid params.");
        return CreateAniUndefined(env);
    }

    AniImageFilter* imageFilter = new AniImageFilter(ImageFilter::CreateBlendImageFilter(
    static_cast<BlendMode>(blendMode), aniSrcImageFilter->GetImageFilter(),
    aniForegroundImageFilter->GetImageFilter()));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_IMAGEFILTER_NAME, imageFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete imageFilter;
        ROSEN_LOGE("AniImageFilter::CreateBlendModeImageFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniImageFilter::CreateComposeImageFilter(
    ani_env* env, [[maybe_unused]]ani_object obj, ani_object aniOuterImageFilterObj, ani_object aniInnerImageFilterObj)
{
    auto aniOuterImageFilter = GetNativeFromObj<AniImageFilter>(env, aniOuterImageFilterObj);
    if (aniOuterImageFilter == nullptr) {
        ROSEN_LOGE("AniImageFilter::CreateComposeImageFilter failed cause by aniOuterImageFilterObj.");
        AniThrowError(env, "aniOuterImageFilterObj invalid params.");
        return CreateAniUndefined(env);
    }
    auto aniInnerImageFilter = GetNativeFromObj<AniImageFilter>(env, aniInnerImageFilterObj);
    if (aniInnerImageFilter == nullptr) {
        ROSEN_LOGE("AniImageFilter::CreateComposeImageFilter failed cause by aniInnerImageFilterObj.");
        AniThrowError(env, "aniInnerImageFilterObj invalid params.");
        return CreateAniUndefined(env);
    }
    AniImageFilter* imageFilter = new AniImageFilter(ImageFilter::CreateComposeImageFilter(
        aniOuterImageFilter->GetImageFilter(), aniInnerImageFilter->GetImageFilter()));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_IMAGEFILTER_NAME, imageFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete imageFilter;
        ROSEN_LOGE("AniImageFilter::CreateComposeImageFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniImageFilter::CreateOffsetImageFilter(ani_env* env, [[maybe_unused]]ani_object obj, ani_double dx,
    ani_double dy, ani_object aniInputImageFilterObj, ani_object aniCropRectObj)
{
    ani_boolean isImageFilterNull;
    ani_boolean isImageFilterUndefined;
    env->Reference_IsNull(aniInputImageFilterObj, &isImageFilterNull);
    env->Reference_IsUndefined(aniInputImageFilterObj, &isImageFilterUndefined);
    AniImageFilter* aniInputImageFilter = nullptr;
    if (isImageFilterUndefined) {
        ROSEN_LOGE("AniImageFilter::CreateOffsetImageFilter aniInputImageFilterObj is undefined.");
        AniThrowError(env, "invalid params.");
        return CreateAniUndefined(env);
    }
    if (!isImageFilterNull && !isImageFilterUndefined) {
        aniInputImageFilter = GetNativeFromObj<AniImageFilter>(env, aniInputImageFilterObj);
        if (aniInputImageFilter == nullptr) {
            ROSEN_LOGE("AniImageFilter::CreateOffsetImageFilter failed cause by aniInputImageFilterObj.");
            AniThrowError(env, "invalid params.");
            return CreateAniUndefined(env);
        }
    }

    ani_boolean isCropRectNull;
    ani_boolean isCropRectUndefined;
    env->Reference_IsNull(aniCropRectObj, &isCropRectNull);
    env->Reference_IsUndefined(aniCropRectObj, &isCropRectUndefined);
    if (isCropRectUndefined) {
        ROSEN_LOGE("AniImageFilter::CreateOffsetImageFilter aniCropRectObj is undefined.");
        AniThrowError(env, "invalid params.");
        return CreateAniUndefined(env);
    }
    Drawing::Rect drawingRect = noCropRect;
    if (!isCropRectUndefined && !isCropRectNull) {
        if (!GetRectFromAniRectObj(env, aniCropRectObj, drawingRect)) {
            ROSEN_LOGE("AniImageFilter::CreateOffsetImageFilter get drawingRect failed");
            AniThrowError(env, "Invalid params.");
            return CreateAniUndefined(env);
        }
    }
    AniImageFilter* imageFilter = new AniImageFilter(ImageFilter::CreateOffsetImageFilter(
            dx, dy, aniInputImageFilter ? aniInputImageFilter->GetImageFilter() : nullptr, drawingRect));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_IMAGEFILTER_NAME, imageFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete imageFilter;
        ROSEN_LOGE("AniImageFilter::CreateOffsetImageFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

// ani_object AniImageFilter::CreateShaderImageFilter(
//     ani_env* env, [[maybe_unused]]ani_object obj, ani_object aniShaderEffectObj, ani_object aniCropRectObj)
// {
//     auto aniShaderEffect = GetNativeFromObj<AniShaderEffect>(env, aniShaderEffectObj);
//     if (aniShaderEffect == nullptr) {
//         ROSEN_LOGE("AniImageFilter::CreateShaderImageFilter failed cause by aniShaderEffectObj.");
//         AniThrowError(env, "invalid params.");
//         return CreateAniUndefined(env);
//     }
//     ani_boolean isNull;
//     ani_boolean isUndefined;
//     env->Reference_IsNull(aniCropRectObj, &isNull);
//     env->Reference_IsUndefined(aniCropRectObj, &isNull);
//     if (isUndefined) {
//         ROSEN_LOGE("AniImageFilter::CreateShaderImageFilter aniCropRectObj is undefined.");
//         AniThrowError(env, "invalid params.");
//         return CreateAniUndefined(env);
//     }
//     Drawing::Rect drawingRect = noCropRect;
//     if (!Reference_IsUndefined && !isNull) {
//         if (!GetRectFromAniRectObj(env, aniCropRectObj, drawingRect)) {
//             ROSEN_LOGE("AniImageFilter::CreateShaderImageFilter get drawingRect failed");
//             AniThrowError(env, "Invalid params.");
//             return CreateAniUndefined(env);
//         }
//     }
//     AniImageFilter* imageFilter = new AniImageFilter(ImageFilter::CreateShaderImageFilter(
//         aniShaderEffect->GetShaderEffect(), drawingRect));
//     ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_IMAGEFILTER_NAME, imageFilter);
//     ani_boolean isUndefined;
//     env->Reference_IsUndefined(aniObj, &isUndefined);
//     if (isUndefined) {
//         delete imageFilter;
//         ROSEN_LOGE("AniImageFilter::CreateShaderImageFilter failed cause aniObj is undefined");
//     }
//     return aniObj;
// }

ani_object AniImageFilter::CreateFromColorFilter(
    ani_env* env, [[maybe_unused]]ani_object obj, ani_object aniColorFilterObj, ani_object aniImageFilterObj)
{
    auto aniColorFilter = GetNativeFromObj<AniColorFilter>(env, aniColorFilterObj);
    if (aniColorFilter == nullptr) {
        ROSEN_LOGE("AniImageFilter::CreateFromColorFilter failed cause by aniColorFilterObj.");
        AniThrowError(env, "aniColorFilterObj invalid params.");
        return CreateAniUndefined(env);
    }

    ani_boolean isImageFilterNull;
    ani_boolean isImageFilterUndefined;
    env->Reference_IsNull(aniImageFilterObj, &isImageFilterNull);
    env->Reference_IsUndefined(aniImageFilterObj, &isImageFilterUndefined);
    AniImageFilter* aniImageFilter = nullptr;
    if (isImageFilterUndefined) {
        ROSEN_LOGE("AniImageFilter::CreateFromColorFilter aniImageFilterObj is undefined.");
        AniThrowError(env, "invalid params.");
        return CreateAniUndefined(env);
    }
    if (!isImageFilterNull && !isImageFilterUndefined) {
        aniImageFilter = GetNativeFromObj<AniImageFilter>(env, aniImageFilterObj);
        if (aniImageFilter == nullptr) {
            ROSEN_LOGE("AniImageFilter::CreateFromColorFilter failed cause by aniImageFilter.");
            AniThrowError(env, "invalid params.");
            return CreateAniUndefined(env);
        }
    }
    AniImageFilter* imageFilter = new AniImageFilter(ImageFilter::CreateColorFilterImageFilter(
        *(aniColorFilter->GetColorFilter()), aniImageFilter ? aniImageFilter->GetImageFilter() : nullptr));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_IMAGEFILTER_NAME, imageFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete imageFilter;
        ROSEN_LOGE("AniImageFilter::CreateFromColorFilter failed cause aniObj is undefined");
    }
    return aniObj;

}

ani_object AniImageFilter::CreateBlurImageFilter(ani_env* env, [[maybe_unused]]ani_object obj,
    ani_double sigmaX, ani_double sigmaY, ani_enum_item aniTileMode, ani_object aniImageFilterObj)
{
    ani_boolean isImageFilterNull;
    ani_boolean isImageFilterUndefined;
    env->Reference_IsNull(aniImageFilterObj, &isImageFilterNull);
    env->Reference_IsUndefined(aniImageFilterObj, &isImageFilterUndefined);
    AniImageFilter* aniImageFilter = nullptr;
    if (isImageFilterUndefined) {
        ROSEN_LOGE("AniImageFilter::CreateBlurImageFilter aniImageFilterObj is undefined.");
        AniThrowError(env, "invalid params.");
        return CreateAniUndefined(env);
    }
    if (!isImageFilterNull && !isImageFilterUndefined) {
        aniImageFilter = GetNativeFromObj<AniImageFilter>(env, aniImageFilterObj);
        if (aniImageFilter == nullptr) {
            ROSEN_LOGE("AniImageFilter::CreateBlurImageFilter failed cause by aniImageFilter.");
            AniThrowError(env, "invalid params.");
            return CreateAniUndefined(env);
        }
    }
    ani_int tMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniTileMode, &tMode)) {
        ROSEN_LOGE("AniImageFilter::CreateBlurImageFilter failed cause by aniTileMode");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }

    AniImageFilter* imageFilter = new AniImageFilter(ImageFilter::CreateBlurImageFilter(
        sigmaX, sigmaY, static_cast<TileMode>(tMode),
        aniImageFilter ? aniImageFilter->GetImageFilter() : nullptr, ImageBlurType::GAUSS));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_IMAGEFILTER_NAME, imageFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete imageFilter;
        ROSEN_LOGE("AniImageFilter::CreateBlurImageFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

AniImageFilter::~AniImageFilter()
{
    imageFilter_ = nullptr;
}

std::shared_ptr<ImageFilter> AniImageFilter::GetImageFilter()
{
    return imageFilter_;
}
} // namespace Drawing
} // namespace OHOS::Rosen
