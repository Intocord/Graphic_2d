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

#include "rs_hwc_xml_parser.h"
#include <algorithm>

#undef LOG_TAG
#define LOG_TAG "HwcXMLParser"

namespace OHOS::Rosen {
namespace {
constexpr const char* HGM_CONFIG_PATH = "/sys_prod/etc/graphic/hgm_policy_config.xml";
}

int32_t HwcXMLParser::LoadConfiguration()
{
    xmlDocument_ = xmlReadFile(HGM_CONFIG_PATH, nullptr, 0);
    if (!xmlDocument_) {
        return XML_FILE_LOAD_FAIL;
    }

    if (!mParsedData_) {
        mParsedData_ = std::make_unique<PolicyConfigData>();
    }

    return EXEC_SUCCESS;
}

int32_t HwcXMLParser::Parse()
{
    HGM_LOGD("XMLParser Parse");
    if (!xmlDocument_) {
        HGM_LOGE("XMLParser xmlDocument_ is empty, should do LoadConfiguration first");
        return HGM_ERROR;
    }
    xmlNode* root = xmlDocGetRootElement(xmlDocument_);
    if (root == nullptr) {
        HGM_LOGE("XMLParser xmlDocGetRootElement failed");
        return XML_GET_ROOT_FAIL;
    }

    if (!ParseInternal(*root)) {
        return XML_PARSE_INTERNAL_FAIL;
    }
    return EXEC_SUCCESS;
}

void HwcXMLParser::Destroy()
{
    HGM_LOGD("XMLParser Destroying the parser");
    if (xmlDocument_ != nullptr) {
        xmlFreeDoc(xmlDocument_);
        xmlDocument_ = nullptr;
    }
}

bool HwcXMLParser::ParseInternal(xmlNode& node)
{
    HGM_LOGD("XMLParser parsing an internal node");
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        HGM_LOGD("XMLParser stop parsing internal, no children nodes");
        return false;
    }

    currNode = currNode->xmlChildrenNode;
    int32_t parseSuccess = EXEC_SUCCESS;
    for (; currNode; currNode = currNode->next) {
        if (parseSuccess != EXEC_SUCCESS) {
            return false;
        }
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        if (xmlStrcmp(node.name, reinterpret_cast<const xmlChar*>("Params"))) {
            parseSuccess = ParseParams(*currNode);
        }
    }
    return true;
}

int32_t HwcXMLParser::ParseParams(xmlNode& node)
{
    std::string paraName = ExtractPropertyValue("name", node);
    if (paraName.empty()) {
        return XML_PARSE_INTERNAL_FAIL;
    }
    if (!mParsedData_) {
        HGM_LOGE("XMLParser mParsedData_ is not initialized");
        return HGM_ERROR;
    }

    int32_t setResult = EXEC_SUCCESS;
    setResult = ParseSubSequentParams(node, paraName);
    if (setResult != EXEC_SUCCESS) {
        HGM_LOGI("XMLParser failed to ParseParams %{public}s", paraName.c_str());
    }
    return EXEC_SUCCESS;
}

int32_t HwcXMLParser::ParseSubSequentParams(xmlNode& node, std::string& paraName)
{
    int32_t setResult = EXEC_SUCCESS;

    if (paraName == "source_tuning_for_yuv420") {
        setResult = ParseSimplex(node, mParsedData_->sourceTuningConfig_);
    } else if (paraName == "rs_solid_color_layer_config") {
        setResult = ParseSimplex(node, mParsedData_->solidLayerConfig_);
    }

    return setResult;
}

int32_t HwcXMLParser::ParseSimplex(xmlNode& node, std::unordered_map<std::string, std::string>& config)
{
    HGM_LOGD("XMLParser parsing simplex");
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        HGM_LOGD("XMLParser stop parsing simplex, no children nodes");
        return HGM_ERROR;
    }

    currNode = currNode->xmlChildrenNode;
    for (; currNode; currNode = currNode->next) {
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        auto key = ExtractPropertyValue("name", *currNode);
        auto value = ExtractPropertyValue("value", *currNode);

        HGM_LOGI("dmulti_process %{public}s: key = %{public}s, value = %{public}s",
            __func__, key.c_str(), value.c_str());
        config[key] = value;
    }

    return EXEC_SUCCESS;
}

std::string HwcXMLParser::ExtractPropertyValue(const std::string& propName, xmlNode& node)
{
    HGM_LOGD("dmulti_process %{public}s: extracting value %{public}s", __func__, propName.c_str());
    std::string propValue = "";
    xmlChar* tempValue = nullptr;
    if (xmlHasProp(&node, reinterpret_cast<const xmlChar*>(propName.c_str()))) {
        tempValue = xmlGetProp(&node, reinterpret_cast<const xmlChar*>(propName.c_str()));
    }
    if (tempValue != nullptr) {
        HGM_LOGD("dmulti_process %{public}s: not a empty tempValue", __func__);
        propValue = reinterpret_cast<const char*>(tempValue);
        xmlFree(tempValue);
        tempValue = nullptr;
    }
    return propValue;
}
} // namespace OHOS::Rosen