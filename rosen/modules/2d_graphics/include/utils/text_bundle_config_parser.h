/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.. All rights reserved.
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

#ifndef TEXT_BUNDLE_CONFIG_PARSER_IMPL_H
#define TEXT_BUNDLE_CONFIG_PARSER_IMPL_H

#include <algorithm>
#include "module_info.h"
#ifdef OHOS_TEXT_ENABLE
#include "application_info.h"
#include "bundlemgr/bundle_mgr_interface.h"
#include "hap_module_info.h"
#include "iservice_registry.h"
#include "system_ability_definition.h"
#include "utils/text_log.h"

const std::string ADAPTER_TEXT_HEIGHT_META_DATA = "ohos.graphics2d.text.adapter_text_height";
#endif

namespace OHOS {
namespace Rosen {
class TextBundleConfigParser {
public:
    static bool IsAdapterTextHeightEnabled()
    {
#ifdef OHOS_TEXT_ENABLE
        static bool isAdapterTextHeightEnabled = []() -> bool {
            bool enabled = IsMetaDataExistInMainMoudle(ADAPTER_TEXT_HEIGHT_META_DATA);
            TEXT_LOGE("luhan IsAdapterTextHeightEnabled = %{public}d", enabled);
            return enabled;
        }();
        return isAdapterTextHeightEnabled;
#else
        return false;
#endif
    }
private:
#ifdef OHOS_TEXT_ENABLE
    static bool IsMetaDataExistInMainMoudle(const std::string& metaData)
    {
        auto bundleMgr = GetSystemAbilityManager();
        if (bundleMgr == nullptr) {
            TEXT_LOGE("BundleMgr is nullptr.");
            return false;
        }

        AppExecFwk::BundleInfo bundleInfo;
        auto errCode = bundleMgr->GetBundleInfoForSelf(
            static_cast<int32_t>(AppExecFwk::GetBundleInfoFlag::GET_BUNDLE_INFO_WITH_HAP_MODULE) |
            static_cast<int32_t>(AppExecFwk::GetBundleInfoFlag::GET_BUNDLE_INFO_WITH_METADATA),
            bundleInfo);
        if (FAILED(errCode)) {
            return false;
        }
            TEXT_LOGE("luhan GetBundleInfoForSelf failed, errCode = %{public}x", errCode);

        auto module = std::find_if(bundleInfo.hapModuleInfos.begin(), bundleInfo.hapModuleInfos.end(),
            [](const AppExecFwk::HapModuleInfo& module) {
                return module.moduleType == AppExecFwk::ModuleType::ENTRY;
            });
        if (module == bundleInfo.hapModuleInfos.end()) {
            return false;
        }

        auto& metaDataList = module->metadata;
        return std::find_if(metaDataList.begin(), metaDataList.end(),
            [&metaData](const AppExecFwk::Metadata& data) {
                return data.name == metaData;
            }) != metaDataList.end();
    }

    static sptr<AppExecFwk::IBundleMgr> GetSystemAbilityManager()
    {
        auto systemAbilityManager = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
        if (systemAbilityManager == nullptr) {
            TEXT_LOGE("SystemAbilityManager is nullptr.");
            return nullptr;
        }

        sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
        if (remoteObject == nullptr) {
            TEXT_LOGE("RemoteObject is nullptr.");
            return nullptr;
        }

        return iface_cast<AppExecFwk::IBundleMgr>(remoteObject);
    }
#endif
};
} // namespace Rosen
} // namespace OHOS

#endif // TEXT_BUNDLE_CONFIG_PARSER_IMPL_H