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

#include "platform/common/rs_log.h"
#include "feature/hyper_graphic_manager/hgm_rp_context.h"
#include "hgm_xml_parser.h"

namespace OHOS {
namespace Rosen {
HgmRPContext::HgmRPContext()
{
    // read hgmConfig
    if (InitHgmConfig() != EXEC_SUCCESS) {
        HGM_LOGW("HgmRPContext failed to initialize HGM configuration");
    }

    hgmRPEnergy_ = std::make_shared<HgmRPEnergy>();
    frameRateGetFunc_ = [this](const RSPropertyUnit unit, float velocity, int32_t area, int32_t length) -> int32_t {
        return hgmFrameRatePolicy_.GetExpectedFrameRate(unit, velocity, area, length);
    };
}

int32_t HgmRPContext::InitHgmConfig()
{
    auto parser = std::make_unique<HgmXMLParser>();

    if (parser->LoadConfiguration() != EXEC_SUCCESS) {
        HGM_LOGW("HgmRPContext failed to load prod xml configuration file");
        return XML_FILE_LOAD_FAIL;
    }
    if (parser->Parse() != EXEC_SUCCESS) {
        HGM_LOGW("HgmRPContext failed to parse prod xml configuration");
        return XML_PARSE_INTERNAL_FAIL;
    }
    if (!configData_) {
        configData_ = parser->GetParsedData();
    }
    return EXEC_SUCCESS;
}

void HgmRPContext::SetServiceToProcessInfo(sptr<HgmServiceToProcessInfo> serviceToProcessInfo)
{
    if (serviceToProcessInfo == nullptr) {
        HGM_LOGW("HgmRPContext serviceToProcessInfo is null");
        return;
    }

    RS_TRACE_NAME_FMT("HgmRPContext::SetServiceToProcessInfo %d, %d, %d",
        serviceToProcessInfo->pendingScreenRefreshRate_, serviceToProcessInfo->adaptiveVsyncChange_,
        serviceToProcessInfo->rpHgmConfigDataChange_);

    if (serviceToProcessInfo->adaptiveVsyncChange_) {
        isAdaptive_ = serviceToProcessInfo->isAdaptive_;
        gameNodeName_ = serviceToProcessInfo->gameNodeName_;
    }

    if (serviceToProcessInfo->rpHgmConfigDataChange_) {
        ltpoEnabled_ = serviceToProcessInfo->ltpoEnabled_;
        isDelayMode_ = serviceToProcessInfo->isDelayMode_;
        pipelineOffsetPulseNum_ = serviceToProcessInfo->pipelineOffsetPulseNum_;
        hgmFrameRatePolicy_.HgmConfigChangeCallback(serviceToProcessInfo->rpHgmConfigData_);
        hgmRPEnergy_->HgmConfigChangeCallback(serviceToProcessInfo->rpHgmConfigData_);
    }
    hgmRPEnergy_->SetTouchState(serviceToProcessInfo->GetPowerIdle());
}

void HgmRPContext::UpdateSurfaceData(const std::string& surfaceName, pid_t pid, int32_t uiFwkType)
{
    surfaceData_.emplace_back(std::tuple<std::string, pid_t, int32_t>({surfaceName, pid, uiFwkType}));
}
} // namespace OHOS
} // namespace Rosen