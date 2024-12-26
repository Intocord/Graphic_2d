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
#ifndef HMFS_NODE_H
#define HMFS_NODE_H

#include "hmfs_common.h"
#include "hmfs_fs.h"
#include "hmfs_io.h"
#include "hmfs_log.h"
#include "resize_data.h"
#include "securec.h"

namespace OHOS {
namespace Hmfs {
enum {
    COLD_BIT_SHIFT = 0,
    FSYNC_BIT_SHIFT,
    DENT_BIT_SHIFT,
    OFFSET_BIT_SHIFT
};

#define XATTR_NODE_OFFSET    ((((uint32_t)-1) << OFFSET_BIT_SHIFT) >> OFFSET_BIT_SHIFT)

unsigned long CurrentNatAddr(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, uint32_t start, int32_t *pack);
bool IsRecoverableDnode(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, NodeData *nodeBlock);
int32_t LookupNatInJournal(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, uint32_t nodeId, NatEntry *rawNat);
void GetNatEntry(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, uint32_t nodeId, NatEntry *rawNat);
uint32_t GetAddressesPerPage(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo,
    NodeData *nodeBlock, NodeData *inodeBlock);
uint32_t CalculateBlockIndex(uint32_t nodeOffset, NodeData *nodeBlock);

inline int32_t IsInode(NodeData *node)
{
    if (node == nullptr) {
        HMFS_ERROR(0, COMMON_LEVEL, "node is nullptr");
        return -1;
    }
    return ((node)->footer.nodeId == (node)->footer.inodeNumber);
}

inline void NodeInfoFromRawNat(NodeInfo *ni, NatEntry *rawNat)
{
    ni->inodeNumber = LE32_TO_NATIVE(rawNat->inodeNumber);
    ni->blockAddr = LE32_TO_NATIVE(rawNat->blockId);
    ni->version = rawNat->version;
}

inline void GetNodeInfo(std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo, uint32_t nodeId, NodeInfo *ni)
{
    NatEntry rawNat;
    ni->nodeId = nodeId;
    GetNatEntry(superBlockInfo, nodeId, &rawNat);
    NodeInfoFromRawNat(ni, &rawNat);
}

inline uint32_t *BlockAddressInINode(NodeData *node)
{
    if (node == nullptr) {
        return nullptr;
    }
    return node->inode.dataBlocksAddr + HmfsCommon::GetInstance().GetExtraIsize(&node->inode);
}

inline uint32_t *BlockAddressInNode(NodeData *node)
{
    if (node == nullptr) {
        return nullptr;
    }
    return IsInode(node) ? BlockAddressInINode(node) : node->directNode.addr;
}

inline uint32_t DatablockAddr(NodeData *nodePage, uint32_t offset)
{
    if (nodePage == nullptr) {
        return 0;
    }
    uint32_t *addr_array = BlockAddressInNode(nodePage);
    return LE32_TO_NATIVE(addr_array[offset]);
}

inline uint32_t InoOfNode(NodeData *nodeBlock)
{
    if (nodeBlock == nullptr) {
        return 0;
    }
    return LE32_TO_NATIVE(nodeBlock->footer.inodeNumber);
}

inline uint32_t OfsOfNode(NodeData *nodeBlock)
{
    if (nodeBlock == nullptr) {
        return 0;
    }
    unsigned flag = LE32_TO_NATIVE(nodeBlock->footer.flag);
    return flag >> OFFSET_BIT_SHIFT;
}

inline uint64_t GetNodeCheckPointVersion(NodeData *nodeBlock)
{
    if (nodeBlock == nullptr) {
        return 0;
    }
    return LE64_TO_NATIVE(nodeBlock->footer.checkPointVersion);
}

inline unsigned long long GetCheckPointVersion(CheckPointData *checkPoint)
{
    if (checkPoint == nullptr) {
        return 0;
    }
    return LE64_TO_NATIVE(checkPoint->checkPointVersion);
}

inline bool IsSetCheckPointFlags(CheckPointData *checkPoint, uint32_t inputFlag)
{
    if (checkPoint == nullptr) {
        return false;
    }
    uint32_t flag = LE32_TO_NATIVE(checkPoint->checkPointFlags);
    return flag & inputFlag ? 1 : 0;
}

inline uint64_t GetCheckpointCrc(CheckPointData *checkPoint)
{
    if (checkPoint == nullptr) {
        return 0;
    }
    size_t offset = LE32_TO_NATIVE(checkPoint->checksumOffset);
    return LE32_TO_NATIVE(*(reinterpret_cast<uint32_t *>(reinterpret_cast<unsigned char *>(checkPoint) + offset)));
}

inline uint32_t NextBlkAddrOfNode(NodeData *nodeBlock)
{
    if (nodeBlock == nullptr) {
        return 0;
    }
    return LE32_TO_NATIVE(nodeBlock->footer.nextBlockAddr);
}

inline int IsNode(NodeData *nodeBlock, int type)
{
    if (nodeBlock == nullptr) {
        return -1;
    }
    return LE32_TO_NATIVE(nodeBlock->footer.flag) & (1 << type);
}

} // namespace Hmfs
} // namespace OHOS
#endif
