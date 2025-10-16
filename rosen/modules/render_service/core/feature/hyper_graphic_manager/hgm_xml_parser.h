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
#ifndef RENDER_SERVICE_CORE_PIPELINE_HGM_XML_PARSER_H
#define RENDER_SERVICE_CORE_PIPELINE_HGM_XML_PARSER_H

#include <string>
#include <unordered_map>
#include <memory>

#include <libxml/parser.h>
#include <libxml/tree.h>

#include "hgm_command.h"
#include "hgm_log.h"

namespace OHOS::Rosen {
class HgmXMLParser {
public:
    int32_t LoadConfiguration();
    int32_t Parse();
    void Destroy();

    explicit HgmXMLParser() : xmlDocument_(nullptr) {}
    ~HgmXMLParser()
    {
        Destroy();
    }

    void GetAppBufferList(std::vector<std::string>& appBufferList)
    {
        if (mParsedData_ != nullptr) {
            appBufferList = mParsedData_->appBufferList_;
        }
    }

private:
    bool ParseInternal(xmlNode& node);
    int32_t ParseParams(xmlNode& node);
    std::string ExtractPropertyValue(const std::string& propName, xmlNode& node);
    void ParseAppBufferList(xmlNode& node);

    xmlDoc* xmlDocument_ = nullptr;
    std::unique_ptr<PolicyConfigData> mParsedData_ = nullptr;
};
} // namespace OHOS::Rosen

#endif // RENDER_SERVICE_CORE_PIPELINE_HGM_XML_PARSER_H