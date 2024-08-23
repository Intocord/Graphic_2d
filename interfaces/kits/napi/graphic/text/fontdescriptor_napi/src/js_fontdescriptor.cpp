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

#include "fontdescriptor_napi/include/js_fontdescriptor.h"
#include "font_descriptor_mgr.h"
#include "napi_async_work.h"
#include "napi_common.h"

namespace OHOS::Rosen {
namespace {
std::unordered_map<int, int> g_weightMap = {
    {100, static_cast<int>(FontWeight::W100)},
    {200, static_cast<int>(FontWeight::W200)},
    {300, static_cast<int>(FontWeight::W300)},
    {400, static_cast<int>(FontWeight::W400)},
    {500, static_cast<int>(FontWeight::W500)},
    {600, static_cast<int>(FontWeight::W600)},
    {700, static_cast<int>(FontWeight::W700)},
    {800, static_cast<int>(FontWeight::W800)},
    {900, static_cast<int>(FontWeight::W900)}
};
}
napi_value JsFontDescriptor::Init(napi_env env, napi_value exportObj)
{
    napi_property_descriptor properties[] = {
        DECLARE_NAPI_STATIC_FUNCTION("matchFontDescriptors", JsFontDescriptor::MatchFontDescriptorsAsync),
		DECLARE_NAPI_STATIC_FUNCTION("getSystemFontListByType", JsFontDescriptor::GetSystemFontListByType),
        DECLARE_NAPI_STATIC_FUNCTION("getFontDescriptorByName", JsFontDescriptor::GetFontDescriptorByName),
    };
    
    NAPI_CHECK_AND_THROW_ERROR(
        napi_define_properties(env, exportObj, sizeof(properties) / sizeof(properties[0]), properties) == napi_ok,
        TextErrorCode::ERROR_INVALID_PARAM, "napi_define_properties failed");
    return exportObj;
}

JsFontDescriptor::JsFontDescriptor() {}

template <typename T>
bool JsFontDescriptor::CheckAndConvertProperty(napi_env env, napi_value obj, const std::string& fieldName, T& out)
{
    bool hasValue = false;
    TEXT_ERROR_CHECK(napi_has_named_property(env, obj, fieldName.c_str(), &hasValue) == napi_ok, return false,
        "napi_has_named_property failed");
    if (hasValue) {
        napi_value napiVal = nullptr;
        TEXT_ERROR_CHECK(napi_get_named_property(env, obj, fieldName.c_str(), &napiVal) == napi_ok, return false,
            "napi_get_named_property failed");
        return ConvertFromJsValue(env, napiVal, out);
    }
    return true;
}

bool JsFontDescriptor::ParseFontDescWeight(napi_env env, napi_value obj, int& weight)
{
    int weightEnum = 0;
    TEXT_CHECK_RETURN_VALUE(CheckAndConvertProperty(env, obj, "weight", weightEnum), false);
    for (auto& item : g_weightMap) {
        if (item.second == weightEnum) {
            weight = item.first;
            return true;
        }
    }
    return false;
}

napi_value JsFontDescriptor::MatchFontDescriptorsAsync(napi_env env, napi_callback_info info)
{
    struct MatchFontDescriptorsContext : public ContextBase {
        FontDescriptorPtr matchDesc = nullptr;
        std::set<FontDescriptorPtr> matchResult;
    };
    sptr<MatchFontDescriptorsContext> cb = sptr<MatchFontDescriptorsContext>::MakeSptr();
    auto inputParser = [env, cb](size_t argc, napi_value *argv) {
        cb->status = napi_invalid_arg;
        cb->errCode = static_cast<int32_t>(TextErrorCode::ERROR_INVALID_PARAM);
        cb->errMessage = "Parameter error";
        TEXT_ERROR_CHECK(argc == ARGC_ONE, return, "wrong number of parameters");
        napi_valuetype valueType = napi_undefined;
        TEXT_ERROR_CHECK(napi_typeof(env, argv[0], &valueType) == napi_ok, return, "napi_typeof failed");
        TEXT_ERROR_CHECK(valueType == napi_object, return, "wrong parameter type");

        cb->matchDesc = std::make_shared<TextEngine::FontParser::FontDescriptor>();
        std::vector<std::pair<const char*, std::variant<
            std::reference_wrapper<std::string>,
            std::reference_wrapper<int>,
            std::reference_wrapper<bool>>>> properties = {
                {"postScriptName", cb->matchDesc->postScriptName},
                {"fullName", cb->matchDesc->fullName},
                {"fontFamily", cb->matchDesc->fontFamily},
                {"fontSubfamily", cb->matchDesc->fontSubfamily},
                {"width", cb->matchDesc->width},
                {"italic", cb->matchDesc->italic},
                {"monoSpace", cb->matchDesc->monoSpace},
                {"symbolic", cb->matchDesc->symbolic},
                {"typeStyle", cb->matchDesc->typeStyle},
            };

        for (auto& item : properties) {
            TEXT_CHECK(std::visit([&](auto& p) -> bool {
                TEXT_ERROR_CHECK(CheckAndConvertProperty(env, argv[0], item.first, p.get()), return false,
                    "converter %{public}s failed", item.first);
                return true;
            }, item.second), return);
        }
        TEXT_ERROR_CHECK(ParseFontDescWeight(env, argv[0], cb->matchDesc->weight), return, "weight parsing failed");
        cb->status = napi_ok;
        cb->errCode = static_cast<int32_t>(TextErrorCode::OK);
        cb->errMessage = "";
    };
    cb->GetCbInfo(env, info, inputParser);

    auto executor = [cb]() {
        FontDescriptorMgrInstance.MatchFontDescriptors(cb->matchDesc, cb->matchResult);
    };
    auto complete = [env, cb](napi_value& output) {
        output = JsFontDescriptor::CreateFontDescriptorArray(env, cb->matchResult);
    };
    return NapiAsyncWork::Enqueue(env, cb, "MatchFontDescriptorsAsync", executor, complete);
}

bool JsFontDescriptor::SetProperty(napi_env env, napi_value object, const char* name, napi_value value)
{
    TEXT_ERROR_CHECK(napi_set_named_property(env, object, name, value) == napi_ok, return false,
        "Failed to set %{public}s", name);
    return true;
}

bool JsFontDescriptor::ConvertFontDescWeight(napi_env env, napi_value obj, int weight)
{
    auto iter = g_weightMap.find(weight);
    if (iter == g_weightMap.end()) {
        return false;
    }
    TEXT_CHECK_RETURN_VALUE(SetProperty(env, obj, "weight", CreateJsValue(env, iter->second)), false);
    return true;
}

bool JsFontDescriptor::CreateAndSetProperties(napi_env env, napi_value fontDescriptor, FontDescriptorPtr item)
{
    std::vector<std::pair<const char*, std::variant<int, double, bool, std::string>>> properties = {
        {"path", item->path},
        {"postScriptName", item->postScriptName},
        {"fullName", item->fullName},
        {"fontFamily", item->fontFamily},
        {"fontSubfamily", item->fontSubfamily},
        {"width", item->width},
        {"italic", item->italic},
        {"monoSpace", item->monoSpace},
        {"symbolic", item->symbolic},
        {"size", item->size},
        {"typeStyle", item->typeStyle},
    };

    for (const auto& prop : properties) {
        TEXT_CHECK(std::visit([&](auto& p) -> bool {
            TEXT_CHECK(SetProperty(env, fontDescriptor, prop.first, CreateJsValue(env, p)), return false);
            return true;
        }, prop.second), return false);
    }
    return true;
}

napi_value JsFontDescriptor::CreateFontDescriptorArray(napi_env env, std::set<FontDescriptorPtr>& result)
{
    TEXT_ERROR_CHECK(env != nullptr, return nullptr, "env is nullptr");
    napi_value descArray = nullptr;
    TEXT_ERROR_CHECK(napi_create_array(env, &descArray) == napi_ok, return nullptr, "napi_create_array failed");
    uint32_t index = 0;
    for (const auto& item : result) {
        napi_value fontDescriptor = nullptr;
        TEXT_ERROR_CHECK(napi_create_object(env, &fontDescriptor) == napi_ok, return nullptr,
            "napi_create_object failed");
        TEXT_CHECK(CreateAndSetProperties(env, fontDescriptor, item), return nullptr);
        TEXT_CHECK(ConvertFontDescWeight(env, fontDescriptor, item->weight), return nullptr);
        TEXT_ERROR_CHECK(napi_set_element(env, descArray, index++, fontDescriptor) == napi_ok, return nullptr,
            "napi_set_element failed");
    }
    return descArray;
}

napi_value JsFontDescriptor::CreateFontDescriptor(napi_env env, FontDescriptorPtr& result)
{
    TEXT_ERROR_CHECK(env != nullptr, return nullptr, "env is nullptr");
    napi_value fontDescriptor = nullptr;
    TEXT_ERROR_CHECK(napi_create_object(env, &fontDescriptor) == napi_ok, return nullptr,
        "napi_create_object failed");
    TEXT_CHECK(CreateAndSetProperties(env, fontDescriptor, result), return nullptr);
    TEXT_CHECK(ConvertFontDescWeight(env, fontDescriptor, result->weight), return nullptr);
    return fontDescriptor;
}

napi_value JsFontDescriptor::GetSystemFontListByType(napi_env env, napi_callback_info info)
{
    struct GetSystemFontListContext : public ContextBase {
        TextEngine::FontParser::SystemFontType systemFontType;
        std::set<std::string> fontList;
    };

    sptr<GetSystemFontListContext> context = new (std::nothrow) GetSystemFontListContext();
    NAPI_CHECK_AND_THROW_ERROR(context != nullptr, TextErrorCode::ERR_NO_MEMORY,
        "GetSystemFontList failed, no memory");

    auto inputParser = [env, context](size_t argc, napi_value *argv) {
        TEXT_ERROR_CHECK(argv != nullptr, return, "GetSystemFontListByType inputParser argv is nullptr");
        NAPI_CHECK_ARGS_RETURN_VOID(context, context->status == napi_ok, napi_invalid_arg,
            "GetSystemFontList status error", TextErrorCode::ERROR_INVALID_PARAM);
        NAPI_CHECK_ARGS_RETURN_VOID(context, argc == ARGC_ONE, napi_invalid_arg,
            "GetSystemFontList argc is invalid", TextErrorCode::ERROR_INVALID_PARAM);
        NAPI_CHECK_ARGS_RETURN_VOID(context, ConvertFromJsValue(env, argv[0], context->systemFontType), 
            napi_invalid_arg, "GetSystemFontListByType inputParser systemFontType is invalid", 
            TextErrorCode::ERROR_INVALID_PARAM);
    };

    context->GetCbInfo(env, info, inputParser);

    auto executor = [context]() {
        FontDescriptorMgrInstance.GetSystemFontList(context->systemFontType, context->fontList);
    };

    auto complete = [env, context](napi_value& output) {
        output = JsFontDescriptor::CreateFontList(env, context->fontList);
    };

    return NapiAsyncWork::Enqueue(env, context, "GetSystemFontList", executor, complete);
}

napi_value JsFontDescriptor::CreateFontList(napi_env env, std::set<std::string>& fontList)
{
    TEXT_ERROR_CHECK(env != nullptr, return nullptr, "JsFontDescriptor::CreateFontList env is nullptr");
    napi_value fullNameArray = nullptr;
    TEXT_ERROR_CHECK(napi_create_array(env, &fullNameArray) == napi_ok, return nullptr, 
        "JsFontDescriptor::CreateFontList napi_create_array failed");
    uint32_t index = 0;
    for (const auto& item : fontList) {
        napi_value fullName = nullptr;
        TEXT_ERROR_CHECK(napi_create_string_utf8(env, item.c_str(), NAPI_AUTO_LENGTH, &fullName) == napi_ok, 
            return nullptr, "%{public}d: napi_create_string_utf8 failed", __LINE__);
        TEXT_ERROR_CHECK(napi_set_element(env, fullNameArray, index++, fullName) == napi_ok, return nullptr,
            "%{public}d: napi_set_element failed", __LINE__);
    }
    return fullNameArray;
}

napi_value JsFontDescriptor::GetFontDescriptorByName(napi_env env, napi_callback_info info)
{
    struct GetFontDescriptorContext : public ContextBase {
        std::string fullName;
        FontDescriptorPtr resultDesc {nullptr};
    };

    sptr<GetFontDescriptorContext> context = new (std::nothrow) GetFontDescriptorContext();
    NAPI_CHECK_AND_THROW_ERROR(context != nullptr, TextErrorCode::ERR_NO_MEMORY,
        "GetFontDescriptorByName failed, no memory");

    auto inputParser = [env, context](size_t argc, napi_value *argv) {
        TEXT_ERROR_CHECK(argv != nullptr, return, "GetFontDescriptorByName inputParser argv is nullptr");
        NAPI_CHECK_ARGS_RETURN_VOID(context, context->status == napi_ok, napi_invalid_arg,
            "GetFontDescriptorByName status error", TextErrorCode::ERROR_INVALID_PARAM);
        NAPI_CHECK_ARGS_RETURN_VOID(context, argc == ARGC_ONE, napi_invalid_arg, 
            "GetFontDescriptorByName argc is invalid", TextErrorCode::ERROR_INVALID_PARAM);
        NAPI_CHECK_ARGS_RETURN_VOID(context, ConvertFromJsValue(env, argv[0], context->fullName), napi_invalid_arg,
            "GetFontDescriptorByName inputParser fullName is invalid", TextErrorCode::ERROR_INVALID_PARAM);
    };

    context->GetCbInfo(env, info, inputParser);

    auto executor = [context]() {
        FontDescriptorMgrInstance.GetFontDescriptorByName(context->fullName, context->resultDesc);
    };

    auto complete = [env, context](napi_value& output) {
        if (context->resultDesc == nullptr) {
            return;
        }
        output = JsFontDescriptor::CreateFontDescriptor(env, context->resultDesc);
    };

    return NapiAsyncWork::Enqueue(env, context, "GetFontDescriptorByName", executor, complete);
}
}