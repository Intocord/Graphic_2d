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

#include "ani_path_iterator.h"
#include "draw/path.h"
#include "path_ani/ani_path.h"

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_PATH_ITERATOR_NAME = "L@ohos/graphics/drawing/drawing/PathIterator;";

ani_status AniPathIterator::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_PATH_ITERATOR_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_PATH_ITERATOR_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "constructorNative", "L@ohos/graphics/drawing/drawing/Path;:V",
            reinterpret_cast<void*>(ConstructorWithPath) },
        ani_native_function { "next", nullptr, reinterpret_cast<void*>(Next) },
        ani_native_function { "hasNext", nullptr, reinterpret_cast<void*>(HasNext) },
        ani_native_function { "peek", nullptr, reinterpret_cast<void*>(Peek) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_PATH_ITERATOR_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

void AniPathIterator::ConstructorWithPath(ani_env* env, ani_object obj, ani_object aniPathObj)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, aniPathObj);
    if (aniPath == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return;
    }

    AniPathIterator* newAniPathIterator = new AniPathIterator(aniPath->GetPath());
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(newAniPathIterator))) {
        ROSEN_LOGE("AniPathIterator::Constructor failed create AniPathIterator");
        delete newAniPathIterator;
        return;
    }
}

bool GetPointArray(ani_env* env, ani_object obj, ani_object aniPointArray, std::vector<Drawing::Point>& points)
{
    ani_double aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Double(aniPointArray, "length", &aniLength)) {
        ROSEN_LOGE("aniPointsObj are invalid");
        return false;
    }
    uint32_t pointSize = aniLength;
    if (pointSize == 0) {
        ROSEN_LOGE("aniPointArray size is empty.");
        return false;
    }
    points.reserve(pointSize);
    for (uint32_t i = 0; i < pointSize; i++) {
        ani_ref pointRef;
        Drawing::Point point;
        if (ANI_OK != env->Object_CallMethodByName_Ref(
            aniPointArray, "$_get", "I:Lstd/core/Object;", &pointRef, (ani_int)i)) {
            ROSEN_LOGE("aniPointArray get pointRef failed.");
            return false;
        }
        if (!GetPointFromAniPointObj(env, static_cast<ani_object>(pointRef), point)) {
            ROSEN_LOGE("pointRef is invalid");
            return false;
        }
        points.push_back(point);
    }
    return true;
}

Drawing::PathVerb AniPathIterator::NextInternal()
{
    if (done_) {
        return Drawing::PathVerb::DONE;
    }
    Drawing::PathVerb verb = pathIterator_.Next(points_);
    if (verb == Drawing::PathVerb::CONIC) {
        float weight = pathIterator_.ConicWeight();
        points_[MAX_PAIRS_PATHVERB - 1].SetX(weight);
    } else if (verb == Drawing::PathVerb::DONE) {
        done_ = true;
    }
    return verb;
}

PathVerb AniPathIterator::GetReturnVerb(const PathVerb& cachedVerb)
{
    switch (cachedVerb) {
        case PathVerb::MOVE: return PathVerb::MOVE;
        case PathVerb::LINE: return PathVerb::LINE;
        case PathVerb::QUAD: return PathVerb::QUAD;
        case PathVerb::CONIC: return PathVerb::CONIC;
        case PathVerb::CUBIC: return PathVerb::CUBIC;
        case PathVerb::CLOSE: return PathVerb::CLOSE;
        case PathVerb::DONE: return PathVerb::DONE;
        default: return NextInternal();
    }
}

ani_enum_item CreateAniEnum(ani_env* env, const char* enumDescripter, ani_size index)
{
    ani_enum enumType;
    ani_status ret = env->FindEnum(enumDescripter, &enumType);
    if (ret != ANI_OK) {
        ROSEN_LOGE("CreateAniEnum find enum failed.");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return nullptr;
    }
    ani_enum_item enumItem;
    env->Enum_GetEnumItemByIndex(enumType, index, &enumItem);
    return enumItem;
}

ani_object AniPathIterator::OnNext(ani_env* env, ani_object aniPointArray, ani_object aniOffsetObj)
{
    int32_t offset = 0;
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniOffsetObj, &isUndefined);
    if (!isUndefined) {
        ani_double aniOffset = 0;
        if (ANI_OK != env->Object_CallMethodByName_Double(aniOffsetObj, "doubleValue", ":D", &aniOffset)) {
            AniThrowError(env, "offset invalid params.");
            return CreateAniUndefined(env);
        }
        if (static_cast<int32_t>(aniOffset) < 0) {
            ROSEN_LOGE("AniPathIterator::Next offset is incorrect.");
            AniThrowError(env, "offset invalid params.");
            return CreateAniUndefined(env);
        }
        offset = static_cast<int32_t>(aniOffset);
    }
    ani_double aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Double(aniPointArray, "length", &aniLength) ||
        static_cast<uint32_t>(aniLength) < offset + MAX_PAIRS_PATHVERB) {
        ROSEN_LOGE("AniPathIterator::Next array size is incorrect.");
        AniThrowError(env, "Invalid params."); 
        return CreateAniUndefined(env);
    }

    PathVerb returnVerb = GetReturnVerb(verb_);
    verb_ = PathVerb::UNINIT;

    for (uint32_t i = 0; i < MAX_PAIRS_PATHVERB; i++) {
        ani_object aniPointObj = CreateAniObject(env, "L@ohos/graphics/common2D/common2D/Point;", nullptr, nullptr);
        if ((env->Object_SetPropertyByName_Double(aniPointObj, "x", ani_double(points_[i].GetX())) != ANI_OK) ||
            (env->Object_SetPropertyByName_Double(aniPointObj, "y", ani_double(points_[i].GetY())) != ANI_OK)) {
            ROSEN_LOGE("AniPathIterator::Next Set aniPointObj from point failed.");
            return CreateAniUndefined(env);
        }

        if (ANI_OK != env->Object_CallMethodByName_Void(
            aniPointArray, "$_set", "ILstd/core/Object;:V", i + offset, aniPointObj)) {
            ROSEN_LOGE("AniPathIterator::Next SObject_CallMethodByName_Void  $_set Faild ");
            return CreateAniUndefined(env);
        }
    }
    return CreateAniEnum(env, "L@ohos/graphics/drawing/PathIteratorVerb;", static_cast<int>(returnVerb));
}

ani_object AniPathIterator::Next(ani_env* env, ani_object obj, ani_object aniPointArray, ani_object aniOffsetObj)
{
    auto aniPathIterator = GetNativeFromObj<AniPathIterator>(env, obj);
    if (aniPathIterator == nullptr) {
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    return aniPathIterator->OnNext(env, aniPointArray, aniOffsetObj);
}

ani_boolean AniPathIterator::OnHasNext(ani_env* env)
{
    if (verb_ == PathVerb::UNINIT) {
        verb_ = NextInternal();
    }
    return verb_ != PathVerb::DONE;
}

ani_boolean AniPathIterator::HasNext(ani_env* env, ani_object obj)
{
    auto aniPathIterator = GetNativeFromObj<AniPathIterator>(env, obj);
    if (aniPathIterator == nullptr) {
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        ROSEN_LOGE("AniPath::AddRoundRect aniPathDirection param error.");
        return false;
    }
    return aniPathIterator->OnHasNext(env);
}

ani_enum_item AniPathIterator::Peek(ani_env* env, ani_object obj)
{
    auto aniPathIterator = GetNativeFromObj<AniPathIterator>(env, obj);
    if (aniPathIterator == nullptr) {
        ROSEN_LOGE("AniPathIterator::Peek aniPathDirection param error.");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return nullptr;
    }
    auto pathVerb = aniPathIterator->GetPathIterator().Peek();
    return CreateAniEnum(env, "L@ohos/graphics/drawing/PathIteratorVerb;", static_cast<int>(pathVerb));
}

PathIterator& AniPathIterator::GetPathIterator()
{
    return pathIterator_;
}
} // namespace Drawing
} // namespace OHOS::Rosen