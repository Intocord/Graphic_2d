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

#ifndef TEXT_TRACE_H
#define TEXT_TRACE_H

#include <string>

#ifdef OHOS_TEXT_ENABLE
#include "hitrace_meter.h"
#include "parameters.h"

namespace OHOS {
enum TextTraceTaskId : int32_t {
    INVALID_TASK_ID = -1,
    LAYOUT_ASYNC_TASK_ID = 0,
    LOAD_FONT_ASYNC_TASK_ID = 1,
};

#define TEXT_TRACE_TAG HITRACE_TAG_GRAPHIC_AGP
#define TEXT_TRACE_PARAMETER "persist.sys.graphic.openDebugTrace"
#define TEXT_NAME "Text#"
#define TEXT_TRACE_NAME(name) (TEXT_NAME + name)

#define TEXT_TRACE(name) TextOptionalTrace optionalTrace(name)
#define TEXT_TRACE_FUNC() TEXT_TRACE(__FUNCTION__)

#define TEXT_TRACE_BEGIN(name) \
    do { \
        if (TextOptionalTrace::IsDebugTraceEnabled()) { \
            StartTrace(TEXT_TRACE_TAG, TEXT_TRACE_NAME(name)); \
        } \
    } while (0)

#define TEXT_TRACE_END() \
    do { \
        if (TextOptionalTrace::IsDebugTraceEnabled()) { \
            FinishTrace(TEXT_TRACE_TAG); \
        } \
    } while (0)

#define TEXT_ASYNC_TRACE_BEGIN(name, value) \
    do { \
        if (TextOptionalTrace::IsDebugTraceEnabled()) { \
            StartAsyncTrace(TEXT_TRACE_TAG, TEXT_TRACE_NAME(name), value); \
        } \
    } while (0)

#define TEXT_ASYNC_TRACE_END(name, value) \
    do { \
        if (TextOptionalTrace::IsDebugTraceEnabled()) { \
            FinishAsyncTrace(TEXT_TRACE_TAG, TEXT_TRACE_NAME(name), value); \
        } \
    } while (0)

#endif // OHOS_TEXT_ENABLE

enum TextTraceLevel : int32_t {
    TEXT_TRACE_LEVEL_DEFAULT,
    TEXT_TRACE_LEVEL_LOW,
    TEXT_TRACE_LEVEL_MIDDLE,
    TEXT_TRACE_LEVEL_HIGH,
    TEXT_TRACE_LEVEL_BUTT
};

#define TEXT_TRACE_LEVEL(level, traceStr) \
    TextOptionalTrace::TraceWithLevel(level, __FUNCTION__, traceStr)

class TextOptionalTrace {
public:
    explicit TextOptionalTrace(const std::string& traceStr)
    {
#ifdef OHOS_TEXT_ENABLE
        TEXT_TRACE_BEGIN(traceStr);
#endif // OHOS_TEXT_ENABLE
    }

    ~TextOptionalTrace()
    {
#ifdef OHOS_TEXT_ENABLE
        TEXT_TRACE_END();
#endif  // OHOS_TEXT_ENABLE
    }

    static void TraceWithLevel(TextTraceLevel level, const std::string& caller, const std::string& traceStr)
    {
#ifdef OHOS_TEXT_ENABLE
        static int32_t systemLevel =
            std::atoi(OHOS::system::GetParameter(TEXT_TRACE_PARAMETER, "0").c_str());
        if (systemLevel <= level) {
            HITRACE_METER_FMT(HITRACE_TAG_GRAPHIC_AGP, TEXT_NAME "%s$%s", caller.c_str(), traceStr.c_str());
        }
#endif  // OHOS_TEXT_ENABLE
    }

    static bool IsDebugTraceEnabled()
    {
        static bool openDebugTrace = OHOS::system::GetIntParameter(TEXT_TRACE_PARAMETER, 0) != 0;
        return openDebugTrace;
    }
};

} // namespace OHOS
#endif // TEXT_TRACE_H
