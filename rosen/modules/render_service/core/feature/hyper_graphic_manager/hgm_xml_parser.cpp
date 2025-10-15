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

#include <algorithm>

#include "platform/common/rs_log.h"
#include "hgm_xml_parser.h"

#undef LOG_TAG
#define LOG_TAG "HgmXMLParser"

namespace OHOS::Rosen {
namespace {
constexpr const char* HGM_CONFIG_PATH = "/sys_prod/etc/graphic/hgm_policy_config.xml";
}

int32_t HgmXMLParser::LoadConfiguration()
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

int32_t HgmXMLParser::Parse()
{
    HGM_LOGD("HgmXMLParser Parse");
    if (!xmlDocument_) {
        HGM_LOGE("HgmXMLParser xmlDocument_ is empty, should do LoadConfiguration first");
        return HGM_ERROR;
    }
    xmlNode* root = xmlDocGetRootElement(xmlDocument_);
    if (root == nullptr) {
        HGM_LOGE("HgmXMLParser xmlDocGetRootElement failed");
        return XML_GET_ROOT_FAIL;
    }

    if (!ParseInternal(*root)) {
        return XML_PARSE_INTERNAL_FAIL;
    }
    return EXEC_SUCCESS;
}

void HgmXMLParser::Destroy()
{
    HGM_LOGD("HgmXMLParser Destroying the parser");
    if (xmlDocument_ != nullptr) {
        xmlFreeDoc(xmlDocument_);
        xmlDocument_ = nullptr;
    }
}

bool HgmXMLParser::ParseInternal(xmlNode& node)
{
    HGM_LOGD("HgmXMLParser parsing an internal node");
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        HGM_LOGD("HgmXMLParser stop parsing internal, no children nodes");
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

int32_t HgmXMLParser::ParseParams(xmlNode& node)
{
    std::string paraName = ExtractPropertyValue("name", node);
    if (paraName.empty()) {
        return XML_PARSE_INTERNAL_FAIL;
    }
    if (!mParsedData_) {
        HGM_LOGE("HgmXMLParser mParsedData_ is not initialized");
        return HGM_ERROR;
    }

    if (paraName == "additional_touch_rate_config") {
        ParseAppBufferList(node);
    }
    return EXEC_SUCCESS;
}

std::string HgmXMLParser::ExtractPropertyValue(const std::string& propName, xmlNode& node)
{
    HGM_LOGD("HgmXMLParser::ExtractPropertyValue %{public}s: extracting value %{public}s", __func__, propName.c_str());
    std::string propValue = "";
    xmlChar* tempValue = nullptr;
    if (xmlHasProp(&node, reinterpret_cast<const xmlChar*>(propName.c_str()))) {
        tempValue = xmlGetProp(&node, reinterpret_cast<const xmlChar*>(propName.c_str()));
    }
    if (tempValue != nullptr) {
        HGM_LOGD("HgmXMLParser::ExtractPropertyValue %{public}s: not a empty tempValue", __func__);
        propValue = reinterpret_cast<const char*>(tempValue);
        xmlFree(tempValue);
        tempValue = nullptr;
    }
    return propValue;
}

void HgmXMLParser::ParseAppBufferList(xmlNode& node)
{
    HGM_LOGD("HgmXMLParser parsing ParseAppBufferList");
    xmlNode* currNode = &node;
    if (currNode->xmlChildrenNode == nullptr) {
        HGM_LOGD("HgmXMLParser stop parsing ParseAppBufferList, no children nodes");
        return;
    }

    mParsedData_->appBufferList_.clear();
    currNode = currNode->xmlChildrenNode;
    for (; currNode; currNode = currNode->next) {
        if (currNode->type != XML_ELEMENT_NODE) {
            continue;
        }
        auto name = ExtractPropertyValue("name", *currNode);
        mParsedData_->appBufferList_.push_back(name);
    }
}
} // namespace OHOS::Rosen