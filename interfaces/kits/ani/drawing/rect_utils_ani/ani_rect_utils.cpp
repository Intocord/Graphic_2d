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

#include "ani_rect_utils.h"

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_RECT_UTILS_NAME = "L@ohos/graphics/drawing/drawing/RectUtils;";

ani_status AniRectUtils::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_RECT_UTILS_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_RECT_UTILS_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "sort", nullptr, reinterpret_cast<void*>(Sort) },
        ani_native_function { "createRect", nullptr,
            reinterpret_cast<void*>(CreateRect) },
        ani_native_function { "isEqual", nullptr,
            reinterpret_cast<void*>(IsEqual) },
        ani_native_function { "getHeight", nullptr, reinterpret_cast<void*>(GetHeight) },
        ani_native_function { "getWidth", nullptr, reinterpret_cast<void*>(GetWidth) },
        ani_native_function { "isEmpty", nullptr,
            reinterpret_cast<void*>(IsEmpty) },
        ani_native_function { "intersect", nullptr, reinterpret_cast<void*>(Intersect) },
        ani_native_function { "offset", nullptr, reinterpret_cast<void*>(Offset) },
        ani_native_function { "round", nullptr, reinterpret_cast<void*>(Round) },
        ani_native_function { "join", nullptr, reinterpret_cast<void*>(Join) },
        ani_native_function { "roundOut", nullptr, reinterpret_cast<void*>(RoundOut) },
        ani_native_function { "contains", "L@ohos/graphics/common2D/common2D/Rect;L@ohos/graphics/common2D/common2D/Rect;:Z",
            reinterpret_cast<void*>(Contains) },
        ani_native_function { "inset", "L@ohos/graphics/common2D/common2D/Rect;DDDD:V", 
            reinterpret_cast<void*>(Inset) },
    };

    ret = env->Class_BindStaticNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_RECT_UTILS_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

// void AniRectUtils::Sort(ani_env* env, ani_object obj, ani_object aniRectObj)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return;
//     }
//     drawingRect.Sort();
//     DrawingRectConvertToAniRect(env, aniRectObj, drawingRect);
// }

// ani_object AniRectUtils::CreateRect(ani_env* env, ani_object obj, ani_double left, ani_double top,
//     ani_double right, ani_double bottom)
// {
//     ani_object aniObj = CreateAniObject(env, "L@ohos/graphics/common2D/common2D/Rect;", nullptr);
//     env->Object_SetPropertyByName_Double(aniObj, "left", left);
//     env->Object_SetPropertyByName_Double(aniObj, "top", top);
//     env->Object_SetPropertyByName_Double(aniObj, "right", right);
//     env->Object_SetPropertyByName_Double(aniObj, "bottom", bottom);
//     return aniObj;
// }

// ani_boolean AniRectUtils::IsEqual(ani_env* env, ani_object obj, ani_object aniRectObj, ani_object aniOtherRect)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     Drawing::Rect otherRect;
//     if (!GetRectFromAniRectObj(env, aniOtherRect, otherRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     return drawingRect == otherRect;
// }

// ani_double AniRectUtils::GetHeight(ani_env* env, ani_object object, ani_object aniRectObj)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return -1;
//     }
//     return drawingRect.GetHeight();
// }

// ani_double AniRectUtils::GetWidth(ani_env* env, ani_object object, ani_object aniRectObj)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return -1;
//     }
//     return drawingRect.GetWidth();
// }

// ani_boolean AniRectUtils::IsEmpty(ani_env* env, ani_object obj, ani_object aniRectObj)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     return drawingRect.IsEmpty();
// }

// ani_boolean AniRectUtils::Intersect(ani_env* env, ani_object obj, ani_object aniRectObj, ani_object aniOtherRect)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     Drawing::Rect otherRect;
//     if (!GetRectFromAniRectObj(env, aniOtherRect, otherRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     bool isIntersect = drawingRect.Intersect(otherRect);
//     if (isIntersect) {
//         DrawingRectConvertToAniRect(env, aniRectObj, drawingRect);
//     }
//     return isIntersect;
// }

// void AniRectUtils::Offset(ani_env* env, ani_object obj, ani_object aniRectObj, ani_double dx, ani_double dy)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return;
//     }
//     drawingRect.Offset(dx, dy);
//     DrawingRectConvertToAniRect(env, aniRectObj, drawingRect);
// }

// void AniRectUtils::Round(ani_env* env, ani_object obj, ani_object aniRectObj)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return;
//     }
//     drawingRect.Round();
//     DrawingRectConvertToAniRect(env, aniRectObj, drawingRect);
// }

// ani_boolean AniRectUtils::Join(ani_env* env, ani_object obj, ani_object aniRectObj, ani_object aniOtherRect)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     Drawing::Rect otherRect;
//     if (!GetRectFromAniRectObj(env, aniOtherRect, otherRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return false;
//     }
//     bool isJoin = drawingRect.Join(otherRect);
//     if (isJoin) {
//         DrawingRectConvertToAniRect(env, aniRectObj, drawingRect);
//     }
//     return isJoin;
// }

// ani_object AniRectUtils::RoundOut(ani_env* env, ani_object obj, ani_object aniRectObj)
// {
//     Drawing::Rect drawingRect;
//     if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
//         AniThrowError(env, "Invalid params. ");
//         return CreateAniUndefined(env);
//     }
//     Drawing::Rect rect = drawingRect.RoundOut();
//     ani_object aniObj = CreateAniObject(env, "L@ohos/graphics/common2D/common2D/Rect;", nullptr);
//     env->Object_SetPropertyByName_Double(aniObj, "left", rect.GetLeft());
//     env->Object_SetPropertyByName_Double(aniObj, "top", rect.GetTop());
//     env->Object_SetPropertyByName_Double(aniObj, "right", rect.GetRight());
//     env->Object_SetPropertyByName_Double(aniObj, "bottom", rect.GetBottom());
//     return aniObj;
// }

ani_boolean AniRectUtils::Contains(ani_env* env, ani_object obj, ani_object aniRectObj, ani_object aniOtherRect)
{
    Drawing::Rect drawingRect;
    if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
        AniThrowError(env, "Invalid params. ");
        return false;
    }
    Drawing::Rect otherRect;
    if (!GetRectFromAniRectObj(env, aniOtherRect, otherRect)) {
        AniThrowError(env, "Invalid params. ");
        return false;
    }
    bool isContains = drawingRect.Contains(otherRect);
    return isContains;
}

void AniRectUtils::Inset(ani_env* env, ani_object obj, ani_object aniRectObj, double left, double top, double right, double bottom)
{
    Drawing::Rect drawingRect;
    if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
        AniThrowError(env, "Invalid params. ");
        return false;
    }

    float originalLeft = drawingRect.GetLeft();
    float originalTop = drawingRect.GetTop();
    float originalRight = drawingRect.GetRight();
    float originalBottom = drawingRect.GetBottom();
    drawingRect.SetLeft(originalLeft + left);
    drawingRect.SetTop(originalTop + top);
    drawingRect.SetRight(originalRight + right);
    drawingRect.SetBottom(originalBottom + bottom);
}
} // namespace Drawing
} // namespace OHOS::Rosen