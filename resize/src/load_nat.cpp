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

#include "load_nat.h"

#include <clocale>
#include <cstdbool>
#include <ctime>

#include "device_manager.h"
#include "hmfs_common.h"
#include "node.h"

namespace OHOS {
namespace Hmfs {
LoadNat::LoadNat(ResizeLoad *loadPtr) : load_(loadPtr)
{
    config_ = load_->GetConfig();
    superBlockInfo_ = load_->GetSuperBlockInfo();
}

int32_t LoadNat::InitNidBitmapBegin()
{
    NodeAddressTable *nat = superBlockInfo_->nodeAddrTable;
    int nidBitmapSize = (nat->maxNodeId + BITS_PER_BYTE - 1) / BITS_PER_BYTE;
    CurrentSegmentInfo *currentSegment = static_cast<CurrentSegmentInfo *>(
        superBlockInfo_->segmentTable->currentSegmentArray + CURSEG_DATA_HOT);
    SummaryBlockData *sum = currentSegment->summaryBlockData;
    JournalEntry *journal = &sum->journal;

    nat->nodeIdBitmap = static_cast<uint8_t *>(calloc(nidBitmapSize, 1));
    if (!nat->nodeIdBitmap) {
        return -ENOMEM;
    }
    HmfsCommon::GetInstance().SetBit(0, nat->nodeIdBitmap);
    uint16_t natCount = LE16_TO_NATIVE(journal->natCount);
    if (natCount > NAT_JOURNAL_ENTRY_COUNT) {
        HMFS_ERROR(0, config_->debugLevel, "\tError: hmfs_init_nid_bitmap truncate natCount(%u) "
            "to NAT_JOURNAL_ENTRY_COUNT(%zu)", natCount, NAT_JOURNAL_ENTRY_COUNT);
        journal->natCount = NATIVE_TO_LE16(NAT_JOURNAL_ENTRY_COUNT);
        config_->fixOn = 1;
    }

    for (int32_t i = 0; i < natCount; i++) {
        uint32_t addr = LE32_TO_NATIVE(journal->natJournalArray.entries[i].natEntry.blockId);
        if (!IsValidBlkAddr(superBlockInfo_, addr)) {
            HMFS_ERROR(0, config_->debugLevel, "\tError: hmfs_init_nid_bitmap: addr(%u) is invalid!!!", addr);
            journal->natCount = NATIVE_TO_LE16(i);
            config_->fixOn = 1;
            continue;
        }

        uint32_t nodeId = LE32_TO_NATIVE(journal->natJournalArray.entries[i].nodeId);
        if (!IsValidNid(superBlockInfo_, nodeId)) {
            HMFS_ERROR(0, config_->debugLevel, "\tError: hmfs_init_nid_bitmap: nodeId(%u) is invalid!!!", nodeId);
            journal->natCount = NATIVE_TO_LE16(i);
            config_->fixOn = 1;
            continue;
        }
        if (addr != NULL_ADDR)
            HmfsCommon::GetInstance().SetBit(nodeId, nat->nodeIdBitmap);
    }
    return SUCCESS_CODE;
}

int32_t LoadNat::InitNodeManager()
{
    SuperBlockData *superBlockData = superBlockInfo_->rawSuper;
    CheckPointData *checkPointData = superBlockInfo_->checkPointData;
    NodeAddressTable *nat = superBlockInfo_->nodeAddrTable;
    nat->natBlockddr = GetLeValue(superBlockData->natBlockId);
    uint32_t natSegs = GetLeValue(superBlockData->segmentCountInNAT) >> 1;
    nat->natBlocks = natSegs << GetLeValue(superBlockData->logBlksPerSeg);
    nat->maxNodeId = NAT_ENTRY_PER_BLOCK * nat->natBlocks;
    nat->fileCount = 0;
    nat->natCount = 0;
    nat->initScanNodeId = GetLeValue(checkPointData->nextFreeNodeId);
    nat->nextScanNodeId = GetLeValue(checkPointData->nextFreeNodeId);

    nat->bitmapSize = GetBitmapSize(superBlockInfo_, static_cast<int32_t>(BitmapType::NAT_BITMAP));

    nat->natBitmap = static_cast<uint8_t *>(malloc(nat->bitmapSize));
    if (nat->natBitmap == nullptr) {
        return -ENOMEM;
    }
    unsigned char *versionBitmap = reinterpret_cast<unsigned char *>(
        load_->GetBitmapPtr(static_cast<uint32_t>(BitmapType::NAT_BITMAP)));
    if (versionBitmap == nullptr) {
        return -EFAULT;
    }
    int ret = memcpy_s(nat->natBitmap, nat->bitmapSize, versionBitmap, nat->bitmapSize);
    HMFS_CHECK_ONLY_LOG(0, config_->debugLevel, ret == 0, "Failed to copy version bitmap");
    return InitNidBitmapBegin();
}

int32_t LoadNat::BuildNodeManager()
{
    HMFS_DEBUG(0, config_->debugLevel, "Enter BuildNodeManager");
    superBlockInfo_->nodeAddrTable = static_cast<NodeAddressTable *>(malloc(sizeof(NodeAddressTable)));
    if (superBlockInfo_->nodeAddrTable == nullptr) {
        return -ENOMEM;
    }
    int32_t err = InitNodeManager();
    if (err != SUCCESS_CODE) {
        return err;
    }
    return SUCCESS_CODE;
}

int32_t LoadNat::HmfsLateInitNidBitmap()
{
    HMFS_DEBUG(0, config_->debugLevel, "Enter HmfsLateInitNidBitmap");
    NodeAddressTable *nat = superBlockInfo_->nodeAddrTable;
    uint32_t startBlk;
    if (!(config_->func == CmdFunc::SLOAD || config_->func == CmdFunc::FSCK)) {
        return SUCCESS_CODE;
    }
    auto buf = std::make_unique<uint8_t[]>(HMFS_BLOCK_SIZE);
    NatBlockData *natBlock = reinterpret_cast<NatBlockData *>(buf.get());
    load_->HmfsRaMetaPages(0, NatBlockOffset(nat->maxNodeId), static_cast<int32_t>(MetaType::META_NAT));
    for (uint32_t nodeId = 0; nodeId < nat->maxNodeId; nodeId++) {
        if (!(nodeId % NAT_ENTRY_PER_BLOCK)) {
            startBlk = CurrentNatAddr(superBlockInfo_, nodeId, nullptr);
            int32_t ret = HmfsIo::GetInstance().DevReadBlock(natBlock, startBlk);
            HMFS_ASSERT(0, config_->debugLevel, ret >= 0);
        }
        if (natBlock->entries[nodeId % NAT_ENTRY_PER_BLOCK].blockId) {
            HmfsCommon::GetInstance().SetBit(nodeId, nat->nodeIdBitmap);
        }
    }
    return SUCCESS_CODE;
}
} // namespace Hmfs
} // namespace OHOS
