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
#ifndef HGM_CONTEXT_H
#define HGM_CONTEXT_H

#include "event_handler.h"
#include "hdi_backend.h"
#include "ipc_callbacks/rs_ihgm_config_change_callback.h"
#include "hgm_info_parcel.h"
#include "transaction/rp_hgm_config_data.h"
#include "variable_frame_rate/rs_variable_frame_rate.h"
#include "vsync_distributor.h"

namespace OHOS {
namespace Rosen {

class HgmContext {
public:
    HgmContext(std::shared_ptr<AppExecFwk::EventHandler> handler);
    ~HgmContext() noexcept = default;

    void InitHgmTaskHandleThread(
        sptr<VSyncController> rsVSyncController, sptr<VSyncController> appVSyncController,
        sptr<VSyncGenerator> vsyncGenerator, sptr<VSyncDistributor> appVSyncDistributor,
        std::function<void(bool, bool)> forceUpdateTask);
    void SetServiceToProcessInfo(sptr<HgmServiceToProcessInfo> serviceToProcessInfo);
    void HandleHgmProcessInfo(const sptr<HgmProcessToServiceInfo>& info);
    void ProcessHgmFrameRate(uint64_t timestamp, sptr<VSyncDistributor> rsVSyncDistributor, uint64_t vsyncId,
        const sptr<HgmProcessToServiceInfo>& processToServiceInfo, sptr<HgmServiceToProcessInfo> serviceToProcessInfo);
    
    void CleanFrameRateLinkerExpectedFpsCallbacks(pid_t remotePid);
    void CleanFrameRateLinkers(pid_t remotePid);
    void CreateFrameRateLinker(const std::string& name, FrameRateLinkerId id, NodeId windowNodeId);
    void NotifyDynamicModeEvent(bool enableDynamicModeEvent);
    void NotifyRefreshRateEvent(pid_t pid, const EventInfo& eventInfo);
    ErrCode NotifyLightFactorStatus(pid_t pid, int32_t lightFactorStatus);
    ErrCode NotifyAppStrategyConfigChangeEvent(pid_t pid, const std::string& pkgName, uint32_t listSize,
        const std::vector<std::pair<std::string, std::string>>& newConfig);
    uint32_t GetScreenCurrentRefreshRate(ScreenId id);
    void SyncFrameRateRange(FrameRateLinkerId id, const FrameRateRange& range,
        int32_t animatorExpectedFrameRate, sptr<VSyncDistributor> appVSyncDistributor);
    int32_t RegisterFrameRateLinkerExpectedFpsUpdateCallback(pid_t pid, int32_t dstPid,
        sptr<RSIFrameRateLinkerExpectedFpsUpdateCallback> callback);
    int32_t RegisterHgmRefreshRateUpdateCallback(pid_t pid, sptr<RSIHgmConfigChangeCallback> callback);
    int32_t RegisterHgmConfigChangeCallback(pid_t pid, sptr<RSIHgmConfigChangeCallback> callback);
    int32_t RegisterHgmRefreshRateModeChangeCallback(pid_t pid, sptr<RSIHgmConfigChangeCallback> callback);
    int32_t GetCurrentRefreshRateMode();
    std::vector<int32_t> GetScreenSupportedRefreshRates(ScreenId id);
    void SetWindowExpectedRefreshRate(pid_t pid, const std::unordered_map<uint64_t, EventInfo>& eventInfos);
    void SetWindowExpectedRefreshRate(pid_t pid, const std::unordered_map<std::string, EventInfo>& eventInfos);
    void SetScreenRefreshRate(ScreenId id, int32_t sceneId, int32_t rate);
    void SetRefreshRateMode(int32_t refreshRateMode);
    void NotifyPackageEvent(pid_t pid, uint32_t listSize, const std::vector<std::string>& packageList);
    void NotifyXComponentExpectedFrameRate(pid_t remotePid, const std::string& id, int32_t expectedFrameRate);
    void NotifyHgmConfigEvent(const std::string& eventName, bool state);
    void UnregisterFrameRateLinker(FrameRateLinkerId id);
    uint32_t GetRealtimeRefreshRate(ScreenId screenId);
    void SetShowRefreshRateEnabled(bool enabled, int32_t type);
    bool NotifySoftVsyncRateDiscountEvent(
        uint32_t pid, const std::string& name, uint32_t rateDiscount, sptr<VSyncDistributor> appVSyncDistributor);

    
    FrameRateRange& GetRSCurrRangeRef()
    {
        return rsCurrRange_;
    }
    std::shared_ptr<RSRenderFrameRateLinker> GetRSFrameRateLinker() const
    {
        return rsFrameRateLinker_;
    }

    uint64_t GetCurrVsyncId()
    {
        return currVsyncId_;
    }
    uint64_t GetLastForceUpdateVsyncId()
    {
        return lastForceUpdateVsyncId_;
    }
    void SetLastForceUpdateVsyncId(uint64_t currVsyncId)
    {
        lastForceUpdateVsyncId_ = currVsyncId;
    }

    RSRenderFrameRateLinkerMap& GetMutableFrameRateLinkerMap()
    {
        return frameRateLinkerMap_;
    }

    const RSRenderFrameRateLinkerMap& GetFrameRateLinkerMap() const
    {
        return frameRateLinkerMap_;
    }

    void AddScreenToHgm(ScreenId screenId);

    void RemoveScreenFromHgm(ScreenId screenId);

private:
    void InitHgmUpdateCallback();
    std::shared_ptr<AppExecFwk::EventHandler> renderServiceHandler_ = nullptr;
    FrameRateRange rsCurrRange_;
    std::shared_ptr<RSRenderFrameRateLinker> rsFrameRateLinker_ = nullptr;
    RSRenderFrameRateLinkerMap frameRateLinkerMap_;
    uint64_t currVsyncId_ = 0;
    uint64_t lastForceUpdateVsyncId_ = UINT64_MAX;
 
    bool ltpoEnabled_ = false;
    bool isDelayMode_ = false;
    int32_t pipelineOffsetPulseNum_ = 0;

    bool rpHgmConfigDataChange_ = false;
    std::shared_ptr<RPHgmConfigData> rpHgmConfigData_ = nullptr;

    bool adaptiveVsyncChange_ = false;
    bool isAdaptive_ = false;
    std::string gameNodeName_ = "";
    mutable std::mutex hgmMutex_;
};
} // namespace OHOS
} // namespace Rosen
#endif // HGM_CONTEXT_H