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

#include "napi_async_work.h"
#include "napi_common.h"
#include "utils/text_log.h"

namespace OHOS::Rosen {
ContextBase::~ContextBase()
{
    TEXT_LOGI("no memory leak after callback or promise[resolved/rejected]");
    TEXT_CHECK(env != nullptr, return);
    TEXT_CHECK(work == nullptr, napi_delete_async_work(env, work));
    TEXT_CHECK(callbackRef == nullptr, napi_delete_reference(env, callbackRef));

    napi_status deStatus = napi_delete_reference(env, selfRef);
    TEXT_ERROR_CHECK(deStatus == napi_ok, return, "Failed to delete selfRef");

    env = nullptr;
    callbackRef = nullptr;
    selfRef = nullptr;
}

void ContextBase::GetCbInfo(napi_env envi, napi_callback_info info, NapiCbInfoParser parser, bool sync)
{
    env = envi;
    size_t argc = ARGC_MAX;
    napi_value argv[ARGC_MAX] = {nullptr};
    status = napi_get_cb_info(env, info, &argc, argv, &self, nullptr);
    NAPI_CHECK_ARGS_RETURN_VOID(this, status == napi_ok, status, "Failed to get cb_info", TextErrorCode::ERROR);
    NAPI_CHECK_ARGS_RETURN_VOID(this, argc <= ARGC_MAX, status, "too many arguments",
        TextErrorCode::ERROR_INVALID_PARAM);
    NAPI_CHECK_ARGS_RETURN_VOID(this, self, status, "no JavaScript this argument",
        TextErrorCode::ERROR_INVALID_PARAM);

    status = napi_create_reference(env, self, 1, &selfRef);
    NAPI_CHECK_ARGS_RETURN_VOID(this, status == napi_ok, status, "Failed to create selfRef", TextErrorCode::ERROR);

    status = napi_unwrap(env, self, &native);
    NAPI_CHECK_ARGS_RETURN_VOID(this, status == napi_ok, status, "Failed to unwrap self", TextErrorCode::ERROR);

    if (!sync && (argc > 0)) {
        // get the last arguments :: <callback>
        size_t index = argc - 1;
        napi_valuetype type = napi_undefined;
        napi_status tyst = napi_typeof(env, argv[index], &type);
        if ((tyst == napi_ok) && (type == napi_function)) {
            status = napi_create_reference(env, argv[index], 1, &callbackRef);
            NAPI_CHECK_ARGS_RETURN_VOID(this, status == napi_ok, status, "Failed to callback ref",
                TextErrorCode::ERROR);
            argc = index;
            TEXT_LOGD("async callback, no promise");
        } else {
            TEXT_LOGD("no callback, async promise");
        }
    }

    if (parser) {
        parser(argc, argv);
    } else {
        NAPI_CHECK_ARGS_RETURN_VOID(this, argc == 0, status, "required no arguments",
            TextErrorCode::ERROR_INVALID_PARAM);
    }
}

napi_value NapiAsyncWork::Enqueue(napi_env env, std::shared_ptr<ContextBase> contextBase, const std::string& name,
                                  NapiAsyncExecute execute, NapiAsyncComplete complete)
{
    TEXT_ERROR_CHECK(contextBase, return nullptr, "contextBase is nullptr");
    contextBase->execute = std::move(execute);
    contextBase->complete = std::move(complete);
    napi_value promise = nullptr;
    napi_status enStatus = napi_invalid_arg;
    if (contextBase->callbackRef == nullptr) {
        enStatus = napi_create_promise(contextBase->env, &contextBase->deferred, &promise);
        TEXT_ERROR_CHECK(enStatus == napi_ok, return nullptr, "Failed to create a deferred object and a promise");
    } else {
        enStatus = napi_get_undefined(contextBase->env, &promise);
        TEXT_ERROR_CHECK(enStatus == napi_ok, return nullptr, "Failed to set the promise to undefined");
    }

    napi_value resource = nullptr;
    enStatus = napi_create_string_utf8(contextBase->env, name.c_str(), NAPI_AUTO_LENGTH, &resource);
    TEXT_ERROR_CHECK(enStatus == napi_ok, return nullptr, "Failed to create UTF-8 string resource");
    enStatus = napi_create_async_work(
        contextBase->env, nullptr, resource,
        [](napi_env env, void* data) {
            TEXT_ERROR_CHECK(data, return, "napi_async_execute_callback nullptr");
            auto contextBase = reinterpret_cast<ContextBase*>(data);
            if (contextBase && contextBase->execute && contextBase->status == napi_ok) {
                contextBase->execute();
            }
        },
        [](napi_env env, napi_status status, void* data) {
            TEXT_ERROR_CHECK(data, return, "napi_async_complete_callback nullptr");
            auto contextBase = reinterpret_cast<ContextBase*>(data);
            TEXT_ERROR_CHECK(contextBase, return, "contextBase is nullptr");

            if ((status != napi_ok) && contextBase && (contextBase->status == napi_ok)) {
                contextBase->status = status;
            }
            if (contextBase && (contextBase->complete) && (status == napi_ok) && (contextBase->status == napi_ok)) {
                contextBase->complete(contextBase->output);
            }
            GenerateOutput(*contextBase);
        },
        reinterpret_cast<void*>(contextBase.get()), &contextBase->work);
    TEXT_ERROR_CHECK(enStatus == napi_ok, return nullptr, "Failed to create async work");
    enStatus = napi_queue_async_work_with_qos(contextBase->env, contextBase->work, napi_qos_user_initiated);
    TEXT_ERROR_CHECK(enStatus == napi_ok, return nullptr, "Failed to queue async_work with napi_qos_user_initiated");
    contextBase->hold = contextBase; // save crossing-thread contextBase.
    return promise;
}

void NapiAsyncWork::GenerateOutput(ContextBase& contextBase)
{
    napi_value result[RESULT_ALL] = {nullptr};
    napi_status genStatus = napi_invalid_arg;
    if (contextBase.status == napi_ok) {
        genStatus = napi_get_undefined(contextBase.env, &result[RESULT_ERROR]);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to set RESULT_ERROR to undefined");
        if (contextBase.output == nullptr) {
            genStatus = napi_get_undefined(contextBase.env, &contextBase.output);
            TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to set contextBase.output to undefined");
        }
        result[RESULT_DATA] = contextBase.output;
    } else {
        napi_value message = nullptr;
        napi_value code = nullptr;
        genStatus =
            napi_create_string_utf8(contextBase.env, contextBase.errMessage.c_str(), NAPI_AUTO_LENGTH, &message);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to create UTF-8 string message");
        genStatus = napi_create_error(contextBase.env, nullptr, message, &result[RESULT_ERROR]);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to create error RESULT_ERROR");
        genStatus = napi_create_int32(contextBase.env, contextBase.errCode, &code);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to create int32_object for errCode");
        genStatus = napi_set_named_property(contextBase.env, result[RESULT_ERROR], "code", code);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to set 'code' property on RESULT_ERROR");
        genStatus = napi_get_undefined(contextBase.env, &result[RESULT_DATA]);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to set RESULT_DATA to undefined");
    }
    if (contextBase.deferred != nullptr) {
        if (contextBase.status == napi_ok) {
            TEXT_LOGD("deferred promise resolved");
            genStatus = napi_resolve_deferred(contextBase.env, contextBase.deferred, result[RESULT_DATA]);
            TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to resolve deferred with RESULT_DATA");
        } else {
            TEXT_LOGD("deferred promise rejected");
            genStatus = napi_reject_deferred(contextBase.env, contextBase.deferred, result[RESULT_ERROR]);
            TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to reject deferred with RESULT_ERROR");
        }
    } else {
        napi_value callback = nullptr;
        genStatus = napi_get_reference_value(contextBase.env, contextBase.callbackRef, &callback);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to get reference value for the callbackRef");
        napi_value callbackResult = nullptr;
        TEXT_LOGD("call callback function");
        genStatus = napi_call_function(contextBase.env, nullptr, callback, RESULT_ALL, result, &callbackResult);
        TEXT_ERROR_CHECK(genStatus == napi_ok, return, "Failed to call callback function");
    }

    contextBase.hold.reset(); // release contextBase.
}
}