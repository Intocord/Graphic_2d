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

#include "ani_text_blob.h"
#include "font_ani/ani_font.h"

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_TEXT_BLOB_NAME = "L@ohos/graphics/drawing/drawing/TextBlob;";
static constexpr size_t CHAR16_SIZE = 2;

ani_status AniTextBlob::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_TEXT_BLOB_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_TEXT_BLOB_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "bounds", nullptr, reinterpret_cast<void*>(Bounds) },
        ani_native_function { "uniqueID", nullptr, reinterpret_cast<void*>(UniqueID) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_TEXT_BLOB_NAME);
        return ANI_NOT_FOUND;
    }

    std::array staticMethods = {
        ani_native_function { "makeFromPosText", nullptr, reinterpret_cast<void*>(MakeFromPosText) },
        ani_native_function { "makeFromString", nullptr, reinterpret_cast<void*>(MakeFromString) },
        ani_native_function { "makeFromRunBuffer", nullptr, reinterpret_cast<void*>(MakeFromRunBuffer) },
    };

    ret = env->Class_BindStaticNativeMethods(cls, staticMethods.data(), staticMethods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind static methods fail: %{public}s", ANI_CLASS_TEXT_BLOB_NAME);
        return ANI_NOT_FOUND;
    }
    return ANI_OK;
}

ani_object AniTextBlob::Bounds(ani_env* env, ani_object obj, ani_object aniRectObj)
{
    auto aniTextBlob = GetNativeFromObj<AniTextBlob>(env, obj);
    if (aniTextBlob == nullptr || aniTextBlob->GetTextBlob() == nullptr) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "AniTextBlob::Bounds textBlob is nullptr");
        return CreateAniUndefined(env);
    }
    
    std::shared_ptr<Rect> rect = aniTextBlob->GetTextBlob()->Bounds();
    if (rect == nullptr) {
        ROSEN_LOGE("AniTextBlob::Bounds rect is nullptr");
        return CreateAniUndefined(env);
    }
    // ani_object aniObj = CreateAniObject(env, "L@ohos/graphics/common2D/common2D/Rect;", nullptr);
    // env->Object_SetPropertyByName_Double(aniObj, "left", rect->GetLeft());
    // env->Object_SetPropertyByName_Double(aniObj, "top", rect->GetTop());
    // env->Object_SetPropertyByName_Double(aniObj, "right", rect->GetRight());
    // env->Object_SetPropertyByName_Double(aniObj, "bottom", rect->GetBottom());
    ani_object rectObj = nullptr;
    if (CreateRectObj(env, *rect, rectObj) != ANI_OK) {
        ROSEN_LOGE("AniTextBlob::Bounds CreateRectObj failed");
        return CreateAniUndefined(env);
    }
    return rectObj;
}

ani_long AniTextBlob::UniqueID(ani_env* env, ani_object obj)
{
    auto aniTextBlob = GetNativeFromObj<AniTextBlob>(env, obj);
    if (aniTextBlob == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return -1;
    }
    auto textBlob = aniTextBlob->GetTextBlob();
    if (textBlob == nullptr) {
        AniThrowError(env, "Invalid params. "); // message length must be a multiple of 4, for example 16, 20, etc
        return -1;
    }
    return textBlob->UniqueID();
}

ani_object AniTextBlob::MakeFromPosText(ani_env* env, ani_object obj, ani_string aniText, ani_int len,
    ani_object pointArray, ani_object aniFontObj)
{
    std::string textStr = CreateStdString(env, aniText);
    ani_int aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Int(pointArray, "length", &aniLength)) {
        ROSEN_LOGE("AniTextBlob::MakeFromPosText points is invalid");
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect Argv[2].");
        return CreateAniUndefined(env);
    }
    if (aniLength == 0 || textStr.size() == 0) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Argv[0] is empty.");
        return CreateAniUndefined(env);
    }
    if (len != aniLength) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "string length does not match points array length.");
        return CreateAniUndefined(env);
    }

    auto aniFont = GetNativeFromObj<AniFont>(env, aniFontObj);
    if (aniFont == nullptr) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect Argv[3] type.");
        return CreateAniUndefined(env);
    }

    std::shared_ptr<Font> font = aniFont->GetFont();
    if (font == nullptr) {
        ROSEN_LOGE("AniTextBlob::MakeFromPosText font is null");
        return CreateAniUndefined(env);
    }
    std::shared_ptr<Font> themeFont = GetThemeFont(font);
    if (themeFont != nullptr) {
        font = themeFont;
    }

    uint32_t pointsSize = aniLength;
    Point* points = new(std::nothrow) Point[pointsSize];
    if (!points) {
        ROSEN_LOGE("AniTextBlob::MakeFromPosText: failed to create Point");
        return nullptr;
    }
    // pointsVec.reserve(pointsSize);
    // for (uint32_t i = 0; i < pointsSize; i++) {
    //     Drawing::Point point;
    //     ani_ref pointRef;
    //     if (ANI_OK != env->Object_CallMethodByName_Ref(points, "$_get", "I:Lstd/core/Object;", &pointRef, (ani_int)i)) {
    //         return CreateAniUndefined(env);
    //     }
    //     if (!GetPointFromAniPointObj(env, static_cast<ani_object>(pointRef), point)) {
    //         return CreateAniUndefined(env);
    //     }
    //     pointsVec.push_back(point);
    // }
    if (!MakePoints(env, points, pointsSize, static_cast<ani_array>(pointArray))) {
        delete[] points;
        ROSEN_LOGE("AniTextBlob::MakeFromPosText: Argv[2] is invalid");
        return CreateAniUndefined(env);
    }
    ani_object aniObj = GetTextBlobObj(env, textStr.c_str(), textStr.size(), points, font);
    delete[] points;
    return aniObj;
}

bool AniTextBlob::MakePoints(ani_env* env, Point* points, uint32_t size, ani_array array)
{
    // points.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        Drawing::Point point;
        ani_ref pointRef;
        if (ANI_OK != env->Array_Get(array, (ani_int)i, &pointRef)) {
            return false;
        }
        if (!GetPointFromPointObj(env, static_cast<ani_object>(pointRef), point)) {
            return false;
        }
        // points.push_back(point);
        points[i] = point;
    }
    return true;
}

ani_object AniTextBlob::MakeFromString(ani_env* env, ani_object obj, ani_string aniText, ani_object aniFontObj,
    ani_enum_item aniEncoding)
{
    auto aniFont = GetNativeFromObj<AniFont>(env, aniFontObj);
    if (aniFont == nullptr || aniFont->GetFont() == nullptr) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "AniTextBlob::MakeFromPosText font is nullptr.");
        return CreateAniUndefined(env);
    }

    std::shared_ptr<Font> font = aniFont->GetFont();
    std::shared_ptr<Font> themeFont = GetThemeFont(font);
    if (themeFont != nullptr) {
        font = themeFont;
    }

    std::u16string textStr;
    ani_status status = CreateStdStringUtf16(env, aniText, textStr);
    if (status != ANI_OK) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Fail get utf16.");
        return CreateAniUndefined(env);
    }

    std::shared_ptr<TextBlob> textBlob =
        TextBlob::MakeFromText(textStr.c_str(), CHAR16_SIZE * textStr.size(), *font, TextEncoding::UTF16);
    if (textBlob == nullptr) {
        ROSEN_LOGE("AniTextBlob::MakeFromPosText textBlob is nullptr");
        return CreateAniUndefined(env);
    }
    return CreateTextBlobObj(env, textBlob);
}

ani_object AniTextBlob::MakeFromRunBuffer(ani_env* env, ani_object obj, ani_object posArray, ani_object aniFontObj,
    ani_object aniRectObj)
{
    ani_int aniLength;
    if (ANI_OK != env->Object_GetPropertyByName_Int(posArray, "length", &aniLength)) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect parameter0 type.");
        return CreateAniUndefined(env);
    }
    if (aniLength == 0) {
        ROSEN_LOGE("AniTextBlob::MakeFromRunBuffer failed. param is invalid");
        return CreateAniUndefined(env);
    }
    uint32_t size = aniLength;

    auto aniFont = GetNativeFromObj<AniFont>(env, aniFontObj);
    if (aniFont == nullptr) {
        ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect parameter1 type.");
        return CreateAniUndefined(env);
    }

    std::shared_ptr<Font> font = aniFont->GetFont();
    if (font == nullptr) {
        ROSEN_LOGE("AniTextBlob::MakeFromRunBuffer font is null");
        return CreateAniUndefined(env);
    }
    std::shared_ptr<Font> themeFont = GetThemeFont(font);
    if (themeFont != nullptr) {
        font = themeFont;
    }

    TextBlobBuilder::RunBuffer runBuffer;
    std::shared_ptr<TextBlobBuilder> textBlobBuilder = std::make_shared<TextBlobBuilder>();

    ani_boolean isRectUndefined = ANI_TRUE;
    env->Reference_IsUndefined(aniRectObj, &isRectUndefined);
    if (isRectUndefined) {
        runBuffer = textBlobBuilder->AllocRunPos(*font, size);
    } else {
        ani_boolean isRectNullptr = ANI_TRUE;
        env->Reference_IsNull(aniRectObj, &isRectNullptr);
        Drawing::Rect drawingRect;
        if (!isRectNullptr && !GetRectFromAniRectObj(env, aniRectObj, drawingRect)) {
            ThrowBusinessError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter2 type. The type of left, top, right and bottom must be number.");
            return CreateAniUndefined(env);
        }
        runBuffer = textBlobBuilder->AllocRunPos(*font, size, isRectNullptr ? nullptr : &drawingRect);
    }

    if (!MakeRunBuffer(env, runBuffer, size, posArray)) {
        ROSEN_LOGE("AniTextBlob::MakeFromRunBuffer Argv[0] is invalid");
        return CreateAniUndefined(env);
    }
    std::shared_ptr<TextBlob> textBlob = textBlobBuilder->Make();
    if (textBlob == nullptr) {
        ROSEN_LOGE("AniTextBlob::MakeFromRunBuffer textBlob is invalid");
        return CreateAniUndefined(env);
    }
    return CreateTextBlobObj(env, textBlob);
}

ani_object AniTextBlob::GetTextBlobObj(ani_env* env, const char* buffer, size_t bufferLen, const Point points[],
    const std::shared_ptr<Font>& font)
{
    std::shared_ptr<TextBlob> textBlob =
        TextBlob::MakeFromPosText(buffer, bufferLen, points, *font, TextEncoding::UTF8);
    if (textBlob == nullptr) {
        ROSEN_LOGE("getJsTextBlob: textBlob is nullptr");
        return CreateAniUndefined(env);
    }
    return CreateTextBlobObj(env, textBlob);
}

ani_object AniTextBlob::CreateTextBlobObj(ani_env* env, const std::shared_ptr<TextBlob> textBlob)
{
    AniTextBlob* aniTextBlob = new AniTextBlob(textBlob);
    ani_object aniObj = CreateAniObjectStatic(env, "@ohos.graphics.drawing.drawing.TextBlob", aniTextBlob);
    ani_boolean isUndefined;
    env->Reference_IsUndefined(aniObj, &isUndefined);
    if (isUndefined) {
        delete aniTextBlob;
        ROSEN_LOGE("AniTextBlob::CreateTextBlobObj failed cause aniObj is undefined");
    }
    return aniObj;
}

bool AniTextBlob::MakeRunBuffer(ani_env* env, TextBlobBuilder::RunBuffer& runBuffer, uint32_t size, ani_object posArray)
{
    if (size > MAX_ELEMENTSIZE) {
        ROSEN_LOGE("AniTextBlob::MakeRunBuffer failed. size exceeds the upper limit.");
        return false;
    }
    for (uint32_t i = 0; i < size; i++) {
        Drawing::Point point;
        ani_ref runBufferRef;
        if (ANI_OK != env->Object_CallMethodByName_Ref(posArray, "$_get", "I:Lstd/core/Object;", &runBufferRef, (ani_int)i)) {
            return false;
        }
        ani_object aniRunBuffer =  static_cast<ani_object>(runBufferRef);

        ani_class runBufferClass;
        if (ANI_OK != env->FindClass("@ohos.graphics.drawing.drawing.TextBlobRunBuffer", &runBufferClass)) {
            return false;
        }
        ani_boolean isRunBufferClass;
        env->Object_InstanceOf(aniRunBuffer, runBufferClass, &isRunBufferClass);

        if (!isRunBufferClass) {
            return false;
        }

        ani_int glyph;
        ani_double positionX;
        ani_double positionY;

        if ((env->Object_GetPropertyByName_Int(aniRunBuffer, "glyph", &glyph) != ANI_OK) ||
            (env->Object_GetPropertyByName_Double(aniRunBuffer, "positionX", &positionX) != ANI_OK) ||
            (env->Object_GetPropertyByName_Double(aniRunBuffer, "positionY", &positionY) != ANI_OK)) {
            return false;
        }
        
        runBuffer.glyphs[i] = (uint16_t)glyph;
        runBuffer.pos[2 * i] = positionX; // 2: double
        runBuffer.pos[2 * i + 1] = positionY; // 2: double
    }
    return true;
}

std::shared_ptr<TextBlob> AniTextBlob::GetTextBlob()
{
    return m_textBlob;
}
} // namespace Drawing
} // namespace OHOS::Rosen