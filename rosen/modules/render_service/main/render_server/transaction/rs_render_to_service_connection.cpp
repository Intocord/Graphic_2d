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

#include "transaction/rs_render_to_service_connection.h"
#include "dfx/rs_service_dump_manager.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderToServiceConnection"

namespace OHOS {
namespace Rosen {
RSRenderToServiceConnection::RSRenderToServiceConnection(sptr<RSRenderServiceAgent> renderServiceAgent,
    sptr<RSRenderProcessManagerAgent> renderProcessManagerAgent) :
    renderServiceAgent_(renderServiceAgent), renderProcessManagerAgent_(renderProcessManagerAgent) {}

int32_t RSRenderToServiceConnection::NotifyRenderProcessInitFinished()
{
    auto& promise = renderProcessManagerAgent_->GetRenderProcessReadyPromise(GetCallingPid());
    promise.set_value(true);
    return 1;
}

void RSRenderToServiceConnection::ReplyDumpResultToService(std::string& dumpString)
{
    RSServiceDumpManager::GetInstance().CollectDump(dumpString);
}

sptr<HgmServiceToProcessInfo> RSRenderToServiceConnection::NotifyRenderServiceProcessHgmFrameRate(uint64_t timestamp, uint64_t vsyncId,
    std::unordered_set<ScreenId> screenIds, const sptr<HgmProcessToServiceInfo>& processToServiceInfo)
{
    RS_LOGI("dmulti_process RSRenderToServiceConnection::NotifyRenderServiceProcessHgmFrameRate");
    sptr<HgmServiceToProcessInfo> serviceToProcessInfo = sptr<HgmServiceToProcessInfo>::MakeSptr();
    renderServiceAgent_->ProcessHgmFrameRate(timestamp, vsyncId, screenIds, processToServiceInfo, serviceToProcessInfo);
    return serviceToProcessInfo;
}
} // namespace Rosen
} // namespace OHOS