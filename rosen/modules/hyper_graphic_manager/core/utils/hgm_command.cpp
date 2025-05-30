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
// namespace {
//     const static PolicyConfigData::ScreenSetting nullScreenSetting;
// }

PolicyConfigVisitor::PolicyConfigVisitor(const std::shared_ptr<PolicyConfigData>& configData)
    : configData_(configData)
{
}

const std::shared_ptr<PolicyConfigData>& PolicyConfigVisitor::GetXmlData() const
{
    return configData_;
}

// void PolicyConfigVisitor::SetSettingModeId(int32_t settingModeId)
// {
//     settingModeId_ = settingModeId;
//     xmlModeId_ = SettingModeId2XmlModeId(settingModeId);
//     dynamicAppStrategy_.UpdateAppStrategyConfigCache();
// }

// int32_t GetRefreshRateModeName(int32_t refreshRateModeId)
// {
//     auto iter = std::find_if(refreshRateForSettings_.begin(), refreshRateForSettings_.end(),
//         [=] (auto nameModeId) { return nameModeId.second == refreshRateModeId; });
//     if (iter != refreshRateForSettings_.end()) {
//         return iter->first;
//     }
//     return 0;
// }

int32_t PolicyConfigVisitor::GetRefreshRateModeName(int32_t refreshRateModeId) const
{
    auto iter = std::find_if(configData_->refreshRateForSettings_.begin(), configData_->refreshRateForSettings_.end(),
        [=] (const auto& nameModeId) {
            return nameModeId.second == refreshRateModeId;
        });
    if (iter != configData_->refreshRateForSettings_.end()) {
        return iter->first;
    }
    return 0;
}

// void PolicyConfigVisitor::ChangeScreen(const std::string& screenConfigType)
// {
//     screenConfigType_ = screenConfigType;
//     dynamicAppStrategy_.UpdateAppStrategyConfigCache();
// }

const PolicyConfigData::ScreenSetting& PolicyConfigVisitor::GetScreenSetting() const
{
    if (configData_->screenConfigs_.find(screenConfigType_) == configData_->screenConfigs_.end()) {
        HGM_LOGD("curScreenStrategyId not existed: %{public}s", screenConfigType_.c_str());
        return nullScreenSetting_;
    }
    const auto &screenConfig = configData_->screenConfigs_.at(screenConfigType_);

    if (screenConfig.find(xmlModeId_) == screenConfig.end()) {
        HGM_LOGD("curRefreshRateMode not existed: %{public}s", curRefreshRateMode.c_str());
        return nullScreenSetting_;
    }
    return screenConfig.at(xmlModeId_);
}

// DynamicSettingMap GetAceSceneDynamicSettingMap(const std::string& screenType, const std::string& settingMode)
// {
//     if (screenConfigs_.count(screenType) && screenConfigs_[screenType].count(settingMode)) {
//         return screenConfigs_[screenType][settingMode].aceSceneDynamicSettings;
//     } else {
//         return {};
//     }
// }

const PolicyConfigData::DynamicSettingMap& PolicyConfigVisitor::GetAceSceneDynamicSettingMap(const std::string& screenType) const
{
    return GetScreenSetting().aceSceneDynamicSettings;
}

int32_t PolicyConfigVisitor::SettingModeId2XmlModeId(int32_t settingModeId) const
{
    if (settingModeId < 0 || settingModeId >= static_cast<int32_t>(configData_->refreshRateForSettings_.size())) {
        return 0;
    }
    return configData_->refreshRateForSettings_.at(settingModeId).second;
}

int32_t PolicyConfigVisitor::XmlModeId2SettingModeId(const int32_t& xmlModeId) const
{
    auto iter = std::find_if(configData_->refreshRateForSettings_.begin(), configData_->refreshRateForSettings_.end(),
        [=] (auto nameModeId) { return nameModeId.second == xmlModeId; });
    if (iter != configData_->refreshRateForSettings_.end()) {
        return static_cast<int32_t>(iter - configData_->refreshRateForSettings_.begin());
    }
    return 0;
}

} // namespace OHOS::Rosen