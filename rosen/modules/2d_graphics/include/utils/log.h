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

#ifndef DRAWING_LOG_H
#define DRAWING_LOG_H

#include <chrono>
#include <cstdint>
#include <functional>
#include <string>
#ifdef OHOS_PLATFORM
#include <hilog/log.h>
#endif

namespace OHOS {
namespace Rosen {

#ifndef LOGD
#ifdef OHOS_PLATFORM

#undef LOG_DOMAIN
#define LOG_DOMAIN 0xD001402

#undef LOG_TAG
#define LOG_TAG "2DGraphics"

#define LOGD(fmt, ...)               \
    HILOG_DEBUG(LOG_CORE, "%{public}s: " fmt, __func__, ##__VA_ARGS__)
#define LOGI(fmt, ...)              \
    HILOG_INFO(LOG_CORE, "%{public}s: " fmt, __func__, ##__VA_ARGS__)
#define LOGW(fmt, ...)              \
    HILOG_WARN(LOG_CORE, "%{public}s: " fmt, __func__, ##__VA_ARGS__)
#define LOGE(fmt, ...)               \
    HILOG_ERROR(LOG_CORE, "%{public}s: " fmt, __func__, ##__VA_ARGS__)
#else
#define LOGD(fmt, ...)
#define LOGI(fmt, ...)
#define LOGW(fmt, ...)
#define LOGE(fmt, ...)
#endif
#endif

class ScopeTrace {
public:
    ScopeTrace(const char* message) : msg(message)
    {
       using namespace std::chrono;
       tickcount = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    }
    ~ScopeTrace()
    {
        using namespace std::chrono;
        LOGD("### %{public}s: duration: %{public}lluns", msg.c_str(), duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count() - tickcount);
    }
    uint64_t tickcount {0};
    std::string msg;
};

} // namespace Rosen
} // namespace OHOS
#endif
