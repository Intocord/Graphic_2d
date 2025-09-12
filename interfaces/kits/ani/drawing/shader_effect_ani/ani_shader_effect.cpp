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

#include "ani_shader_effect.h"
#include "matrix_ani/ani_matrix.h"

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_SHADER_EFFECT_NAME = "L@ohos/graphics/drawing/drawing/ShaderEffect;";

ani_status AniShaderEffect::AniInit(ani_env *env)
{
    ROSEN_LOGE("hmx [ANI] find class: %{public}s", ANI_CLASS_SHADER_EFFECT_NAME);
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_SHADER_EFFECT_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_SHADER_EFFECT_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "createColorShader", "i:C{@ohos.graphics.drawing.drawing.ShaderEffect}",
            reinterpret_cast<void*>(CreateColorShader) },
        ani_native_function { "createLinearGradient", nullptr,
            reinterpret_cast<void*>(CreateLinearGradient) },
        ani_native_function { "createConicalGradient", nullptr, reinterpret_cast<void*>(CreateConicalGradient) },
        ani_native_function { "createSweepGradient", nullptr, reinterpret_cast<void*>(CreateSweepGradient) },
        ani_native_function { "createRadialGradient", nullptr, reinterpret_cast<void*>(CreateRadialGradient) },
        ani_native_function { "createBlendShader", nullptr, reinterpret_cast<void*>(CreateBlendShader) },
    };

    ret = env->Class_BindStaticNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_SHADER_EFFECT_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

bool GetColorsArray(ani_env* env, ani_object corlorsArray, std::vector<ColorQuad>& colors)
{
    ani_int aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Int(corlorsArray, "length", &aniLength)) {
        ROSEN_LOGE("colors are invalid");
        return false;
    }
    uint32_t colorsSize = aniLength;
    colors.reserve(colorsSize);
    for (uint32_t i = 0; i < colorsSize; i++) {
        ani_int color;
        ani_ref colorRef;
        if (ANI_OK != env->Object_CallMethodByName_Ref(corlorsArray, 
            "$_get", "I:Lstd/core/Object;", &colorRef, (ani_int)i) ||
            ANI_OK != env->Object_CallMethodByName_Int(static_cast<ani_object>(colorRef), "unboxed", ":I", &color)) {
            ROSEN_LOGE("get color ref failed.");
            return false;
        }
        colors.push_back(static_cast<Drawing::ColorQuad>(color));
    }
    return true;
}

bool GetPosArray(ani_env* env, ani_object posArray, std::vector<float>& pos)
{
    ani_int aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Int(posArray, "length", &aniLength)) {
        ROSEN_LOGE("pos are invalid");
        return false;
    }
    uint32_t size = aniLength;
    pos.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        ani_double value;
        ani_ref posRef;
        if (ANI_OK != env->Object_CallMethodByName_Ref(posArray, "$_get", "I:Lstd/core/Object;", &posRef, (ani_int)i) ||
            ANI_OK != env->Object_CallMethodByName_Double(static_cast<ani_object>(posRef), "unboxed", ":D", &value)) {
            ROSEN_LOGE("get pos ref failed.");
            return false;
        }
        pos.push_back(static_cast<float>(value));
    }
    return true;
}

ani_boolean AniShaderEffect::IsReferenceValid(ani_env* env, ani_object obj)
{
    ani_boolean isUndefined = ANI_TRUE;
    ani_boolean isNull = ANI_TRUE;
    env->Reference_IsUndefined(obj, &isUndefined);
    env->Reference_IsNull(obj, &isNull);
    return !isUndefined && !isNull;
} 

ani_object AniShaderEffect::CreateColorShader(ani_env* env, ani_object obj, ani_int color)
{
    AniShaderEffect* aniShaderEffect = new AniShaderEffect(ShaderEffect::CreateColorShader(color));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_SHADER_EFFECT_NAME, aniShaderEffect);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniShaderEffect;
        ROSEN_LOGE("AniShaderEffect::CreateColorShader failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniShaderEffect::CreateLinearGradient(ani_env* env, ani_object obj, ani_object startPt, ani_object endPt,
    ani_object colorsArray, ani_enum_item aniTileMode, ani_object aniPos, ani_object aniMatrix)
{
    Drawing::Point startPoint;
    if (GetPointFromPointObj(env, startPt, startPoint) != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateLinearGradient get startPoint failed.");
        return CreateAniUndefined(env);
    }
    Drawing::Point endPoint;
    if (GetPointFromPointObj(env, endPt, endPoint) != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateLinearGradient get endPoint failed.");
        return CreateAniUndefined(env);
    }
    std::vector<ColorQuad> colors;
    if (!GetColorsArray(env, colorsArray, colors)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateLinearGradient get colorsArray failed.");
        return CreateAniUndefined(env);
    }

    ani_int tileMode;
    if(ANI_OK != env->EnumItem_GetValue_Int(aniTileMode, &tileMode)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateLinearGradient get TileMode enum failed.");
        return CreateAniUndefined(env);
    }

    TileMode mode = static_cast<TileMode>(tileMode);
     if (mode < TileMode::CLAMP || mode > TileMode::DECAL) {
        ROSEN_LOGE("hmx AniShaderEffect::CreateLinearGradient 2");
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }

    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;
    ani_boolean isUndefined = ANI_TRUE;
    // ani_boolean isNull = ANI_TRUE;
    // env->Reference_IsUndefined(aniPos, &isUndefined);
    // env->Reference_IsNull(aniPos, &isNull);
    if (IsReferenceValid(env, aniPos)) {
        ROSEN_LOGE("hmx AniShaderEffect::CreateLinearGradient 3");
        if(!GetPosArray(env, aniPos, pos)) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateLinearGradient get posArray failed.");
            return CreateAniUndefined(env);
        }
    }

    // env->Reference_IsUndefined(aniMatrix, &isUndefined);
    // env->Reference_IsNull(aniMatrix, &isNull);
    if (IsReferenceValid(env, aniMatrix)) {
        ROSEN_LOGE("hmx AniShaderEffect::CreateLinearGradient 4 %{public}d", aniMatrix == nullptr);
        auto aniMatrixObj = GetNativeFromObj<AniMatrix>(env, aniMatrix);
        if (aniMatrixObj == nullptr) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateLinearGradient get matrix failed.");
            return CreateAniUndefined(env);
        }
        drawingMatrixPtr = aniMatrixObj->GetMatrix().get();
    }
    AniShaderEffect* aniShaderEffect = new AniShaderEffect(
        ShaderEffect::CreateLinearGradient(startPoint, endPoint, colors, pos, mode, drawingMatrixPtr));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_SHADER_EFFECT_NAME, aniShaderEffect);
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniShaderEffect;
        ROSEN_LOGE("AniShaderEffect::CreateLinearGradient failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniShaderEffect::CreateConicalGradient(ani_env* env, ani_object obj, ani_object startPt,
    ani_double startRadius, ani_object endPt, ani_double endRadius, ani_object colorsArray,
    ani_enum_item aniTileMode, ani_object aniPos, ani_object aniMatrix)
{
    Drawing::Point startPoint;
    if (GetPointFromPointObj(env, startPt, startPoint) != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateConicalGradient get startPoint failed.");
        return CreateAniUndefined(env);
    }
    Drawing::Point endPoint;
    if (GetPointFromPointObj(env, endPt, endPoint) != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateConicalGradient get endPoint failed.");
        return CreateAniUndefined(env);
    }
    std::vector<ColorQuad> colors;
    if (!GetColorsArray(env, colorsArray, colors)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateConicalGradient get colorsArray failed.");
        return CreateAniUndefined(env);
    }

    ani_int tileMode;
    if(ANI_OK != env->EnumItem_GetValue_Int(aniTileMode, &tileMode)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateConicalGradient get TileMode enum failed.");
        return CreateAniUndefined(env);
    }

    TileMode mode = static_cast<TileMode>(tileMode);
     if (mode < TileMode::CLAMP || mode > TileMode::DECAL) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateConicalGradient incorrect TileMode range.");
        return CreateAniUndefined(env);
    }

    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;
    ani_boolean isUndefined = ANI_TRUE;
    // ani_boolean isNull = ANI_TRUE;
    // env->Reference_IsUndefined(aniPos, &isUndefined);
    // env->Reference_IsNull(aniPos, &isNull);
    if (IsReferenceValid(env, aniPos)) {
        if(!GetPosArray(env, aniPos, pos)) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateConicalGradient get posArray failed.");
            return CreateAniUndefined(env);
        }
    }

    // env->Reference_IsUndefined(aniMatrix, &isUndefined);
    // env->Reference_IsNull(aniMatrix, &isNull);
    if (IsReferenceValid(env, aniMatrix)) {
        auto aniMatrixObj = GetNativeFromObj<AniMatrix>(env, aniMatrix);
        if (aniMatrixObj == nullptr) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateConicalGradient get matrix failed.");
            return CreateAniUndefined(env);
        }
        drawingMatrixPtr = aniMatrixObj->GetMatrix().get();
    }
    AniShaderEffect* aniShaderEffect = new AniShaderEffect(
        ShaderEffect::CreateTwoPointConical(startPoint, startRadius, endPoint, endRadius, colors, pos,
            mode, drawingMatrixPtr));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_SHADER_EFFECT_NAME, aniShaderEffect);
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniShaderEffect;
        ROSEN_LOGE("AniShaderEffect::CreateConicalGradient failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniShaderEffect::CreateSweepGradient(ani_env* env, ani_object obj, ani_object centerPt, ani_object colorsArray,
    ani_enum_item aniTileMode, ani_double startAngle, ani_double endAngle, ani_object aniPos, ani_object aniMatrix)
{
    Drawing::Point centerPoint;
    if (GetPointFromPointObj(env, centerPt, centerPoint) != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateSweepGradient get centerPoint failed.");
        return CreateAniUndefined(env);
    }

    std::vector<ColorQuad> colors;
    if (!GetColorsArray(env, colorsArray, colors)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateSweepGradient get colorsArray failed.");
        return CreateAniUndefined(env);
    }

    ani_int tileMode;
    if(ANI_OK != env->EnumItem_GetValue_Int(aniTileMode, &tileMode)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateSweepGradient get TileMode enum failed.");
        return CreateAniUndefined(env);
    }

    TileMode mode = static_cast<TileMode>(tileMode);
     if (mode < TileMode::CLAMP || mode > TileMode::DECAL) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateSweepGradient incorrect TileMode range.");
        return CreateAniUndefined(env);
    }

    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;
    ani_boolean isUndefined = ANI_TRUE;
    // ani_boolean isNull = ANI_TRUE;
    // env->Reference_IsUndefined(aniPos, &isUndefined);
    // env->Reference_IsNull(aniPos, &isNull);
    if (IsReferenceValid(env, aniPos)) {
        if(!GetPosArray(env, aniPos, pos)) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateSweepGradient get posArray failed.");
            return CreateAniUndefined(env);
        }
    }

    // env->Reference_IsUndefined(aniMatrix, &isUndefined);
    // env->Reference_IsNull(aniMatrix, &isNull);
    if (IsReferenceValid(env, aniMatrix)) {
        auto aniMatrixObj = GetNativeFromObj<AniMatrix>(env, aniMatrix);
        if (aniMatrixObj == nullptr) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateConicalGradient get matrix failed.");
            return CreateAniUndefined(env);
        }
        drawingMatrixPtr = aniMatrixObj->GetMatrix().get();
    }
    AniShaderEffect* aniShaderEffect = new AniShaderEffect(
        ShaderEffect::CreateSweepGradient(centerPoint, colors, pos, mode,
        startAngle, endAngle, drawingMatrixPtr));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_SHADER_EFFECT_NAME, aniShaderEffect);
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniShaderEffect;
        ROSEN_LOGE("AniShaderEffect::CreateSweepGradient failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniShaderEffect::CreateRadialGradient(ani_env* env, ani_object obj, ani_object centerPt, ani_double radius,
    ani_object colorsArray, ani_enum_item aniTileMode, ani_object aniPos, ani_object aniMatrix)
{
    Drawing::Point centerPoint;
    if (GetPointFromPointObj(env, centerPt, centerPoint) != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateRadialGradient get centerPoint failed.");
        return CreateAniUndefined(env);
    }

    std::vector<ColorQuad> colors;
    if (!GetColorsArray(env, colorsArray, colors)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateRadialGradient get colorsArray failed.");
        return CreateAniUndefined(env);
    }

    ani_int tileMode;
    if(ANI_OK != env->EnumItem_GetValue_Int(aniTileMode, &tileMode)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateRadialGradient get TileMode enum failed.");
        return CreateAniUndefined(env);
    }

    TileMode mode = static_cast<TileMode>(tileMode);
     if (mode < TileMode::CLAMP || mode > TileMode::DECAL) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "AniShaderEffect::CreateRadialGradient incorrect TileMode range.");
        return CreateAniUndefined(env);
    }

    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;
    ani_boolean isUndefined = ANI_TRUE;
    // ani_boolean isNull = ANI_TRUE;
    // env->Reference_IsUndefined(aniPos, &isUndefined);
    // env->Reference_IsNull(aniPos, &isNull);
    if (IsReferenceValid(env, aniPos)) {
        if(!GetPosArray(env, aniPos, pos)) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateRadialGradient get posArray failed.");
            return CreateAniUndefined(env);
        }
    }

    // env->Reference_IsUndefined(aniMatrix, &isUndefined);
    // env->Reference_IsNull(aniMatrix, &isNull);
    if (IsReferenceValid(env, aniMatrix)) {
        auto aniMatrixObj = GetNativeFromObj<AniMatrix>(env, aniMatrix);
        if (aniMatrixObj == nullptr) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "AniShaderEffect::CreateConicalGradient get matrix failed.");
            return CreateAniUndefined(env);
        }
        drawingMatrixPtr = aniMatrixObj->GetMatrix().get();
    }
    AniShaderEffect* aniShaderEffect = new AniShaderEffect(
        ShaderEffect::CreateRadialGradient(centerPoint, radius, colors, pos, 
            mode, drawingMatrixPtr));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_SHADER_EFFECT_NAME, aniShaderEffect);
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniShaderEffect;
        ROSEN_LOGE("AniShaderEffect::CreateColorShader( failed cause aniObj is undefined");
    }
    return aniObj;
}

ani_object AniShaderEffect::CreateBlendShader(ani_env* env, ani_object obj, ani_object dstShaderEffect,
    ani_object srcShaderEffect, ani_enum_item aniBlendMode)
{
    auto aniDstShaderEffect = GetNativeFromObj<AniShaderEffect>(env, dstShaderEffect);
    if (aniDstShaderEffect == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    if (aniDstShaderEffect->GetShaderEffect() == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    auto aniSrcShaderEffect = GetNativeFromObj<AniShaderEffect>(env, srcShaderEffect);
    if (aniSrcShaderEffect == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    if (aniSrcShaderEffect->GetShaderEffect() == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }

    ani_int blendMode;
    if (ANI_OK != env->EnumItem_GetValue_Int(aniBlendMode, &blendMode)) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }

    BlendMode mode = static_cast<BlendMode>(blendMode);
     if (mode < BlendMode::CLEAR || mode > BlendMode::LUMINOSITY) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return CreateAniUndefined(env);
    }
    AniShaderEffect* aniShaderEffect = new AniShaderEffect(
        ShaderEffect::CreateBlendShader(*aniDstShaderEffect->GetShaderEffect(),
        *aniSrcShaderEffect->GetShaderEffect(), mode));
    ani_object aniObj = CreateAniObjectStatic(env, ANI_CLASS_SHADER_EFFECT_NAME, aniShaderEffect);
    ani_boolean isUndefined = ANI_TRUE;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniShaderEffect;
        ROSEN_LOGE("AniShaderEffect::CreateColorShader( failed cause aniObj is undefined");
    }
    return aniObj;
}

std::shared_ptr<ShaderEffect> AniShaderEffect::GetShaderEffect()
{
    return m_shaderEffect;
}
} // namespace Drawing
} // namespace OHOS::Rosen