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

#include "mkfs_format.h"

#include <memory>
#include <cinttypes>
#include <cmath>
#include <string>
#include <sys/types.h>

#include "securec.h"
#include "hmfs_utils.h"
#include "cp_writer.h"
#include "main_writer.h"
#include "sit_writer.h"
#include "nat_writer.h"
#include "super_block_writer.h"
#include "hmfs_define.h"
#include "device_manager.h"
#include "mkfs_command.h"
#include "hmfs_io.h"
#include "hmfs_common.h"
#include "hmfs_encoding.h"
#include "hmfs_zoned.h"

namespace OHOS {
namespace Hmfs {

HmfsMkfs::HmfsMkfs(CmdConfig& cfgPara) : cfgPara_(cfgPara)
{
    HmfsIo::CreateInstance(cfgPara);
    HmfsCommon::CreateInstance(cfgPara);
    DeviceManager::CreateInstance(cfgPara);
}

int32_t HmfsMkfs::GetDeviceSectorInfo()
{
    uint32_t segmentSize = HMFS_BLOCK_SIZE * BLOCKS_PER_SEGMENT;

    hmfsData_.sectorCount = DeviceManager::GetInstance().GetTotalSectors();
    for (uint32_t i = 0; i < cfgPara_.deviceList.size(); i++) {
        DeviceInfo* deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(i);
        ASSERT(deviceInfo != nullptr);

        if (i == 0) {
            hmfsData_.sectorSize = deviceInfo->sectorSize;
            hmfsData_.sectorsPerBlk = HMFS_BLOCK_SIZE / hmfsData_.sectorSize;

            if (cfgPara_.wantedSectorCount < hmfsData_.sectorCount) {
                HMFS_INFO("total device sectors = %" PRIu64 " (in %u bytes)\n", hmfsData_.sectorCount,
                          hmfsData_.sectorSize);
                hmfsData_.sectorCount = cfgPara_.wantedSectorCount;
                deviceInfo->sectorCount = hmfsData_.sectorCount;
            }
            if (hmfsData_.sectorCount * hmfsData_.sectorSize > HMFS_MAX_DISK_SIZE) {
                HMFS_ERROR("HMFS can support 16TB at most.");
                return -1;
            }

            if (deviceInfo->sectorCount * deviceInfo->sectorSize < hmfsData_.zoneAlignStartOffset) {
                HMFS_ERROR("Device size is not sufficient for HMFS volume.");
                return -1;
            }

            deviceInfo->segmentCount =
                (deviceInfo->sectorCount * hmfsData_.sectorSize - hmfsData_.zoneAlignStartOffset) / segmentSize;
            deviceInfo->startBlkId = 0;
            deviceInfo->endBlkId = deviceInfo->segmentCount * BLOCKS_PER_SEGMENT - 1 + hmfsData_.segment0BlkId;
        } else {
            DeviceInfo* prevDevice = DeviceManager::GetInstance().GetDeviceInfo(i - 1);
            ASSERT(prevDevice != nullptr);

            deviceInfo->segmentCount = deviceInfo->sectorCount / (hmfsData_.sectorsPerBlk * BLOCKS_PER_SEGMENT);
            deviceInfo->startBlkId = prevDevice->endBlkId + 1;
            deviceInfo->endBlkId = deviceInfo->startBlkId + deviceInfo->segmentCount * BLOCKS_PER_SEGMENT - 1;
        }

        hmfsData_.segmentCount += deviceInfo->segmentCount;
    }

    if (hmfsData_.segmentCount < HMFS_MIN_SEGMENT_COUNT) {
        HMFS_ERROR("Device size is not sufficient for HMFS volume.");
        return -1;
    }

    return 0;
}

int32_t HmfsMkfs::GetZoneInfo()
{
    /*
     * Check device types and determine the final volume operation mode:
     *   - If all devices are regular block devices, default operation.
     *   - If at least one HM device is found, operate in HM mode (BLKZONED
     *     feature will be enabled by mkfs).
     *   - If an HA device is found, let mkfs decide based on the -m option
     *     setting by the user.
     */
    hmfsData_.zonedModel = HMFS_ZONED_NONE;
    for (uint32_t id = 0; id < cfgPara_.deviceList.size(); id++) {
        DeviceInfo* deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(id);
        if (deviceInfo && (deviceInfo->zonedModel > hmfsData_.zonedModel)) {
            hmfsData_.zonedModel = deviceInfo->zonedModel;
        }
    }

    if ((hmfsData_.zonedModel != HMFS_ZONED_NONE) && !cfgPara_.zonedMode) {
        HMFS_ERROR("Zoned block device feature is required.");
        return -1;
    }

    if (hmfsData_.zonedModel != HMFS_ZONED_NONE) {
        /*
         * For zoned model, the zones sizes of all zoned devices must
         * be equal.
         */
        for (uint32_t id = 0; id < cfgPara_.deviceList.size(); id++) {
            DeviceInfo* deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(id);
            if ((deviceInfo == nullptr) || (deviceInfo->zonedModel == HMFS_ZONED_NONE)) {
                continue;
            }

            if (id == 0) {
                hmfsData_.blocksPerZone = deviceInfo->zoneBlocks;
            } else if (deviceInfo->zoneBlocks != hmfsData_.blocksPerZone) {
                HMFS_ERROR("zones of different size are not supported");
                return -1;
            }
        }

        /*
         * Align sections to the device zone size and align F2FS zones
         * to the device zones. For HMFS_ZONED_HA model without the
         * BLKZONED feature set at format time, this is only an
         * optimization as sequential writes will not be enforced.
         */
        cfgPara_.segsPerSection = hmfsData_.blocksPerZone / BLOCKS_PER_SEGMENT;
        cfgPara_.sectionsPerZone = 1;
    } else {
        if (cfgPara_.zonedMode) {
            HMFS_ERROR("%s may not be a zoned block device.", cfgPara_.deviceList[0].c_str());
            return -1;
        }
    }

    hmfsData_.segsPerZone = cfgPara_.segsPerSection * cfgPara_.sectionsPerZone;

    HMFS_INFO("Segments per section = %d", cfgPara_.segsPerSection);
    HMFS_INFO("Sections per zone = %d", cfgPara_.sectionsPerZone);
    HMFS_INFO("sector size = %u", hmfsData_.sectorSize);
    HMFS_INFO("total sectors = %" PRIu64 " (%" PRIu64 " MB)", hmfsData_.sectorCount,
              (hmfsData_.sectorCount * (hmfsData_.sectorSize >> 9)) >> 11);
    return 0;
}

int32_t HmfsMkfs::ClacHmfsData()
{
    uint32_t segmentSize = HMFS_BLOCK_SIZE * BLOCKS_PER_SEGMENT;
    uint32_t zoneSize = cfgPara_.sectionsPerZone * cfgPara_.segsPerSection * segmentSize;

    if (cfgPara_.features & HMFS_FEATURE_RO) {
        hmfsData_.zoneAlignStartOffset = HMFS_BLOCK_SIZE * HMFS_SUPER_BLOCK_COUNT;
    } else {
        hmfsData_.zoneAlignStartOffset = AlignUpCount(HMFS_BLOCK_SIZE * HMFS_SUPER_BLOCK_COUNT, zoneSize) * zoneSize;
    }

    if (cfgPara_.zonedMode && cfgPara_.deviceList.size() > 1) {
        DeviceInfo* deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(0);
        if (deviceInfo != nullptr) {
            hmfsData_.zoneAlignStartOffset += (deviceInfo->sectorCount * deviceInfo->sectorSize) % zoneSize;
        }
    }

    hmfsData_.segment0BlkId = hmfsData_.zoneAlignStartOffset / HMFS_BLOCK_SIZE;
    HMFS_INFO("zone aligned segment0 blkaddr = %u", hmfsData_.segment0BlkId);

    if (GetDeviceSectorInfo()) {
        return -1;
    }

    if (GetZoneInfo()) {
        return -1;
    }

    if (cfgPara_.zonedMode &&
        ((cfgPara_.deviceList.size() == 1 &&
          (hmfsData_.segment0BlkId + hmfsData_.startSector / DEFAULT_SECTORS_PER_BLOCK) % hmfsData_.blocksPerZone) ||
         (cfgPara_.deviceList.size() > 1 &&
          DeviceManager::GetInstance().GetDeviceInfo(1)->startBlkId % hmfsData_.blocksPerZone))) {
        HMFS_ERROR("Unaligned segment0 block address %u", hmfsData_.segment0BlkId);
        return -1;
    }

    hmfsData_.zoneAlignedSegCount = hmfsData_.segmentCount / hmfsData_.segsPerZone * hmfsData_.segsPerZone;

    hmfsData_.sitStartBlkId = hmfsData_.segment0BlkId + hmfsData_.segmentCountInCP * BLOCKS_PER_SEGMENT;

    uint32_t sitBlockCount = AlignUpCount(hmfsData_.zoneAlignedSegCount, SIT_ENTRIES_PER_BLOCK);
    hmfsData_.segmentCountInSIT = AlignUpCount(sitBlockCount, BLOCKS_PER_SEGMENT) * HMFS_SIT_COUNT;

    hmfsData_.natStartBlkId = hmfsData_.sitStartBlkId + hmfsData_.segmentCountInSIT * BLOCKS_PER_SEGMENT;

    uint32_t validBlksRemaind =
        (hmfsData_.zoneAlignedSegCount - hmfsData_.segmentCountInCP - hmfsData_.segmentCountInSIT) * BLOCKS_PER_SEGMENT;
    uint32_t natBlockCount = AlignUpCount(validBlksRemaind, NAT_ENTRIES_PER_BLOCK);

    uint32_t sitBitmapSize = (hmfsData_.segmentCountInSIT / HMFS_SIT_COUNT) / BLOCKS_PER_SEGMENT / BITS_PER_BYTE;
    uint32_t sitMaxBitmapSize = (sitBitmapSize > SIT_MAX_BITMAP_SIZE) ? SIT_MAX_BITMAP_SIZE : sitBitmapSize;

    if (cfgPara_.largeNatBitmap) {
        uint32_t natSegments = AlignUpCount(natBlockCount, BLOCKS_PER_SEGMENT) * DEFAULT_NAT_ENTRY_RATIO / 100;
        hmfsData_.segmentCountInNAT = natSegments ? natSegments : 1;
        uint32_t natMaxBitmapSize = hmfsData_.segmentCountInNAT * BLOCKS_PER_SEGMENT / BITS_PER_BYTE;

        /* use cp_payload if free space of f2fs_checkpoint is not enough */
        if (sitMaxBitmapSize + natMaxBitmapSize > CP_MAX_BITMAP_SIZE) {
            uint32_t diff = sitMaxBitmapSize + natMaxBitmapSize - CP_MAX_BITMAP_SIZE;
            hmfsData_.cpPayload = AlignUpCount(diff, HMFS_BLOCK_SIZE);
        } else {
            hmfsData_.cpPayload = 0;
        }
    } else {
        uint32_t natMaxBitmapSize;
        if (sitMaxBitmapSize > CP_MAX_SIT_BITMAP_SIZE) {
            natMaxBitmapSize = CP_MAX_BITMAP_SIZE;
            hmfsData_.cpPayload = AlignUpCount(sitMaxBitmapSize, HMFS_BLOCK_SIZE);
        } else {
            natMaxBitmapSize = CP_MAX_BITMAP_SIZE - sitMaxBitmapSize;
            hmfsData_.cpPayload = 0;
        }

        uint32_t natMaxSegments = (natMaxBitmapSize * 8) / BLOCKS_PER_SEGMENT;
        hmfsData_.segmentCountInNAT = AlignUpCount(natBlockCount, BLOCKS_PER_SEGMENT);
        if (hmfsData_.segmentCountInNAT > natMaxSegments) {
            hmfsData_.segmentCountInNAT = natMaxSegments;
        }
    }
    hmfsData_.segmentCountInNAT *= HMFS_NAT_COUNT;

    validBlksRemaind -= hmfsData_.segmentCountInNAT * BLOCKS_PER_SEGMENT;
    uint32_t ssaBlockCount = (cfgPara_.features & HMFS_FEATURE_RO) ? 0 : (validBlksRemaind / BLOCKS_PER_SEGMENT + 1);
    hmfsData_.segmentCountInSSA = AlignUpCount(ssaBlockCount, BLOCKS_PER_SEGMENT);

    uint32_t metaSegmentCount = hmfsData_.segmentCountInCP + hmfsData_.segmentCountInSIT + hmfsData_.segmentCountInNAT +
                                hmfsData_.segmentCountInSSA;
    uint32_t remainder = metaSegmentCount % hmfsData_.segsPerZone;
    if (remainder) {
        hmfsData_.segmentCountInSSA += hmfsData_.segsPerZone - remainder;
    }

    uint64_t metaZoneCount = AlignUpCount(metaSegmentCount, hmfsData_.segsPerZone);
    hmfsData_.mainStartBlkId = hmfsData_.segment0BlkId + metaZoneCount * hmfsData_.segsPerZone * BLOCKS_PER_SEGMENT;

    if (cfgPara_.zonedMode) {
        /*
         * Make sure there is enough randomly writeable
         * space at the beginning of the disk.
         */
        uint32_t mainBlkZone = hmfsData_.mainStartBlkId / hmfsData_.blocksPerZone;
        for (uint32_t id = 0; id < cfgPara_.deviceList.size(); id++) {
            DeviceInfo* deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(id);
            if (id == 0) {
                if ((deviceInfo->zonedModel == HMFS_ZONED_HM) && (deviceInfo->nrRndZones < mainBlkZone)) {
                    HMFS_ERROR("Device does not have enough random write zones (%u needed)", mainBlkZone);
                    return -1;
                }
            } else if ((deviceInfo->zonedModel != HMFS_ZONED_NONE) &&
                       (deviceInfo->startBlkId < hmfsData_.mainStartBlkId)) {
                HMFS_ERROR("Conventional device is too small, %" PRIu64 " MiB needed.",
                           (hmfsData_.mainStartBlkId - deviceInfo->startBlkId) >> 8);
                return -1;
            }
        }
    }

    uint32_t mainZoneCount = hmfsData_.zoneAlignedSegCount / hmfsData_.segsPerZone - metaZoneCount;
    if (mainZoneCount == 0) {
        HMFS_ERROR("device size is not sufficient for HMFS volume");
        return -1;
    }

    hmfsData_.sectionCount = mainZoneCount * cfgPara_.sectionsPerZone;
    hmfsData_.segmentCountInMain = hmfsData_.sectionCount * cfgPara_.segsPerSection;

    uint32_t availZones = (cfgPara_.features & HMFS_FEATURE_RO) ? 2 : 6;
    if (mainZoneCount <= availZones) {
        HMFS_ERROR("%d zones: Need more zones by shrinking zone size", mainZoneCount);
        return -1;
    }

    if (cfgPara_.features & HMFS_FEATURE_RO) {
        hmfsData_.curSeg[CURSEG_NODE_HOT] = LastSection(LastZone(mainZoneCount));
        hmfsData_.curSeg[CURSEG_NODE_WARM] = 0;
        hmfsData_.curSeg[CURSEG_NODE_COLD] = 0;
        hmfsData_.curSeg[CURSEG_DATA_HOT] = 0;
        hmfsData_.curSeg[CURSEG_DATA_COLD] = 0;
        hmfsData_.curSeg[CURSEG_DATA_WARM] = 0;
    } else if (cfgPara_.heapBasedAllocation) {
        hmfsData_.curSeg[CURSEG_NODE_HOT] = LastSection(LastZone(mainZoneCount));
        hmfsData_.curSeg[CURSEG_NODE_WARM] = PreviousZone(CURSEG_NODE_HOT);
        hmfsData_.curSeg[CURSEG_NODE_COLD] = PreviousZone(CURSEG_NODE_WARM);
        hmfsData_.curSeg[CURSEG_DATA_HOT] = PreviousZone(CURSEG_NODE_COLD);
        hmfsData_.curSeg[CURSEG_DATA_COLD] = 0;
        hmfsData_.curSeg[CURSEG_DATA_WARM] = NextZone(CURSEG_DATA_COLD);
    } else if (cfgPara_.zonedMode) {
        hmfsData_.curSeg[CURSEG_NODE_HOT] = 0;
        hmfsData_.curSeg[CURSEG_NODE_WARM] = NextZone(CURSEG_NODE_HOT);
        hmfsData_.curSeg[CURSEG_NODE_COLD] = NextZone(CURSEG_NODE_WARM);
        hmfsData_.curSeg[CURSEG_DATA_HOT] = NextZone(CURSEG_NODE_COLD);
        hmfsData_.curSeg[CURSEG_DATA_WARM] = NextZone(CURSEG_DATA_HOT);
        hmfsData_.curSeg[CURSEG_DATA_COLD] = NextZone(CURSEG_DATA_WARM);
    } else {
        hmfsData_.curSeg[CURSEG_NODE_HOT] = 0;
        hmfsData_.curSeg[CURSEG_NODE_WARM] = NextZone(CURSEG_NODE_HOT);
        hmfsData_.curSeg[CURSEG_NODE_COLD] = NextZone(CURSEG_NODE_WARM);
        hmfsData_.curSeg[CURSEG_DATA_HOT] = NextZone(CURSEG_NODE_COLD);
        hmfsData_.curSeg[CURSEG_DATA_COLD] = std::max(LastZone(mainZoneCount >> 2), NextZone(CURSEG_DATA_HOT));
        hmfsData_.curSeg[CURSEG_DATA_WARM] = std::max(LastZone(mainZoneCount >> 1), NextZone(CURSEG_DATA_COLD));
    }
    VerifyCurSegData();

    if (HmfsCommon::GetInstance().GetKernelVersion(hmfsData_.version, sizeof(hmfsData_.version))) {
        return -1;
    }

    return 0;
}

void HmfsMkfs::VerifyCurSegData(void)
{
    if (cfgPara_.features & HMFS_FEATURE_RO) {
        return;
    }

    bool needReorder = false;
    for (int32_t i = 0; i < CURSEG_TYPE_MAX; i++) {
        for (int32_t j = i + 1; j < CURSEG_TYPE_MAX; j++) {
            if (hmfsData_.curSeg[i] == hmfsData_.curSeg[j]) {
                needReorder = true;
                break;
            }
        }
    }

    if (needReorder) {
        hmfsData_.curSeg[0] = 0;
        for (int32_t i = 1; i < CURSEG_TYPE_MAX; i++) {
            hmfsData_.curSeg[i] = NextZone(i - 1);
        }
    }
}

int32_t HmfsMkfs::CreateDeviceInfo()
{
    for (size_t i = 0; i < cfgPara_.deviceList.size(); i++) {
        if (DeviceManager::GetInstance().CreateDeviceInfo(cfgPara_.deviceList[i], i == 0)) {
            return -1;
        }
    }

    return 0;
}

void HmfsMkfs::CreateFormaters()
{
    // super block must be first
    areaFormaters_.emplace_back(std::make_unique<SuperBlockWriter>(this));
    areaFormaters_.emplace_back(std::make_unique<SitWriter>(this));
    areaFormaters_.emplace_back(std::make_unique<NatWriter>(this));
    areaFormaters_.emplace_back(std::make_unique<MainAreaWriter>(this));
    areaFormaters_.emplace_back(std::make_unique<CpWriter>(this));
}

SuperBlockData* HmfsMkfs::GetSuperBlockData()
{
    if (areaFormaters_.size() == 0) {
        return nullptr;
    }
    return &static_cast<SuperBlockWriter*>(areaFormaters_[0].get())->superBlock_->superBlock;
}

int32_t HmfsMkfs::Format()
{
    CreateFormaters();
    for (auto& formater : areaFormaters_) {
        if (formater->Prepare()) {
            return -1;
        }
    }
    for (auto& formater : areaFormaters_) {
        if (formater->Write()) {
            return -1;
        }
    }

    if (HmfsIo::GetInstance().HmfsFinalizeDevice()) {
        return -1;
    }

    return 0;
}

int32_t HmfsMkfs::OverwriteDevices()
{
    if (!DeviceManager::GetInstance().CheckDeviceFormated()) {
        return 0;
    }

    if (!cfgPara_.forceOverwrite) {
        HMFS_INFO("Use the -f option to force overwrite.");
        return -1;
    }

    auto buf = std::make_unique<uint8_t[]>(HMFS_BLOCK_SIZE);
    if (buf == nullptr) {
        HMFS_ERROR("not enough memory to overwrite");
        return -1;
    }
    memset_s(buf.get(), HMFS_BLOCK_SIZE, 0, HMFS_BLOCK_SIZE);

    constexpr uint64_t OVERWRITE_BLOCK_COUNT = 1024;
    for (uint64_t blkId = 0; blkId < OVERWRITE_BLOCK_COUNT; blkId++) {
        if (HmfsIo::GetInstance().DevFillBlock(buf.get(), blkId)) {
            HMFS_ERROR("Fail to fill zeros at block id %" PRIu64 ".", blkId);
            return -1;
        }
    }
    if (HmfsIo::GetInstance().HmfsFsyncDevice()) {
        return -1;
    }

    return 0;
}

int32_t HmfsMkfs::Process()
{
    if (CreateDeviceInfo()) {
        return -1;
    }

    if (OverwriteDevices()) {
        return -1;
    }

    if (ClacHmfsData()) {
        return -1;
    }

    if (cfgPara_.trim && DeviceManager::GetInstance().TrimDevices()) {
        return -1;
    }

    if (Format()) {
        HMFS_ERROR("Failed to format the device.");
        return -1;
    }

    HMFS_INFO("Format successful.");
    return 0;
}

} // namespace Hmfs
} // namespace OHOS

int32_t main(int32_t argc, char* argv[])
{
    if (OHOS::Hmfs::MkfsCmdParser::GetInstance().Parse(argc, argv)) {
        return -1;
    }
    auto cfgPara = OHOS::Hmfs::MkfsCmdParser::GetInstance().GetCmdConfig();
    OHOS::Hmfs::HmfsMkfs mkfs(cfgPara);
    return mkfs.Process();
}
