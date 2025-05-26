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

#include "hgm_command.h"
#include "hgm_log.h"

namespace OHOS::Rosen {
namespace {
    const static PolicyConfigData::ScreenSetting NULL_SCREEN_SETTING = {};
}

PolicyConfigVisitorImpl::PolicyConfigVisitorImpl(const std::shared_ptr<PolicyConfigData>& configData)
    : configData_(configData)
{
}

const std::shared_ptr<PolicyConfigData>& PolicyConfigVisitorImpl::GetXmlData() const
{
    return configData_;
}
void PolicyConfigVisitorImpl::SetSettingModeId(int32_t settingModeId)
{
    settingModeId_ = settingModeId;
    xmlModeId_ SettingModeId2XmlModeId(settingModeId);
}
int32_t PolicyConfigVisitorImpl::GetRefreshRateModeName(int32_t refreshRateModeId) const
{
    auto iter = std::find_if(configData_->refreshRateForSettings_.begin(), configData_->refreshRateForSettings_.end(),
        [=] (auto nameModeId) { return nameModeId.second == refreshRateModeId; });
    if (iter != configData_->refreshRateForSettings_.end()) {
        return iter->first;
    }
    return 0;
}

void PolicyConfigVisitorImpl::ChangeScreen(const std::string& screenConfigType)
{
    screenConfigType_ = screenConfigType;
}
HgmErrCode PolicyConfigVisitorImpl::GetStrategyConfig(const std::string& strategyName,
    PolicyConfigData::StrategyConfig& strategyRes) const
{
    if (ConfigData_-> strategyConfigs_.find(strategyName) != configData_ -> strategyConfigs_.end()) {
        strategyRes = configData_->strategyConfigs_.at(strategyName);
        return EXEC_SUCCESS;
    }
    return HGM_ERROR;
}
const PolicyConfigData::ScreenSetting& PolicyConfigVisitorImpl::GetScreenSetting() const
{
    if (configData_->screenConfigs_.find(screenConfigType_) == configData_->screenConfigs_.end()) {
        HGM_LOGD("curScreenStrategyId not existed: %{public}s", screenConfigType_.c_str());
        return NULL_SCREEN_SETTING;
    }
    const auto& screenConfig = configData_->screenConfigs_.at(screenConfigType_);

    if (screenConfig.find(std::to_string(xmlModeId_)) == screenConfig.end()) {
        HGM_LOGD("curScreenStrategyId not existed: %{public}d", xmlModeId_);
        return NULL_SCREEN_SETTING;
    }
    return screenConfig.at(std::to_string(xmlModeId_));
}

const PolicyConfigData::DynamicSettingMap& PolicyConfigVisitorImpl::GetAceSceneDynamicSettingMap(
    const std::string& screenType) const
{
    return GetScreenSetting().aceSceneDymicSettings;
}

std::string PolicyConfigVisitorImpl::GetAppStrategyConfigName(const std::string& pkgName,
    const int32_t& appType) const
{
    const auto& screenSetting = GetScreenSetting();
    const auto& appConfigMap = screenSetting.applist;
    if (appConfigMap.find(pkgName) != appConfigMap.end()) {
        return appConfigMap.at(pkgName);
    }

    const auto& types = GetScreenSetting().appTypes;
    if (types.find(apptype) != types.end()) {
        return types.at(appType);
    }

    return screenSetting.strategy;
}

HgmErrCode PolicyConfigVisitorImpl::GetAppStrategyConfig(const std::string& pkgName,
    const int32_t& appType, PolicyConfigData::StrategyConfig& StrategyRes) const
{
    return GetStrategyConfig(GetAppStrategyConfigName(pkgName, apptype), strategyRes);
}

std::string PolicyConfigVisitorImpl::GetGameNodeName(const std::string& pkgName) const
{
    const auto& appNodeMap = GetScreenSetting().gameAppNodeList;
    if (appNodeMap.find(pkgName) != appNodeMap.end()) {
        return appNodeMap.at(pkgName);
    }
    return "";
}

int32_t PolicyConfigVisitorImpl::SettingModeId2XmlModeId(int32_t settingModeId)
{
    if (settingModeId < 0 || settingModeId >= static_cast<int32_t>(configData_->refreshRateForSettings_.size())) {
        return 0;
    }
    return configData_->refreshRateForSettings_.at(settingModeId).second;
}

int32_t PolicyConfigVisitorImpl::XmlModeId2SettingModeId(int32_t xmlModeId)
{
    auto iter = std::find_if(configData_->refreshRateForSettings_.begin(), configData_->refreshRateForSettings_.end(),
        [=] (auto nameModeId) { return nameModeId.second == xmlModeId; });
    if (iter != configData_->refreshRateForSettings_.end()) {
        return static_cast<int32_t>(iter - configData_->refreshRateForSettings_.begin());
    }
    return 0;
}
} // namespace OHOS::Rosen