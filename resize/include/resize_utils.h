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

#ifndef RESIZE_UTILS_H
#define RESIZE_UTILS_H

#include <cstring>
#include <string>
#include <sys/types.h>

#include "hmfs_common.h"
#include "hmfs_io.h"
#include "hmfs_utils.h"
#include "hmfs_zoned.h"
#include "resize_data.h"
#include "securec.h"

namespace OHOS {
namespace Hmfs {
uint32_t CurrentSitAddr(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_, uint32_t sitNumber);
void ResetCurSegment(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_, int32_t type);
void UpdateSuperBlock(SuperBlockData *superBlock, int32_t superBlockMask);
void PrintRawSuperBlockInfo(SuperBlockData *superBlock, int32_t debugLevel, int32_t layout);
void PrintCheckpointInfo(CheckPointData *checkPoint, int32_t debugLevel, int32_t layout);
void PrintSuperBlockDataFeature(SuperBlockData *superBlockData);
void PrintSuperBlockDataErrors(SuperBlockData *superBlockData, int32_t hmfsErrors);

bool IsUsableSegment(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo,
    uint32_t sitNumber, std::shared_ptr<HmfsConfigData> config);
void PrintSuperBlockDataStopReason(SuperBlockData *superBlockData, int32_t forceStop);

inline bool IsCheckpointFlags(CheckPointData *checkPointData, uint32_t flag)
{
    uint32_t checkPointFlags = LE32_TO_NATIVE(checkPointData->checkPointFlags);
    return checkPointFlags & flag ? true : false;
}

inline bool NeedFsyncDataRecord(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo,
    std::shared_ptr<HmfsConfigData> config)
{
    return !IsCheckpointFlags(superBlockInfo->checkPointData, CP_FLAG_UMOUNT) ||
        config->zonedModel == HMFS_ZONED_HM;
}

inline uint32_t EndBlockAddr(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo)
{
    return superBlockInfo->segmentTable->mainBlockAddr +
        (LE32_TO_NATIVE(superBlockInfo->rawSuper->segmentCountInMain) <<
        superBlockInfo->logBlksPerSeg);
}

inline bool HasQuotaInode(SuperBlockData *superBlock)
{
    if (superBlock == nullptr) {
        return false;
    }
    for (int32_t i = 0; i < MAX_QUOTAS; i++) {
        if (superBlock->quotaInodeId[i]) {
            return true;
        }
    }
    return false;
}

inline void CheckSegRange(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_, uint32_t sitNumber)
{
    uint32_t endSegno = superBlockInfo_->segmentTable->segmentCount - 1;
    HMFS_ASSERT(0, COMMON_LEVEL, sitNumber <= endSegno);
}

inline void GetCurrentSitPage(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_,
    uint32_t sitNumber, SitBlockData *sitBlk)
{
    uint32_t blockAddr = CurrentSitAddr(superBlockInfo_, sitNumber);
    HMFS_ASSERT(0, COMMON_LEVEL, HmfsIo::GetInstance().DevReadBlock(sitBlk, blockAddr) >= 0);
}

inline SegmentEntry *GetSegEntry(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_, uint32_t sitNumber)
{
    SitInfo *sitInfo = superBlockInfo_->segmentTable->sitInfo;
    return &sitInfo->segEntries[sitNumber];
}

inline int GetDeviceIdx(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, uint32_t sitNumber,
    std::shared_ptr<HmfsConfigData> config)
{
    uint32_t segStartBlkaddr = superBlockInfo->segmentTable->mainBlockAddr + sitNumber * BLOCKS_PER_SEGMENT;
    for (int i = 0; i < config->deviceNumber; i++) {
        if (config->devices[i].startBlockId <= segStartBlkaddr &&
            config->devices[i].endBlockId > segStartBlkaddr) {
            return i;
        }
    }
    return 0;
}

inline int GetZoneIdxFromDev(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, uint32_t sitNumber,
    uint32_t devIdx, std::shared_ptr<HmfsConfigData> config)
{
    uint32_t segStartBlkaddr = START_BLOCK(superBlockInfo, sitNumber);

    return (segStartBlkaddr - config->devices[devIdx].startBlockId) >>
        HmfsCommon::GetInstance().LogBase2(superBlockInfo->segmentsPerSection * superBlockInfo->blocksPerSeg);
}

inline uint32_t GetFreeSegments(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_,
    std::shared_ptr<HmfsConfigData> config)
{
    uint32_t freeSegs = 0;
    uint32_t mainSegments = MAIN_SEGS(superBlockInfo_);
    for (uint32_t i = 0; i < mainSegments; i++) {
        SegmentEntry *sitEntry = GetSegEntry(superBlockInfo_, i);
        if (sitEntry->validBlocks == 0x0 && !IsCurrentSegmentNumber(superBlockInfo_, i) &&
            IsUsableSegment(superBlockInfo_, i, config)) {
            freeSegs++;
        }
    }
    return freeSegs;
}

inline bool isDigit(const std::string &str)
{
    for (char c : str) {
        if (!std::isdigit(c)) {
            return false;
        }
    }
    return true;
}

inline int32_t TestBitLe(uint32_t nr, const uint8_t *addr)
{
    constexpr uint32_t bitsPerByte = 8;
    constexpr uint32_t byteMask = 7;
    return ((1 << (nr & byteMask)) & (addr[nr >> bitsPerByte]));
}

} // namespace Hmfs
} // namespace OHOS

#endif // RESIZE_UTILS_H