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

#include "feature/hyper_graphic_manager/hgm_hardware_utils.h"

#include "common/rs_optional_trace.h"
#include "parameters.h"

#include "hgm_core.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/hardware_thread/rs_realtime_refresh_rate_manager.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr int64_t NS_MS_UNIT_CONVERSION = 1000000;
constexpr uint32_t DELAY_TIME_OFFSET = 100;
constexpr int32_t MAX_SETRATE_RETRY_COUNT = 20;
constexpr ScreenId MAX_HAL_DISPLAY_ID = 20;
}

void HgmHardwareUtils::ExecuteSwitchRefreshRate(const std::shared_ptr<HdiOutput> output)
{
    uint32_t refreshRate = refreshRateParam_.rate;
    static bool refreshRateSwitch = system::GetBoolParameter("persist.hgm.refreshrate.enabled", true);
    if (!refreshRateSwitch) {
        RS_LOGD("refreshRateSwitch is off, currRefreshRate is %{public}d", refreshRate);
        return;
    }

    if (hgmCore_.GetFrameRateMgr() == nullptr) {
        RS_LOGD("FrameRateMgr is null");
        return;
    }
    ScreenId id = output->GetScreenId();
    auto screenRefreshRateImme = hgmCore_.GetScreenRefreshRateImme();
    if (screenRefreshRateImme > 0) {
        RS_LOGD("ExecuteSwitchRefreshRate:rate change: %{public}u -> %{public}u", refreshRate, screenRefreshRateImme);
        refreshRate = screenRefreshRateImme;
    }
    ScreenId curScreenId = hgmCore_.GetFrameRateMgr()->GetCurScreenId();
    ScreenId lastCurScreenId = hgmCore_.GetFrameRateMgr()->GetLastCurScreenId();
    bool shouldSetRefreshRate = (refreshRate != hgmCore_.GetScreenCurrentRefreshRate(id) ||
                                 lastCurScreenId != curScreenId);
    bool needRetrySetRate = false;
    auto retryIter = setRateRetryMap_.find(id);
    if (retryIter != setRateRetryMap_.end()) {
        needRetrySetRate = retryIter->second.first;
    }
    if (shouldSetRefreshRate || needRetrySetRate) {
        RS_LOGD("CommitAndReleaseLayers screenId %{public}d refreshRate %{public}d \
            needRetrySetRate %{public}d", static_cast<int>(id), refreshRate, needRetrySetRate);
        int32_t sceneId = (lastCurScreenId != curScreenId || needRetrySetRate) ? SWITCH_SCREEN_SCENE : 0;
        hgmCore_.GetFrameRateMgr()->SetLastCurScreenId(curScreenId);
        int32_t status = hgmCore_.SetScreenRefreshRate(id, sceneId, refreshRate, shouldSetRefreshRate);
        if (retryIter != setRateRetryMap_.end()) {
            retryIter->second.first = false;
            retryIter->second.second = shouldSetRefreshRate ? 0 : retryIter->second.second;
        }
        if (status < EXEC_SUCCESS) {
            RS_LOGD("HgmContext: failed to set refreshRate %{public}d, screenId %{public}" PRIu64 "",
                refreshRate, id);
        }
    }
}

void HgmHardwareUtils::UpdateRetrySetRateStatus(ScreenId id, int32_t modeId, uint32_t setRateRet)
{
    if (auto retryIter = setRateRetryMap_.find(id); retryIter != setRateRetryMap_.end()) {
        auto& [needRetrySetRate, setRateRetryCount] = retryIter->second;
        needRetrySetRate = (setRateRet == static_cast<uint32_t>(StatusCode::SET_RATE_ERROR));
        if (!needRetrySetRate) {
            setRateRetryCount = 0;
        } else if (setRateRetryCount < MAX_SETRATE_RETRY_COUNT) {
            setRateRetryCount++;
        } else {
            RS_LOGW("skip retrying for ScreenId:%{public}" PRIu64 ", set refresh rate failed more than %{public}d",
                id, MAX_SETRATE_RETRY_COUNT);
            needRetrySetRate = false;
        }
        RS_LOGD_IF(needRetrySetRate,
            "RSHardwareThread: need retry set modeId %{public}" PRId32 ", ScreenId:%{public}" PRIu64, modeId, id);
    }
}

void HgmHardwareUtils::PerformSetActiveMode(std::shared_ptr<HdiOutput> output)
{
    uint64_t timestamp = refreshRateParam_.frameTimestamp;
    uint64_t constraintRelativeTime = refreshRateParam_.constraintRelativeTime;
    RSScreenManager* scmFromHgm = hgmCore_.GetScreenManager();
    if (scmFromHgm == nullptr) {
        RS_LOGE("%{public}s, scmFromHgm == nullptr", __func__);
        return;
    }
    vblankIdleCorrector_.ProcessScreenConstraint(timestamp, constraintRelativeTime);
    HgmRefreshRates newRate = RSSystemProperties::GetHgmRefreshRatesEnabled();
    if (hgmRefreshRates_ != newRate) {
        hgmRefreshRates_ = newRate;
        // To review
        hgmCore_.SetScreenRefreshRate(scmFromHgm->GetDefaultScreenId(), 0, static_cast<int32_t>(hgmRefreshRates_));
    }

    std::unique_ptr<std::unordered_map<ScreenId, int32_t>> modeMap(hgmCore_.GetModesToApply());
    if (modeMap == nullptr) {
        return;
    }

    RS_TRACE_NAME_FMT("HgmContext::PerformSetActiveMode setting active mode. rate: %d",
        hgmCore_.GetScreenCurrentRefreshRate(hgmCore_.GetActiveScreenId()));
    for (auto mapIter = modeMap->begin(); mapIter != modeMap->end(); ++mapIter) {
        ScreenId id = mapIter->first;
        int32_t modeId = mapIter->second;

        auto supportedModes = scmFromHgm->GetScreenSupportedModes(id);
        for (auto mode : supportedModes) {
            RS_OPTIONAL_TRACE_NAME_FMT(
                "HgmContext check modes w:%" PRId32", h:%" PRId32", rate:%" PRId32", id:%" PRId32"",
                mode.GetScreenWidth(), mode.GetScreenHeight(), mode.GetScreenRefreshRate(), mode.GetScreenModeId());
        }

        uint32_t ret = scmFromHgm->SetScreenActiveMode(id, modeId);
        if (id <= MAX_HAL_DISPLAY_ID) {
            setRateRetryMap_.try_emplace(id, std::make_pair(false, 0));
            UpdateRetrySetRateStatus(id, modeId, ret);
        } else {
            RS_LOGD("UpdateRetrySetRateStatus fail, invalid ScreenId:%{public}" PRIu64, id);
        }

        auto pendingPeriod = hgmCore_.GetIdealPeriod(hgmCore_.GetScreenCurrentRefreshRate(id));
        int64_t pendingTimestamp = static_cast<int64_t>(timestamp);
        if (auto hdiBackend = HdiBackend::GetInstance(); hdiBackend != nullptr) {
            hdiBackend->SetPendingMode(output, pendingPeriod, pendingTimestamp);
            hdiBackend->StartSample(output);
        }
    }
}

void HgmHardwareUtils::UpdateRefreshRateParam(uint32_t pendingScreenRefreshRate,
    uint64_t frameTimestamp, uint64_t pendingConstraintRelativeTime)
{
    refreshRateParam_ = {
        .rate = pendingScreenRefreshRate,
        .frameTimestamp = frameTimestamp,
        .constraintRelativeTime = pendingConstraintRelativeTime,
    };
}

const RefreshRateParam& HgmHardwareUtils::UpdateRefreshRateParamToRenderComposer(uint32_t& currentRate,
    uint32_t pendingScreenRefreshRate, uint64_t frameTimestamp, uint64_t pendingConstraintRelativeTime)
{
    RS_TRACE_NAME_FMT("%s", __func__);
    UpdateRefreshRateParam(pendingScreenRefreshRate, frameTimestamp, pendingConstraintRelativeTime);
    currentRate = hgmCore_.GetScreenCurrentRefreshRate(hgmCore_.GetActiveScreenId());
    return refreshRateParam_;
}

void HgmHardwareUtils::SwitchRefreshRate(const std::shared_ptr<HdiOutput> hdiOutput)
{
    RS_TRACE_NAME_FMT("%s rate:%u", __func__, refreshRateParam_.rate);
    ScreenId id = hdiOutput->GetScreenId();
    auto screen = hgmCore_.GetScreen(id);
    if (!screen || !screen->GetSelfOwnedScreenFlag() || refreshRateParam_.rate <= 0) {
        return;
    }

    std::lock_guard<std::mutex> lock(switchRateMutex_);
    ExecuteSwitchRefreshRate(hdiOutput);
    PerformSetActiveMode(hdiOutput);
    AddRefreshRateCount(hdiOutput);
}

void HgmHardwareUtils::AddRefreshRateCount(const std::shared_ptr<HdiOutput> hdiOutput)
{
    RSScreenManager* scmFromHgm = hgmCore_.GetScreenManager();
    if (scmFromHgm == nullptr) {
        RS_LOGE("%{public}s, scmFromHgm == nullptr", __func__);
        return;
    }
    ScreenId id = scmFromHgm->GetDefaultScreenId();
    uint32_t currentRefreshRate = hgmCore_.GetScreenCurrentRefreshRate(id);
    auto [iter, success] = refreshRateCounts_.try_emplace(currentRefreshRate, 1);
    if (!success) {
        iter->second++;
    }
    RSRealtimeRefreshRateManager::Instance().CountRealtimeFrame(hdiOutput->GetScreenId());
    auto frameRateMgr = hgmCore_.GetFrameRateMgr();
    if (frameRateMgr == nullptr) {
        return;
    }
    frameRateMgr->HandleRsFrame();
}
} // namespace Rosen
} // namespace OHOS