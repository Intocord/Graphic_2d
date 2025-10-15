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

#include "rs_render_multi_process_manager.h"

#include <chrono>
#include <future>
#include <mutex>
#include <signal.h>
#include <sys/prctl.h>

#include "dfx/rs_service_dump_manager.h"
#include "rs_render_to_composer_connection.h"
#include "rs_render_composer_agent.h"
#include "rs_render_composer_manager.h"
#include "screen_manager/screen_types.h"
#include "render_process/rs_render_process.h"
#include "rs_profiler.h"
#include "rs_trace.h"

#include "pipeline/main_thread/rs_main_thread.h"
#include "platform/ohos/rs_render_service_connect_hub.h"
#include "transaction/rs_client_to_render_connection.h"

#undef LOG_TAG
#define LOG_TAG "RSMultiRenderProcessManager"

namespace OHOS {
namespace Rosen {
namespace {
constexpr int32_t MAX_RETRIES = 5;
}

RSMultiRenderProcessManager::RSMultiRenderProcessManager(RSRenderService& renderService) :
    RSRenderProcessManager(renderService) {}

int32_t ForkAndExec(GroupId groupId)
{
    pid_t pid = fork();
    RS_LOGW("Forked done %{public}d", pid);
    if (pid < 0) {
        RS_LOGE("fork failed, errorno:%{public}d, errormsg:%{public}s", errno, strerror(errno));
        return -1;
    }
    if (pid == 0) {
        RS_LOGW("dmulti_process Forked success self %{public}d, parent %{public}d", getpid(), getppid());
        prctl(PR_SET_PDEATHSIG, SIGKILL);
        std::string processName = "render_process_" + std::to_string(groupId);
        const char* binName = processName.c_str();
        char* argv[] = {const_cast<char*>(binName), NULL};
        if (execv("/system/bin/render_process", argv) == -1) {
            RS_LOGE("Fork execv command failed, errorno:%{public}d, errormsg:%{public}s", errno, strerror(errno));
            exit(-1);
        }
        return 0;
    } else {
        RS_LOGW("dmulti_process Forked success parent %{public}d, child %{public}d", getpid(), pid);
        return pid;
    }
}

void RSMultiRenderProcessManager::RecordRenderProcessConnection(pid_t pid,
    sptr<RSIServiceToRenderConnection> serviceToRenderConnection,
    sptr<RSIComposerToRenderConnection> composerToRenderConnection,
    sptr<RSIConnectToRenderProcess> connectToRenderConnection)
{
    serviceToRenderConnections_[pid] = serviceToRenderConnection;
    composerToRenderConnections_[pid] = composerToRenderConnection;
    connectToRenderConnections_[pid] = connectToRenderConnection;
}

pid_t RSMultiRenderProcessManager::GetRenderProcessPid(GroupId groupId)
{
    std::unique_lock<std::mutex> lock(mutex_);
    auto iter = groupIdToRenderProcessPid_.find(groupId);
    if (iter != groupIdToRenderProcessPid_.end()) {
        return iter->second;
    }
    return 0;
}

sptr<RSScreenProperty> RSMultiRenderProcessManager::GetPendingScreenProperty(pid_t pid)
{
    if (auto it = pendingScreenConnectInfos_.find(pid); it != pendingScreenConnectInfos_.end()) {
        return it->second.property;
    }
    return nullptr;
}

std::promise<bool>& RSMultiRenderProcessManager::GetRenderProcessReadyPromise(pid_t pid)
{
    return renderProcessReadyPromises_[pid];
}

GroupId RSMultiRenderProcessManager::GetGroupId(ScreenId screenId)
{
    const auto& screenIdToGroupId = renderService_.renderModeConfig_->GetScreenIdToGroupId();
    const auto itr = screenIdToGroupId.find(screenId);
    const GroupId groupId = (itr != screenIdToGroupId.end()) ?
        itr->second : renderService_.renderModeConfig_->GetDefaultRenderProcess();
    return groupId;
}

sptr<IRemoteObject> RSMultiRenderProcessManager::OnScreenConnected(ScreenId screenId, const ScreenEventData& data, const sptr<RSScreenProperty>& property)
{
    RSRenderProcessManager::OnScreenConnected(screenId, data, property);

    // 找到screenId对应groupId
    GroupId groupId = GetGroupId(screenId);
    RS_LOGI("ccc RSMultiRenderProcessManager::OnScreenConnected size is %{public}d", groupIdToRenderProcessPid_.size());
    sptr<IRemoteObject> renderConnProxy = groupIdToRenderProcessPid_.find(groupId) != groupIdToRenderProcessPid_.end() ?
        HandleExistingGroup(groupId, screenId, property) :
        HandleNewGroup(groupId, screenId, property);
    
    return renderConnProxy;
}

sptr<IRemoteObject> RSMultiRenderProcessManager::HandleExistingGroup(GroupId groupId, ScreenId screenId, const sptr<RSScreenProperty>& property)
{
    RS_LOGI("ccc groupId has connected already screenId is %{public}" PRIu64, property->GetScreenId());
    const auto pid = GetRenderProcessPid(groupId);
    sptr<RSIServiceToRenderConnection> serviceToRenderConnection = serviceToRenderConnections_[pid];
    RS_LOGI("ccc groupId has connected already screenId is %{public}d 2", !!serviceToRenderConnection);
    auto composerConn = renderService_.rsRenderComposerManager_->GetRSComposerConnection(property->GetScreenId());
    serviceToRenderConnection->NotifyScreenConnectInfoToRender(property, composerConn);
    sptr<IRemoteObject> renderConnProxy = connectToRenderConnections_[pid]->AsObject();
    sptr<RSIComposerToRenderConnection> composerToRenderConnection = composerToRenderConnections_[pid];
    renderService_.rsRenderComposerManager_->SetComposerToRenderConnection(screenId, composerToRenderConnection);
    return renderConnProxy;
}

sptr<IRemoteObject> RSMultiRenderProcessManager::HandleNewGroup(GroupId groupId, ScreenId screenId, const sptr<RSScreenProperty>& property)
{
    RS_LOGI("dmulti_process groupId first time connect");
    std::promise<bool> renderProcessReadyPromise;
    std::future<bool> renderProcessReadyFuture = renderProcessReadyPromise.get_future();

    // Fork ScreenId对应子进程
    RS_LOGI("dmulti_process start to fork subprocess");
    int32_t pid = -1;
    for (int32_t retryCount = MAX_RETRIES; retryCount > 0; --retryCount) {
        pid = ForkAndExec(groupId);
        RS_LOGI("dmulti_process ForkAndExec return pid[%{public}d]", pid);
        if (pid > 0) {
            PendingScreenConnectInfo screenConnectInfo {.screenId = screenId, .property = property};
            pendingScreenConnectInfos_.insert_or_assign(pid, screenConnectInfo);
            groupIdToRenderProcessPid_.insert_or_assign(groupId, pid);
            renderProcessReadyPromises_[pid] = std::move(renderProcessReadyPromise);
            break;
        }
        RS_LOGE("dmulti_process fork failed, retrying...");
        sleep(1);
    }
    if (pid <= 0) {
        RS_LOGE("dmulti_process fork failed after 5 retries");
        exit(-1);
    }

    // 阻塞式等待ClientToRenderConnectionProxy
    renderProcessReadyFuture.wait();
    RS_LOGI("dmulti_process notify render process get successfully");
    sptr<IRemoteObject> renderConnProxy = connectToRenderConnections_[pid]->AsObject();
    sptr<RSIComposerToRenderConnection> composerToRenderProxy = composerToRenderConnections_[pid];
    renderService_.rsRenderComposerManager_->SetComposerToRenderConnection(screenId, composerToRenderProxy);
    return renderConnProxy;
}

void RSMultiRenderProcessManager::OnScreenDisconnected(ScreenId id)
{
    RSRenderProcessManager::OnScreenDisconnected(id);

    auto serviceToRenderConnection = GetServiceToRenderConn(id);
    if (serviceToRenderConnection == nullptr) {
        RS_LOGE("dmulti_process %{public}s: serviceToRenderConnection is nullptr", __func__);
        return;
    }
    serviceToRenderConnection->NotifyScreenDisconnectInfoToRender(id);
}

void RSMultiRenderProcessManager::OnScreenPropertyChanged(ScreenId id, const sptr<RSScreenProperty>& property,
    std::optional<ScreenId> associatedScreenId)
{
    RSRenderProcessManager::OnScreenPropertyChanged(id, property, associatedScreenId);

    auto serviceToRenderConnection = associatedScreenId.has_value() ?
                                    GetServiceToRenderConn(*associatedScreenId) : GetServiceToRenderConn(id);
    if (serviceToRenderConnection == nullptr) {
        RS_LOGE("dmulti_process %{public}s: serviceToRenderConnection is nullptr, screenId: %{public}" PRIu64,
            __func__, associatedScreenId.has_value() ? *associatedScreenId : id);
        return;
    }
    serviceToRenderConnection->NotifyScreenPropertyChangedInfoToRender(property);
}

void RSMultiRenderProcessManager::OnFrameRefresh()
{
//    auto mainThread = RSMainThread::Instance();
//    if (mainThread == nullptr) {
//        RS_LOGE("%{public}s: mainThread is nullptr", __func__);
//        return;
//    }
//    mainThread->PostTask([mainThread]() {
//        mainThread->SetForceUpdateUniRenderFlag(true);
//        mainThread->RequestNextVSync();
//    });
    return;
}

void RSMultiRenderProcessManager::OnVBlankIdle(ScreenId id, uint64_t ns)
{
    auto composerConn = renderService_.rsRenderComposerManager_->GetRSComposerConnection(id);
    composerConn->OnScreenVBlankIdleCallback(id, ns);
    return;
}

void RSMultiRenderProcessManager::OnVirtualScreenConnected(ScreenId id, ScreenId associatedScreenId,
    const sptr<RSScreenProperty>& property)
{
    auto serviceToRenderConn = GetServiceToRenderConn(associatedScreenId);
    if (!serviceToRenderConn) {
        RS_LOGE("dmulti_process %{public}s: serviceToRenderConnection is nullptr, associatedScreenId: %{public}" PRIu64,
            __func__, associatedScreenId);
        return;
    }

    auto iter = virtualToPhysicalScreenMap_.find(id);
    if (iter != virtualToPhysicalScreenMap_.end() && iter->second != associatedScreenId) {
        auto oldScreenServiceToRenderConn = GetServiceToRenderConn(iter->second);
        oldScreenServiceToRenderConn->NotifyScreenDisconnectInfoToRender(id);
    }

    serviceToRenderConn->NotifyScreenConnectInfoToRender(property, nullptr);
    virtualToPhysicalScreenMap_[id] = associatedScreenId;
}

void RSMultiRenderProcessManager::OnVirtualScreenDisconnected(ScreenId id)
{
    auto iter = virtualToPhysicalScreenMap_.find(id);
    if (iter == virtualToPhysicalScreenMap_.end()) {
        RS_LOGW("dmulti_process %{public}s: cannot find render process by virtual screenId: %{public}" PRIu64,
            __func__, id);
        return;
    }
    auto serviceToRenderConn = GetServiceToRenderConn(iter->second);
    if (!serviceToRenderConn) {
        RS_LOGE("dmulti_process %{public}s: serviceToRenderConnection is nullptr", __func__);
        return;
    }
    serviceToRenderConn->NotifyScreenDisconnectInfoToRender(id);
    virtualToPhysicalScreenMap_.erase(iter);
}

sptr<RSIServiceToRenderConnection> RSMultiRenderProcessManager::GetServiceToRenderConn(ScreenId screenId)
{
    GroupId groupId = GetGroupId(screenId);
    const auto pid = GetRenderProcessPid(groupId);
    auto it = serviceToRenderConnections_.find(pid);
    if (it != serviceToRenderConnections_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<sptr<RSIServiceToRenderConnection>> RSMultiRenderProcessManager::GetServiceToRenderConns()
{
    std::vector<sptr<RSIServiceToRenderConnection>> connections;
    for (const auto& [_, conn] : serviceToRenderConnections_) {
        connections.emplace_back(conn);
    }
    return connections;
}

sptr<RSIConnectToRenderProcess> RSMultiRenderProcessManager::GetConnectToRenderConnection(ScreenId screenId)
{
    GroupId groupId = GetGroupId(screenId);
    const auto pid = GetRenderProcessPid(groupId);
    auto it = connectToRenderConnections_.find(pid);
    if (it != connectToRenderConnections_.end()) {
        return it->second;
    }
    return nullptr;
}

bool RSMultiRenderProcessManager::RegisterTypeface(uint64_t globalUniqueId,
    std::shared_ptr<Drawing::Typeface>& typeface)
{
    auto serviceToRenderConns = GetServiceToRenderConns();
    if (serviceToRenderConns.empty()) {
        RS_LOGE("%{public}s serviceToRenderConns is empty", __func__);
        return false;
    }
    bool result = true;
    for (auto conn : serviceToRenderConns) {
        result &= conn->RegisterTypeface(globalUniqueId, typeface);
    }
    return result;
}

bool RSMultiRenderProcessManager::UnRegisterTypeface(uint64_t globalUniqueId)
{
    auto serviceToRenderConns = GetServiceToRenderConns();
    if (serviceToRenderConns.empty()) {
        RS_LOGE("%{public}s serviceToRenderConns is empty", __func__);
        return false;
    }
    bool result = true;
    for (auto conn : serviceToRenderConns) {
        result &= conn->UnRegisterTypeface(globalUniqueId);
    }
    return result;
}
} // namespace Rosen
} // namespace OHOS
