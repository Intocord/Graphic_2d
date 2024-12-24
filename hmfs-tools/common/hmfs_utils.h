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

#ifndef HMFS_UTILS_H
#define HMFS_UTILS_H

#include <inttypes.h>

/*-------------------------------- bit ending swap --------------------------------*/
template <typename T>
constexpr T SwapBits(T value, T mask, uint32_t offset)
{
    return ((value >> offset) & mask) | ((value & mask) << offset);
}

inline uint16_t ReverseBytes(uint16_t value)
{
    constexpr uint32_t OFFSET_0 = 8;
    return static_cast<uint16_t>(value << OFFSET_0) | static_cast<uint16_t>(value >> OFFSET_0);
}

inline uint32_t ReverseBytes(uint32_t value)
{
    constexpr uint32_t BYTES_MASK = 0xff00ffU;
    constexpr uint32_t OFFSET_0 = 8;
    constexpr uint32_t OFFSET_1 = 16;
    value = SwapBits(value, BYTES_MASK, OFFSET_0);
    return (value >> OFFSET_1) | (value << OFFSET_1);
}

inline uint64_t ReverseBytes(uint64_t value)
{
    constexpr uint64_t BYTES_MASK = 0xff00ff00ff00ffLU;
    constexpr uint64_t WORDS_MASK = 0xffff0000ffffLU;
    constexpr uint32_t OFFSET_0 = 8;
    constexpr uint32_t OFFSET_1 = 16;
    constexpr uint32_t OFFSET_2 = 32;
    value = SwapBits(value, BYTES_MASK, OFFSET_0);
    value = SwapBits(value, WORDS_MASK, OFFSET_1);
    return (value >> OFFSET_2) | (value << OFFSET_2);
}

template <typename T>
constexpr T BSWAP(T x)
{
    if (sizeof(T) == sizeof(uint16_t)) {
        return ReverseBytes(static_cast<uint16_t>(x));
    }
    if (sizeof(T) == sizeof(uint32_t)) {
        return ReverseBytes(static_cast<uint32_t>(x));
    }
    return ReverseBytes(static_cast<uint64_t>(x));
}

#if __BYTE_ORDER == __BIG_ENDIAN
#define NATIVE_TO_LE16(x)        BSWAP(uint16_t(x))
#define NATIVE_TO_LE32(x)        BSWAP(uint32_t(x))
#define NATIVE_TO_LE64(x)        BSWAP(uint64_t(x))
#define LE16_TO_NATIVE(x)        BSWAP(uint16_t(x))
#define LE32_TO_NATIVE(x)        BSWAP(uint32_t(x))
#define LE64_TO_NATIVE(x)        BSWAP(uint64_t(x))
#elif __BYTE_ORDER == __LITTLE_ENDIAN
#define NATIVE_TO_LE16(x)        (static_cast<uint16_t>(x))
#define NATIVE_TO_LE32(x)        (static_cast<uint32_t>(x))
#define NATIVE_TO_LE64(x)        (static_cast<uint64_t>(x))
#define LE16_TO_NATIVE(x)        (static_cast<uint16_t>(x))
#define LE32_TO_NATIVE(x)        (static_cast<uint32_t>(x))
#define LE64_TO_NATIVE(x)        (static_cast<uint64_t>(x))
#endif

template <typename T, typename V>
inline void SetLeValue(T& member, V val)
{
    if constexpr (sizeof(T) == sizeof(uint16_t)) {
        member = NATIVE_TO_LE16(val);
    } else if constexpr (sizeof(T) == sizeof(uint32_t)) {
        member = NATIVE_TO_LE32(val);
    } else if constexpr (sizeof(T) == sizeof(uint64_t)) {
        member = NATIVE_TO_LE64(val);
    } else {
        member = val;
    }
}

template <typename T>
inline T GetLeValue(T value)
{
    if constexpr (sizeof(T) == sizeof(uint16_t)) {
        return LE16_TO_NATIVE(value);
    } else if constexpr (sizeof(T) == sizeof(uint32_t)) {
        return LE32_TO_NATIVE(value);
    } else if constexpr (sizeof(T) == sizeof(uint64_t)) {
        return LE64_TO_NATIVE(value);
    } else {
        return value;
    }
}

/*-------------------------------- log & output --------------------------------*/
#ifndef PRINT_TO_HILOG
#define HMFS_INFO(fmt, ...) \
    printf("Info: " fmt "\n", ##__VA_ARGS__)
#define HMFS_ERROR(fmt, ...) \
    printf("[%s:%d]Error: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__)
#define HMFS_DEBUG(fmt, ...) \
    printf("[%s:%d]Debug: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__)
#define HMFS_MINOR_DEBUG(fmt, ...) \
    printf("[%s:%d]Debug: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__)
#define HMFS_TRIVIAL_DEBUG(fmt, ...) \
    printf("[%s:%d]Debug: " fmt "\n", (__FILE__), (__LINE__), ##__VA_ARGS__)
#else
#include "hilog/log.h"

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

#define HMFS_INFO(fmt, ...) \
    HILOG_INFO(LOG_CORE, "[%{public}s:%{public}d]" fmt, (HMFS_FILE_NAME), (__LINE__), ##__VA_ARGS__)
#define HMFS_ERROR(fmt, ...) \
    HILOG_ERROR(LOG_CORE, "[%{public}s:%{public}d]" fmt, (HMFS_FILE_NAME), (__LINE__), ##__VA_ARGS__)
#define HMFS_DEBUG(fmt, ...) \
    HILOG_DEBUG(LOG_CORE, "[%{public}s:%{public}d]" fmt, (HMFS_FILE_NAME), (__LINE__), ##__VA_ARGS__)
#define HMFS_MINOR_DEBUG(fmt, ...) \
    HMFS_DEBUG(fmt, ##__VA_ARGS__)
#define HMFS_TRIVIAL_DEBUG(fmt, ...) \
    HMFS_DEBUG(fmt, ##__VA_ARGS__)
#endif

#define HMFS_PRINT(fmt, ...) \
    printf(fmt "\n", ##__VA_ARGS__)

#define HMFS_OUTPUT(level, fmt, ...) \
    do { \
        if (level >= 0) { \
            printf("[%s:%4d] " fmt, __func__, __LINE__, ##__VA_ARGS__); \
        } \
    } while (0)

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
#define HMFS_ASSERT(exper) \
    do { \
        if (!(exper)) { \
            HMFS_ERROR("[HMFS_ASSERT %s]", #exper); \
            exit(-1); \
        } \
    } while (0)

#define HMFS_CHECK(retCode, exper, fmt, ...) \
    if (!(retCode)) { \
        HMFS_ERROR(fmt, ##__VA_ARGS__); \
        exper; \
    }

#define HMFS_CHECK_ONLY_EXPER(retCode, exper) \
    if (!(retCode)) { \
        exper; \
    }

#define HMFS_CHECK_ONLY_LOG(retCode, fmt, ...) \
    if (!(retCode)) { \
        HMFS_ERROR(fmt, ##__VA_ARGS__); \
    }

#endif // HMFS_UTILS_H