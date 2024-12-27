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

#ifndef HMFS_LOG_H
#define HMFS_LOG_H

#include "constant.h"
#include "hmfs_utils.h"
#ifdef PRINT_TO_HILOG
#include "hilog/log.h"
#endif

namespace OHOS {
namespace Hmfs {
#ifndef PRINT_TO_HILOG
#define HMFS_INFO(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            printf("Info: " fmt "\n", ##__VA_ARGS__); \
        } \
    } while (0)

#define HMFS_ERROR(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            printf("[%s:%d]Error: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)


#define HMFS_DEBUG(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            printf("[%s:%d]Debug: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)

#define HMFS_MINOR_DEBUG(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            printf("[%s:%d]Debug: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)

#define HMFS_TRIVIAL_DEBUG(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            printf("[%s:%d]Debug: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)

#else

#ifndef HMFS_FILE_NAME
#define HMFS_FILE_NAME   (strrchr((__FILE__), '/') ? strrchr((__FILE__), '/') + 1 : (__FILE__))
#endif

#define HMFS_DOMAIN (0xD002C00 + 0x12)
#ifndef HMFS_LABEL
#define HMFS_LABEL "HMFS_TOOLS"
#endif

#undef LOG_TAG
#define LOG_TAG HMFS_LABEL
#undef LOG_DOMAIN
#define LOG_DOMAIN HMFS_DOMAIN

#define HMFS_INFO(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            HILOG_INFO(LOG_CORE, "[%{public}s:%{public}d]" fmt, (HMFS_FILE_NAME), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)

#define HMFS_ERROR(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            HILOG_ERROR(LOG_CORE, "[%{public}s:%{public}d]" fmt, (HMFS_FILE_NAME), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)

#define HMFS_DEBUG(level, debugLevel, fmt, ...) \
    do { \
        if (debugLevel >= level) { \
            HILOG_DEBUG(LOG_CORE, "[%{public}s:%{public}d]" fmt, (HMFS_FILE_NAME), (__LINE__), ##__VA_ARGS__); \
        } \
    } while (0)

#define HMFS_MINOR_DEBUG(level, debugLevel, fmt, ...) \
    HMFS_DEBUG(level, debugLevel, fmt, ##__VA_ARGS__)
#define HMFS_TRIVIAL_DEBUG(level, debugLevel, fmt, ...) \
    HMFS_DEBUG(level, debugLevel, fmt, ##__VA_ARGS__)
#endif

/*
 * Print to console
 */
template <typename T>
void PrintToConsole(const char* memberName, const T& member)
{
    static_assert(std::is_integral<T>::value, "Type must be integral");
    T value = GetLeValue(member);
    printf("%-35s ", memberName);
    if constexpr (sizeof(T) == sizeof(uint64_t)) {
        printf("\t[0x%16" PRIx64 " : %" PRIu64 "]\n", value, value);
    } else if constexpr (sizeof(T) == sizeof(uint32_t) || sizeof(T) == sizeof(uint8_t)) {
        printf("\t[0x%16x : %u]\n", value, value);
    } else {
        printf("\t[0x%16x : %u]\n", value, value);
    }
}

#define PRINT_TO_COLSOLE(ptr, member) PrintToConsole(#member, (ptr)->member)

/*-------------------------------- check & assert --------------------------------*/
#define HMFS_ASSERT(level, debugLevel, exper) \
    do { \
        if (!(exper)) { \
            HMFS_ERROR(level, debugLevel, "[HMFS_ASSERT %s]", #exper); \
            exit(-1); \
        } \
    } while (0)

#define HMFS_CHECK(level, debugLevel, exper, retCode, fmt, ...) \
    if (!(exper)) { \
        HMFS_ERROR(level, debugLevel, fmt, ##__VA_ARGS__); \
        retCode; \
    }

#define HMFS_CHECK_ONLY_LOG(level, debugLevel, exper, fmt, ...) \
    if (!(exper)) { \
        HMFS_ERROR(level, debugLevel, fmt, ##__VA_ARGS__); \
    }

#ifdef PRINT_COMMON_LOG
#define COMMON_LEVEL (0)
#else
#define COMMON_LEVEL (-1)
#endif
} // namespace Hmfs
} // namespace OHOS
#endif // HMFS_LOG_H
