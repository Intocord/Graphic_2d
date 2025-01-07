/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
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
#ifndef RENDER_SERVICE_BASE_CORE_COMMON_RS_PERFMONIYOR_LREPORTER_H
#define RENDER_SERVICE_BASE_CORE_COMMON_RS_PERFMONIYOR_LREPORTER_H

#include "common/rs_common_def.h"
#include "common/rs_macros.h"
#ifdef ROSEN_OHOS
#include "src/gpu/GrPerfMonitorReporter.h"
#endif
#include <ctime>
#include <mutex>
#include <map>

namespace OHOS {
namespace Rosen {

enum BLUR_CLEAR_CACHE_REASON {
    ROTATION_CHANGED = 0,
    BLUR_REGION_CHANGED,
    BLUR_CONTENT_CHANGED,
    DIRTY_OVER_SIZE,
    SKIP_FRAME_NO_VSYNC,
    NODE_IS_OCCLUDED,
    FORCE_CLEAR_CACHE,
};

class RSPerfMonitorReporter {
public:
    RSB_EXPORT static RSPerfMonitorReporter& GetInstance();
    RSB_EXPORT void SetFocusAppInfo(const char* bundleName);
    void ReportBlurStatEvent();
    void ReportCacheReasonEvent();
    void ReportBlurPerfEvent(NodeId nodeId, const std::string& nodeName,
        int16_t filterType, float blurRadius, int32_t width, int32_t height,
        int64_t blurDuration, bool isBlurType);
    void UpdateBlurNode(const std::string& nodeName, int64_t duration, bool isBlurType);
    void AddBlurCacheReason(const std::string& nodeName, BLUR_CLEAR_CACHE_REASON reason,
        bool isBlurType);
    static bool IsOpenPerf();
private:
    std::map<std::string, std::vector<uint16_t>> statsBlur_;
    std::map<std::string, std::vector<uint16_t>> statsReason_;
    std::mutex mtx_;
};

} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_CORE_COMMON_RS_PERFMONIYOR_LREPORTER_H
