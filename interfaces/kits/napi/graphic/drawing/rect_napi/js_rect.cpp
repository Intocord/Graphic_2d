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

#include "js_rect.h"
#include "js_common.h"
#include "js_drawing_utils.h"
#include "native_value.h"

namespace OHOS::Rosen {
namespace Drawing {
thread_local napi_ref JsRect::constructor_ = nullptr;
const std::string CLASS_NAME = "Rect";
napi_value JsRect::Init(napi_env env, napi_value exportObj)
{
    napi_property_descriptor properties[] = {

    };

    napi_value constructor = nullptr;
    napi_status status = napi_define_class(env, CLASS_NAME.c_str(), NAPI_AUTO_LENGTH, Constructor, nullptr,
                                           sizeof(properties) / sizeof(properties[0]), properties, &constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRect::Init Failed to define Rect class");
        return nullptr;
    }

    status = napi_create_reference(env, constructor, 1, &constructor_);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRect::Init Failed to create reference of constructor");
        return nullptr;
    }

    status = napi_set_named_property(env, exportObj, CLASS_NAME.c_str(), constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRect::Init Failed to set constructor");
        return nullptr;
    }

    return exportObj;
}

napi_value JsRect::Constructor(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_FOUR;
    napi_value argv[ARGC_FOUR] = {nullptr};
    napi_value jsThis = nullptr;
    JsRect *jsRect = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argc, argv, &jsThis, nullptr);
    if (status != napi_ok) {
        ROSEN_LOGE("JsRect::Constructor failed to napi_get_cb_info");
        return nullptr;
    }
    Drawing::Rect* drawingRect = nullptr;
    if (argc == ARGC_ZERO) {
        drawingRect = new(std::nothrow) Drawing::Rect();
        if (drawingRect == nullptr) {
            ROSEN_LOGE("Failed to create Rect");
            return nullptr;
        }
        jsRect = new(std::nothrow) JsRect(*drawingRect);
    } else if (argc == ARGC_FOUR) {
        double left = 0.0;
        GET_DOUBLE_PARAM(ARGC_ZERO, left);
        double top = 0.0;
        GET_DOUBLE_PARAM(ARGC_ONE, top);
        double right = 0.0;
        GET_DOUBLE_PARAM(ARGC_TWO, right);
        double bottom = 0.0;
        GET_DOUBLE_PARAM(ARGC_THREE, bottom);
        drawingRect = new(std::nothrow) Drawing::Rect(left, top, right, bottom);
        if (drawingRect == nullptr) {
            ROSEN_LOGE("Failed to create Rect");
            return nullptr;
        }
        jsRect = new(std::nothrow) JsRect(*drawingRect);
    } else {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect number of parameters.");
    }

    if (!jsRect) {
        delete drawingRect;
        ROSEN_LOGE("Failed to create JsRect");
        return nullptr;
    }
    status = napi_wrap(env, jsThis, jsRect, JsRect::Destructor, nullptr, nullptr);
    if (status != napi_ok) {
        delete jsRect;
        ROSEN_LOGE("JsRect::Constructor Failed to wrap native instance");
        return nullptr;
    }

    return jsThis;
}

void JsRect::Destructor(napi_env env, void* nativeObject, void* finalize)
{
    (void)finalize;
    if (nativeObject != nullptr) {
        JsRect* napi = reinterpret_cast<JsRect*>(nativeObject);
        delete napi;
    }
}

const Rect& JsRect::GetRect()
{
    return m_rect;
}

napi_value JsRect::IsEquals(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    JsRect* rect = CheckParamsAndGetThis<JsRect>(env, info);
    return (rect != nullptr) ? rect->OnIsEquals(env, info) : nullptr;
}

napi_value JsRect::OnIsEquals(napi_env env, napi_callback_info info)
{
    napi_value argv[ARGC_TWO] = { nullptr };
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_TWO);
    RectF& rect = *new RectF();
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    bool result = (m_rect == rect);
    return CreateJsValue(env, result);
}
} // namespace Drawing
} // namespace OHOS::Rosen
