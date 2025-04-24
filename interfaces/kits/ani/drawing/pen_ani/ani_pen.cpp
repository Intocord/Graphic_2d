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
#include "ani_pen.h"
#include "color_filter_ani/ani_color_filter.h"


namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_PEN_NAME = "L@ohos/graphics/drawing/drawing/Pen;";

ani_status AniPen::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_PEN_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_PEN_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "nativeConstructor", ":V", reinterpret_cast<void*>(Constructor) },
        ani_native_function { "nativeConstructorWithPen", "L@ohos/graphics/drawing/drawing/Pen;:V",
            reinterpret_cast<void*>(ConstructorWithPen) },
        ani_native_function { "setBlendMode", "L@ohos/graphics/drawing/drawing/BlendMode;:V",
            reinterpret_cast<void*>(SetBlendMode) },
        ani_native_function { "reset", ":V", reinterpret_cast<void*>(Reset) },
        ani_native_function { "setColorFilter", "L@ohos/graphics/drawing/drawing/ColorFilter;:V", reinterpret_cast<void*>(SetColorFilter) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_PEN_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

void AniPen::Constructor(ani_env* env, ani_object obj)
{
    AniPen* aniPen = new AniPen();
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(aniPen))) {
        ROSEN_LOGE("AniPen::Constructor failed create aniPen");
        return;
    }
}

void AniPen::ConstructorWithPen(ani_env* env, ani_object obj, ani_object aniPenObj)
{
    auto aniPen = GetNativeFromObj<AniPen>(env, aniPenObj);
    if (aniPen == nullptr || aniPen->GetPen() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }
    Pen* pen = aniPen->GetPen();
    AniPen* newAniPen = new AniPen(*pen);
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(newAniPen))) {
        ROSEN_LOGE("AniPen::Constructor failed create aniPen");
        return;
    }
}

AniPen::AniPen()
{
    pen_ = new Pen();
}

AniPen::AniPen(const Pen& pen)
{
    pen_ = new Pen(pen);
}

AniPen::~AniPen()
{
    delete pen_;
    pen_ = nullptr;
}

void AniPen::SetBlendMode(ani_env* env, ani_object obj, ani_enum_item aniBlendMode)
{
    auto aniPen = GetNativeFromObj<AniPen>(env, obj);
    if (aniPen == nullptr || aniPen->GetPen() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }
    Pen* pen = aniPen->GetPen();
    ani_int blendMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniBlendMode, &blendMode)) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    pen->SetBlendMode(static_cast<BlendMode>(blendMode));
}

void AniPen::Reset(ani_env* env, ani_object obj)
{
    auto aniPen = GetNativeFromObj<AniPen>(env, obj);
    if (aniPen == nullptr || aniPen->GetPen() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }
    Pen* pen = aniPen->GetPen();
    pen->Reset();
}

void AniPen::SetColorFilter(ani_env* env, ani_object obj, ani_object objColorFilter)
{
    auto aniPen = GetNativeFromObj<AniPen>(env, obj);
    if (aniPen == nullptr || aniPen->GetPen() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    auto aniColorFilter = GetNativeFromObj<AniColorFilter>(env, objColorFilter);
    if (aniColorFilter == nullptr || aniColorFilter->GetColorFilter() == nullptr) {
        ROSEN_LOGE("AniPen::SetColorFilter colorFilter is nullptr");
        AniThrowError(env, "Invalid params.");
        return;
    }

    Filter filter = aniPen->GetPen()->GetFilter();
    filter.SetColorFilter(aniColorFilter->GetColorFilter());
    aniPen->GetPen()->SetFilter(filter);
}

Pen* AniPen::GetPen()
{
    return pen_;
}
} // namespace Drawing
} // namespace OHOS::Rosen
