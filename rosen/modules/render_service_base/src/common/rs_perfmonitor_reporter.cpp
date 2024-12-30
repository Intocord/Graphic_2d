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

#include "rs_trace.h"
#include "src/gpu/GrPerfMonitorReporter.h"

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
    if (!IsOpenPerf()) {
        return;
    }
    ReportBlurStatEvent();
    ReportCacheReasonEvent();
    GrPerfMonitorReporter::GetInstance().reportTextureStatsEvent();
    GrPerfMonitorReporter::GetInstance().setCurrentBundleName(bundleName);
}

void RSPerfMonitorReporter::ReportBlurStatEvent()
{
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
}

void RSPerfMonitorReporter::ReportCacheReasonEvent()
{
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
}

void RSPerfMonitorReporter::ReportBlurPerfEvent(NodeId nodeId, const std::string& nodeName,
    int16_t filterType, float blurRadius, int32_t width, int32_t height, int64_t blurDuration,
    bool isBlurType)
{
    if (!IsOpenPerf() || !isBlurType || nodeName.empty()) {
        return;
    }
    int32_t pid = ExtractPid(nodeId);
    std::string bundleName = GrPerfMonitorReporter::GetInstance().getCurrentBundleName();
    RS_TRACE_NAME_FMT("SubHealthEvent RS_NODE_BLUR [%s], [%s], [%lld]", bundleName.c_str(),
        nodeName.c_str(), blurDuration);
    HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_NODE_BLUR",
        HiviewDFX::HiSysEvent::EventType::FAULT, "PID", pid, "NODE_NAME", nodeName,
        "BUNDLE_NAME", bundleName, "FILTER_TYPE", filterType, "BLUR_RADIUS", blurRadius,
        "BLUR_WIDTH", width, "BLUR_HEIGHT", height, "BLUR_TIME", blurDuration,
        "BLUR_STATUS", CPU_ONDRAW);
}

void RSPerfMonitorReporter::UpdateBlurNode(const std::string& nodeName, int64_t duration,
    bool isBlurType)
{
    COUNTER_TYPE cType = static_cast<COUNTER_TYPE>(GrPerfMonitorReporter::getSplitRange(duration));
    if (!IsOpenPerf() || !isBlurType || nodeName.empty() || cType <= COUNTER_1_UNDAER) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx_);
    if (statsBlur_.find(nodeName) == statsBlur_.end()) {
        statsBlur_[nodeName] = std::vector<uint16_t>(COUNTER_SIZE, 0);
    }
    statsBlur_[nodeName][cType]++;
}

void RSPerfMonitorReporter::AddBlurCacheReason(const std::string& nodeName, BLUR_CLEAR_CACHE_REASON reason,
    bool isBlurType)
{
    if (!IsOpenPerf() || !isBlurType || nodeName.empty()) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx_);
    if (statsReason_.find(nodeName) == statsReason_.end()) {
        statsReason_[nodeName] = std::vector<uint16_t>(REASON_SIZE, 0);
    }
    statsReason_[nodeName][reason]++;
}

bool RSPerfMonitorReporter::IsOpenPerf()
{
    static bool isOpenPerf = GrPerfMonitorReporter::GetInstance().isOpenPerf();
    return isOpenPerf;
}
} // namespace Rosen
} // namespace OHOS
