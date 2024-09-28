/*
 * Copyright (c) 2024-2024 Huawei Device Co., Ltd.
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

#include "rs_vsync_rate_reduce_manager.h"
#include <parameters.h>
#include <ratio>
#include <thread>
#include <unordered_set>
#include "common/rs_obj_abs_geometry.h"
#include "common/rs_optional_trace.h"
#include "pipeline/rs_main_thread.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {

namespace {
constexpr int VSYNC_RATE_TABLE[][4] = {
    {1, 1, 2,  2},
    {1, 2, 2,  3},
    {2, 3, 4,  6},
    {2, 4, 6,  12},
    {3, 6, 10, 20},
};
constexpr float V_VAL_MIN = 0.0;
constexpr float V_VAL_MAX = 1.0;
constexpr float WORKLOAD_TIMES[] = {1.0, 1.5, 2, 2.5};
constexpr float V_VAL_INTERVALS[] = {V_VAL_MAX, 0.75, 0.5, 0.25, V_VAL_MIN};
constexpr int BALANCE_FRAME_COUNT = 3;
constexpr int WORKLOAD_LEVEL_COUNT = sizeof(VSYNC_RATE_TABLE) / sizeof(VSYNC_RATE_TABLE[0]);
constexpr float V_VAL_LEVEL_1 = 1.0f;
constexpr float V_VAL_LEVEL_2 = 0.8f;
constexpr float V_VAL_LEVEL_3 = 0.6f;
constexpr float V_VAL_LEVEL_4 = 0.4f;
constexpr float V_VAL_LEVEL_5 = 0.2f;
constexpr float CONTINUOUS_RATIO_LEVEL_0 = 4.0f / 8.0f;
constexpr float CONTINUOUS_RATIO_LEVEL_1 = 3.0f / 8.0f;
constexpr float CONTINUOUS_RATIO_LEVEL_2 = 2.0f / 8.0f;
constexpr float CONTINUOUS_RATIO_LEVEL_3 = 1.0f / 8.0f;
constexpr float CONTINUOUS_RATIO_LEVEL_4 = 1.0f / 10.0f;
constexpr float CONTINUOUS_RATIO_LEVEL_5 = 1.0f / 12.0f;
constexpr int64_t PERIOD_CHECK_THRESHOLD = 1000 * 1000 * 1000; // 1000,000,000ns = 1.0s
constexpr int32_t DEFAULT_RATE = 1;
constexpr int32_t SIMI_VISIBLE_RATE = 2;
constexpr int32_t SYSTEM_ANIMATED_SCENES_RATE = 2;
constexpr int32_t INVISBLE_WINDOW_RATE = 10;
} // Anonymous namespace

RSVsyncRateReduceManager::RSVsyncRateReduceManager()
{
    focusNodeId_ = 0;
    oneFramePeriod_ = 0;
}

void RSVsyncRateReduceManager::EnqueueFrameDuration(float duration)
{
    std::lock_guard<std::mutex> lock(mutexFrameDuration_);
    while (frameDurations_.size() >= BALANCE_FRAME_COUNT) {
        frameDurations_.pop_front();
    }
    frameDurations_.push_back(duration);
}

void RSVsyncRateReduceManager::Init(const sptr<VSyncDistributor>& appVSyncDistributor)
{
    appVSyncDistributor_ = appVSyncDistributor;
    deviceType_ = RSMainThread::Instance()->GetDeviceType();
    vsyncControlEnabled_ = (deviceType_ == DeviceType::PC) && RSSystemParameters::GetVSyncControlEnabled();
    RSSystemParameters::GetVRateExcludedSurfaces(excludedSurfaceNames_);
}

void RSVsyncRateReduceManager::ResetFrameValues(uint32_t rsRefreshRate)
{
    if (!vsyncControlEnabled_ || rsRefreshRate < 1) {
        return;
    }
    focusNodeId_ = 0;
    oneFramePeriod_ = PERIOD_CHECK_THRESHOLD / rsRefreshRate;
    rsRefreshRate_ = rsRefreshRate;
    surfaceVRateMap_.clear();
    isSystemAnimatedScenes_ = !RSMainThread::Instance()->IsSystemAnimatedScenesListEmpty();
    vSyncRatesChanged_ = false;
    vSyncRateMap_.clear();
    curAllMainAndLeashWindowNodesIds_.clear();
    visMapForVSyncVisLev_.clear();
}

void RSVsyncRateReduceManager::CollectSurfaceVsyncInfo(const ScreenInfo& screenInfo, RSSurfaceRenderNode& surfaceNode)
{
    if (isSystemAnimatedScenes_ && (surfaceNode.GetDstRect().IsEmpty() || surfaceNode.IsLeashWindow())) {
        return;
    }
    if (!isSystemAnimatedScenes_ && !surfaceNode.IsSCBNode()) {
        return;
    }
    const auto& nodeId = surfaceNode.GetId();
    if (surfaceVRateMap_.count(nodeId) > 0) {
        return;
    }
    const auto& nodeName = surfaceNode.GetName();
    for (const auto& excludedSurfaceName: excludedSurfaceNames_) {
        if (nodeName.find(excludedSurfaceName) != std::string::npos) {
            return;
        }
    }
    auto& geoPtr = surfaceNode.GetRenderProperties().GetBoundsGeometry();
    if (geoPtr == nullptr) {
        RS_LOGE("CollectSurfaceVsyncInfo geoPtr is null %{public}s", nodeName.c_str());
        return;
    }
    auto& appAbsRect = geoPtr->GetAbsRect();
    int width = static_cast<int>(std::round(appAbsRect.width_ * screenInfo.GetRogWidthRatio()));
    int height = static_cast<int>(std::round(appAbsRect.height_ * screenInfo.GetRogHeightRatio()));
    SurfaceVRateInfo vRateInfo;
    vRateInfo.name_ = nodeName;
    vRateInfo.nodeId_ = nodeId;
    vRateInfo.visibleRegion_ = surfaceNode.GetVisibleRegion();
    vRateInfo.appWindowArea_ = width * height;
    surfaceVRateMap_.emplace(nodeId, std::move(vRateInfo));
}

void RSVsyncRateReduceManager::SetUniVsync()
{
    if (!vsyncControlEnabled_) {
        return;
    }
    RS_TRACE_FUNC();
    UpdateRatesLevel();
    CalcRates();
    NotifyVRates();
}

int RSVsyncRateReduceManager::UpdateRatesLevel()
{
    float totalDuration = 0;
    {
        std::lock_guard<std::mutex> lock(mutexFrameDuration_);
        if (frameDurations_.size() < BALANCE_FRAME_COUNT) {
            return curRatesLevel_;
        }
        for (int i = 0; i < BALANCE_FRAME_COUNT; i++) {
            totalDuration = totalDuration + frameDurations_[i];
        }
        frameDurations_.pop_front();
    }
    int plusLevel = -1;
    float expectPeriod = BALANCE_FRAME_COUNT;
    for (int i = sizeof(WORKLOAD_TIMES); i > 0; --i) {
        if (totalDuration > expectPeriod * WORKLOAD_TIMES[i - 1]) {
            plusLevel = i;
            break;
        }
    }
    int tempLevel = plusLevel + curRatesLevel_;
    tempLevel = tempLevel > 0 ? tempLevel : 0;
    curRatesLevel_ = (tempLevel >= WORKLOAD_LEVEL_COUNT) ? WORKLOAD_LEVEL_COUNT - 1 : tempLevel;
    return  curRatesLevel_;
}

void RSVsyncRateReduceManager::CalcRates()
{
    for (const auto& [nodeId, vRateInfo]: surfaceVRateMap_) {
        double vVal = 0;
        int visArea = vRateInfo.visibleRegion_.Area();
        if (nodeId == focusNodeId_ || visArea >= std::round(vRateInfo.appWindowArea_ * CONTINUOUS_RATIO_LEVEL_0)) {
            vVal = V_VAL_LEVEL_1;
        } else if (isSystemAnimatedScenes_) {
            vVal = V_VAL_LEVEL_3;
        } else if (visArea <= std::round(vRateInfo.appWindowArea_ * CONTINUOUS_RATIO_LEVEL_5)) {
            vVal = 0;
        } else {
            RectI maxVisRect = CalcMaxVisibleRect(vRateInfo.visibleRegion_, vRateInfo.appWindowArea_).ToRectI();
            vVal = CalcVValByAreas(vRateInfo.appWindowArea_, maxVisRect.width_ * maxVisRect.height_, visArea);
        }
        if (vVal >= 1 && (lastVSyncRateMap_.count(nodeId) < 1 || lastVSyncRateMap_[nodeId] <= 1)) {
            continue;
        }
        int rate = GetRateByBalanceLevel(vVal);
        vSyncRateMap_[nodeId] = rate;
        SetVSyncRatesChanged(lastVSyncRateMap_.count(nodeId) < 1 || lastVSyncRateMap_[nodeId] != rate);
        RS_OPTIONAL_TRACE_NAME_FMT("CalcRates name=%s id=%" PRIu64 ",vVal=%.2f,rate=%d,isSysAni=%d",
            vRateInfo.name_.c_str(), nodeId, vVal, rate, isSystemAnimatedScenes_);
    }
}

void RSVsyncRateReduceManager::NotifyVRates()
{
    if (vSyncRateMap_.empty() || !CheckNeedNotify()) {
        return;
    }
    bool isVisibleChanged = lastVSyncRateMap_.size() != vSyncRateMap_.size();
    if (!isVisibleChanged) {
        auto iterCur = vSyncRateMap_.begin();
        auto iterLast = lastVSyncRateMap_.begin();
        for (; iterCur != vSyncRateMap_.end(); iterCur++, iterLast++) {
            if (iterCur->first == iterLast->first && iterCur->second == iterLast->second) {
                continue;
            }
            isVisibleChanged = true;
            appVSyncDistributor_->SetQosVSyncRate(iterCur->first, iterCur->second, isSystemAnimatedScenes_);
            RS_OPTIONAL_TRACE_NAME_FMT("NotifyVRates nodeId=%" PRIu64 " rate=%d isSysAnimate=%d", iterCur->first,
                iterCur->second, isSystemAnimatedScenes_);
        }
        if (isVisibleChanged) {
            lastVSyncRateMap_ = vSyncRateMap_;
        }
    } else {
        lastVSyncRateMap_.clear();
        for (const auto& [nodeId, rate]: vSyncRateMap_) {
            appVSyncDistributor_->SetQosVSyncRate(nodeId, rate, isSystemAnimatedScenes_);
            RS_OPTIONAL_TRACE_NAME_FMT("NotifyVRates nodeId=%" PRIu64 " rate=%d isSysAnimate=%d", nodeId, rate,
                isSystemAnimatedScenes_);
            lastVSyncRateMap_.emplace(nodeId, rate);
        }
    }
}

bool RSVsyncRateReduceManager::CheckNeedNotify()
{
    bool surfaceIdsChanged = lastAllMainAndLeashWindowNodesIds_ != curAllMainAndLeashWindowNodesIds_;
    bool focusChanged = lastFocusNodeId_ != focusNodeId_;
    bool needRefresh = !isSystemAnimatedScenes_ && isReduceBySystemAnimatedScenes_;
    bool notifyCdt = vSyncRatesChanged_ || surfaceIdsChanged || focusChanged || needRefresh;
    RS_LOGD("CheckNeedNotify notifyCdt=%{public}d %{public}s%{public}s%{public}s%{public}s%{public}s", notifyCdt,
        isSystemAnimatedScenes_ ? "sysAnimated|" : "", needRefresh ? "needR|" : "", vSyncRatesChanged_ ? "ratesC|" : "",
        surfaceIdsChanged ? "surfaceIdsC|" : "", focusChanged ? "focusIdC" : "");
    RS_TRACE_NAME_FMT("CheckNeedNotify notifyCdt=%d %s%s%s%s%s", notifyCdt,
        isSystemAnimatedScenes_ ? "sysAnimated|" : "", needRefresh ? "needR|" : "", vSyncRatesChanged_ ? "ratesC|" : "",
        surfaceIdsChanged ? "surfaceIdsC|" : "", focusChanged ? "focusIdC" : "");
    if (!notifyCdt) {
        return false;
    }
    if (surfaceIdsChanged) {
        lastAllMainAndLeashWindowNodesIds_ = curAllMainAndLeashWindowNodesIds_;
    }
    if (focusChanged) {
        lastFocusNodeId_ = focusNodeId_;
    }
    if (needRefresh) {
        isReduceBySystemAnimatedScenes_ = false;
    }
    if (isSystemAnimatedScenes_) {
        isReduceBySystemAnimatedScenes_ = true;
    }
    return true;
}

int RSVsyncRateReduceManager::GetRateByBalanceLevel(double vVal)
{
    if (curRatesLevel_ > WORKLOAD_LEVEL_COUNT - 1) {
        RS_LOGE("GetRateByBalanceLevel curRatesLevel error");
        return 1;
    }
    if (vVal <= 0) {
        return std::numeric_limits<int>::max();
    }
    auto& rates = VSYNC_RATE_TABLE[curRatesLevel_];
    if (vVal >= V_VAL_INTERVALS[0]) {
        return 1;
    }
    for (int i = 0; i < sizeof (V_VAL_INTERVALS); ++i) {
        if (vVal > V_VAL_INTERVALS[i]) {
            return rates[i - 1];
        }
    }
    return std::numeric_limits<int>::max();
}

inline Occlusion::Rect RSVsyncRateReduceManager::GetMaxVerticalRect(const Occlusion::Region &region)
{
    Occlusion::Rect maxRect;
    auto& regionRects = region.GetRegionRects();
    for (auto regionRect : regionRects) {
        if (regionRect.Area() > maxRect.Area()) {
            maxRect = regionRect;
        }
    }
    return maxRect;
}

Occlusion::Rect RSVsyncRateReduceManager::CalcMaxVisibleRect(const Occlusion::Region &region,
    int appWindowArea)
{
    int maxRArea = 0;
    Occlusion::Rect maxRect;
    Occlusion::Region srcRegion = region;
    Occlusion::Rect srcBound = region.GetBound();
    Occlusion::Region occRegion = Occlusion::Region(srcBound).Sub(srcRegion);
    int minArea = std::round(appWindowArea * CONTINUOUS_RATIO_LEVEL_5);

    const std::vector<Occlusion::Rect>& rects = region.GetRegionRects();
    std::unordered_set<int> xPositionSet = {srcBound.left_, srcBound.right_};
    std::vector<int> xPositions;
    for (const auto &rect: rects) {
        if (rect.Area() > maxRArea) {
            maxRect = rect;
            maxRArea = maxRect.Area();
        }
        xPositionSet.emplace(rect.left_);
        xPositionSet.emplace(rect.right_);
    }
    if (maxRArea >= std::round(appWindowArea * CONTINUOUS_RATIO_LEVEL_1)) {
        return maxRect;
    }
    xPositions.assign(xPositionSet.begin(), xPositionSet.end());
    std::sort(xPositions.begin(), xPositions.end());
    for (int i = 0; i < xPositions.size() - 1; ++i) {
        for (int j = i + 1; j < xPositions.size(); ++j) {
            Occlusion::Rect subBound(xPositions[i], srcBound.top_, xPositions[j], srcBound.bottom_);
            int baseArea = std::max(maxRArea, minArea);
            if (subBound.Area() <= baseArea) {
                continue;
            }
            Occlusion::Region subRegion{subBound};
            Occlusion::Region verticalRegion = subRegion.And(srcRegion);
            if (verticalRegion.Area() <= baseArea) {
                continue;
            }
            Occlusion::Rect tmpRect = GetMaxVerticalRect(verticalRegion);
            if (tmpRect.Area() > maxRArea) {
                maxRect = tmpRect;
                maxRArea = tmpRect.Area();
            }
        }
    }
    return maxRect;
}

float RSVsyncRateReduceManager::CalcVValByAreas(int windowArea, int maxVisRectArea, int visTotalArea)
{
    int level0Area = std::round(windowArea * CONTINUOUS_RATIO_LEVEL_0);
    int level1Area = std::round(windowArea * CONTINUOUS_RATIO_LEVEL_1);
    if (visTotalArea >= level0Area || maxVisRectArea >= level1Area) {
        return V_VAL_LEVEL_1;
    }
    int level2Area = std::round(windowArea * CONTINUOUS_RATIO_LEVEL_2);
    if (visTotalArea >= level1Area || maxVisRectArea >= level2Area) {
        return V_VAL_LEVEL_2;
    }
    int level3Area = std::round(windowArea * CONTINUOUS_RATIO_LEVEL_3);
    if (visTotalArea >= level2Area || maxVisRectArea >= level3Area) {
        return V_VAL_LEVEL_3;
    }
    int level4Area = std::round(windowArea * CONTINUOUS_RATIO_LEVEL_4);
    if (visTotalArea >= level3Area || maxVisRectArea >= level4Area) {
        return V_VAL_LEVEL_4;
    }
    int level5Area = std::round(windowArea * CONTINUOUS_RATIO_LEVEL_5);
    if (visTotalArea >= level4Area || maxVisRectArea >= level5Area) {
        return V_VAL_LEVEL_5;
    }
    // visTotalArea < 1/10 || maxVisRectArea < 1/12
    return 0;
}

uint64_t RSVsyncRateReduceManager::Now()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
}

double RSVsyncRateReduceManager::ToSeconds(uint64_t nano)
{
    constexpr double nanoToSeconds = 1e-9;
    return nano * nanoToSeconds;
}

uint64_t RSVsyncRateReduceManager::ToNanoseconds(double seconds)
{
    constexpr double secondsToNano = 1e9;
    return seconds * secondsToNano;
}

void RSVsyncRateReduceManager::SetVSyncRateByVisibleLevel(std::map<NodeId, RSVisibleLevel>& visMapForVsyncRate,
    std::vector<RSBaseRenderNode::SharedPtr>& curAllSurfaces)
{
    if (!vsyncControlEnabled_ || appVSyncDistributor_ == nullptr) {
        return;
    }
    if (!RSMainThread::Instance()->IsSystemAnimatedScenesListEmpty()) {
        visMapForVsyncRate.clear();
        for (auto it = curAllSurfaces.rbegin(); it != curAllSurfaces.rend(); ++it) {
            auto curSurface = RSBaseRenderNode::ReinterpretCast<RSSurfaceRenderNode>(*it);
            if (curSurface == nullptr || curSurface->GetDstRect().IsEmpty() || curSurface->IsLeashWindow()) {
                continue;
            }
            visMapForVsyncRate[curSurface->GetId()] = RSVisibleLevel::RS_SYSTEM_ANIMATE_SCENE;
        }
        isReduceBySystemAnimatedScenes_ = true;
    }
    NotifyVSyncRates(visMapForVsyncRate);
}

void RSVsyncRateReduceManager::NotifyVSyncRates(const std::map<NodeId, RSVisibleLevel>& vSyncRates)
{
    RS_TRACE_NAME_FMT("NotifyVSyncRates vSyncRates.size=[%lu]", vSyncRates.size());
    if (vSyncRates.empty()) {
        return;
    }
    auto notifyVsyncFunc = [distributor = appVSyncDistributor_] (NodeId nodeId, RSVisibleLevel level) {
        bool isSysAnimate = false;
        int32_t rate = DEFAULT_RATE;
        if (level == RSVisibleLevel::RS_SEMI_DEFAULT_VISIBLE) {
            rate = SIMI_VISIBLE_RATE;
        } else if (level == RSVisibleLevel::RS_SYSTEM_ANIMATE_SCENE) {
            isSysAnimate = true;
            rate = SYSTEM_ANIMATED_SCENES_RATE;
        } else if (level == RSVisibleLevel::RS_INVISIBLE) {
            rate = INVISBLE_WINDOW_RATE;
        } else {
            rate = DEFAULT_RATE;
        }
        distributor->SetQosVSyncRate(nodeId, rate, isSysAnimate);
        RS_OPTIONAL_TRACE_NAME_FMT("NotifyVSyncRates nodeId=%" PRIu64 " rate=%d isSysAnimate=%d", nodeId, rate,
            isSysAnimate);
    };

    bool isVisibleChanged = lastVisMapForVSyncVisLev_.size() != vSyncRates.size();
    if (!isVisibleChanged) {
        auto iterCur = vSyncRates.begin();
        auto iterLast = lastVisMapForVSyncVisLev_.begin();
        for (; iterCur != vSyncRates.end(); iterCur++, iterLast++) {
            if (iterCur->first != iterLast->first || iterCur->second != iterLast->second) {
                isVisibleChanged = true;
                notifyVsyncFunc(iterCur->first, iterCur->second);
            }
        }
        if (isVisibleChanged) {
            lastVisMapForVSyncVisLev_ = vSyncRates;
        }
    } else {
        lastVisMapForVSyncVisLev_.clear();
        for (const auto& [nodeId, visLevel] : vSyncRates) {
            notifyVsyncFunc(nodeId, visLevel);
            lastVisMapForVSyncVisLev_.emplace(nodeId, visLevel);
        }
    }
}

} // namespace Rosen
} // namespace OHOS
