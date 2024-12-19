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

#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#ifdef HAVE_LINUX_LIMITS_H
#include <linux/limits.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef HAVE_SYS_IOCTL_H
#include <sys/ioctl.h>
#endif
#include <sys/stat.h>
#ifdef HAVE_SYS_SYSMACROS_H
#include <sys/sysmacros.h>
#endif
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "securec.h"
#include "config.h"
#include "hmfs_utils.h"


#ifndef _LARGEFILE64_SOURCE
#define _LARGEFILE64_SOURCE
#endif


namespace OHOS::Hmfs {
HmfsZoned& HmfsZoned::GetInstance()
{
    static HmfsZoned instance;
    return instance;
}

#ifdef HAVE_LINUX_BLKZONED_H

int HmfsZoned::GetSysFsPath(std::string& devPath, const std::string& attr, std::string& filePath)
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
        HMFS_INFO("can't find /sys, assuming normal block device.");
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
        HMFS_ERROR("Unsupported device zoned model");
        return -1;
    }

    return 0;
}

uint32_t HmfsZoned::HmfsGetZoneChunkSectors(DeviceInfo *deviceInfo)
{
    std::string filePath;
    int res = GetSysFsPath(deviceInfo->path, "queue/chunk_sectors", filePath);
    if (res != 0) {
        HMFS_ERROR("\tError: Failed to get device sysfs attribute path\n");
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

    deviceInfo->nrZones = deviceInfo->sectorCount / chunkSectors;
    if (deviceInfo->sectorCount % chunkSectors) {
        deviceInfo->nrZones++;
    }

    return 0;
}

int HmfsZoned::HmfsReportZone(int32_t fd, uint64_t sector, BlockZone *blkzone)
{
    int ret = -1;
    auto report = std::make_unique<OneZoneReport>();
    OneZoneReport *zoneReport = report.get();
    if (!report) {
        HMFS_ERROR("No memory for report zones\n");
        return -ENOMEM;
    }
    auto result = memset_s(zoneReport, sizeof(OneZoneReport), 0, sizeof(OneZoneReport));
    HMFS_CHECK(result == EOK, return -1, "Failed to memset zoneReport");
    zoneReport->rep.sector = sector;
    zoneReport->rep.nrZones = 1;

    ret = ioctl(fd, BLKREPORTZONE, zoneReport);
    if (ret != 0) {
        ret = -errno;
        HMFS_ERROR("ioctl BLKREPORTZONE failed: errno=%d\n", errno);
        return ret;
    }

    *blkzone = zoneReport->zone;
    return ret;
}

void HmfsZoned::HmfsCheckZonesPart2(DeviceInfo *deviceInfo, BlockZoneReport *report, 
    BlockZone *blockZone, unsigned int n)
{
    if (BLK_ZONE_CONV(blockZone)) {
        HMFS_MINOR_DEBUG("Zone %05u: Conventional, cond 0x%x (%s), sector %llu, %llu sectors\n",
            n, BLK_ZONE_COND(blockZone), BlkZoneCondStr(blockZone), BLK_ZONE_SECTOR(blockZone),
            BLK_ZONE_LENGTH(blockZone));
        deviceInfo->zoneCapBlocks[n] = BLK_ZONE_LENGTH(blockZone) >> (HMFS_BLKSIZE_BITS - SECTOR_SIZE_SHIFT);
    } else {
        HMFS_MINOR_DEBUG("Zone %05u: type 0x%x (%s), cond 0x%x (%s), need_reset %d, nonSeq %d, sector %llu,"
            " %llu sectors, capacity %llu, wp sector %llu\n",
            n, BLK_ZONE_TYPE(blockZone), BlkZoneTypeStr(blockZone), BLK_ZONE_COND(blockZone),
            BlkZoneCondStr(blockZone), BLK_ZONE_NEED_RESET(blockZone), BLK_ZONE_NON_SEQ(blockZone),
            BLK_ZONE_SECTOR(blockZone), BLK_ZONE_LENGTH(blockZone),
            BLK_ZONE_CAPACITY(blockZone, report->flags), BLK_ZONE_WP_SECTOR(blockZone));
        deviceInfo->zoneCapBlocks[n] = BLK_ZONE_CAPACITY(blockZone,
            report->flags) >> (HMFS_BLKSIZE_BITS - SECTOR_SIZE_SHIFT);
    }
}

int HmfsZoned::HmfsCheckZonesPart(DeviceInfo *deviceInfo, BlockZoneReport *report, 
    uint64_t &sector, uint64_t &totalSectors, unsigned int &n)
{
    int lastIsConv = 1;
    while (sector < totalSectors) {
        auto ret = memset_s(report, HMFS_REPORT_ZONES_BUFSZ, 0, HMFS_REPORT_ZONES_BUFSZ);
        HMFS_CHECK(ret == EOK, return -1, "Failed to memset report");
        report->sector = sector;
        report->nrZones = (HMFS_REPORT_ZONES_BUFSZ - sizeof(BlockZoneReport)) / sizeof(BlockZone);

        if (ioctl(deviceInfo->fd, BLKREPORTZONE, report) != 0) {
            return -errno;
        }

        if (report->nrZones == 0) {
            break;
        }

        BlockZone *blockZone = reinterpret_cast<BlockZone *>(report + 1);
        for (unsigned int i = 0; i < report->nrZones && sector < totalSectors; i++) {
            if (BLK_ZONE_COND(blockZone) == BLK_ZONE_COND_READONLY ||
                BLK_ZONE_COND(blockZone) == BLK_ZONE_COND_OFFLINE) {
                lastIsConv = 0;
            }

            if (BLK_ZONE_CONV(blockZone) || BLK_ZONE_SEQ_PREF(blockZone)) {
                if (lastIsConv) {
                    deviceInfo->nrRndZones++;
                }
            } else {
                lastIsConv = 0;
            }
            HmfsCheckZonesPart2(deviceInfo, report, blockZone, n);

            sector = BLK_ZONE_SECTOR(blockZone) + BLK_ZONE_LENGTH(blockZone);
            n++;
            blockZone++;
        }
    }
    return 0;
}

int HmfsZoned::HmfsCheckZones(DeviceInfo *deviceInfo)
{
    uint64_t sector = 0;
    unsigned int n = 0;
    int ret = -1;

    auto report = std::make_unique<uint8_t[]>(HMFS_REPORT_ZONES_BUFSZ);
    BlockZoneReport *zoneReport = reinterpret_cast<BlockZoneReport *>(report.get());
    if (zoneReport == nullptr) {
        HMFS_ERROR("No memory for report zones\n");
        return -ENOMEM;
    }

    deviceInfo->zoneCapBlocks = std::make_unique<size_t[]>(deviceInfo->nrZones);
    if (!deviceInfo->zoneCapBlocks) {
        HMFS_ERROR("No memory for zone capacity list.\n");
        return -ENOMEM;
    }
    auto result = memset_s(deviceInfo->zoneCapBlocks.get(), (deviceInfo->nrZones * sizeof(size_t)), 0,
        (deviceInfo->nrZones * sizeof(size_t)));
    HMFS_CHECK(result == EOK, return -1, "Failed to memset zoneCapBlocks");
    deviceInfo->nrRndZones = 0;

    uint64_t totalSectors = (deviceInfo->sectorCount * deviceInfo->sectorSize) >> SECTOR_SIZE_SHIFT;
    ret = HmfsCheckZonesPart(deviceInfo, zoneReport, sector, totalSectors, n);
    if (ret < 0) {
        HMFS_ERROR("ioctl BLKREPORTZONE failed\n");
        return ret;
    }

    if (sector != totalSectors) {
        HMFS_ERROR("Invalid zones: last sector reported is %llu, expected %llu\n",
            (unsigned long long)(sector << SECTOR_SIZE_SHIFT) / deviceInfo->sectorSize,
            (unsigned long long)deviceInfo->sectorCount);
        return -1;
    }

    if (n != deviceInfo->nrZones) {
        HMFS_ERROR("Inconsistent number of zones: expected %u zones, got %u\n", deviceInfo->nrZones, n);
        return -1;
    }

    if (deviceInfo->isMetaDevice && deviceInfo->zonedModel == HMFS_ZONED_HM && deviceInfo->nrRndZones == 0) {
        HMFS_ERROR("No conventional zone for super block\n");
        ret = -1;
    }
    return ret;
}

int HmfsZoned::HmfsResetZones(DeviceInfo *deviceInfo)
{
    auto buf = std::make_unique<uint8_t[]>(HMFS_REPORT_ZONES_BUFSZ);
    if (buf == nullptr) {
        HMFS_ERROR("Not enough memory for reset zones.");
        return -1;
    }

    BlockZoneReport* zoneReport = reinterpret_cast<BlockZoneReport*>(buf.get());
    uint64_t sector = 0;
    uint64_t sectorCount = (deviceInfo->sectorCount * deviceInfo->sectorSize) / DEFAULT_SECTOR_SIZE;
    while (sector < sectorCount) {
        auto result = memset_s(zoneReport, HMFS_REPORT_ZONES_BUFSZ, 0, HMFS_REPORT_ZONES_BUFSZ);
        HMFS_CHECK(result == EOK, return -1, "Failed to memset zoneReport");
        zoneReport->sector = sector;
        zoneReport->nrZones = (HMFS_REPORT_ZONES_BUFSZ - sizeof(BlockZoneReport)) / sizeof(BlockZone);
        int32_t ret = ioctl(deviceInfo->fd, BLKREPORTZONE, zoneReport);
        if (ret != 0) {
            HMFS_ERROR("ioctl BLKREPORTZONES failed");
            return -1;
        }

        if (zoneReport->nrZones == 0) {
            break;
        }

        BlockZone* blockZone = reinterpret_cast<BlockZone*>(zoneReport + 1);
        for (uint32_t i = 0; i < zoneReport->nrZones && sector < sectorCount; i++) {
            if (BLK_ZONE_SEQ(blockZone) && !BLK_ZONE_EMPTY(blockZone)) {
                struct blk_zone_range range;
                range.sector = BLK_ZONE_SECTOR(blockZone);
                range.nr_sectors = BLK_ZONE_LENGTH(blockZone);
                ret = ioctl(deviceInfo->fd, BLKRESETZONE, &range);
                if (ret != 0) {
                    HMFS_ERROR("Failed to perform ioctl BLKREPORTZONES");
                    return -1;
                }
            }
            sector = BLK_ZONE_SECTOR(blockZone) + BLK_ZONE_LENGTH(blockZone);
            blockZone++;
        }
    }

    HMFS_INFO("Discarded %" PRIu64 " MB", (sector * DEFAULT_SECTOR_SIZE) / (1024 * 1024));
    return 0;
}

uint32_t HmfsZoned::HmfsGetUsableSegments(SuperBlockData *superBlock)
{
    if (superBlock == nullptr) {
        return 0;
    }
#ifdef HAVE_BLK_ZONE_REP_V2
    CmdConfig& cfgPara = CmdParser::GetSingleton()->GetCmdConfig();
    if (cfgPara.func == CmdFunc::RESIZE) {
        return GetLeValue(superBlock->segmentCountInMain);
    }

    uint32_t usableSegs = 0;
    for (uint32_t i = 0; i < DeviceManager::GetInstance().GetDeviceCount(); i++) {
        DeviceInfo *deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(i);
        if (deviceInfo == nullptr) {
            break;
        }

        if (deviceInfo->zonedModel <= HMFS_ZONED_HM) {
            usableSegs += deviceInfo->segmentCount;
            continue;
        }
        for (uint32_t j = 0; j < deviceInfo->nrZones; j++) {
            usableSegs += AlignUpCount(deviceInfo->zoneCapBlocks[j], BLOCKS_PER_SEGMENT);
        }
    }
    usableSegs -= (GetLeValue(superBlock->mainBlkId) - GetLeValue(superBlock->segment0BlkId)) >>
        GetLeValue(superBlock->logBlksPerSeg);
    return usableSegs;
#else
    return GetLeValue(superBlock->segmentCountInMain);
#endif
}


const char *HmfsZoned::BlkZoneTypeStr(BlockZone *blockZone)
{
    switch (BLK_ZONE_TYPE(blockZone)) {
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
    switch (BLK_ZONE_COND(blockZone)) {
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
    HMFS_ERROR("%d: Unsupported zoned block device\n", i);
    return -1;
}

int HmfsZoned::HmfsGetZonedModel(DeviceInfo* deviceInfo)
{
    deviceInfo->zonedModel = HMFS_ZONED_NONE;
    return 0;
}

int HmfsZoned::HmfsGetZoneBlocks(DeviceInfo* deviceInfo)
{
    deviceInfo->nrZones = 0;
    deviceInfo->zoneBlocks = 0;
    deviceInfo->zonedModel = HMFS_ZONED_NONE;

    return 0;
}

int HmfsZoned::HmfsCheckZones(DeviceInfo* deviceInfo)
{
    HMFS_ERROR("Unsupported zoned block device\n");
    return -1;
}

// int HmfsZoned::HmfsResetZone(int i, void *blkzone)
// {
//     HMFS_ERROR("%d: Unsupported zoned block device\n", i);
//     return -1;
// }

int HmfsZoned::HmfsResetZones(DeviceInfo *deviceInfo)
{
    HMFS_ERROR("%d: Unsupported zoned block device\n", i);
    return -1;
}

uint32_t HmfsZoned::HmfsGetUsableSegments(SuperBlockData *sb)
{
    return GetLeValue(sb->segmentCountInMain);
}
#endif
}