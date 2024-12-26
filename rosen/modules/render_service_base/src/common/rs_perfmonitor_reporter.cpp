/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "src/gpu/GrPerfMonitorReporter.h"

namespace OHOS {
namespace Rosen {
const int32_t COUNTER_SIZE = 4;
const int32_t REASON_SIZE = 7;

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
        HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_STATS_BLUR",
            HiviewDFX::HiSysEvent::EventType::STATISTIC, "BUNDLE_NAME", bundleName,
            "NODE_NAME", node.first, "BLUR_TIME", node.second);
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
        HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_STATS_CAHCHE",
            HiviewDFX::HiSysEvent::EventType::STATISTIC, "BUNDLE_NAME", bundleName,
            "NODE_NAME", node.first, "CACHE_REASON", node.second);
    }
    uploadReason.clear();
}

void RSPerfMonitorReporter::ReportBlurPerfEvent(NodeId nodeId, const std::string& nodeName, int64_t blurDuration)
{
    if (!IsOpenPerf() || blurDuration < COUNTER_MS_8_OVER) {
        return;
    }
    int32_t pid = ExtractPid(nodeId);
    std::string bundleName = GrPerfMonitorReporter::GetInstance().getCurrentBundleName();
    HiSysEventWrite(HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_NODE_BLUR",
        HiviewDFX::HiSysEvent::EventType::FAULT, "PID", pid, "NODE_NAME", nodeName,
        "BUNDLE_NAME", bundleName, "BLUR_TIME", blurDuration);
}

void RSPerfMonitorReporter::UpdateBlurNode(const std::string& nodeName, int64_t duration)
{
    COUNTER_TYPE cType = static_cast<COUNTER_TYPE>(GrPerfMonitorReporter::getSplitRange(duration));
    if (!IsOpenPerf() || nodeName.empty() || cType <= COUNTER_1_UNDAER) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx_);
    if (statsBlur_.find(nodeName) == statsBlur_.end()) {
        statsBlur_[nodeName] = std::vector<uint16_t>(COUNTER_SIZE, 0);
    }
    statsBlur_[nodeName][cType]++;
}

void RSPerfMonitorReporter::AddFilterCacheReason(const std::string& nodeName, BLUR_CLEAR_CACHE_REASON reason)
{
    if (!IsOpenPerf()) {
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
