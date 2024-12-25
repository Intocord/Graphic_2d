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
#include "device_manager.h"

#include <cstdio>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <iostream>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/fs.h>
#include <unistd.h>

#ifndef _WIN32
#define O_BINARY 0
#endif

#include "hmfs_common.h"
#include "hmfs_io.h"
#include "hmfs_utils.h"
#include "hmfs_zoned.h"

namespace OHOS {
namespace Hmfs {

DeviceManager& DeviceManager::GetInstance()
{
    static DeviceManager instance(CmdParser::GetSingleton().GetCmdConfig());
    return instance;
}

int32_t DeviceManager::CreateDeviceInfoPart1(std::unique_ptr<DeviceInfo>& device, 
    struct stat *statInfo, bool isMetaDevice)
{
    if (S_ISREG(statInfo->st_mode)) {
        device->sectorCount = statInfo->st_size / device->sectorSize;
    } else if (S_ISBLK(statInfo->st_mode)) {
#ifdef BLKSSZGET
        uint32_t sectorSize;
        if (ioctl(device->fd, BLKSSZGET, &sectorSize) < 0) {
            HMFS_ERROR(0, cmdPara_.debugLevel, "Using the default sector size. errno: %d", errno);
        } else if (device->sectorSize < sectorSize) {
            device->sectorSize = sectorSize;
        }
#endif

#ifdef BLKGETSIZE64
        if (ioctl(device->fd, BLKGETSIZE64, &device->sectorCount) < 0) {
            HMFS_ERROR(0, cmdPara_.debugLevel, "Cannot get the device size. errno: %d", errno);
            return -1;
        }
#else
        if (ioctl(device->fd, BLKGETSIZE, &device->sectorCount) < 0) {
            HMFS_ERROR(0, cmdPara_.debugLevel, "Cannot get the device size. errno: %d", errno);
            return -1;
        }
#endif
        device->sectorCount /= device->sectorSize;
    } else {
        HMFS_ERROR(0, cmdPara_.debugLevel, "Volume type is not supported");
        return -1;
    }

    if ((!isMetaDevice) && (device->sectorSize != devices_[0]->sectorSize)) {
        HMFS_ERROR(0, cmdPara_.debugLevel, "Different sector sizes");
        return -1;
    }
    return 0;
}

int32_t DeviceManager::CreateDeviceInfoPart2(std::unique_ptr<DeviceInfo>& device)
{
    if (device->zonedModel != HMFS_ZONED_NONE) {
        if (HmfsZoned::GetInstance().HmfsGetZoneBlocks(device.get())) {
            HMFS_ERROR(0, cmdPara_.debugLevel, "Failed to get number of blocks per zone");
            return -1;
        }

        if (!HmfsCommon::GetInstance().IsPowerOf2(device->zoneSize)) {
            HMFS_INFO(0, cmdPara_.debugLevel, "zoned: zone size %" PRIu64 " (not a power of 2)", device->zoneSize);
        }

        if (HmfsZoned::GetInstance().HmfsCheckZones(device.get())) {
            HMFS_ERROR(0, cmdPara_.debugLevel, "Failed to check zone configuration");
            return -1;
        }
        HMFS_INFO(0, cmdPara_.debugLevel, "Host-%s zoned block device:",
            (device->zonedModel == HMFS_ZONED_HA) ? "aware" : "managed");
        HMFS_INFO(0, cmdPara_.debugLevel, "      %u zones, %" PRIu64 " zone size(bytes), %u randomly writeable zones",
            device->zoneCount, device->zoneSize, device->randomZonesCount);
        HMFS_INFO(0, cmdPara_.debugLevel, "      %zu blocks per zone", device->zoneBlocks);
    }

    if (cmdPara_.wantedSectorCount != std::numeric_limits<uint64_t>::max()) {
        HMFS_INFO(0, cmdPara_.debugLevel, "wanted sector count = %" PRIu64 ", wanted sector size = %" PRIu64 ".",
            cmdPara_.wantedSectorCount, cmdPara_.wantedSectorSize);
        if (cmdPara_.wantedSectorSize == std::numeric_limits<uint64_t>::max()) {
            cmdPara_.wantedSectorSize = device->sectorSize;
        } else if (device->sectorSize != cmdPara_.wantedSectorSize) {
            cmdPara_.wantedSectorCount *= cmdPara_.wantedSectorSize;
            cmdPara_.wantedSectorCount /= device->sectorSize;
        }
    }
    totalSectors_ += device->sectorCount;
    devices_.emplace_back(std::move(device));
    return 0;
}

int32_t DeviceManager::CreateDeviceInfo(std::string& path, bool isMetaDevice)
{
    HMFS_INFO(0, cmdPara_.debugLevel, "DeviceManager::CreateDeviceInfo, path = %s", path.c_str());
    auto device = std::make_unique<DeviceInfo>();
    device->path = path;
    device->isMetaDevice = isMetaDevice;

    struct stat statInfo;
    if (stat(path.c_str(), &statInfo) < 0) {
        HMFS_ERROR(0, cmdPara_.debugLevel, "Failed to get the device stat for %s. errno: %d", path.c_str(), errno);
        return -1;
    }

    if (S_ISBLK(statInfo.st_mode)) {
        if (HmfsZoned::GetInstance().HmfsGetZonedModel(device.get()) < 0) {
            return -1;
        }
    }

    int32_t flags = O_RDWR;
    if (S_ISBLK(statInfo.st_mode)) {
        flags |= O_EXCL;
    }
    device->fd = open(path.c_str(), flags);
    if (device->fd < 0) {
        HMFS_ERROR(0, cmdPara_.debugLevel, "Failed to open the device. errno: %d", errno);
        return -1;
    }
    if (CreateDeviceInfoPart1(device, &statInfo, isMetaDevice) < 0) {
        return -1;
    }
    if (CreateDeviceInfoPart2(device) < 0) {
        return -1;
    }
    return 0;
}

uint32_t DeviceManager::GetDeviceCount()
{
    return devices_.size();
}

DeviceInfo* DeviceManager::GetDeviceInfo(uint32_t deviceId)
{
    if (deviceId >= devices_.size()) {
        return nullptr;
    }
    return devices_[deviceId].get();
}

uint64_t DeviceManager::GetTotalSectors()
{
    return totalSectors_;
}

bool DeviceManager::CheckDeviceFormated()
{
    return false;
}

int32_t DeviceManager::TrimDevices()
{
    for (auto& device : devices_) {
        if (TrimDevice(device.get())) {
            HMFS_ERROR(0, cmdPara_.debugLevel, "Failed to trim whole device.");
            return -1;
        }
    }

    return 0;
}

int32_t DeviceManager::TrimDevice(DeviceInfo* deviceInfo)
{
    int32_t fd = deviceInfo->fd;
    struct stat statInfo;
    if (fstat(fd, &statInfo) < 0) {
        HMFS_ERROR(0, cmdPara_.debugLevel, "Failed to get the device stat");
        return -1;
    }

    uint64_t range[2] = {0, deviceInfo->sectorCount * deviceInfo->sectorSize};

#if defined(WITH_BLKDISCARD) && defined(BLKDISCARD)
    HMFS_INFO(0, cmdPara_.debugLevel, "[%s] Discarding device", deviceInfo->path.c_str());
    if (S_ISREG(statInfo.st_mode)) {
#if defined(HAVE_FALLOCATE) && defined(FALLOC_FL_PUNCH_HOLE)
        HMFS_INFO(0, cmdPara_.debugLevel, "range[1] = %" PRIu64 "", range[1]);
        if (fallocate(fd, FALLOC_FL_PUNCH_HOLE | FALLOC_FL_KEEP_SIZE, range[0], range[1]) < 0) {
            HMFS_INFO(0, cmdPara_.debugLevel, "fallocate(PUNCH_HOLE|KEEP_SIZE) is failed");
        }
#endif
        return 0;
    } else if (S_ISBLK(statInfo.st_mode)) {
        if (deviceInfo->zonedModel != HMFS_ZONED_NONE) {
            return HmfsZoned::GetInstance().HmfsResetZones(deviceInfo);
        }
#ifdef BLKSECDISCARD
        if (ioctl(fd, BLKSECDISCARD, &range) < 0) {
            HMFS_INFO(0, cmdPara_.debugLevel, "This device doesn't support BLKSECDISCARD");
        } else {
            HMFS_INFO(0, cmdPara_.debugLevel, "Secure Discarded %" PRIu64 " MB", HmfsBytesToMb(statInfo.st_size));
            return 0;
        }
#endif
        if (ioctl(fd, BLKDISCARD, &range) < 0) {
            HMFS_INFO(0, cmdPara_.debugLevel, "This device doesn't support BLKDISCARD");
        } else {
            HMFS_INFO(0, cmdPara_.debugLevel, "Discarded %" PRIu64 " MB", HmfsBytesToMb(range[1]));
        }
    } else {
        return -1;
    }
#endif
    return 0;
}

} // namespace Hmfs
} // namespace OHOS
