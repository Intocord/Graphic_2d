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

#include <array>

#include "ani_color_filter.h"
#include "ani_drawing_utils.h"
#include "draw/color.h"

namespace OHOS::Rosen {
namespace Drawing {
const std::string CLASS_NAME = "ColorFilter";
static const std::string COLOR_FILTER_CLS_NAME =
    "L@ohos/graphics/drawing/drawing/ColorFilter;";

ani_object AniColorFilter::Create(ani_env* env, std::string name, const char* signature, ani_long addr)
{
    ani_class cls;
    if (env->FindClass(name.c_str(), &cls) != ANI_OK) {
        DRAWING_LOGE("not found '%{public}s'", name.c_str());
        return {};
    };
    ani_method ctor;
    if (env->Class_FindMethod(cls, "<ctor>", signature, &ctor) != ANI_OK) {
        DRAWING_LOGE("get ctor failed '%{public}s'", name.c_str());
        return {};
    };
    ani_object obj = {};
    if (env->Object_New(cls, ctor, &obj, addr) != ANI_OK) {
        DRAWING_LOGE("create object failed '%{public}s'", name.c_str());
        return obj;
    };
    DRAWING_LOGE("create object success '%{public}s'", name.c_str());
    return obj;
}

AniColorFilter::~AniColorFilter()
{
    m_ColorFilter = nullptr;
}

ani_object AniColorFilter::CreateBlendModeColorFilter(ani_env* env, uint32_t color, ani_enum_item mode)
{

    ani_object result = nullptr;

    ani_int aniMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(mode, &aniMode)) {
        DRAWING_LOGE("Enum_GetEnumItemByIndex FAILD");
        return result;
    }
    
    // ApiColorSpaceType csType = ApiColorSpaceType(intValue);
    // if (!CheckColorSpaceTypeRange(env, csType)) {
    //     return result;
    // }

    std::shared_ptr<ColorFilter> colorFilter = ColorFilter::CreateBlendModeColorFilter(color, BlendMode(aniMode));
    std::unique_ptr<AniColorFilter> aniColorFilter = std::make_unique<AniColorFilter>(colorFilter);
    const char* methodSig = "J:V";
    return AniColorFilter::Create(env, COLOR_FILTER_CLS_NAME, methodSig, reinterpret_cast<ani_long>(aniColorFilter.release()));
}

std::shared_ptr<ColorFilter> AniColorFilter::GetColorFilter()
{
    return m_ColorFilter;
}

ani_status AniColorFilter::Init(ani_env* env)
{
    static const char *className = "L@ohos/graphics/drawing/drawing/ColorFilter;";
    ani_class cls;
    if (ANI_OK != env->FindClass(className, &cls)) {
        DRAWING_LOGE("Not found L@ohos/graphics/drawing/drawing/ColorFilter;");
        return ANI_ERROR;
    }
    std::array methods = {
        ani_native_function {"createBlendModeColorFilter", "DD:L@ohos/graphics/drawing/drawing/ColorFilter;",
            reinterpret_cast<void*>(OHOS::Rosen::Drawing::AniColorFilter::CreateBlendModeColorFilter)},
    };
    ani_status ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ANI_OK != ret) {
        DRAWING_LOGE("[Init] Class_BindNativeMethods failed :%{public}d", ret);
        return ANI_ERROR;
    };
    return ANI_OK;
}
} // namespace Drawing
} // namespace OHOS::Rosen
