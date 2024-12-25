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

#ifndef HMFS_ZONED_H
#define HMFS_ZONED_H

#include <memory>
#include "device_manager.h"

#if defined(HAVE_LINUX_BLKZONED_H)
#include <linux/blkzoned.h>
#elif defined(HAVE_KERNEL_UAPI_LINUX_BLKZONED_H)
#include <kernel/uapi/linux/blkzoned.h>
#endif

namespace OHOS {
namespace Hmfs {
typedef int (ReportZonesCb)(int i, void *, void *);

#ifdef HAVE_LINUX_BLKZONED_H
struct BlockZone {
    uint64_t start;          /* Zone start sector */
    uint64_t len;            /* Zone length in number of sectors */
    uint64_t wp;             /* Zone write pointer position */
    uint8_t  type;           /* Zone type */
    uint8_t  cond;           /* Zone condition */
    uint8_t  nonSeq;        /* Non-sequential write resources active */
    uint8_t  reset;          /* Reset write pointer recommended */
    uint8_t  resv[4];
    uint64_t capacity;       /* Zone capacity in number of sectors */
    uint8_t  reserved[24];
};

struct BlockZoneReport {
    uint64_t sector;
    uint32_t zoneCount;
    uint32_t flags;
    BlockZone zones[0];
};

static inline uint8_t BlockZoneType(BlockZone *z)
{
    return z->type;
}

static inline uint8_t BlockZoneCond(BlockZone *z)
{
    return z->cond;
}

static inline bool BlockZoneConv(BlockZone *z)
{
    return (z->type == BLK_ZONE_TYPE_CONVENTIONAL);
}

static inline bool BlockZoneSeqReq(BlockZone *z)
{
    return (z->type == BLK_ZONE_TYPE_SEQWRITE_REQ);
}

static inline bool BlockZoneSeqPref(BlockZone *z)
{
    return (z->type == BLK_ZONE_TYPE_SEQWRITE_PREF);
}

static inline bool BlockZoneSeq(BlockZone *z)
{
    return (BlockZoneSeqReq(z) || BlockZoneSeqPref(z));
}

static inline bool BlockZoneEmpty(BlockZone *z)
{
    return (BlockZoneCond(z) == BLK_ZONE_COND_EMPTY);
}

static inline uint64_t BlockZoneSector(BlockZone *z)
{
    return z->start;
}

static inline uint64_t BlockZoneLength(BlockZone *z)
{
    return z->len;
}

static inline uint64_t BlockZoneWpSector(BlockZone *z)
{
    return z->wp;
}

static inline int BlockZoneNeedReset(BlockZone *z)
{
    return static_cast<int>((z)->reset);
}

static inline int BlockZoneNonSeq(BlockZone *z)
{
    return static_cast<int>((z)->nonSeq);
}

#define BLK_ZONE_REP_CAPACITY (1 << 0)

inline uint64_t BLK_ZONE_CAPACITY(BlockZone *z, uint32_t flags)
{
    return (flags & BLK_ZONE_REP_CAPACITY) ? z->capacity : z->len;
}

struct OneZoneReport {
    BlockZoneReport rep;
    BlockZone zone;
};
#endif
struct BlockZone;

class HmfsZoned {
public:
    static HmfsZoned& GetInstance();
#ifdef HAVE_LINUX_BLKZONED_H
    int GetSysFsPath(std::string &devPath, const std::string &attr, std::string &filePath);
    uint32_t HmfsGetZoneChunkSectors(DeviceInfo *deviceInfo);
#endif
    int HmfsResetZonesPart(DeviceInfo *deviceInfo, BlockZoneReport* zoneReport,
        uint64_t &sector, uint64_t sectorCount);
    int HmfsResetZones(DeviceInfo *deviceInfo);
    int HmfsGetZonedModel(DeviceInfo *deviceInfo);
    int HmfsGetZoneBlocks(DeviceInfo *deviceInfo);
    int HmfsCheckZones(DeviceInfo *deviceInfo);
    uint32_t HmfsGetUsableSegments(SuperBlockData *superBlock);
    int HmfsReportZone(int32_t fd, uint64_t sector, BlockZone *blkzone);
private:
    HmfsZoned() = default;
#ifdef HAVE_LINUX_BLKZONED_H
    void HmfsCheckZonesPart2(DeviceInfo *deviceInfo, BlockZoneReport *report,
        BlockZone *blockZone, uint32_t n, int &lastIsConv);
    int HmfsCheckZonesPart(DeviceInfo *deviceInfo, BlockZoneReport *report,
        uint64_t &sector, uint64_t &totalSectors, uint32_t &n);
    const char *BlkZoneTypeStr(BlockZone *blockZone);
    const char *BlkZoneCondStr(BlockZone *blockZone);
#endif
};
} // namespace Hmfs
} // namespace OHOS
#endif // HMFS_ZONED_H