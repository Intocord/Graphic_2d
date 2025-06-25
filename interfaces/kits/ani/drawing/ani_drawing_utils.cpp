/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#include "ani_drawing_utils.h"
#include "typeface_ani/ani_typeface.h"
#include "rosen_text/font_collection.h"
#include "txt/platform.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

ani_status AniThrowError(ani_env* env, const std::string& message)
{
    ani_class errCls;
    const char* className = "Lescompat/Error;";
    if (ANI_OK != env->FindClass(className, &errCls)) {
        ROSEN_LOGE("Not found %{public}s", className);
        return ANI_ERROR;
    }

    ani_method errCtor;
    if (ANI_OK != env->Class_FindMethod(errCls, "<ctor>", "Lstd/core/String;Lescompat/ErrorOptions;:V", &errCtor)) {
        ROSEN_LOGE("get errCtor Failed %{public}s", className);
        return ANI_ERROR;
    }

    ani_object errObj;
    if (ANI_OK != env->Object_New(errCls, errCtor, &errObj, CreateAniString(env, message))) {
        ROSEN_LOGE("Create Object Failed %{public}s", className);
        return ANI_ERROR;
    }

    env->ThrowError(static_cast<ani_error>(errObj));
    return ANI_OK;
}

bool GetColorQuadFromColorObj(ani_env* env, ani_object obj, Drawing::ColorQuad &color)
{
    ani_class colorClass;
    env->FindClass("L@ohos/graphics/common2D/common2D/Color;", &colorClass);
    ani_boolean isColorClass;
    env->Object_InstanceOf(obj, colorClass, &isColorClass);

    if (!isColorClass) {
        return false;
    }
    
    ani_double alpha;
    ani_double red;
    ani_double green;
    ani_double blue;

    if ((env->Object_GetPropertyByName_Double(obj, "alpha", &alpha) != ANI_OK) ||
        (env->Object_GetPropertyByName_Double(obj, "red", &red) != ANI_OK) ||
        (env->Object_GetPropertyByName_Double(obj, "green", &green) != ANI_OK) ||
        (env->Object_GetPropertyByName_Double(obj, "blue", &blue) != ANI_OK)) {
        ROSEN_LOGE("GetColorQuadFromParam failed by Color class");
        return false;
    }

    if (alpha < 0 || alpha > Color::RGB_MAX ||
        red < 0 || red > Color::RGB_MAX ||
        green < 0 || green > Color::RGB_MAX ||
        blue < 0 || blue > Color::RGB_MAX) {
        ROSEN_LOGE("GetColorQuadFromParam failed by Color class invaild value");
        return false;
    }

    color = Color::ColorQuadSetARGB(static_cast<uint32_t>(alpha), static_cast<uint32_t>(red),
        static_cast<uint32_t>(green), static_cast<uint32_t>(blue));
    return true;
}

bool GetColorQuadFromParam(ani_env* env, ani_object obj, Drawing::ColorQuad &color)
{
    ani_class doubleClass;
    env->FindClass("Lstd/core/Double;", &doubleClass);
    
    ani_boolean isNumber;
    env->Object_InstanceOf(obj, doubleClass, &isNumber);
    if (isNumber) {
        ani_double aniColor;
        if (ANI_OK != env->Object_CallMethodByName_Double(obj, "unboxed", ":D", &aniColor)) {
            ROSEN_LOGE("GetColorQuadFromParam failed by double vaule");
            return false;
        }
        color = static_cast<ColorQuad>(aniColor);
        return true;
    }

    return GetColorQuadFromColorObj(env, obj, color);
}

bool GetRectFromAniRectObj(ani_env* env, ani_object obj, Drawing::Rect& rect)
{
    ani_class rectClass;
    env->FindClass("L@ohos/graphics/common2D/common2D/Rect;", &rectClass);
    ani_boolean isRectClass;
    env->Object_InstanceOf(obj, rectClass, &isRectClass);

    if (!isRectClass) {
        return false;
    }

    ani_double left;
    ani_double top;
    ani_double right;
    ani_double bottom;

    if ((env->Object_GetPropertyByName_Double(obj, "left", &left) != ANI_OK) ||
        (env->Object_GetPropertyByName_Double(obj, "top", &top) != ANI_OK) ||
        (env->Object_GetPropertyByName_Double(obj, "right", &right) != ANI_OK) ||
        (env->Object_GetPropertyByName_Double(obj, "bottom", &bottom) != ANI_OK)) {
        ROSEN_LOGE("GetRectFromAniRectObj failed");
        return false;
    }

    rect.SetLeft(left);
    rect.SetTop(top);
    rect.SetRight(right);
    rect.SetBottom(bottom);
    return true;
}

ani_object GetAniRectObjFromRect(ani_env* env, Rect& rect)
{
    ani_object aniObj = CreateAniObject(env, "L@ohos/graphics/common2D/common2D/RectInternal;", nullptr);
    env->Object_SetPropertyByName_Double(aniObj, "left", rect.GetLeft());
    env->Object_SetPropertyByName_Double(aniObj, "top", rect.GetTop());
    env->Object_SetPropertyByName_Double(aniObj, "right", rect.GetRight());
    env->Object_SetPropertyByName_Double(aniObj, "bottom", rect.GetBottom());
    return aniObj;
}

ani_object GetAniColorFromColor(ani_env* env, Color& color)
{
    ani_object aniObj = CreateAniObject(env, "L@ohos/graphics/common2D/common2D/Color;", nullptr);
    env->Object_SetPropertyByName_Double(aniObj, "alpha", color.GetAlpha());
    env->Object_SetPropertyByName_Double(aniObj, "red", color.GetRed());
    env->Object_SetPropertyByName_Double(aniObj, "green", color.GetGreen());
    env->Object_SetPropertyByName_Double(aniObj, "blue", color.GetBlue());
    return aniObj;
}

ani_object CreateAniUndefined(ani_env* env)
{
    ani_ref aniRef;
    env->GetUndefined(&aniRef);
    return static_cast<ani_object>(aniRef);
}

std::shared_ptr<Font> GetThemeFont(std::shared_ptr<Font> font)
{
    std::shared_ptr<FontMgr> fontMgr = GetFontMgr(font);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    std::shared_ptr<Typeface> themeTypeface =
        std::shared_ptr<Typeface>(fontMgr->MatchFamilyStyle(SPText::OHOS_THEME_FONT, FontStyle()));
    if (themeTypeface == nullptr) {
        return nullptr;
    }
    std::shared_ptr<Font> themeFont = std::make_shared<Font>(*font);
    themeFont->SetTypeface(themeTypeface);
    return themeFont;
}

std::shared_ptr<Font> MatchThemeFont(std::shared_ptr<Font> font, int32_t unicode)
{
    std::shared_ptr<FontMgr> fontMgr = GetFontMgr(font);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    auto themeFamilies = SPText::DefaultFamilyNameMgr::GetInstance().GetThemeFontFamilies();
    std::shared_ptr<Drawing::Font> themeFont = std::make_shared<Drawing::Font>(*font);
    for (const auto& family : themeFamilies) {
        std::shared_ptr<Drawing::Typeface> themeTypeface =
            std::shared_ptr<Drawing::Typeface>(fontMgr->MatchFamilyStyle(family.c_str(), FontStyle()));
        themeFont->SetTypeface(themeTypeface);
        if (themeFont->UnicharToGlyph(unicode)) {
            return themeFont;
        }
    }
    return nullptr;
}

std::shared_ptr<FontMgr> GetFontMgr(std::shared_ptr<Font> font)
{
    if (!font->IsThemeFontFollowed() || font->GetTypeface() != AniTypeface::GetZhCnTypeface()) {
        return nullptr;
    }

    std::shared_ptr<FontCollection> fontCollection = FontCollection::Create();
    if (fontCollection == nullptr) {
        return nullptr;
    }
    std::shared_ptr<FontMgr> fontMgr = fontCollection->GetFontMgr();
    if (fontMgr == nullptr) {
        return nullptr;
    }
    return fontMgr;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS