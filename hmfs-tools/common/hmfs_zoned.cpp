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

#include "hmfs_zoned.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <libgen.h>
#include <linux/limits.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "securec.h"
#include "hmfs_log.h"

namespace OHOS {
namespace Hmfs {
HmfsZoned& HmfsZoned::GetInstance()
{
    static HmfsZoned instance;
    return instance;
}

#ifdef HAVE_LINUX_BLKZONED_H

int HmfsZoned::GetSysFsPath(std::string &devPath, const std::string &attr, std::string &filePath)
{
    struct stat statbuf;
    if (stat(devPath.c_str(), &statbuf) < 0) {
        return -1;
    }

    int32_t majorNum = major(statbuf.st_rdev);
    int32_t minorNum = minor(statbuf.st_rdev);
    std::string sysBlockPath = "/sys/dev/block/" + std::to_string(majorNum) + ":" + std::to_string(minorNum);

    char linkBuf[PATH_MAX];
    ssize_t len = readlink(sysBlockPath.c_str(), linkBuf, sizeof(linkBuf) - 1);
    if (len < 0) {
        return -1;
    }
    linkBuf[len] = '\0';
    std::string resolvedPath(linkBuf);

    std::string sysfsPath = "/sys/dev/block/" + resolvedPath;
    std::string partitionPath = sysfsPath + "/partition";
    if (std::filesystem::exists(partitionPath)) {
        auto lastSlash = sysfsPath.find_last_of('/');
        if (lastSlash == std::string::npos) {
            return -1;
        }
        sysfsPath = sysfsPath.substr(0, lastSlash);
    }

    filePath = sysfsPath + "/" + attr;
    return 0;
}

int HmfsZoned::HmfsGetZonedModel(DeviceInfo *deviceInfo)
{
    std::string filePath;
    int res = GetSysFsPath(deviceInfo->path, "queue/zoned", filePath);
    if (res != 0) {
        HMFS_DEBUG(0, COMMON_LEVEL, "can't find /sys, assuming normal block device.");
        deviceInfo->zonedModel = HMFS_ZONED_NONE;
        return 0;
    }

    std::ifstream file(filePath, std::ifstream::in);
    if (!file) {
        deviceInfo->zonedModel = HMFS_ZONED_NONE;
        return 0;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    content.erase(std::remove(content.begin(), content.end(), '\n'), content.end());
    if (content == "none") {
        deviceInfo->zonedModel = HMFS_ZONED_NONE;
    } else if (content == "host-aware") {
        deviceInfo->zonedModel = HMFS_ZONED_HA;
    } else if (content == "host-managed") {
        deviceInfo->zonedModel = HMFS_ZONED_HM;
    } else {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: Unsupported device zoned model");
        return -1;
    }

    return 0;
}

uint32_t HmfsZoned::HmfsGetZoneChunkSectors(DeviceInfo *deviceInfo)
{
    std::string filePath;
    int res = GetSysFsPath(deviceInfo->path, "queue/chunk_sectors", filePath);
    if (res != 0) {
        HMFS_DEBUG(0, COMMON_LEVEL, "\tError: Failed to get device sysfs attribute path\n");
        return 0;
    }

    std::ifstream file(filePath, std::ifstream::in);
    if (!file) {
        return 0;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    content.erase(std::remove(content.begin(), content.end(), '\n'), content.end());
    uint32_t sectors = atoi(content.c_str());
    return sectors;
}

int HmfsZoned::HmfsGetZoneBlocks(DeviceInfo *deviceInfo)
{
    deviceInfo->zoneBlocks = 0;
    uint64_t chunkSectors = HmfsGetZoneChunkSectors(deviceInfo);
    if (chunkSectors == 0) {
        return -1;
    }

    deviceInfo->zoneSize = chunkSectors << SECTOR_SIZE_SHIFT;
    deviceInfo->zoneBlocks = chunkSectors >> (HMFS_BLKSIZE_BITS - SECTOR_SIZE_SHIFT);
    chunkSectors = deviceInfo->zoneSize / deviceInfo->sectorSize;

    deviceInfo->zoneCount = deviceInfo->sectorCount / chunkSectors;
    if (deviceInfo->sectorCount % chunkSectors) {
        deviceInfo->zoneCount++;
    }

    return 0;
}

int HmfsZoned::HmfsReportZone(int32_t fd, uint64_t sector, BlockZone *blkzone)
{
    int ret = -1;
    auto report = std::make_unique<OneZoneReport>();
    OneZoneReport *zoneReport = report.get();
    if (!report) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: No memory for report zones\n");
        return -ENOMEM;
    }
    auto result = memset_s(zoneReport, sizeof(OneZoneReport), 0, sizeof(OneZoneReport));
    HMFS_CHECK(0, COMMON_LEVEL, result == EOK, return -1, "Failed to memset zoneReport");
    zoneReport->rep.sector = sector;
    zoneReport->rep.zoneCount = 1;

    ret = ioctl(fd, BLKREPORTZONE, zoneReport);
    if (ret != 0) {
        ret = -errno;
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: ioctl BLKREPORTZONE failed: errno=%d\n", errno);
        return ret;
    }

    *blkzone = zoneReport->zone;
    return ret;
}

void HmfsZoned::HmfsCheckZonesPart2(DeviceInfo *deviceInfo, BlockZoneReport *report,
    BlockZone *blockZone, uint32_t n, int &lastIsConv)
{
    if (BlockZoneCond(blockZone) == BLK_ZONE_COND_READONLY ||
        BlockZoneCond(blockZone) == BLK_ZONE_COND_OFFLINE) {
        lastIsConv = 0;
    }

    if (BlockZoneConv(blockZone) || BlockZoneSeqPref(blockZone)) {
        if (lastIsConv) {
            deviceInfo->randomZonesCount++;
        }
    } else {
        lastIsConv = 0;
    }

    if (BlockZoneConv(blockZone)) {
        HMFS_MINOR_DEBUG(0, COMMON_LEVEL, "Zone %05u: Conventional, cond 0x%x (%s), sector %" PRIu64 ","
            "%" PRIu64 " sectors",
            n, BlockZoneCond(blockZone), BlkZoneCondStr(blockZone), BlockZoneSector(blockZone),
            BlockZoneLength(blockZone));
        deviceInfo->zoneCapBlocks[n] = BlockZoneLength(blockZone) >> (HMFS_BLKSIZE_BITS - SECTOR_SIZE_SHIFT);
    } else {
        uint64_t blockZoneSize = BLK_ZONE_CAPACITY(blockZone, report->flags);
        HMFS_MINOR_DEBUG(0, COMMON_LEVEL, "Zone %05u: type 0x%x (%s), cond 0x%x (%s), need_reset %d, nonSeq %d,"
            " sector %" PRIu64 ", %" PRIu64 " sectors, capacity %" PRIu64 ", wp sector %" PRIu64 "",
            n, BlockZoneType(blockZone), BlkZoneTypeStr(blockZone), BlockZoneCond(blockZone),
            BlkZoneCondStr(blockZone), BlockZoneNeedReset(blockZone), BlockZoneNonSeq(blockZone),
            BlockZoneSector(blockZone), BlockZoneLength(blockZone),
            blockZoneSize, BlockZoneWpSector(blockZone));
        deviceInfo->zoneCapBlocks[n] = blockZoneSize >> (HMFS_BLKSIZE_BITS - SECTOR_SIZE_SHIFT);
    }
}

int HmfsZoned::HmfsCheckZonesPart(DeviceInfo *deviceInfo, BlockZoneReport *report,
    uint64_t &sector, uint64_t &totalSectors, uint32_t &n)
{
    int lastIsConv = 1;
    while (sector < totalSectors) {
        auto ret = memset_s(report, HMFS_REPORT_ZONES_BUFSZ, 0, HMFS_REPORT_ZONES_BUFSZ);
        HMFS_CHECK(0, COMMON_LEVEL, ret == EOK, return -1, "Failed to memset report");
        report->sector = sector;
        report->zoneCount = (HMFS_REPORT_ZONES_BUFSZ - sizeof(BlockZoneReport)) / sizeof(BlockZone);

        if (ioctl(deviceInfo->fd, BLKREPORTZONE, report) != 0) {
            return -errno;
        }

        if (report->zoneCount == 0) {
            break;
        }

        BlockZone *blockZone = reinterpret_cast<BlockZone *>(report + 1);
        for (uint32_t i = 0; i < report->zoneCount && sector < totalSectors; i++) {
            HmfsCheckZonesPart2(deviceInfo, report, blockZone, n, lastIsConv);
            sector = BlockZoneSector(blockZone) + BlockZoneLength(blockZone);
            n++;
            blockZone++;
        }
    }
    return 0;
}

int HmfsZoned::HmfsCheckZones(DeviceInfo *deviceInfo)
{
    uint64_t sector = 0;
    uint32_t n = 0;
    int ret = -1;

    auto report = std::make_unique<uint8_t[]>(HMFS_REPORT_ZONES_BUFSZ);
    BlockZoneReport *zoneReport = reinterpret_cast<BlockZoneReport *>(report.get());
    if (zoneReport == nullptr) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: No memory for report zones\n");
        return -ENOMEM;
    }

    deviceInfo->zoneCapBlocks = std::make_unique<size_t[]>(deviceInfo->zoneCount);
    if (!deviceInfo->zoneCapBlocks) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: No memory for zone capacity list.\n");
        return -ENOMEM;
    }
    auto result = memset_s(deviceInfo->zoneCapBlocks.get(), (deviceInfo->zoneCount * sizeof(size_t)), 0,
        (deviceInfo->zoneCount * sizeof(size_t)));
    HMFS_CHECK(0, COMMON_LEVEL, result == EOK, return -1, "Failed to memset zoneCapBlocks");
    deviceInfo->randomZonesCount = 0;

    uint64_t totalSectors = (deviceInfo->sectorCount * deviceInfo->sectorSize) >> SECTOR_SIZE_SHIFT;
    ret = HmfsCheckZonesPart(deviceInfo, zoneReport, sector, totalSectors, n);
    if (ret < 0) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: ioctl BLKREPORTZONE failed\n");
        return ret;
    }

    if (sector != totalSectors) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: Invalid zones: last sector reported is %llu, expected %llu\n",
            static_cast<unsigned long long>((sector << SECTOR_SIZE_SHIFT) / deviceInfo->sectorSize),
            static_cast<unsigned long long>(deviceInfo->sectorCount));
        return -1;
    }

    if (n != deviceInfo->zoneCount) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: Inconsistent number of zones: expected %u zones, got %u\n",
            deviceInfo->zoneCount, n);
        return -1;
    }

    if (deviceInfo->isMetaDevice && deviceInfo->zonedModel == HMFS_ZONED_HM && deviceInfo->randomZonesCount == 0) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: No conventional zone for super block\n");
        ret = -1;
    }
    return ret;
}

int HmfsZoned::HmfsResetZonesPart(DeviceInfo *deviceInfo, BlockZoneReport* zoneReport,
    uint64_t &sector, uint64_t sectorCount)
{
    int ret = 0;
    BlockZone* blockZone = reinterpret_cast<BlockZone*>(zoneReport + 1);
    for (uint32_t i = 0; i < zoneReport->zoneCount && sector < sectorCount; i++) {
        if (BlockZoneSeq(blockZone) && !BlockZoneEmpty(blockZone)) {
            struct blk_zone_range range;
            range.sector = BlockZoneSector(blockZone);
            range.nr_sectors = BlockZoneLength(blockZone);
            ret = ioctl(deviceInfo->fd, BLKRESETZONE, &range);
            if (ret != 0) {
                HMFS_DEBUG(0, COMMON_LEVEL, "Error: Failed to perform ioctl BLKREPORTZONES");
                return -1;
            }
        }
        sector = BlockZoneSector(blockZone) + BlockZoneLength(blockZone);
        blockZone++;
    }
    return 0;
}

int HmfsZoned::HmfsResetZones(DeviceInfo *deviceInfo)
{
    auto buf = std::make_unique<uint8_t[]>(HMFS_REPORT_ZONES_BUFSZ);
    if (buf == nullptr) {
        HMFS_DEBUG(0, COMMON_LEVEL, "Error: Not enough memory for reset zones.");
        return -1;
    }

    BlockZoneReport* zoneReport = reinterpret_cast<BlockZoneReport*>(buf.get());
    uint64_t sector = 0;
    uint64_t sectorCount = (deviceInfo->sectorCount * deviceInfo->sectorSize) / DEFAULT_SECTOR_SIZE;
    while (sector < sectorCount) {
        auto result = memset_s(zoneReport, HMFS_REPORT_ZONES_BUFSZ, 0, HMFS_REPORT_ZONES_BUFSZ);
        HMFS_CHECK(0, COMMON_LEVEL, result == EOK, return -1, "Failed to memset zoneReport");
        zoneReport->sector = sector;
        zoneReport->zoneCount = (HMFS_REPORT_ZONES_BUFSZ - sizeof(BlockZoneReport)) / sizeof(BlockZone);
        int32_t ret = ioctl(deviceInfo->fd, BLKREPORTZONE, zoneReport);
        if (ret != 0) {
            HMFS_DEBUG(0, COMMON_LEVEL, "Error: ioctl BLKREPORTZONES failed");
            return -1;
        }

        if (zoneReport->zoneCount == 0) {
            break;
        }

        if (HmfsZoned::HmfsResetZonesPart(deviceInfo, zoneReport, sector, sectorCount) < 0) {
            return -1;
        }
    }

    HMFS_INFO(0, COMMON_LEVEL, "Discarded %" PRIu64 " MB", (sector * DEFAULT_SECTOR_SIZE) / (1024 * 1024));
    return 0;
}

uint32_t HmfsZoned::HmfsGetUsableSegments(SuperBlockData *superBlock)
{
    if (superBlock == nullptr) {
        return 0;
    }
    return GetLeValue(superBlock->segmentCountInMain);
}

const char *HmfsZoned::BlkZoneTypeStr(BlockZone *blockZone)
{
    switch (BlockZoneType(blockZone)) {
        case BLK_ZONE_TYPE_CONVENTIONAL:
            return "Conventional";
        case BLK_ZONE_TYPE_SEQWRITE_REQ:
            return "Sequential-write-required";
        case BLK_ZONE_TYPE_SEQWRITE_PREF:
            return "Sequential-write-preferred";
        default:
            return "Unknown-type";
    }
}

const char *HmfsZoned::BlkZoneCondStr(BlockZone *blockZone)
{
    switch (BlockZoneCond(blockZone)) {
        case BLK_ZONE_COND_NOT_WP:
            return "Not-write-pointer";
        case BLK_ZONE_COND_EMPTY:
            return "Empty";
        case BLK_ZONE_COND_IMP_OPEN:
            return "Implicit-open";
        case BLK_ZONE_COND_EXP_OPEN:
            return "Explicit-open";
        case BLK_ZONE_COND_CLOSED:
            return "Closed";
        case BLK_ZONE_COND_READONLY:
            return "Read-only";
        case BLK_ZONE_COND_FULL:
            return "Full";
        case BLK_ZONE_COND_OFFLINE:
            return "Offline";
        default:
            return "Unknown-cond";
    }
}

#else

int HmfsZoned::HmfsReportZone(int32_t fd, uint64_t sector, BlockZone *blkzone)
{
    HMFS_ERROR(0, COMMON_LEVEL, "%d: Unsupported zoned block device\n", i);
    return -1;
}

int HmfsZoned::HmfsGetZonedModel(DeviceInfo* deviceInfo)
{
    deviceInfo->zonedModel = HMFS_ZONED_NONE;
    return 0;
}

int HmfsZoned::HmfsGetZoneBlocks(DeviceInfo* deviceInfo)
{
    deviceInfo->zoneCount = 0;
    deviceInfo->zoneBlocks = 0;
    deviceInfo->zonedModel = HMFS_ZONED_NONE;

    return 0;
}

int HmfsZoned::HmfsCheckZones(DeviceInfo* deviceInfo)
{
    HMFS_ERROR(0, COMMON_LEVEL, "Unsupported zoned block device\n");
    return -1;
}

int HmfsZoned::HmfsResetZones(DeviceInfo *deviceInfo)
{
    HMFS_ERROR(0, COMMON_LEVEL, "%d: Unsupported zoned block device\n", i);
    return -1;
}

uint32_t HmfsZoned::HmfsGetUsableSegments(SuperBlockData *superBlock)
{
    return GetLeValue(superBlock->segmentCountInMain);
}
#endif
} // namespace Hmfs
} // namespace OHOS
