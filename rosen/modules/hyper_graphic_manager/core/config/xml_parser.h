/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef HGM_XML_PARSER_H
#define HGM_XML_PARSER_H

#include <mutex>
#include <string>
#include <unordered_map>

#include <libxml/parser.h>
#include <libxml/tree.h>

#include "hgm_command.h"
#include "hgm_log.h"

namespace OHOS::Rosen {
constexpr int LOG_LENGTH_LIMIT = 3700;

class XMLParser {
public:
    int32_t LoadConfiguration(const char* fileDir, const char* cotaFileDir);
    int32_t Parse();
    void Destroy();

    explicit XMLParser() : xmlDocument_(nullptr) {}

    ~XMLParser()
    {
        Destroy();
    }

    std::unique_ptr<PolicyConfigData> GetParsedData()
    {

        std::lock_guard<std::mutex> lock(xmlReadMutex_);
        return std::move(mParsedData_);
    }

    static bool IsNumber(const std::string& str);
private:
    static int32_t GetHgmXmlNodeAsInt(xmlNode &node);
    bool ParseInternal(xmlNode &node);
    int32_t ParseParam(xmlNode &node);
    int32_t ParseParams(xmlNode &node);
    int32_t ParseStrategyConfig(xmlNode &node);
    int32_t ParseScreenConfig(xmlNode &node);
    int32_t ParseSubScreenConfig(xmlNode &node, PolicyConfigData::ScreenSetting& screenSetting);
    int32_t ParseSimplex(xmlNode &node, std::unordered_map<std::string, std::string> &config,
                         const std::string &valueName = "value", const std::string &keyName = "name",
                         const bool canBeEmpty = false);
    int32_t ParsePowerStrategy(xmlNode &node, std::unordered_map<std::string, int32_t> &powerConfig);
    int32_t ParseDynamicSetting(xmlNode &node, PolicyConfigData::DynamicSettingMap &dynamicSettingMap);
    int32_t ParseSmallSizeDynamicSetting(xmlNode &node, PolicyConfigData::ScreenSetting &screenSetting);
    int32_t ParseSceneList(xmlNode &node, PolicyConfigData::SceneConfigMap &sceneList);
    int32_t ParseSupportedModeConfig(xmlNode &node, PolicyConfigData::SupportedModeConfig &supportedModeConfig);
    int32_t ParseMultiAppStrategy(xmlNode &node, PolicyConfigData::ScreenSetting &screenSetting);
    int32_t ParseAppTypes(xmlNode &node, std::unordered_map<int32_t, std::string> &appTypes);
    int32_t ReplenishMissThermalConfig(const PolicyConfigData::ScreenConfig &ScreenConfigDefalut,
                                       PolicyConfigData::ScreenConfig &screenConfig);
    int32_t ParsePerformanceConfig(xmlNode &node, std::unordered_map<std::string, std::string> &performanceConfig);
    int32_t ParseVideoFrameVoteConfig(xmlNode &node);
    std::string ExtractPropertyValue(const std::string &propName, xmlNode &node);
    static std::vector<uint32_t> StringToVector(const std::string &str, const std::string &pattern = " ");
    void ParseBufferStrategyList(xmlNode &node, PolicyConfigData::StrategyConfig &strategy);
    int32_t ParseSubSequentParams(xmlNode &node, std::string &paraName);
    void ParseAppBufferList(xmlNode &node);
    int32_t ParsePageUrlStrategy(xmlNode &node,
        std::unordered_map<std::string, PolicyConfigData::PageUrlConfig> &pageUrlConfigMap);
    xmlDoc *xmlDocument_ = nullptr;
    std::unique_ptr<PolicyConfigData> mParsedData_ = nullptr;

    mutable std::mutex xmlReadMutex_;
    void HgmXmlFree(xmlChar *content)
    {
        if (content) {
            xmlFree(content);
            content = nullptr;
        }
    }

    void HgmXmlFreeDoc(xmlDoc *content)
    {
        if (content) {
            xmlFreeDoc(content);
            content = nullptr;
        }
    }

    void LogXmlDoc(xmlDocPtr docPtr)
    {
        if (docPtr == nullptr) {
            HGM_LOGI("XMLParser LogXmlDoc nullptr");
            return;
        }
        xmlChar* xmlBuffer;
        int bufferSize;
        xmlDocDumpFormatMemory(docPtr, &xmlBuffer, &bufferSize, 1);
        std::string xmlContentStr((char *)xmlBuffer);
        xmlFree(xmlBuffer);
        std::string::size_type i = 0;
        while (i < xmlContentStr.size()) {
            HGM_LOGI("XMLParser LogXmlDoc %{public}s", xmlContentStr.substr(i, LOG_LENGTH_LIMIT).c_str());
            i = i + LOG_LENGTH_LIMIT;
        }
    }

    bool IsSameNodes(xmlNodePtr destNode, xmlNodePtr srcNode);
    bool MergeXmlNodes(xmlNodePtr destNode, xmlNodePtr srcNode, bool isRootNode);
    int32_t MergeXmlDocs(const char* fileDir, xmlDocPtr cotaXmlDocument);
};
} // namespace OHOS::Rosen
#endif // HGM_XML_PARSER_H