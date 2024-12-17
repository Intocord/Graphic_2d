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

#ifndef OHOS_HMFS_RESIZE_LOAD_H
#define OHOS_HMFS_RESIZE_LOAD_H

#include <iostream>

#include "hmfs_fs.h"
#include "hmfs_log.h"
#include "load_check_point.h"
#include "load_nat.h"
#include "load_sit.h"
#include "load_super_block.h"
#include "resize_data.h"
#include "resize_utils.h"

namespace OHOS {
namespace Hmfs {
class LoadSuperBlock;
class LoadCheckPoint;
class LoadSit;
class LoadNat;
class ResizeLoad {
public:
    ResizeLoad(std::shared_ptr<HmfsConfigData> configData, std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo);
    ~ResizeLoad() = default;
    void InitSuperBlockInfo();
    int32_t HmfsShouldProceed(SuperBlockData *superBlockData, uint32_t flag);
    int32_t UpdateSbFeatures();
    void *GetBitmapPtr(uint32_t flag);
    uint32_t GetStartCpAddr();
    uint32_t GetNextFreeBlockAddr(CurrentSegmentInfo *currentSegment);
    bool HmfsIsValidBlkaddr(uint32_t blkaddr, int32_t type);
    FsyncInodeEntry *GetFsyncInode(struct ListNode *head, uint32_t inodeNumber);
    FsyncInodeEntry *AddFsyncinode(struct ListNode *head, uint32_t inodeNumber);
    int32_t FindFsyncInode(struct ListNode *head);
    int32_t HmfsRaMetaPages(uint32_t start, int32_t numPages, int32_t type);
    int32_t DoRecordFsyncData(NodeData *nodeBlock, uint32_t blkaddr);
    int32_t RecordFsyncData(LoadSit &loadSit);
    int32_t HmfsLoadData();
    void HmfsUnLoadData();
    std::shared_ptr<HmfsConfigData> GetConfig();
    std::shared_ptr<HmfsSuperBlockInfo> GetSuperBlockInfo();

private:
    void InitializeSuperBlockParameters();
    void InitializeDevicePaths();
    void InitializeDeviceSegments();
    void InitializeZonedModel();
    void InitializeSingleDevice();
    void LogSuperBlockInfo();
    int32_t ProcessDataBlocks(NodeData *nodeBlock, uint32_t blockAddr);
    void DelFsyncInode(FsyncInodeEntry *entry);
    int32_t TraverseDnodes(struct ListNode *inodeList);
    void DestroyFsyncDnodes(struct ListNode *head);
    std::shared_ptr<HmfsConfigData> config_ = nullptr;
    std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_ = nullptr;
};
}
}
#endif