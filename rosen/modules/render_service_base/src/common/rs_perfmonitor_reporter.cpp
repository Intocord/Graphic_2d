/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "common/rs_perfmonitor_reporter.h"
#include "common/rs_background_thread.h"
#ifdef ROSEN_OHOS
#include "hisysevent.h"
#endif
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
const int32_t COUNTER_SIZE = 4;
const int32_t REASON_SIZE = 7;
const char* CPU_ONDRAW = "CPU_ONDRAW";

RSPerfMonitorReporter& RSPerfMonitorReporter::GetInstance()
{
    static RSPerfMonitorReporter instance;
    return instance;
}

void RSPerfMonitorReporter::SetFocusAppInfo(const char* bundleName)
{
#ifdef ROSEN_OHOS
    if (!IsOpenPerf()) {
        return;
    }
    auto task = [this, bundleName]() {
        this->ReportBlurStatEvent();
        this->ReportCacheReasonEvent();

        GrPerfMonitorReporter::GetInstance().reportTextureStatsEvent();
        GrPerfMonitorReporter::GetInstance().setCurrentBundleName(bundleName);
    };
    RSBackgroundThread::Instance().PostTask(task);
#endif
}

void RSPerfMonitorReporter::ReportBlurStatEvent()
{
#ifdef ROSEN_OHOS
    std::string bundleName = GrPerfMonitorReporter::GetInstance().getCurrentBundleName();
    std::map<std::string, std::vector<uint16_t>> uploadBlur;
    {
        std::lock_guard<std::mutex> guard(mtx_);
        uploadBlur = statsBlur_;
        statsBlur_.clear();
    }
    for (const auto& node : uploadBlur) {
        RS_TRACE_NAME_FMT("SubHealthEvent RS_STATS_BLUR [%s], [%s]", bundleName.c_str(),
            node.first.c_str());
        HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_STATS_BLUR",
            HiviewDFX::HiSysEvent::EventType::STATISTIC, "BUNDLE_NAME", bundleName,
            "NODE_NAME", node.first, "BLUR_TIME", node.second, "BLUR_STATUS", CPU_ONDRAW);
    }
    uploadBlur.clear();
#endif
}

void RSPerfMonitorReporter::ReportCacheReasonEvent()
{
#ifdef ROSEN_OHOS
    std::string bundleName = GrPerfMonitorReporter::GetInstance().getCurrentBundleName();
    std::map<std::string, std::vector<uint16_t>> uploadReason;
    {
        std::lock_guard<std::mutex> guard(mtx_);
        uploadReason = statsReason_;
        statsReason_.clear();
    }
    for (const auto& node : uploadReason) {
        RS_TRACE_NAME_FMT("SubHealthEvent RS_STATS_CAHCHE [%s], [%s]", bundleName.c_str(),
            node.first.c_str());
        HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_STATS_CAHCHE",
            HiviewDFX::HiSysEvent::EventType::STATISTIC, "BUNDLE_NAME", bundleName,
            "NODE_NAME", node.first, "CACHE_REASON", node.second);
    }
    uploadReason.clear();
#endif
}

void RSPerfMonitorReporter::ReportBlurPerfEvent(NodeId nodeId, const std::string& nodeName,
    int16_t filterType, float blurRadius, int32_t width, int32_t height, int64_t blurDuration,
    bool isBlurType)
{
#ifdef ROSEN_OHOS
    if (!IsOpenPerf() || !isBlurType || nodeName.empty() || blurDuration < COUNTER_MS_THIRD_TYPE) {
        return;
    }
    auto task = [nodeId, nodeName, filterType, blurRadius, width, height, blurDuration]() {
        int32_t pid = ExtractPid(nodeId);
        std::string bundleName = GrPerfMonitorReporter::GetInstance().getCurrentBundleName();
        RS_TRACE_NAME_FMT("SubHealthEvent RS_NODE_BLUR [%s], [%s], [%lld]", bundleName.c_str(),
            nodeName.c_str(), blurDuration);
        HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_NODE_BLUR",
            HiviewDFX::HiSysEvent::EventType::FAULT, "PID", pid, "NODE_NAME", nodeName,
            "BUNDLE_NAME", bundleName, "FILTER_TYPE", filterType, "BLUR_RADIUS", blurRadius,
            "BLUR_WIDTH", width, "BLUR_HEIGHT", height, "BLUR_TIME", blurDuration,
            "BLUR_STATUS", CPU_ONDRAW);
    };
    RSBackgroundThread::Instance().PostTask(task);
#endif
}

void RSPerfMonitorReporter::UpdateBlurNode(const std::string& nodeName, int64_t duration,
    bool isBlurType)
{
#ifdef ROSEN_OHOS
    COUNTER_TYPE cType = static_cast<COUNTER_TYPE>(GrPerfMonitorReporter::getSplitRange(duration));
    if (!IsOpenPerf() || !isBlurType || nodeName.empty() || cType <= COUNTER_INVALID_TYPE) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx_);
    if (statsBlur_.find(nodeName) == statsBlur_.end()) {
        statsBlur_[nodeName] = std::vector<uint16_t>(COUNTER_SIZE, 0);
    }
    statsBlur_[nodeName][cType]++;
#endif
}

void RSPerfMonitorReporter::AddBlurCacheReason(const std::string& nodeName, BLUR_CLEAR_CACHE_REASON reason,
    bool isBlurType)
{
#ifdef ROSEN_OHOS
    if (!IsOpenPerf() || !isBlurType || nodeName.empty()) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx_);
    if (statsReason_.find(nodeName) == statsReason_.end()) {
        statsReason_[nodeName] = std::vector<uint16_t>(REASON_SIZE, 0);
    }
    statsReason_[nodeName][reason]++;
#endif
}

bool RSPerfMonitorReporter::IsOpenPerf()
{
#ifdef ROSEN_OHOS
    static bool isOpenPerf = GrPerfMonitorReporter::GetInstance().isOpenPerf();
    return isOpenPerf;
#else
    return false;
#endif
}
} // namespace Rosen
} // namespace OHOS
