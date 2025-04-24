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

#include "ani_brush.h"
#include <cstdint>

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_BRUSH_NAME = "L@ohos/graphics/drawing/drawing/Brush;";

ani_status AniBrush::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_BRUSH_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_BRUSH_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "nativeConstructor", ":V", reinterpret_cast<void*>(Constructor) },
        ani_native_function { "nativeConstructorWithBrush", "L@ohos/graphics/drawing/drawing/Brush;:V",
            reinterpret_cast<void*>(ConstructorBrush) },
        ani_native_function { "setBlendMode", "L@ohos/graphics/drawing/drawing/BlendMode;:V",
            reinterpret_cast<void*>(SetBlendMode) },
        ani_native_function { "reset", ":V", reinterpret_cast<void*>(Reset) },
        ani_native_function { "setColorFilter", "L@ohos/graphics/drawing/drawing/BlendMode;:V", reinterpret_cast<void*>(Reset) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_BRUSH_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

void AniBrush::Constructor(ani_env* env, ani_object obj)
{
    AniBrush* aniBrush = new AniBrush();
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(aniBrush))) {
        ROSEN_LOGE("AniBrush::Constructor failed create aniBrush");
        return;
    }
}

void AniBrush::ConstructorBrush(ani_env* env, ani_object obj, ani_object aniBrushObj)
{
    auto aniBrush = GetNativeFromObj<AniBrush>(env, aniBrushObj);
    if (aniBrush == nullptr || aniBrush->GetBrush() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }
    Brush* brush = aniBrush->GetBrush();
    AniBrush* newAniBrush = new AniBrush(*brush);
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(newAniBrush))) {
        ROSEN_LOGE("AniBrush::Constructor failed create aniBrush");
        return;
    }
}

AniBrush::AniBrush()
{
    brush_ = new Brush();
}

AniBrush::AniBrush(const Brush& brush)
{
    brush_ = new Brush(brush);
}

AniBrush::~AniBrush()
{
    delete brush_;
    brush_ = nullptr;
}

void AniBrush::SetBlendMode(ani_env* env, ani_object obj, ani_enum_item aniBlendMode)
{
    auto aniBrush = GetNativeFromObj<AniBrush>(env, obj);
    if (aniBrush == nullptr || aniBrush->GetBrush() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }
    Brush* brush = aniBrush->GetBrush();
    ani_int blendMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniBlendMode, &blendMode)) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    // GET_ENUM_PARAM(ARGC_ZERO, mode, 0, static_cast<int32_t>(BlendMode::LUMINOSITY));

    brush->SetBlendMode(static_cast<BlendMode>(blendMode));
}

void AniBrush::Reset(ani_env* env, ani_object obj)
{
    auto aniBrush = GetNativeFromObj<AniBrush>(env, obj);
    if (aniBrush == nullptr || aniBrush->GetBrush() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }
    Brush* brush = aniBrush->GetBrush();
    brush->Reset();
}

void AniBrush::SetColorFilter(ani_env env, ani_object obj, ani_object objColorFilter)
{
    auto aniBrush = GetNativeFromObj<AniBrush>(env, obj);
    if (aniBrush == nullptr || aniBrush->GetBrush() == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    auto aniColorFilter = GetNativeFromObj<aniColorFilter>(env, objColorFilter);
    if (aniColorFilter == nullptr || aniColorFilter->GetFilter() == nullptr) {
        ROSEN_LOGE("AniBrush::SetColorFilter colorFilter is nullptr");
        AniThrowError(env, "Invalid params.");
        return;
    }

    Filter filter = aniBrush->GetBrush()->GetFilter();
    filter.SetColorFilter(aniColorFilter->GetColorFilter());
    aniBrush->GetBrush()->SetFilter(filter);
}

Brush* AniBrush::GetBrush()
{
    return brush_;
}
} // namespace Drawing
} // namespace OHOS::Rosen
