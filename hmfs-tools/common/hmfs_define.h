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
#ifndef HMFS_DEFINE_H
#define HMFS_DEFINE_H

#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>

#include "config.h"

namespace OHOS {
namespace Hmfs {
/*
 * Swap bits
 */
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



#define HMFS_BLK_ALIGN(x)           (((x) + HMFS_BLOCK_SIZE - 1) / HMFS_BLOCK_SIZE)

constexpr uint32_t NULL_ADDR = 0x0U;
constexpr int NEW_ADDR       = -1U;
constexpr int COMPRESS_ADDR  = -2U;


constexpr uint8_t HMFS_ENC_UTF8_12_1 = 1;

constexpr uint16_t MAX_VOLUME_NAME = 512;



#define MIN_NAT_BITMAP_SIZE         64
#define MAX_SIT_BITMAP_SIZE_IN_CKPT (CP_CHECKSUM_OFFSET - CP_BITMAP_OFFSET - MIN_NAT_BITMAP_SIZE)
#define MAX_BITMAP_SIZE_IN_CKPT (CP_CHECKSUM_OFFSET - CP_BITMAP_OFFSET)


#define SIT_VBLOCK_MAP_SIZE 64
#define SIT_ENTRY_PER_BLOCK (HMFS_BLOCK_SIZE / sizeof(struct sitEntry))

#define SIZE_ALIGN(val, size)    (((val) + (size) - 1) / (size))
#define SEG_ALIGN(blks)          SIZE_ALIGN(blks, BLOCKS_PER_SEGMENT)

constexpr uint8_t HMFS_MIN_SEGMENT = 9;
#define HMFS_MAX_SEGMENT_SIZE       ((16 * 1024 * 1024) / 2)
#define MAX_SIT_BITMAP_SIZE \
    (SEG_ALIGN(SIZE_ALIGN(HMFS_MAX_SEGMENT_SIZE, SIT_ENTRY_PER_BLOCK)) * BLOCKS_PER_SEGMENT / 8)
#define MAX_CP_PAYLOAD \
    (SEG_ALIGN(SIZE_ALIGN(UINT32_MAX, NAT_ENTRY_PER_BLOCK)) * DEFAULT_NAT_ENTRY_RATIO / 100 * BLOCKS_PER_SEGMENT / 8 + \
    MAX_SIT_BITMAP_SIZE - MAX_BITMAP_SIZE_IN_CKPT)


#define    ENTRIES_IN_SUM         512
#define    SUMMARY_SIZE           (7)    /* sizeof(struct summary) */
#define    SUM_FOOTER_SIZE        (5)    /* sizeof(struct SummaryFooter) */
#define    SUM_ENTRIES_SIZE       (SUMMARY_SIZE * ENTRIES_IN_SUM)


#define SUM_JOURNAL_SIZE       (HMFS_BLOCK_SIZE - SUM_FOOTER_SIZE - SUM_ENTRIES_SIZE)
#define NAT_JOURNAL_ENTRIES    ((SUM_JOURNAL_SIZE - 2) / sizeof(NatJournalEntry))
#define SIT_JOURNAL_ENTRIES    ((SUM_JOURNAL_SIZE - 2) / sizeof(SitJournalEntry))

enum HmfsExtType {
    HMFS_INLINE_XATTR = 0x01,
    HMFS_INLINE_DATA = 0x02,
    HMFS_INLINE_DENTRY = 0x04,
    HMFS_DATA_EXIST = 0x08,
    HMFS_INLINE_DOTS = 0x10,
    HMFS_EXTRA_ATTR = 0x20,
    HMFS_PIN_FILE = 0x40,
    HMFS_COMPRESS_RELEASED = 0x80,
};

} // namespace Hmfs
} // namespace OHOS

#endif // HMFS_DEFINE_H