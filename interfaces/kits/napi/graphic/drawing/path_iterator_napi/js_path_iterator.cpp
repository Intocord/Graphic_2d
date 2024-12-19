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

#include "path_napi/js_path.h"
#include "js_path_iterator.h"

#include "native_value.h"

#include "js_drawing_utils.h"
#include "utils/performanceCaculate.h"

namespace OHOS::Rosen {
namespace Drawing {
thread_local napi_ref JsPathIterator::constructor_ = nullptr;
const std::string CLASS_NAME = "PathIterator";

static const napi_property_descriptor g_properties[] = {
    DECLARE_NAPI_FUNCTION("next", JsPathIterator::Next),
    DECLARE_NAPI_FUNCTION("hasNext", JsPathIterator::HasNext),
    DECLARE_NAPI_FUNCTION("peek", JsPathIterator::Peek),
};

napi_value JsPathIterator::Init(napi_env env, napi_value exportObj)
{
    napi_value constructor = nullptr;
    napi_status status = napi_define_class(env, CLASS_NAME.c_str(), NAPI_AUTO_LENGTH, Constructor, nullptr,
        sizeof(g_properties) / sizeof(g_properties[0]), g_properties, &constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("Failed to define PathIterator class");
        return nullptr;
    }

    status = napi_create_reference(env, constructor, 1, &constructor_);
    if (status != napi_ok) {
        ROSEN_LOGE("Failed to create reference of constructor");
        return nullptr;
    }

    status = napi_set_named_property(env, exportObj, CLASS_NAME.c_str(), constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("Failed to set constructor");
        return nullptr;
    }

    return exportObj;
}

napi_value JsPathIterator::Constructor(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_ONE;
    napi_value argv[ARGC_ONE] = {nullptr};
    napi_value jsThis = nullptr;
    JsPathIterator* jsPathIterator = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argc, argv, &jsThis, nullptr);
    if (status != napi_ok) {
        ROSEN_LOGE("PathIterator::Constructor Failed to napi_get_cb_info");
        return nullptr;
    }
    if (argc == ARGC_ZERO) {
        PathIterator* pathIterator = new PathIterator();
        jsPathIterator = new JsPathIterator(pathIterator);
    } else if (argc == ARGC_ONE) {
        napi_valuetype valueType = napi_undefined;
        if (argv[0] == nullptr || napi_typeof(env, argv[0], &valueType) != napi_ok || valueType != napi_object) {
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "JsPathIterator::Constructor Argv[0] is invalid");
        }
        JsPath* path = nullptr;
        GET_UNWRAP_PARAM(ARGC_ZERO, path);
        PathIterator* p = new PathIterator(*path->GetPath());
        jsPathIterator = new JsPathIterator(p);
    } else {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect number of parameters.");
    }
    if (!jsPathIterator) {
        ROSEN_LOGE("Failed to create JsPathIterator");
        return nullptr;
    }
    status = napi_wrap(env, jsThis, jsPathIterator,
        JsPathIterator::Destructor, nullptr, nullptr);
    if (status != napi_ok) {
        delete jsPathIterator;
        ROSEN_LOGE("JsPathIterator::Constructor Failed to wrap native instance");
        return nullptr;
    }
    return jsThis;
}

void JsPathIterator::Destructor(napi_env env, void *nativeObject, void *finalize)
{
    (void)finalize;
    if (nativeObject != nullptr) {
        JsPathIterator *napi = reinterpret_cast<JsPathIterator *>(nativeObject);
        delete napi;
    }
}

napi_value JsPathIterator::CreateJsPathIterator(napi_env env, PathIterator* iter)
{
    napi_value constructor = nullptr;
    napi_value result = nullptr;
    napi_status status = napi_get_reference_value(env, constructor_, &constructor);
    if (status == napi_ok) {
        auto jsPathIterator = new JsPathIterator(iter);
        napi_create_object(env, &result);
        if (result == nullptr) {
            delete jsPathIterator;
            ROSEN_LOGE("JsPathIterator::CreateJsPath Create pathiterator object failed!");
            return nullptr;
        }
        status = napi_wrap(env, result, jsPathIterator, JsPathIterator::Destructor, nullptr, nullptr);
        if (status != napi_ok) {
            delete jsPathIterator;
            ROSEN_LOGE("JsPathIterator::CreateJsPath failed to wrap native instance");
            return nullptr;
        }
        napi_define_properties(env, result, sizeof(g_properties) / sizeof(g_properties[0]), g_properties);
        return result;
    }
    return result;
}

JsPathIterator::~JsPathIterator()
{
    if (m_iter != nullptr) {
        delete m_iter;
        m_iter = nullptr;
    }
}

napi_value JsPathIterator::Next(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    JsPathIterator* me = CheckParamsAndGetThis<JsPathIterator>(env, info);
    return (me != nullptr) ? me->OnNext(env, info) : nullptr;
}

napi_value JsPathIterator::HasNext(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    JsPathIterator* me = CheckParamsAndGetThis<JsPathIterator>(env, info);
    return (me != nullptr) ? me->OnHasNext(env, info) : nullptr;
}

napi_value JsPathIterator::Peek(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    JsPathIterator* me = CheckParamsAndGetThis<JsPathIterator>(env, info);
    return (me != nullptr) ? me->OnPeek(env, info) : nullptr;
}

napi_value JsPathIterator::OnNext(napi_env env, napi_callback_info info)
{
    if (m_iter == nullptr) {
        ROSEN_LOGE("JsPathIterator::OnNext pathiterator is nullptr");
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid params.");
    }

    size_t argc = ARGC_TWO;
    napi_value argv[ARGC_TWO] = { nullptr };
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_ONE, ARGC_TWO);

    napi_value array = argv[ARGC_ZERO];

    int32_t offset = 0;
    if (argc == ARGC_TWO) {
        GET_INT32_PARAM(ARGC_ONE, offset);
        if (offset < 0) {
            ROSEN_LOGE("JsPathIterator::OnNext offset is incorrect.");
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect offset.");
        }
    }

    uint32_t size = 0;
    if (napi_get_array_length(env, array, &size) != napi_ok || (size < 0) ||
        (size < static_cast<uint32_t>(offset) + 4)) {
        ROSEN_LOGE("JsPathIterator::OnNext array size is incorrect.");
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect array size.");
    }

    Point* points = new Point[size];
    if (!(ConvertFromJsPointsArray(env, array, points, size))) {
        ROSEN_LOGE("JsPathIterator::OnNext Argv is invalid");
        return nullptr;
    }

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    int32_t verb = static_cast<int32_t>(m_iter->Next(points, offset));

    for (uint32_t i = 0; i < size; i++) {
        if (napi_set_element(env, array, i, ConvertPointToJsValue(env, points[i])) != napi_ok) {
            ROSEN_LOGE("JsPathIterator::OnNext set array failed");
            return nullptr;
        }
    }
    return CreateJsNumber(env, verb);
}

napi_value JsPathIterator::OnPeek(napi_env env, napi_callback_info info)
{
    if (m_iter == nullptr) {
        ROSEN_LOGE("JsPathIterator::OnPeek pathiterator is nullptr");
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid params.");
    }

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    return CreateJsNumber(env, static_cast<int32_t>(m_iter->Peek()));
}

napi_value JsPathIterator::OnHasNext(napi_env env, napi_callback_info info)
{
    if (m_iter == nullptr) {
        ROSEN_LOGE("JsPathIterator::OnHasNext pathiterator is nullptr");
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid params.");
    }

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    bool hasNext = false;
    if (m_iter->GetVerb() != PathVerb::Done) {
        hasNext = true;
    }
    return CreateJsValue(env, hasNext);
}

PathIterator* JsPathIterator::GetPathIterator()
{
    return m_iter;
}
} // namespace Drawing
} // namespace OHOS::Rosen
