/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_MAIN_RENDER_SERVER_RS_RENDER_SERVICE_H
#define RENDER_SERVICE_MAIN_RENDER_SERVER_RS_RENDER_SERVICE_H

#include <event_handler.h>
#include <map>
#include <unordered_set>

#include "rs_render_pipeline.h"
#include "rs_render_mode_config.h"
#include "rs_render_multi_process_manager.h"
#include "rs_render_single_process_manager.h"
#include "vsync_controller.h"
#include "vsync_distributor.h"
#include "vsync_iconnection_token.h"
#include "vsync_receiver.h"
#include "dfx/rs_service_dumper.h"

#include "screen_manager/rs_screen_manager.h"
#include "transaction/zidl/rs_render_service_stub.h"
#include "feature/hyper_graphic_manager/hgm_context.h"

namespace OHOS {
namespace Rosen {
class RSRenderComposerManager;
class RSMainThread;
class HgmContext;
class RSRenderService : public RSRenderServiceStub {
public:
    RSRenderService();
    ~RSRenderService() noexcept;

    RSRenderService(const RSRenderService&) = delete;
    RSRenderService& operator=(const RSRenderService&) = delete;

    bool Init_V2();
    void Run();

private:
    int Dump(int fd, const std::vector<std::u16string>& args) override;
    void DumpSurfaceNode(std::string& dumpString, NodeId id) const;

    std::pair<sptr<RSIClientToServiceConnection>, sptr<RSIClientToRenderConnection>> CreateConnection(const sptr<RSIConnectionToken>& token) override;
    bool RemoveConnection(const sptr<RSIConnectionToken>& token) override;
    void RegisterRcdMsg();

    void InitDVSyncParams(DVSyncFeatureParam &dvsyncParam);

    void ParseMultiProcessXml();
    void CoreComponentsInit();
    void VsyncComponentInit();
    void RenderProcessManagerInit();
    bool SAMgrRegister();
    void PublishRenderServiceReady();
    sptr<ReplyToRenderInfo> RegisterRenderProcessConnection(const sptr<ConnectToServiceInfo>& connectToServiceInfo) override;
    std::shared_ptr<HgmContext> GetHgmContext() {
        return hgmContext_;
    }
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    sptr<RSScreenManager> screenManager_ = nullptr;
    sptr<RSRenderProcessManager> renderProcessManager_ = nullptr;
    sptr<VSyncGenerator> vsyncGenerator_ = nullptr;
    sptr<VSyncController> rsVSyncController_ = nullptr;
    sptr<VSyncController> appVSyncController_ = nullptr;
    sptr<VSyncDistributor> rsVSyncDistributor_ = nullptr;
    sptr<VSyncDistributor> appVSyncDistributor_ = nullptr;
    std::shared_ptr<RSRenderComposerManager> rsRenderComposerManager_ = nullptr;
    std::shared_ptr<const RenderModeConfig> renderModeConfig_ = nullptr;

    void ProcessHgmFrameRate(uint64_t timestamp, uint64_t vsyncId,
        const sptr<HgmProcessToServiceInfo>& processToServiceInfo, sptr<HgmServiceToProcessInfo> serviceToProcessInfo);
    void HandleTouchEvent(int32_t touchStatus, int32_t touchCnt);
    std::shared_ptr<HgmContext> hgmContext_ = nullptr;

    // TODO: DO NOT USE. Will be removed asap.
    RSMainThread* mainThread_ = nullptr;
    std::shared_ptr<RSRenderPipeline> renderPipeline_ = nullptr;

    friend class RSRenderToServiceConnection;
    friend class RSRenderProcessManager;
    friend class RSRenderServiceAgent;
    friend class RSSingleRenderProcessManager;
    friend class RSMultiRenderProcessManager;
    friend class RSConnectToRenderProcess;
    mutable std::mutex mutex_;
    std::map<sptr<IRemoteObject>, sptr<RSIClientToServiceConnection>> connections_;
    
    std::shared_ptr<RSServiceDumper> rsDumper_;
    
#ifdef RS_PROFILER_ENABLED
    friend class RSProfiler;
#endif
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_MAIN_RENDER_SERVER_RS_RENDER_SERVICE_H
