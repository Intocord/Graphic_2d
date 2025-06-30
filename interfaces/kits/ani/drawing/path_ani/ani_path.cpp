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

#include "ani_path.h"
#include "ani_path_iterator.h"
#include "ani_drawing_utils.h"

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_PATH_NAME = "L@ohos/graphics/drawing/drawing/Path;";

ani_status AniPath::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_PATH_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_PATH_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "constructorNative", ":V", reinterpret_cast<void*>(Constructor) },
        ani_native_function { "constructorNative", "L@ohos/graphics/drawing/drawing/Path;:V",
            reinterpret_cast<void*>(ConstructorWithPath) },
        ani_native_function { "arcTo", "DDDDDD:V", reinterpret_cast<void*>(ArcTo) },
        ani_native_function { "reset", ":V", reinterpret_cast<void*>(Reset) },
        ani_native_function { "getSegment", ":Z" reinterpret_cast<void*>(GetSegment) },
        ani_native_function { "getPathIterator", ":L@ohos/graphics/drawing/drawing/PathIterator;"
            reinterpret_cast<void*>(GetPathIterator) },
        ani_native_function { "rLineTo", "DD:V", reinterpret_cast<void*>(RLineTo) },
        ani_native_function { "addRoundRect", nullptr, reinterpret_cast<void*>(AddRoundRect) },
        ani_native_function { "rQuadTo", "DDDD:V", reinterpret_cast<void*>(RQuadTo) },
        ani_native_function { "transform", "L@ohos/graphics/drawing/drawing/Matrix;:V",
            reinterpret_cast<void*>(Transform) },
        ani_native_function { "offset", "DD:L@ohos/graphics/drawing/drawing/Path;", reinterpret_cast<void*>(Offset) },
        ani_native_function { "addArc", "L@ohos/graphics/common2D/common2D/Rect;DD:v" reinterpret_cast<void*>(AddArc) },
        ani_native_function { "rMoveTo", "DD:V", reinterpret_cast<void*>(RMoveTo) },
        ani_native_function { "getPositionAndTangent" , nullptr, reinterpret_cast<void*>(GetPositionAndTangent) },
        // ani_native_function { "getLength", "", reinterpret_cast<void*>(GetLength) },
        // ani_native_function { "op", ":B", reinterpret_cast<void*>(Op) },
        // ani_native_function { "addPolygon", "", reinterpret_cast<void*>(AddPolygon) },
        // ani_native_function { "conicTo", "", reinterpret_cast<void*>(ConicTo) },
        // ani_native_function { "addCircle", "", reinterpret_cast<void*>(AddCircle) },
        // ani_native_function { "rCubicTo", "", reinterpret_cast<void*>(RCubicTo) },
        // ani_native_function { "rConicTo", "", reinterpret_cast<void*>(RConicTo) },
        // ani_native_function { "setFillType", "", reinterpret_cast<void*>(SetFillType) },
        // ani_native_function { "addRect", "", reinterpret_cast<void*>(AddRect) },
        // ani_native_function { "getMatrix", "", reinterpret_cast<void*>(GetMatrix) },
        // ani_native_function { "getBounds", "", reinterpret_cast<void*>(GetBounds) },
        // ani_native_function { "addOval", "", reinterpret_cast<void*>(AddOval) },
        // ani_native_function { "contains", "", reinterpret_cast<void*>(Contains) },
        // ani_native_function { "addPath", "", reinterpret_cast<void*>(AddPath) },
        // ani_native_function { "isClosed", "", reinterpret_cast<void*>(IsClosed) },
        // ani_native_function { "buildFromSvgString", "", reinterpret_cast<void*>(BuildFromSvgStrin) },
        // ani_native_function { "cubicTo", "", reinterpret_cast<void*>(CubicTo) },
        // ani_native_function { "quadTo", "", reinterpret_cast<void*>(QuadTo) },
        // ani_native_function { "lineTo", "", reinterpret_cast<void*>(LineTo) },
        // ani_native_function { "moveTo", "", reinterpret_cast<void*>(MoveTo) },
        // ani_native_function { "close", "", reinterpret_cast<void*>(Close) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_PATH_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

void AniPath::Constructor(ani_env* env, ani_object obj)
{
    AniPath* aniPath = new AniPath();
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(aniPath))) {
        ROSEN_LOGE("AniPath::Constructor failed create AniPath");
        delete aniPath;
        return;
    }
}

void AniPath::ConstructorWithPath(ani_env* env, ani_object obj, ani_object aniPathObj)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, aniPathObj);
    if (aniPath == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return;
    }

    AniPath* newAniPath = new AniPath(aniPath->GetPath());
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(newAniPath))) {
        ROSEN_LOGE("AniPath::Constructor failed create AniPath");
        delete newAniPath;
        return;
    }
}

void AniPath::Reset(ani_env* env, ani_object obj)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        AniThrowError(env, "Invalid params. ");
        return;
    }

    aniPath->GetPath().Reset();
}

void AniPath::ArcTo(ani_env* env, ani_object obj, ani_double x1, ani_double y1, ani_double x2, ani_double y2,
    ani_double startDeg, ani_double sweepDeg)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        AniThrowError(env, "Invalid params. ");
        return;
    }

    aniPath->GetPath().ArcTo(x1, y1, x2, y2, startDeg, sweepDeg);
    return;
}

ani_boolean AniPath::GetSegment(ani_env* env, ani_object obj, ani_boolean forceClosed, ani_double start, ani_double stop,
    ani_boolean startWithMoveTo, ani_object aniPathObj)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        AniThrowError(env, "aniPath Invalid params. ");
        return false;
    }
    auto dst = GetNativeFromObj<AniPath>(env, aniPathObj);
    if (dst == nullptr) {
        AniThrowError(env, "dst path Invalid params. ");
        return false;
    }
    bool result = aniPath->GetPath().GetSegment(start, stop, &(dst->GetPath()), startWithMoveTo, forceClosed);
    return static_cast<ani_boolean>(result);
}

ani_object AniPath::GetPathIterator(ani_env* env, ani_object obj)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::GetPathIterator path is nullptr");
        AniThrowError(env, "aniPath Invalid params. ");
        return CreateAniUndefined(env);
    }
    AniPathIterator* aniPathItertor = new AniPathIterator(aniPath->GetPath());
    ani_object aniObj = CreateAniObject(env, "L@ohos/graphics/drawing/drawing/PathIterator;", nullptr, nullptr);
    if (ANI_OK != env->Object_SetFieldByName_Long(aniObj, NATIVE_OBJ, reinterpret_cast<ani_long>(aniPathItertor))) {
        ROSEN_LOGE("AniPath::GetPathIterator failed create PathIntertor.");
        delete aniPathItertor;
        return CreateAniUndefined(env);
    }
    return aniObj;
}

void AniPath::RLineTo(ani_env* env, ani_object obj, ani_double dx, ani_double dy)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::RLineTo path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return;
    }
    aniPath->GetPath().RLineTo(dx, dy);
}

void AniPath::AddRoundRect(ani_env* env, ani_object obj, ani_object aniRoundRectObj, ani_obj aniPathDirectionObj)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::AddRoundRect path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return;
    }

    auto aniRoundRect = GetNativeFromObj<AniRoundRect>(env, aniRoundRectObj);
    if (aniRoundRect == nullptr) {
        ROSEN_LOGE("AniPath::AddRoundRect aniRoundRectObj param error.");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return;
    }

    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniPathDirectionObj, &isUndefined);
    if (isUndefined) {
        aniPath->GetPath().AddRoundRect(aniRoundRect->GetRoundRect());
        return;
    }
    ani_int pathDirection = 0;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniPathDirection, &pathDirection)) {
        ROSEN_LOGE("AniPath::AddRoundRect aniPathDirection param error.");
        AniThrowError(env, "Invalid params."); // message length must be a multiple of 4, for example 16, 20, etc
        return;
    }
    aniPath->GetPath().AddRoundRect(aniRoundRect->GetRoundRect(), static_cast<PathDirection>(pathDirection));
}

void AniPath::RQuadTo(ani_env* env, ani_object obj, ani_double dx1, ani_double dy1, ani_double dx2, ani_double dy2)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::RQuadTo path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return;
    }
    aniPath->GetPath().RQuadTo(dx1, dy1, dx2, dy2);
}

void AniPath::Transform(ani_env* env, ani_object obj, ani_object aniMatrix)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::Transform path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return;
    }
    auto matrix = GetNativeFromObj<AniMatrix>(env, aniMatrix);
    if (matrix == nullptr) {
        ROSEN_LOGE("AniPath::Transform matrix is nullptr");
        AniThrowError(env, "matrix Invalid params.");
        return;
    }
    aniPath->GetPath().Tranform(newAniMatrix->GetMatrix());
}

ani_object AniPath::Offset(ani_env* env, ani_object obj, ani_double dx, ani_double dy)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::Offset path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return CreateAniUndefined();
    }
    aniPath->GetPath().Offset(dx, dy);
}

void AniPath::AddArc(ani_env* env, ani_object obj, ani_object aniRectObj, ani_double startAngle, ani_double endAngle)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::AddArc path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return;
    }
    Drawing::Rect drawingRect;
    if (!GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
        ROSEN_LOGE("AniPath::AddArc rectObj param error.");
        AniThrowError(env, "Invalid params. ");
        return;
    }
    aniPath->GetPath().AddArc(drawingRect, startAngle, endAngle);
}

void AniPath::RMoveTo(ani_env* env, ani_object obj, ani_double dx, ani_double dy)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::RMoveTo path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return;
    }
    aniPath->GetPath().RMoveTo(dx, dy);
}

ani_boolean AniPath::GetPositionAndTangent(ani_env* env, ani_object obj, ani_boolean forceClosed,
    ani_double distance, ani_object aniPosition, ani_object aniTangent)
{
    auto aniPath = GetNativeFromObj<AniPath>(env, obj);
    if (aniPath == nullptr) {
        ROSEN_LOGE("AniPath::RMoveTo path is nullptr");
        AniThrowError(env, "aniPath Invalid params.");
        return false;
    }
    Drawing::Point position;
    if (!GetPointFromAniPointObj(env, aniPosition, pointPosition)) {
        ROSEN_LOGE("AniPath::GetPositionAndTangent aniPosition param error.");
        AniThrowError(env, "Invalid params.");
        return false;
    }

    Drawing::Point tangent;
    if (!GetPointFromAniPointObj(env, aniTangent, tangent)) {
        ROSEN_LOGE("AniPath::GetPositionAndTangent aniTangent param error.");
        AniThrowError(env, "Invalid params.");
        return false;
    }
    bool result = aniPath->GetPath().GetPositionAndTangent(distance, position, tangent, forceClosed);
    env->Object_SetPropertyByName_Double(aniPosition, "x", position.GetX());
    env->Object_SetPropertyByName_Double(aniPosition, "y", position.GetY());
    env->Object_SetPropertyByName_Double(aniTangent, "x", tangent.GetX());
    env->Object_SetPropertyByName_Double(aniTangent, "y", tangent.GetY());
    return static_cast<ani_boolean>(result);
}

Path& AniPath::GetPath()
{
    return path_;
}
} // namespace Drawing
} // namespace OHOS::Rosen