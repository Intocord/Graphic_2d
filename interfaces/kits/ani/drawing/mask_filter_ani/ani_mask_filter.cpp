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

#include "ani_mask_filter.h"

#include "interop_js/arkts_esvalue.h"
#include "interop_js/arkts_interop_js_api.h"
#include "interop_js/hybridgref_ani.h"
#include "interop_js/hybridgref_napi.h"
#include "drawing/mask_filter_napi/js_mask_filter.h"

namespace OHOS::Rosen {
namespace Drawing {

const char* ANI_CLASS_MASKFILTER_NAME = "@ohos.graphics.drawing.drawing.MaskFilter";

ani_status AniMaskFilter::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_MASKFILTER_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_MASKFILTER_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "createBlurMaskFilter", nullptr, reinterpret_cast<void*>(CreateBlurMaskFilter) },
        ani_native_function { "maskFilterTransferStaticNative", nullptr,
            reinterpret_cast<void*>(MaskFilterTransferStatic) },
        ani_native_function { "getMaskFilterAddr", nullptr, reinterpret_cast<void*>(GetMaskFilterAddr) },
    };

    ret = env->Class_BindStaticNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_MASKFILTER_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

ani_object AniMaskFilter::MaskFilterTransferStatic(ani_env* env, [[maybe_unused]]ani_object obj, ani_object input)
{
    void* unwrapResult = nullptr;
    bool success = arkts_esvalue_unwrap(env, input, &unwrapResult);
    if (!success) {
        ROSEN_LOGE("MaskFilterTransferStatic failed to unwrap");
        return nullptr;
    }
    if (unwrapResult == nullptr) {
        ROSEN_LOGE("MaskFilterTransferStatic unwrapResult is null");
        return nullptr;
    }
    JsMaskFilter* jsMaskFilter = reinterpret_cast<JsMaskFilter*>(unwrapResult);
    if (jsMaskFilter->GetMaskFilterPtr() == nullptr) {
        ROSEN_LOGE("MaskFilterTransferStatic jsMaskFilter is null");
        return nullptr;
    }

    AniMaskFilter* aniMaskFilter = new AniMaskFilter(jsMaskFilter->GetMaskFilterPtr());
    ani_object aniMaskFilterObj = CreateAniObject(env, ANI_CLASS_MASKFILTER_NAME, nullptr);
    if (ANI_OK != env->Object_SetFieldByName_Long(aniMaskFilterObj, NATIVE_OBJ,
        reinterpret_cast<ani_long>(aniMaskFilter))) {
        ROSEN_LOGE("MaskFilterTransferStatic failed create aniMaskFilter");
        delete aniMaskFilter;
        return nullptr;
    }
    return aniMaskFilterObj;
}

ani_long AniMaskFilter::GetMaskFilterAddr(ani_env* env, [[maybe_unused]]ani_object obj, ani_object input)
{
    auto aniMaskFilter = GetNativeFromObj<AniMaskFilter>(env, input);
    if (aniMaskFilter == nullptr || aniMaskFilter->GetMaskFilter() == nullptr) {
        ROSEN_LOGE("GetMaskFilterAddr aniMaskFilter is null");
        return 0;
    }
    return reinterpret_cast<ani_long>(aniMaskFilter->GetMaskFilterPtrAddr());
}

std::shared_ptr<MaskFilter>* AniMaskFilter::GetMaskFilterPtrAddr()
{
    return &maskFilter_;
}

ani_object AniMaskFilter::CreateBlurMaskFilter(
    ani_env* env, [[maybe_unused]]ani_object obj, ani_enum_item aniBlurType, ani_double sigma)
{
    ani_int blurType;
    ani_status ret = env->EnumItem_GetValue_Int(aniBlurType, &blurType);
    if (ret != ANI_OK) {
        ROSEN_LOGE("AniMaskFilter::CreateBlurMaskFilter failed cause by aniBlurType %{public}d", ret);
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid param blurType.");
        return CreateAniUndefined(env);
    }
    AniMaskFilter* maskFilter = new AniMaskFilter(
        MaskFilter::CreateBlurMaskFilter(static_cast<BlurType>(blurType), sigma));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_MASKFILTER_NAME, maskFilter);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete maskFilter;
        ROSEN_LOGE("AniMaskFilter::CreateBlurMaskFilter failed cause aniObj is undefined");
    }
    return aniObj;
}

AniMaskFilter::~AniMaskFilter()
{
    maskFilter_ = nullptr;
}

std::shared_ptr<MaskFilter> AniMaskFilter::GetMaskFilter()
{
    return maskFilter_;
}
} // namespace Drawing
} // namespace OHOS::Rosen
