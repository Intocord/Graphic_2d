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

#include "rs_connect_to_render_process.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "transaction/rs_client_to_render_connection.h"

#undef LOG_TAG
#define LOG_TAG "RSConnectToRenderProcess"

namespace OHOS {
namespace Rosen {

// 多进程
RSConnectToRenderProcess::RSConnectToRenderProcess(pid_t remotePid, wptr<RSRenderProcess> renderProcess,
    RSMainThread *mainThread, sptr<RSRenderPipelineAgent> renderPipelineAgent)
    : remotePid_(remotePid), renderProcess_(renderProcess), mainThread_(mainThread),
      renderPipelineAgent_(renderPipelineAgent)
{}

// 单进程
RSConnectToRenderProcess::RSConnectToRenderProcess(pid_t remotePid, wptr<RSRenderService> renderService,
    sptr<IRemoteObject> token, sptr<RSRenderPipelineAgent> renderPipelineAgent)
    : remotePid_(remotePid), renderService_(renderService), token_(token), renderPipelineAgent_(renderPipelineAgent)
{}

sptr<RSIClientToRenderConnection> RSConnectToRenderProcess::CreateRenderConnection(const sptr<RSIConnectionToken>& token)
{
    if (!token) {
        RS_LOGE("RSConnectToRenderProcess::CreateRenderConnection CreateRenderConnection failed, token is nullptr.");
        return nullptr;
    }
    RS_LOGI("RSConnectToRenderProcess::%{public}s, %{public}p", __func__, token.GetRefPtr());
    pid_t remotePid = GetCallingPid();
    auto tokenObj = token->AsObject();
    sptr<RSIClientToRenderConnection> tmp;

    std::unique_lock<std::mutex> lock(connMutex_);
    // if connections_ has the same token one, return it.
    auto it = connections_.find(tokenObj);
    if (it != connections_.end()) {
        tmp = it->second;
        RS_LOGE("RSConnectToRenderProcess::%{public}s, has the same token one %{public}p, return %{public}p", __func__,
            tokenObj.GetRefPtr(), tmp.GetRefPtr());
        return tmp;
    }

    RS_LOGI("RSConnectToRenderProcess::CreateRenderConnection");
    sptr<RSIClientToRenderConnection> newRenderConn;
    if (auto renderService = renderService_.promote()) {
        newRenderConn = new RSClientToRenderConnection(remotePid, renderService_, renderService_->mainThread_,
            renderPipelineAgent_, tokenObj);
    } else if (renderProcess_.promote()) {
        newRenderConn = new RSClientToRenderConnection(remotePid, mainThread_, renderPipelineAgent_, renderProcess_);
    }
    if(mainThread_) {
        mainThread_->AddTransactionDataPidInfo(remotePid);
    }
    connections_[tokenObj] = newRenderConn;
    RS_LOGI("RSConnectToRenderProcess::%{public}s, has not the same token one %{public}p, return %{public}p.", __func__,
        tokenObj.GetRefPtr(), newRenderConn.GetRefPtr());
    return newRenderConn;
}
} // namespace Rosen
} // namespace OHOS