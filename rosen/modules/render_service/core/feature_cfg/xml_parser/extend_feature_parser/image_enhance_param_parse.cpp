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

#include "common/rs_common_hook.h"
#include "image_enhance_param_parse.h"

#include "hgm_core.h"

namespace OHOS::Rosen {
int32_t ImageEnhanceParamParse::ParseFeatureParam(FeatureParamMapType& featureMap, xmlNode& node)
{
    RS_LOGI("ImageEnhanceParamParse start");
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        RS_LOGE("ImageEnhanceParamParse stop parsing, no children nodes");
        return PARSE_GET_CHILD_FAIL;
    }

    currNode = currNode->xmlChildrenNode;
    for (; currNode; currNode = currNode->next) {
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        std::string nodeName = ExtractPropertyValue("name", *currNode);
        if (nodeName == "ImageEnhance" && ParseImageEnhanceInternal(*currNode) != PARSE_EXEC_SUCCESS) {
            RS_LOGD("ImageEnhanceParamParse stop parsing, parse internal fail");
            return PARSE_INTERNAL_FAIL;
        }
        if (nodeName == "ImageEnhanceParam" && ParseImageEnhanceParamInternal(*currNode) != PARSE_EXEC_SUCCESS) {
            RS_LOGD("ImageEnhanceParamParse stop parsing, parse param internal fail");
            return PARSE_INTERNAL_FAIL;
        }
        if ((nodeName == "SLR" || nodeName == "ESR") &&
            ParseImageEnhanceAlgoInternal(*currNode) != PARSE_EXEC_SUCCESS) {
            RS_LOGD("ImageEnhanceParamParse stop parsing, parse algo internal fail");
            return PARSE_INTERNAL_FAIL;
        }
    }
    return PARSE_EXEC_SUCCESS;
}

int32_t ImageEnhanceParamParse::ParseImageEnhanceInternal(xmlNode& node)
{
    int xmlParamType = GetXmlNodeAsInt(node);
    if (xmlParamType != PARSE_XML_FEATURE_MULTIPARAM ||
        ParseFeatureMultiParamForApp(node) != PARSE_EXEC_SUCCESS) {
        return PARSE_INTERNAL_FAIL;
    }
    HgmTaskHandleThread::Instance().PostTask([]() {
        auto& hgmCore = HgmCore::Instance();
        hgmCore.SetImageEnhanceScene(ImageEnhanceParam::GetImageEnhanceScene());
        RS_LOGI("ImageEnhanceParamParse postTask about ImageEnhanceScene");
    });
    return PARSE_EXEC_SUCCESS;
}

int32_t ImageEnhanceParamParse::ParseFeatureMultiParamForApp(xmlNode& node)
{
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        return PARSE_GET_CHILD_FAIL;
    }
    currNode = currNode->xmlChildrenNode;
    for (; currNode; currNode = currNode->next) {
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        std::string appName = ExtractPropertyValue("name", *currNode);
        RS_LOGI("ImageEnhanceParamParse ImageEnhanceApp: appName:%{public}s", appName.c_str());
        if (!appName.empty()) {
            ImageEnhanceParam::SetImageEnhanceScene(appName);
        }
    }
    return PARSE_EXEC_SUCCESS;
}

int32_t ImageEnhanceParamParse::ParseImageEnhanceParamInternal(xmlNode& node)
{
    int xmlParamType = GetXmlNodeAsInt(node);
    if (xmlParamType != PARSE_XML_FEATURE_MULTIPARAM ||
        ParseImageEnhanceParam(node) != PARSE_EXEC_SUCCESS) {
        return PARSE_INTERNAL_FAIL;
    }
    return PARSE_EXEC_SUCCESS;
}

int32_t ImageEnhanceParamParse::ParseImageEnhanceParam(xmlNode& node)
{
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        return PARSE_GET_CHILD_FAIL;
    }
    currNode = currNode->xmlChildrenNode;
    RSImageDetailEnhanceParams params;
    const std::unordered_map<std::string, std::function<bool(xmlNode&)>> handlers = {
        { "MinSize", [&] (xmlNode& node) {return ExtractValue<int>(node, "%d", params.minSize);} },
        { "MaxSize", [&] (xmlNode& node) {return ExtractValue<int>(node, "%d", params.maxSize);} },
        { "MinScaleRatio", [&] (xmlNode& node) {return ExtractValue<float>(node, "%f", params.minScaleRatio);} },
        { "MaxScaleRatio", [&] (xmlNode& node) {return ExtractValue<float>(node, "%f", params.maxScaleRatio);} },
    };
    for (; currNode; currNode = currNode->next) {
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        auto it = handlers.find(ExtractPropertyValue("name", *currNode));
        if (it == handlers.end()) {
            return PARSE_INTERNAL_FAIL;
        }
        if (!it->second(*currNode)) {
            return PARSE_INTERNAL_FAIL;
        }
    }
    RsCommonHook::Instance().SetImageEnhanceParams(params);
    return PARSE_EXEC_SUCCESS;
}

int32_t ImageEnhanceParamParse::ParseImageEnhanceAlgoInternal(xmlNode& node)
{
    int xmlParamType = GetXmlNodeAsInt(node);
    if (xmlParamType != PARSE_XML_FEATURE_MULTIPARAM ||
        ParseImageEnhanceAlgoParam(node) != PARSE_EXEC_SUCCESS) {
        return PARSE_INTERNAL_FAIL;
    }
    return PARSE_EXEC_SUCCESS;
}

int32_t ImageEnhanceParamParse::ParseImageEnhanceAlgoParam(xmlNode& node)
{
    std::string name = ExtractPropertyValue("name", node);
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        return PARSE_GET_CHILD_FAIL;
    }
    currNode = currNode->xmlChildrenNode;
    RSImageDetailEnhanceAlgoParams algoParams;
    RSImageDetailEnhanceRangeParams params;
    const std::unordered_map<std::string, std::function<bool(xmlNode&)>> handlers = {
        { "RangeMin", [&] (xmlNode& node) {return ExtractValue<float>(node, "%f", params.rangeMin);} },
        { "RangeMax", [&] (xmlNode& node) {return ExtractValue<float>(node, "%f", params.rangeMax);} },
        { "param", [&] (xmlNode& node) {
            if (ExtractValue<float>(node, "%f", params.effectParam)) {
                algoParams.rangeParams.push_back(params);
                return true;
            } else {
                return false;
            }} },
        { "MinSize", [&] (xmlNode& node) {return ExtractValue<int>(node, "%d", algoParams.minSize);} },
        { "MaxSize", [&] (xmlNode& node) {return ExtractValue<int>(node, "%d", algoParams.maxSize);} },
    };
    for (; currNode; currNode = currNode->next) {
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        auto it = handlers.find(ExtractPropertyValue("name", *currNode));
        if (it == handlers.end()) {
            return PARSE_INTERNAL_FAIL;
        }
        if (!it->second(*currNode)) {
            return PARSE_INTERNAL_FAIL;
        }
    }
    RsCommonHook::Instance().SetImageEnhanceAlgoParams(name, algoParams);
    return PARSE_EXEC_SUCCESS;
}

} // namespace OHOS::Rosen