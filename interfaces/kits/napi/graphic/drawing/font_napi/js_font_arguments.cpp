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

#include "js_font_arguments.h"

#include "native_value.h"

#include "js_drawing_utils.h"


namespace OHOS::Rosen {
namespace Drawing {
thread_local napi_ref JsFontArguments::constructor_ = nullptr;
const std::string CLASS_NAME = "FontArguments";
napi_value JsFontArguments::Init(napi_env env, napi_value exportObj)
{
    napi_property_descriptor properties[] = {
        DECLARE_NAPI_FUNCTION("addVariation", JsFontArguments::AddVariation),
    };

    napi_value constructor = nullptr;
    napi_status status = napi_define_class(env, CLASS_NAME.c_str(), NAPI_AUTO_LENGTH, Constructor, nullptr,
                                           sizeof(properties) / sizeof(properties[0]), properties, &constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsFontArguments::Init failed to define Tool class");
        return nullptr;
    }

    status = napi_create_reference(env, constructor, 1, &constructor_);
    if (status != napi_ok) {
        ROSEN_LOGE("JsFontArguments::Init Failed to create reference of constructor");
        return nullptr;
    }

    status = napi_set_named_property(env, exportObj, CLASS_NAME.c_str(), constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsFontArguments::Init Failed to set constructor");
        return nullptr;
    }

    return exportObj;
}

napi_value JsFontArguments::Constructor(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_ZERO;
    napi_value jsThis = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argc, nullptr, &jsThis, nullptr);
    if (status != napi_ok) {
        ROSEN_LOGE("failed to napi_get_cb_info");
        return nullptr;
    }
    if (argc != ARGC_ZERO) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Invalid params.");
    }

    auto fontArguments = std::make_shared<FontArgumentsHelper>();
    JsFontArguments *jsFontArguments = new JsFontArguments(fontArguments);

    status = napi_wrap(env, jsThis, jsFontArguments, JsFontArguments::Destructor, nullptr, nullptr);
    if (status != napi_ok) {
        delete jsFontArguments;
        ROSEN_LOGE("failed to wrap native instance");
        return nullptr;
    }
    return jsThis;
}

void JsFontArguments::Destructor(napi_env env, void *nativeObject, void *finalize)
{
    (void)finalize;
    if (nativeObject != nullptr) {
        JsFontArguments *napi = reinterpret_cast<JsFontArguments *>(nativeObject);
        delete napi;
    }
}

JsFontArguments::~JsFontArguments()
{
    m_fontArguments = nullptr;
}

std::shared_ptr<FontArgumentsHelper> JsFontArguments::GetFontArgumentsHelper()
{
    return m_fontArguments;
}

void JsFontArguments::ConvertToFontArguments(const FontArgumentsHelper& fontArgumentsHelper,
    FontArguments& fontArguments)
{
    fontArguments.SetCollectionIndex(fontArgumentsHelper.fontCollectionIndex_);
    fontArguments.SetVariationDesignPosition({reinterpret_cast<const FontArguments::VariationPosition::Coordinate*>(
        fontArgumentsHelper.coordinate_.data()), fontArgumentsHelper.coordinate_.size()});
}

uint32_t JsFontArguments::ConvertAxisToNumber(std::string axis)
{
    return (((uint32_t)axis[ARGC_ZERO] << 24) | ((uint32_t)axis[ARGC_ONE] << 16) |
            ((uint32_t)axis[ARGC_TWO] << 8) | (uint32_t)axis[ARGC_THREE]);
}

napi_value JsFontArguments::AddVariation(napi_value env, napi_callback_info info)
{
    size_t argc = ARGC_TWO;
    napi_value argv[ARGC_TWO] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_TWO, ARGC_TWO);

    std::string axis = "";
    GET_JSVALUE_PARAM(ARGC_ZERO, axis);

    double value = 0.0;
    GET_DOUBLE_PARAM(ARGC_ONE, value);

    JsFontArguments* jsFontArguments = CheckParamsAndGetThis<JsFontArguments>(env, info);
    if (jsFontArguments == nullptr) {
        ROSEN_LOGE("JsFontArguments::AddVariation this is nullptr");
        return nullptr;
    }
    auto fontArgumentsHelper = jsFontArguments->GetFontArgumentsHelper();
    if (jsFontArguments == nullptr) {
        ROSEN_LOGE("JsFontArguments::AddVariation failed to GetFontArgumentsHelper");
        return nullptr;
    }
    fontArgumentsHelper->coordinate_.push_back({ConvertAxisToNumber(axis), (float)value});
    return nullptr;
}
} // namespace Drawing
} // namespace OHOS::Rosen