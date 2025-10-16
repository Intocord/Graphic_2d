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

#include "feature/hyper_graphic_manager/hgm_context.h"

#include "common/rs_optional_trace.h"
#include "hgm_config_callback_manager.h"

#include "parameters.h"
#include "pipeline/hardware_thread/rs_realtime_refresh_rate_manager.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "rs_frame_report.h"
#include "rs_frame_blur_predict.h"

namespace OHOS {
namespace Rosen {
namespace {
const std::string VOTER_SCENE_BLUR = "VOTER_SCENE_BLUR";
const std::string VOTER_SCENE_GPU = "VOTER_SCENE_GPU";
}

HgmContext::HgmContext(std::shared_ptr<AppExecFwk::EventHandler> handler)
{
    renderServiceHandler_ = handler;
    rsFrameRateLinker_ = std::make_shared<RSRenderFrameRateLinker>(
        [](const RSRenderFrameRateLinker& linker) { HgmCore::Instance().SetHgmTaskFlag(true); });
}

void HgmContext::InitHgmTaskHandleThread(
    sptr<VSyncController> rsVSyncController, sptr<VSyncController> appVSyncController,
    sptr<VSyncGenerator> vsyncGenerator, sptr<VSyncDistributor> appVSyncDistributor,
    std::function<void(bool, bool)> forceUpdateTask)
{
    RS_LOGI("HgmTaskHandleThread init");
    HgmTaskHandleThread::Instance().PostSyncTask([
        forceUpdateTask, rsVSyncController,
        appVSyncController, vsyncGenerator, appVSyncDistributor]() {
        auto frameRateMgr = OHOS::Rosen::HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr == nullptr) {
            return;
        }
        frameRateMgr->SetForceUpdateCallback(forceUpdateTask);
        frameRateMgr->Init(rsVSyncController, appVSyncController, vsyncGenerator, appVSyncDistributor);
    });
}

void HgmContext::InitHgmUpdateCallback()
{
    auto hgmConfigUpdateCallbackTask = [this](std::shared_ptr<RPHgmConfigData> configData,
        bool ltpoEnabled, bool isDelayMode, int32_t pipelineOffsetPulseNum) {
        renderServiceHandler_->PostTask([this, configData, ltpoEnabled, isDelayMode, pipelineOffsetPulseNum]() {
            rpHgmConfigDataChange_ = true;
            rpHgmConfigData_ = std::move(configData);
            ltpoEnabled_ = ltpoEnabled;
            isDelayMode_ = isDelayMode;
            pipelineOffsetPulseNum_ = pipelineOffsetPulseNum;
        });
    };

    auto adaptiveVsyncUpdateCallbackTask = [this](bool isAdaptive, const std::string& gameNodeName) {
        renderServiceHandler_->PostTask([this, isAdaptive, gameNodeName]() {
            adaptiveVsyncChange_ = true;
            isAdaptive_ = isAdaptive;
            gameNodeName_ = gameNodeName;
        });
    };

    HgmTaskHandleThread::Instance().PostTask([
    hgmConfigUpdateCallbackTask, adaptiveVsyncUpdateCallbackTask]() {
        auto frameRateMgr = OHOS::Rosen::HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr == nullptr) {
            return;
        }
        frameRateMgr->SetHgmConfigUpdateCallback(hgmConfigUpdateCallbackTask);
        frameRateMgr->SetAdaptiveVsyncUpdateCallback(adaptiveVsyncUpdateCallbackTask);
    });
}

void HgmContext::HandleHgmProcessInfo(const sptr<HgmProcessToServiceInfo>& info)
{ 
    if (info == nullptr) {
        return;
    }

    HgmEnergyConsumptionPolicy::Instance().HandleEnergyCommonData(info->GetEnergyCommonData());
    for (const auto& destoryId : info->GetFrameRateLinkerDestoryIds()) {
        auto linker = frameRateLinkerMap_.GetFrameRateLinker(destoryId);
        if (linker == nullptr) {
            continue;
        }
        frameRateLinkerMap_.UnregisterFrameRateLinker(destoryId);
    }
    for (const auto& [linkerId, updateInfo] : info->GetFrameRateLinkerUpdateInfoMap()) {
        auto linker = frameRateLinkerMap_.GetFrameRateLinker(linkerId);
        if (linker == nullptr) {
            continue;
        }
        linker->SetExpectedRange(updateInfo.range);
        linker->SetAnimatorExpectedFrameRate(updateInfo.animatorExpectedFrameRate);
    }
    rsCurrRange_ = info->GetRSCurrRange();
    auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
    if (frameRateMgr == nullptr) {
        return;
    }
    for (const auto& [surfaceName, nodePid, uiFwkType] : info->GetSurfaceData()) {
        frameRateMgr->UpdateSurfaceTime(surfaceName, nodePid, static_cast<UIFWKType>(uiFwkType));
    }
    frameRateMgr->SetIsGameNodeOnTree(info->IsGameNodeOnTree());
}

void HgmContext::SetServiceToProcessInfo(sptr<HgmServiceToProcessInfo> serviceToProcessInfo)
{
    if(serviceToProcessInfo == nullptr) {
        RS_LOGE("HgmRPContext serviceToProcessInfo is null");
        return;
    }

    serviceToProcessInfo->SetHgmRefreshRateInfo(HgmCore::Instance().GetPendingScreenRefreshRate(),
        HgmCore::Instance().GetPendingConstraintRelativeTime());
    serviceToProcessInfo->SetAdaptiveVsyncInfo(adaptiveVsyncChange_, isAdaptive_, gameNodeName_);
    serviceToProcessInfo->SetRPHgmConfigData(rpHgmConfigDataChange_, ltpoEnabled_, isDelayMode_,
        pipelineOffsetPulseNum_, rpHgmConfigData_);
    serviceToProcessInfo->SetPowerIdle(HgmEnergyConsumptionPolicy::Instance().GetPowerIdle());
    adaptiveVsyncChange_ = false;
    rpHgmConfigDataChange_ = false;
    RS_TRACE_NAME_FMT("HgmContext::SetServiceToProcessInfo %d, %d, %d", serviceToProcessInfo->pendingScreenRefreshRate_,
        serviceToProcessInfo->adaptiveVsyncChange_, serviceToProcessInfo->rpHgmConfigDataChange_);
}

void HgmContext::ProcessHgmFrameRate(
    uint64_t timestamp, sptr<VSyncDistributor> rsVSyncDistributor, uint64_t vsyncId,
    const sptr<HgmProcessToServiceInfo>& processToServiceInfo, sptr<HgmServiceToProcessInfo> serviceToProcessInfo)
{
    RS_LOGI("dmulti_process yxp HgmContext::ProcessHgmFrameRate triggered successfully");

    static std::once_flag initInitHgmUpdateCallbackFlag;
    std::call_once(initInitHgmUpdateCallbackFlag, [this]() {
        InitHgmUpdateCallback();
    });

<<<<<<< HEAD
    if (frameRateMgr->AdaptiveStatus() == SupportASStatus::SUPPORT_AS) {
        frameRateMgr->HandleGameNode(RSMainThread::Instance()->GetContext().GetNodeMap());
    }
    
=======
    HandleHgmProcessInfo(processToServiceInfo);
    currVsyncId_ = vsyncId;
    bool isUiDvsyncOn = rsVSyncDistributor != nullptr ? rsVSyncDistributor->IsUiDvsyncOn() : false;
    auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
    if (frameRateMgr == nullptr || rsVSyncDistributor == nullptr) {
        RS_LOGE("dmulti_process HgmContext::ProcessHgmFrameRate frameRateMgr nullptr");
        return;
    }

>>>>>>> ca25e5ef0f (Multi-screen total)
    // Check and processing refresh rate task.
    frameRateMgr->ProcessPendingRefreshRate(
        timestamp, vsyncId, rsVSyncDistributor->GetRefreshRate(), isUiDvsyncOn);

    SetServiceToProcessInfo(serviceToProcessInfo);

    if (rsFrameRateLinker_ != nullptr) {
        auto rsCurrRange = rsCurrRange_;
        rsCurrRange.type_ = RS_ANIMATION_FRAME_RATE_TYPE;
        HgmEnergyConsumptionPolicy::Instance().GetAnimationIdleFps(rsCurrRange);
        rsFrameRateLinker_->SetExpectedRange(rsCurrRange);
        RS_TRACE_NAME_FMT("rsCurrRange = (%d, %d, %d)", rsCurrRange.min_, rsCurrRange.max_, rsCurrRange.preferred_);
    }
    rsCurrRange_.IsValid() ? frameRateMgr->GetRsFrameRateTimer().Start() : frameRateMgr->GetRsFrameRateTimer().Stop();
    
    bool needRefresh = frameRateMgr->UpdateUIFrameworkDirtyNodes(
        processToServiceInfo->GetUIFrameworkDirtyNodeNameMap(), timestamp);
    bool setHgmTaskFlag = HgmCore::Instance().SetHgmTaskFlag(false);
    // auto& rsVsyncRateReduceManager = RSMainThread::Instance()->GetRSVsyncRateReduceManager();
    // bool vrateStatusChange = rsVsyncRateReduceManager.SetVSyncRatesChangeStatus(false);
    // bool vrateStatusChange = false;
    // bool isVideoCallVsyncChange = HgmEnergyConsumptionPolicy::Instance().GetVideoCallVsyncChange();
    // if (!vrateStatusChange && !setHgmTaskFlag && !needRefresh && !isVideoCallVsyncChange &&
    //     HgmCore::Instance().GetPendingScreenRefreshRate() == frameRateMgr->GetCurrRefreshRate()) {
    //     return;
    // }
    // HgmTaskHandleThread::Instance().PostTask([timestamp, rsFrameRateLinker = rsFrameRateLinker_,
    //     appFrameRateLinkers = RSMainThread::Instance()->GetContext().GetFrameRateLinkerMap().Get(),
    //     linkers = rsVsyncRateReduceManager.GetVrateMap()]() mutable {
    //         RS_TRACE_NAME("ProcessHgmFrameRate");
    //         if (auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr(); frameRateMgr != nullptr) {
    //             frameRateMgr->UniProcessDataForLtpo(timestamp, rsFrameRateLinker, appFrameRateLinkers, linkers);
    //         }
    //     });
    HgmTaskHandleThread::Instance().PostTask([timestamp, rsFrameRateLinker_ = rsFrameRateLinker_,
        appFrameRateLinkers = frameRateLinkerMap_.Get()] () {
        // appFrameRateLinkers = RSMainThread::Instance()->GetContext().GetFrameRateLinkerMap().Get()]() {
        RS_TRACE_NAME("ProcessHgmFrameRate");
        if (auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr(); frameRateMgr != nullptr) {
            frameRateMgr->UniProcessDataForLtpo(timestamp, rsFrameRateLinker_, appFrameRateLinkers, {});
        }
    });
}

void HgmContext::AddScreenToHgm(ScreenId screenId)
{
    RS_LOGI("%{public}s in screenId:%{public}" PRIu64, __func__, screenId);
    HgmTaskHandleThread::Instance().PostSyncTask([this, screenId = screenId] () {
        auto& hgmCore = OHOS::Rosen::HgmCore::Instance();
        RSScreenManager* scmFromHgm = hgmCore.GetScreenManager();
        if (scmFromHgm == nullptr) {
            RS_LOGE("%{public}s, scmFromHgm == nullptr", __func__);
            return;
        }

        int32_t initModeId = 0;
        RSScreenModeInfo rsScreenModeInfo;
        scmFromHgm->GetScreenActiveMode(screenId, rsScreenModeInfo);
        initModeId = rsScreenModeInfo.GetScreenModeId();
        const auto& capability = scmFromHgm->GetScreenCapability(screenId);
        ScreenInfo curScreenInfo = scmFromHgm->QueryScreenInfo(screenId);
        ScreenSize screenSize = {curScreenInfo.width, curScreenInfo.height, capability.GetPhyWidth(), capability.GetPhyHeight()};
        RS_LOGI("%{public}s: add screen: w * h: [%{public}u * %{public}u], capability w * h: "
            "[%{public}u * %{public}u]", __func__, curScreenInfo.width, curScreenInfo.height,
            capability.GetPhyWidth(), capability.GetPhyHeight());
        if (hgmCore.AddScreen(screenId, initModeId, screenSize, scmFromHgm->GetScreenSupportedModes(screenId))) {
            RS_LOGE("%{public}s failed to add screen : %{public}" PRIu64, __func__, screenId);
            return;
        }
    });
}

void HgmContext::RemoveScreenFromHgm(ScreenId screenId)
{
    RS_LOGI("%{public}s in", __func__);
    HgmTaskHandleThread::Instance().PostTask([screenId = screenId] () {
        auto& hgmCore = OHOS::Rosen::HgmCore::Instance();
        RS_LOGI("remove screen, screenId: %{public}" PRIu64, screenId);
        if (hgmCore.RemoveScreen(screenId)) {
            RS_LOGW("failed to remove screen : %{public}" PRIu64, screenId);
        }
    });
}

void HgmContext::CleanFrameRateLinkerExpectedFpsCallbacks(pid_t remotePid)
{
    frameRateLinkerMap_.UnRegisterExpectedFpsUpdateCallbackByListener(remotePid);
}

void HgmContext::CleanFrameRateLinkers(pid_t remotePid)
{
    frameRateLinkerMap_.FilterFrameRateLinkerByPid(remotePid);
}

void HgmContext::CreateFrameRateLinker(const std::string& name, FrameRateLinkerId id, NodeId windowNodeId)
{
    auto linker = std::make_shared<RSRenderFrameRateLinker>(id);
    linker->SetVsyncName(name);
    linker->SetWindowNodeId(windowNodeId);
    frameRateLinkerMap_.RegisterFrameRateLinker(linker);
}

void HgmContext::NotifyDynamicModeEvent(bool enableDynamicModeEvent)
{
    HgmTaskHandleThread::Instance().PostTask([enableDynamicModeEvent]() {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr == nullptr) {
            RS_LOGW("NotifyDynamicModeEvent: frameRateMgr is nullptr.");
            return;
        }
        frameRateMgr->HandleDynamicModeEvent(enableDynamicModeEvent);
    });
}

void HgmContext::NotifyRefreshRateEvent(pid_t pid, const EventInfo& eventInfo)
{
    if (VOTER_SCENE_BLUR == eventInfo.eventName) {
        RsFrameBlurPredict::GetInstance().TakeEffectBlurScene(eventInfo);
        return;
    }

    if (VOTER_SCENE_GPU == eventInfo.eventName) {
        RsFrameReport::GetInstance().ReportScbSceneInfo(eventInfo.description, eventInfo.eventStatus);
        return;
    }
    HgmTaskHandleThread::Instance().PostTask([pid, eventInfo]() {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr != nullptr) {
            frameRateMgr->HandleRefreshRateEvent(pid, eventInfo);
        }
    });
}

ErrCode HgmContext::NotifyLightFactorStatus(pid_t pid, int32_t lightFactorStatus)
{
    HgmTaskHandleThread::Instance().PostTask([pid, lightFactorStatus] () {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr != nullptr) {
            frameRateMgr->HandleLightFactorStatus(pid, lightFactorStatus);
        }
    });
    return ERR_OK;
}

ErrCode HgmContext::NotifyAppStrategyConfigChangeEvent(pid_t pid, const std::string& pkgName, uint32_t listSize,
    const std::vector<std::pair<std::string, std::string>>& newConfig)
{
    HgmTaskHandleThread::Instance().PostTask([pid, listSize, pkgName, newConfig] () {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr != nullptr) {
            frameRateMgr->HandleAppStrategyConfigEvent(pid, pkgName, newConfig);
        }
    });
    return ERR_OK;
}

uint32_t HgmContext::GetScreenCurrentRefreshRate(ScreenId id)
{
    uint32_t rate = HgmTaskHandleThread::Instance().ScheduleTask([id] () -> uint32_t {
        return HgmCore::Instance().GetScreenCurrentRefreshRate(id);
    }).get();
    if (rate == 0) {
        RS_LOGW("GetScreenCurrentRefreshRate failed to get current refreshrate of screen : %{public}" PRIu64, id);
    }
    return rate;
}

void HgmContext::SyncFrameRateRange(FrameRateLinkerId id, const FrameRateRange& range,
    int32_t animatorExpectedFrameRate, sptr<VSyncDistributor> appVSyncDistributor)
{
    auto& linkerMap = GetMutableFrameRateLinkerMap();
    auto linker = linkerMap.GetFrameRateLinker(id);
    if (linker == nullptr) {
        RS_LOGW("SyncFrameRateRange there is no frameRateLinker for id %{public}" PRIu64, id);
        return;
    }
    linker->SetExpectedRange(range);
    linker->SetAnimatorExpectedFrameRate(animatorExpectedFrameRate);
    if (range.type_ != OHOS::Rosen::NATIVE_VSYNC_FRAME_RATE_TYPE) {
        return;
    }
    if (appVSyncDistributor == nullptr) {
        return;
    }
    auto conn = appVSyncDistributor->GetVSyncConnection(id);
    if (conn == nullptr) {
        return;
    }
    std::weak_ptr<RSRenderFrameRateLinker> weakPtr = linker;
    conn->RegisterRequestNativeVSyncCallback([weakPtr]() {
        RS_TRACE_NAME("NativeVSync request frame, update timepoint");
        auto linker = weakPtr.lock();
        if (linker == nullptr) {
            return;
        }
        linker->UpdateNativeVSyncTimePoint();
    });
}

int32_t HgmContext::RegisterFrameRateLinkerExpectedFpsUpdateCallback(pid_t pid, int32_t dstPid,
    sptr<RSIFrameRateLinkerExpectedFpsUpdateCallback> callback)
{
    if (dstPid == 0) {
        return StatusCode::INVALID_ARGUMENTS;
    }
    auto& linkerMap = GetMutableFrameRateLinkerMap();
    linkerMap.RegisterFrameRateLinkerExpectedFpsUpdateCallback(pid, dstPid, callback);
    return StatusCode::SUCCESS;
}

int32_t HgmContext::RegisterHgmRefreshRateUpdateCallback(pid_t pid, sptr<RSIHgmConfigChangeCallback> callback)
{
    std::lock_guard<std::mutex> lock(hgmMutex_);

    HgmTaskHandleThread::Instance().PostSyncTask([pid, &callback] () {
        HgmConfigCallbackManager::GetInstance()->RegisterHgmRefreshRateUpdateCallback(pid, callback);
    });
    return StatusCode::SUCCESS;
}

int32_t HgmContext::RegisterHgmConfigChangeCallback(pid_t pid, sptr<RSIHgmConfigChangeCallback> callback)
{
    std::lock_guard<std::mutex> lock(hgmMutex_);
    if (!callback) {
        RS_LOGD("RegisterHgmConfigChangeCallback: callback is nullptr");
        return StatusCode::INVALID_ARGUMENTS;
    }

    HgmTaskHandleThread::Instance().PostSyncTask([pid, &callback] () {
        HgmConfigCallbackManager::GetInstance()->RegisterHgmConfigChangeCallback(pid, callback);
    });
    return StatusCode::SUCCESS;
}

int32_t HgmContext::RegisterHgmRefreshRateModeChangeCallback(pid_t pid, sptr<RSIHgmConfigChangeCallback> callback)
{
    std::lock_guard<std::mutex> lock(hgmMutex_);
    if (!callback) {
        RS_LOGD("RegisterHgmRefreshRateModeChangeCallback: callback is nullptr");
        return StatusCode::INVALID_ARGUMENTS;
    }

    HgmTaskHandleThread::Instance().PostSyncTask([pid, &callback] () {
        HgmConfigCallbackManager::GetInstance()->RegisterHgmRefreshRateModeChangeCallback(pid, callback);
    });
    return StatusCode::SUCCESS;
}

int32_t HgmContext::GetCurrentRefreshRateMode()
{
    return HgmTaskHandleThread::Instance().ScheduleTask([] () -> int32_t {
        return HgmCore::Instance().GetCurrentRefreshRateMode();
    }).get();
}

std::vector<int32_t> HgmContext::GetScreenSupportedRefreshRates(ScreenId id)
{
    return HgmTaskHandleThread::Instance().ScheduleTask([id] () -> std::vector<int32_t> {
        return HgmCore::Instance().GetScreenComponentRefreshRates(id);
    }).get();
}

ErrCode HgmContext::GetShowRefreshRateEnabled(bool& enable)
{
    enable = RSRealtimeRefreshRateManager::Instance().GetShowRefreshRateEnabled();
    return ERR_OK;
}

void HgmContext::SetWindowExpectedRefreshRate(pid_t pid, const std::unordered_map<uint64_t, EventInfo>& eventInfos)
{
    HgmTaskHandleThread::Instance().PostTask([pid, eventInfos]() {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr != nullptr) {
            auto& softVsyncMgr = frameRateMgr->SoftVSyncMgrRef();
            softVsyncMgr.SetWindowExpectedRefreshRate(pid, eventInfos);
        }
    });
}

void HgmContext::SetWindowExpectedRefreshRate(pid_t pid, const std::unordered_map<std::string, EventInfo>& eventInfos)
{
    HgmTaskHandleThread::Instance().PostTask([pid, eventInfos]() {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr != nullptr) {
            auto& softVsyncMgr = frameRateMgr->SoftVSyncMgrRef();
            softVsyncMgr.SetWindowExpectedRefreshRate(pid, eventInfos);
        }
    });
}

void HgmContext::SetScreenRefreshRate(ScreenId id, int32_t sceneId, int32_t rate)
{
    RS_TRACE_NAME_FMT("RSClientToServiceConnection::SetScreenRefreshRate");
    HgmTaskHandleThread::Instance().PostTask([id, sceneId, rate] () {
        int32_t setResult = HgmCore::Instance().SetScreenRefreshRate(id, sceneId, rate);
        if (setResult != 0) {
            RS_LOGW("SetScreenRefreshRate request of screen %{public}" PRIu64 " of rate %{public}d is refused",
                id, rate);
            return;
        }
    });
}

void HgmContext::SetRefreshRateMode(int32_t refreshRateMode)
{
    ROSEN_TRACE_BEGIN(HITRACE_TAG_GRAPHIC_AGP, "RSClientToServiceConnection::SetRefreshRateMode");
    HgmTaskHandleThread::Instance().PostTask([refreshRateMode] () {
        int32_t setResult = HgmCore::Instance().SetRefreshRateMode(refreshRateMode);
        RSSystemProperties::SetHgmRefreshRateModesEnabled(std::to_string(refreshRateMode));
        if (setResult != 0) {
            RS_LOGW("SetRefreshRateMode mode %{public}d is not supported", refreshRateMode);
        }
    });
    ROSEN_TRACE_END(HITRACE_TAG_GRAPHIC_AGP);
}

void HgmContext::NotifyPackageEvent(pid_t pid, uint32_t listSize, const std::vector<std::string>& packageList)
{
    HgmTaskHandleThread::Instance().PostTask([pid, listSize, packageList]() {
        auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
        if (frameRateMgr != nullptr) {
            frameRateMgr->HandlePackageEvent(pid, packageList);
        }
    });
}

void HgmContext::NotifyXComponentExpectedFrameRate(pid_t remotePid, const std::string& id, int32_t expectedFrameRate)
{
    HgmTaskHandleThread::Instance().PostTask([remotePid, id, expectedFrameRate]() {
        HgmConfigCallbackManager::GetInstance()->SyncXComponentExpectedFrameRateCallback(
            remotePid, id, expectedFrameRate);
    });
}

void HgmContext::UnregisterFrameRateLinker(FrameRateLinkerId id)
{
    auto& linkerMap = GetMutableFrameRateLinkerMap();
    auto linker = linkerMap.GetFrameRateLinker(id);
    if (linker == nullptr) {
        RS_LOGE("UnregisterFrameRateLinker there is no frameRateLinker for id %{public}" PRIu64, id);
        return;
    }
    linkerMap.UnregisterFrameRateLinker(id);
}

uint32_t HgmContext::GetRealtimeRefreshRate(ScreenId screenId)
{
    return RSRealtimeRefreshRateManager::Instance().GetRealtimeRefreshRate(screenId);
}

void HgmContext::SetShowRefreshRateEnabled(bool enabled, int32_t type)
{
    RSRealtimeRefreshRateManager::Instance().SetShowRefreshRateEnabled(enabled, type);
}

bool HgmContext::NotifySoftVsyncRateDiscountEvent(
    uint32_t pid, const std::string& name, uint32_t rateDiscount, sptr<VSyncDistributor> appVSyncDistributor)
{
    if (!appVSyncDistributor) {
        return false;
    }

    std::vector<uint64_t> linkerIds = appVSyncDistributor->GetVsyncNameLinkerIds(pid, name);
    if (linkerIds.empty()) {
        RS_LOGW("NotifySoftVsyncRateDiscountEvent: pid=%{public}d linkerIds is nullptr.", pid);
        return false;
    }

    auto frameRateMgr = HgmCore::Instance().GetFrameRateMgr();
    if (frameRateMgr == nullptr) {
        RS_LOGW("NotifySoftVsyncRateDiscountEvent: pid=%{public}d frameRateMgr is nullptr.", pid);
        return false;
    }

    if (!frameRateMgr->SetVsyncRateDiscountLTPO(linkerIds, rateDiscount)) {
        RS_LOGW("NotifySoftVsyncRateDiscountEvent: pid=%{public}d Set LTPO fail.", pid);
        return false;
    }

    VsyncError ret = appVSyncDistributor->SetVsyncRateDiscountLTPS(pid, name, rateDiscount);
    if (ret != VSYNC_ERROR_OK) {
        RS_LOGW("NotifySoftVsyncRateDiscountEvent: pid=%{public}d Set LTPS fail.", pid);
        return false;
    }

    return true;
}
} // namespace Rosen
} // namespace OHOS