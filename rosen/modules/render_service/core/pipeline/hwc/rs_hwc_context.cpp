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

#include "rs_hwc_context.h"
#include "rs_hwc_xml_parser.h"
#include "common/rs_common_hook.h"
#include "hwc_param.h"
#include "platform/common/rs_log.h"
#include "hgm_log.h"

namespace OHOS::Rosen {
RSHwcContext::RSHwcContext()
{
    RS_LOGI("dmulti_process RSHwcContext init");
    if (InitHwcConfig() != EXEC_SUCCESS) {
        RS_LOGE("dmulti_process RSHwcContext InitHwcConfig failed");
    }
    if (!configData_) {
        configData_ = std::make_shared<PolicyConfigData>();
    }
    configData_->hwcSourceTuningConfig_ = HWCParam::GetSourceTuningForAppMap();
    configData_->hwcSolidLayerConfig_ = HWCParam::GetSolidColorLayerMap();
}

int32_t RSHwcContext::InitHwcConfig()
{
    auto parser = std::make_unique<HwcXMLParser>();

    if (parser->LoadConfiguration() != EXEC_SUCCESS) {
        HGM_LOGW("RSHwcContext failed to load prod xml configuration file");
        return XML_FILE_LOAD_FAIL;
    }
    if (parser->Parse() != EXEC_SUCCESS) {
        HGM_LOGW("RSHwcContext failed to parse prod xml configuration");
        return XML_PARSE_INTERNAL_FAIL;
    }
    if (!configData_) {
        configData_ = parser->GetParsedData();
    }
    return EXEC_SUCCESS;
}

const std::shared_ptr<PolicyConfigData>& RSHwcContext::GetPolicyConfigData()
{
    return configData_;
}

// use in temporary scheme to check package name
void RSHwcContext::CheckPackageInConfigList(const std::vector<std::string>& pkgs)
{
    RS_LOGI("RSHwcContext CheckPackageInConfigList start");
    auto& rsCommonHook = RsCommonHook::Instance();
    rsCommonHook.SetVideoSurfaceFlag(false);
    rsCommonHook.SetHardwareEnabledByHwcnodeBelowSelfInAppFlag(false);
    rsCommonHook.SetHardwareEnabledByBackgroundAlphaFlag(false);
    rsCommonHook.SetIsWhiteListForSolidColorLayerFlag(false);
    std::unordered_map<std::string, std::string>& videoConfigFromHgm = configData_->sourceTuningConfig_;
    std::unordered_map<std::string, std::string>& solidLayerConfigFromHgm = configData_->solidLayerConfig_;
    std::unordered_map<std::string, std::string>& hwcVideoConfigFromHgm = configData_->hwcSourceTuningConfig_;
    std::unordered_map<std::string, std::string>& hwcSolidLayerConfigFromHgm = configData_->hwcSolidLayerConfig_;
    if (pkgs.size() > 1) {
        return;
    }
    for (auto& param: pkgs) {
        std::string pkgNameForCheck = param.substr(0, param.find(':'));
        // 1 means crop source tuning
        auto videoIter = videoConfigFromHgm.find(pkgNameForCheck);
        auto hwcVideoIter = hwcVideoConfigFromHgm.find(pkgNameForCheck);
        if ((videoIter != videoConfigFromHgm.end() && videoIter->second == "1") ||
            (hwcVideoIter != hwcVideoConfigFromHgm.end() && hwcVideoIter->second == "1")) {
            rsCommonHook.SetVideoSurfaceFlag(true);
        // 2 means skip hardware disabled by hwc node and background alpha
        } else if ((videoIter != videoConfigFromHgm.end() && videoIter->second == "2") ||
                   (hwcVideoIter != hwcVideoConfigFromHgm.end() && hwcVideoIter->second == "2")) {
            rsCommonHook.SetHardwareEnabledByHwcnodeBelowSelfInAppFlag(true);
            rsCommonHook.SetHardwareEnabledByBackgroundAlphaFlag(true);
        }
        // 1 means enable dss by solid color layer
        auto iter = solidLayerConfigFromHgm.find(pkgNameForCheck);
        auto hwcIter = hwcSolidLayerConfigFromHgm.find(pkgNameForCheck);
        if ((iter != solidLayerConfigFromHgm.end() && iter->second == "1") ||
            (hwcIter != hwcSolidLayerConfigFromHgm.end() && hwcIter->second == "1")) {
            rsCommonHook.SetIsWhiteListForSolidColorLayerFlag(true);
        }
    }
}
} // namespace OHOS::Rosen