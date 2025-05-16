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

#include "js_rect_utils.h"
#include "js_drawing_utils.h"
#include "native_value.h"
#include "utils/performanceCaculate.h"
#include "utils/log.h"

namespace OHOS::Rosen {
namespace Drawing {
thread_local napi_ref JsRectUtils::constructor_ = nullptr;
const std::string CLASS_NAME = "RectUtils";

napi_value JsRectUtils::Init(napi_env env, napi_value exportObj)
{
    napi_property_descriptor properties[] = {
        DECLARE_NAPI_STATIC_FUNCTION("getHeight", JsRectUtils::GetHeight),
        DECLARE_NAPI_STATIC_FUNCTION("getWidth", JsRectUtils::GetWidth),
        DECLARE_NAPI_STATIC_FUNCTION("intersect", JsRectUtils::Intersect),
        DECLARE_NAPI_STATIC_FUNCTION("isEmpty", JsRectUtils::IsEmpty),
        DECLARE_NAPI_STATIC_FUNCTION("offset", JsRectUtils::Offset),
        DECLARE_NAPI_STATIC_FUNCTION("sort", JsRectUtils::Sort),
        DECLARE_NAPI_STATIC_FUNCTION("join", JsRectUtils::Join),
        DECLARE_NAPI_STATIC_FUNCTION("round", JsRectUtils::Round),
        DECLARE_NAPI_STATIC_FUNCTION("roundOut", JsRectUtils::RoundOut),
        DECLARE_NAPI_STATIC_FUNCTION("createRect", JsRectUtils::CreateRect),
        DECLARE_NAPI_STATIC_FUNCTION("isEqual", JsRectUtils::IsEqual),
    };

    napi_value constructor = nullptr;
    napi_status status = napi_define_class(env, CLASS_NAME.c_str(), NAPI_AUTO_LENGTH, Constructor, nullptr,
                                           sizeof(properties) / sizeof(properties[0]), properties, &constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRectUtils::Init Failed to define JsRectUtils class");
        return nullptr;
    }

    status = napi_create_reference(env, constructor, 1, &constructor_);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRectUtils::Init Failed to create reference of constructor");
        return nullptr;
    }

    status = napi_set_named_property(env, exportObj, CLASS_NAME.c_str(), constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRectUtils::Init Failed to set constructor");
        return nullptr;
    }

    return exportObj;
}

napi_value JsRectUtils::Constructor(napi_env env, napi_callback_info info)
{
    size_t argCount = 0;
    napi_value jsThis = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argCount, nullptr, &jsThis, nullptr);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRectUtils::Constructor failed to napi_get_cb_info");
        return nullptr;
    }

    JsRectUtils *jsRectUtils = new(std::nothrow) JsRectUtils();
    if (!jsRectUtils) {
        ROSEN_LOGE("Failed to create JsRectUtils");
        return nullptr;
    }
    status = napi_wrap(env, jsThis, jsRectUtils, JsRectUtils::Destructor, nullptr, nullptr);
    if (status != napi_ok) {
        delete jsRectUtils;
        ROSEN_LOGE("JsRectUtils::Constructor Failed to wrap native instance");
        return nullptr;
    }

    return jsThis;
}

void JsRectUtils::Destructor(napi_env env, void* nativeObject, void* finalize)
{
    (void)finalize;
    if (nativeObject != nullptr) {
        JsRectUtils* napi = reinterpret_cast<JsRectUtils*>(nativeObject);
        delete napi;
    }
}

bool DrawingRectConvertToJsRect(napi_env env, napi_value jsValue, Rect& drawingRect)
{
    if (jsValue == nullptr) {
        ROSEN_LOGE("jsValue is nullptr");
        return false;
    }
    napi_set_named_property(env, jsValue, "left", CreateJsNumber(env, drawingRect.GetLeft()));
    napi_set_named_property(env, jsValue, "top", CreateJsNumber(env, drawingRect.GetTop()));
    napi_set_named_property(env, jsValue, "right", CreateJsNumber(env, drawingRect.GetRight()));
    napi_set_named_property(env, jsValue, "bottom", CreateJsNumber(env, drawingRect.GetBottom()));
    return true;
}

napi_value JsRectUtils::GetHeight(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    return CreateJsNumber(env, drawingRect.GetHeight());
}

napi_value JsRectUtils::GetWidth(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    return CreateJsNumber(env, drawingRect.GetWidth());
}

napi_value JsRectUtils::Intersect(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_TWO] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_TWO);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);

    Drawing::Rect otherDrawingRect;
    double ltrb2[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ONE], ltrb2, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter1 type. The type of left, top, right and bottom must be number.");
    }
    otherDrawingRect = Drawing::Rect(ltrb2[ARGC_ZERO], ltrb2[ARGC_ONE], ltrb2[ARGC_TWO], ltrb2[ARGC_THREE]);

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    bool isIntersect = false;
    isIntersect = drawingRect.Intersect(otherDrawingRect);
    if (isIntersect && !DrawingRectConvertToJsRect(env, argv[ARGC_ZERO], drawingRect)) {
        ROSEN_LOGE("JsRectUtils::Intersect drawing rect failed to convert jsRect");
        return CreateJsValue(env, false);
    }

    return CreateJsValue(env, isIntersect);
}

napi_value JsRectUtils::IsEmpty(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);

    return CreateJsValue(env, drawingRect.IsEmpty());
}

napi_value JsRectUtils::Offset(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_THREE] = { nullptr };
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_THREE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);

    double dx = 0.0;
    GET_DOUBLE_PARAM(ARGC_ONE, dx);
    double dy = 0.0;
    GET_DOUBLE_PARAM(ARGC_TWO, dy);

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    JS_CALL_DRAWING_FUNC(drawingRect.Offset(dx, dy));
    if (!DrawingRectConvertToJsRect(env, argv[ARGC_ZERO], drawingRect)) {
        ROSEN_LOGE("JsRectUtils::Offset drawing rect failed to convert jsRect");
        return nullptr;
    }

    return nullptr;
}

napi_value JsRectUtils::Sort(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    JS_CALL_DRAWING_FUNC(drawingRect.Sort());
    if (!DrawingRectConvertToJsRect(env, argv[ARGC_ZERO], drawingRect)) {
        ROSEN_LOGE("JsRectUtils::Offset drawing rect failed to convert jsRect");
        return nullptr;
    }

    return nullptr;
}

napi_value JsRectUtils::Join(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_TWO] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_TWO);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);

    Drawing::Rect otherDrawingRect;
    double ltrb2[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ONE], ltrb2, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter1 type. The type of left, top, right and bottom must be number.");
    }
    otherDrawingRect = Drawing::Rect(ltrb2[ARGC_ZERO], ltrb2[ARGC_ONE], ltrb2[ARGC_TWO], ltrb2[ARGC_THREE]);

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    bool isJoin = false;
    isJoin = drawingRect.Join(otherDrawingRect);
    if (isJoin && !DrawingRectConvertToJsRect(env, argv[ARGC_ZERO], drawingRect)) {
        ROSEN_LOGE("JsRectUtils::Join drawing rect failed to convert jsRect");
        return CreateJsValue(env, false);
    }

    return CreateJsValue(env, isJoin);
}

napi_value JsRectUtils::Round(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    JS_CALL_DRAWING_FUNC(drawingRect.Round());
    if (!DrawingRectConvertToJsRect(env, argv[ARGC_ZERO], drawingRect)) {
        ROSEN_LOGE("JsRectUtils::Round drawing rect failed to convert jsRect");
        return nullptr;
    }

    return nullptr;
}

napi_value JsRectUtils::RoundOut(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);

    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);

    std::shared_ptr<Drawing::Rect> otherDrawingRect;
    double ltrb2[ARGC_FOUR] = {0};
    otherDrawingRect = std::make_shared<Drawing::Rect>(ltrb2[ARGC_ZERO],
                 ltrb2[ARGC_ONE], ltrb2[ARGC_TWO], ltrb2[ARGC_THREE]);

    Drawing::RectI rectI;
    double ltrb3[ARGC_FOUR] = {0};
    rectI = Drawing::RectI(ltrb3[ARGC_ZERO], ltrb3[ARGC_ONE], ltrb3[ARGC_TWO], ltrb3[ARGC_THREE]);

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);

    rectI = drawingRect.RoundOut();
    otherDrawingRect->SetLeft(rectI.GetLeft());
    otherDrawingRect->SetTop(rectI.GetTop());
    otherDrawingRect->SetRight(rectI.GetRight());
    otherDrawingRect->SetBottom(rectI.GetBottom());

    return GetRectAndConvertToJsValue(env, otherDrawingRect);
}

napi_value JsRectUtils::CreateRect(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_FOUR] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_FOUR);
    
    double l = 0.0;
    GET_DOUBLE_PARAM(ARGC_ZERO, l);
    double t = 0.0;
    GET_DOUBLE_PARAM(ARGC_ONE, t);
    double r = 0.0;
    GET_DOUBLE_PARAM(ARGC_TWO, r);
    double b = 0.0;
    GET_DOUBLE_PARAM(ARGC_THREE, b);
    std::shared_ptr<Drawing::RectF> RectF = std::make_shared<Drawing::RectF>(l, t, r, b);
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    return GetRectAndConvertToJsValue(env, RectF);
}

napi_value JsRectUtils::IsEqual(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_TWO] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_TWO);
    Drawing::Rect drawingRect;
    double ltrb[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ZERO], ltrb, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
    }
    drawingRect = Drawing::Rect(ltrb[ARGC_ZERO], ltrb[ARGC_ONE], ltrb[ARGC_TWO], ltrb[ARGC_THREE]);

    Drawing::Rect otherDrawingRect;
    double ltrb2[ARGC_FOUR] = {0};
    if (!ConvertFromJsRect(env, argv[ARGC_ONE], ltrb2, ARGC_FOUR)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter1 type. The type of left, top, right and bottom must be number.");
    }
    otherDrawingRect = Drawing::Rect(ltrb2[ARGC_ZERO], ltrb2[ARGC_ONE], ltrb2[ARGC_TWO], ltrb2[ARGC_THREE]);

    bool result = (drawingRect == otherDrawingRect);
    return CreateJsValue(env, result);
}
} // namespace Drawing
} // namespace OHOS::Rosen
