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

#include "bundle_manager.h"

#ifdef OHOS_TEXT_ENABLE
#include "application_info.h"
#include "hap_module_info.h"
#include "iservice_registry.h"
#include "system_ability_definition.h"
#include "utils/text_log.h"
#endif

namespace OHOS {
namespace Rosen {
namespace SPText {
#ifdef OHOS_TEXT_ENABLE
std::string BundleManager::GetMetaDataValue(const std::string& metaData)
{
    auto bundleMgr = GetSystemAbilityManager();
    if (bundleMgr == nullptr) {
        TEXT_LOGE("bundleMgr is nullptr.");
        return "";
    }

    AppExecFwk::BundleInfo bundleInfo;
    bundleMgr->GetBundleInfoForSelf(
        static_cast<int32_t>(AppExecFwk::GetBundleInfoFlag::GET_BUNDLE_INFO_WITH_HAP_MODULE) |
        static_cast<int32_t>(AppExecFwk::GetBundleInfoFlag::GET_BUNDLE_INFO_WITH_METADATA),
        bundleInfo);

    return ExtractValueFromMetaData(bundleInfo, metaData);
}

std::string BundleManager::ExtractValueFromMetaData(const AppExecFwk::BundleInfo& bundleInfo,
    const std::string& metaData)
{
    for (const AppExecFwk::HapModuleInfo& module : bundleInfo.hapModuleInfos) {
        if (module.metadata.empty()) {
            continue;
        }

        for (const AppExecFwk::Metadata& data : module.metadata) {
            if (data.name == metaData) {
                return data.value;
            }
        }
    }

    return "";
}

sptr<AppExecFwk::IBundleMgr> BundleManager::GetSystemAbilityManager()
{
    auto systemAbilityManager = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (systemAbilityManager == nullptr) {
        TEXT_LOGE("systemAbilityManager is nullptr.");
        return nullptr;
    }

    sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
    if (remoteObject == nullptr) {
        TEXT_LOGE("remoteObject is nullptr.");
        return nullptr;
    }

    return iface_cast<AppExecFwk::IBundleMgr>(remoteObject);
}

const std::string ADAPTER_TEXT_HEIGHT_META_DATA = "ohos.graphics2d.text.adapter_text_height";
const std::string ADAPTER_TEXT_HEIGHT_ENABLE_VALUE = "true";
#endif
bool BundleManager::GetAdapterTextHeight()
{
#ifdef OHOS_TEXT_ENABLE
    static bool adapterTextHeight =
        GetMetaDataValue(ADAPTER_TEXT_HEIGHT_META_DATA) == ADAPTER_TEXT_HEIGHT_ENABLE_VALUE;
    return adapterTextHeight;
#else
    return false;
#endif
}
} // namespace SPText
} // namespace Rosen
} // namespace OHOS