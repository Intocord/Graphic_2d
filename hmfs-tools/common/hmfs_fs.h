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

#ifndef HMFS_FS_H
#define HMFS_FS_H

#include <string>
#include <sys/types.h>

#include "constant.h"
#include "hmfs_utils.h"
#include "hmfs_quota.h"

namespace OHOS {
namespace Hmfs {
/*
 * super block area, data is writed in little-ending
 */
struct HmfsDevice {
    char path[DEVICE_PATH_MAX_LEN];
    uint32_t segmentCount;
}__attribute__((packed));

struct SuperBlockData {
    uint32_t magicNumber;           /* Magic Number */
    uint16_t majorVersion;        /* Major Version */
    uint16_t minorVersion;        /* Minor Version */
    uint32_t logSectorSize;        /* log2 sector size in bytes */
    uint32_t log2SectorsPerBlock;    /* log2 # of sectors per block */
    uint32_t logBlockSize;        /* log2 block size in bytes */
    uint32_t logBlksPerSeg;        /* log2 # of blocks per segment */
    uint32_t segsPerSection;        /* # of segments per section */
    uint32_t sectionsPerZone;        /* # of sections per zone */
    uint32_t checksumOffset;        /* checksum offset inside super block */
    uint64_t blockCount; /* total # of user blocks */
    uint32_t sectionCount;        /* total # of sections */
    uint32_t segmentCount;        /* total # of segments */
    uint32_t segmentCountInCP;    /* # of segments for checkpoint */
    uint32_t segmentCountInSIT;    /* # of segments for SIT */
    uint32_t segmentCountInNAT;    /* # of segments for NAT */
    uint32_t segmentCountInSSA;    /* # of segments for SSA */
    uint32_t segmentCountInMain;    /* # of segments for main area */
    uint32_t segment0BlockId;     /* start block address of segment 0 */
    uint32_t checkPointBlockId;            /* start block address of checkpoint */
    uint32_t sitBlockId;        /* start block address of SIT */
    uint32_t natBlockId;        /* start block address of NAT */
    uint32_t ssaBlockId;        /* start block address of SSA */
    uint32_t mainBlockId;        /* start block address of main area */
    uint32_t rootInodeId;        /* root inode number */
    uint32_t nodeInodeId;        /* node inode number */
    uint32_t metaInodeId;        /* meta inode number */
    uint8_t uuid[UUID_SIZE];            /* 128-bit uuid for volume */
    uint16_t volumeName[VOLUME_NAME_MAX_LEN];    /* volume name */
    uint32_t coldExtensionCount;        /* # of cold extensions */
    char extensionList[EXTENSION_COUNT_MAX][EXTENSION_LEN_MAX];    /* extension array */
    uint32_t checkPointPayload;
    uint8_t version[VERSION_TOTAL_LEN];    /* the kernel version */
    uint8_t initVersion[VERSION_TOTAL_LEN];    /* the initial kernel version */
    uint32_t features;            /* defined features */
    uint8_t encryptionLevel;        /* versioning level for encryption */
    uint8_t encryptionSalt[ENCRYPTION_SALT_SIZE];    /* Salt used for string2key algorithm */
    HmfsDevice devices[MAX_DEVICE_COUNT];    /* device list */
    uint32_t quotaInodeId[MAX_QUOTAS];    /* quota inode numbers */
    uint8_t hotExtensionCount;        /* # of hot file extension */
    uint16_t encoding;        /* Filename charset encoding */
    uint16_t encodingFlags;    /* Filename charset encoding flags */
    uint8_t stopReason[CP_STOP_REASON_MAX];    /* stop checkpoint reason */
    uint8_t errors[HMFS_MAX_ERRORS];        /* reason of image corrupts */
    uint8_t reserved[258];        /* valid reserved region */
    uint32_t checksum;            /* checksum of superblock */
}__attribute__((packed));

/*
 * SIT
 */
struct SitEntry {
    /* [15:10] : allocation type such as CURSEG_TYPE_XXXX
     * [9:0] : valid block count
     */
    uint16_t usedBlocks;
    uint8_t blockBitmap[SIT_BITMAP_SIZE];     /* bitmap for valid blocks */
    uint64_t modificationTime;           /* segment age for cleaning */
} __attribute__((packed));

struct SitBlockData {
    SitEntry entries[SIT_ENTRIES_PER_BLOCK];
};

/*
 * NAT
 */
struct NatEntry {
    uint8_t version;    /* latest version of cached nat entry */
    uint32_t inodeNumber;   /* inode number */
    uint32_t blockId;   /* block id */
} __attribute__((packed));

struct NatBlockData {
    NatEntry entries[NAT_ENTRIES_PER_BLOCK];
};

/*
 * CP
 */
struct CheckPointData {
    uint64_t checkPointVersion;        /* checkpoint block version number */
    uint64_t userBlockCount;    /* # of user blocks */
    uint64_t validBlockCount;    /* # of valid blocks in main area */
    uint32_t reservedSegmentCount;    /* # of reserved segments for gc */
    uint32_t overprovisionSegmentCount;    /* # of overprovision segments */
    uint32_t freeSegmentCount;    /* # of free segments in main area */

    /* information of current node segments */
    uint32_t curNodeSegNo[HMFS_MAX_ACTIVE_NODE_LOGS];
    uint16_t curNodeBlkOffset[HMFS_MAX_ACTIVE_NODE_LOGS];
    /* information of current data segments */
    uint32_t curDataSegNo[HMFS_MAX_ACTIVE_DATA_LOGS];
    uint16_t curDataBlkOffset[HMFS_MAX_ACTIVE_DATA_LOGS];
    uint32_t checkPointFlags;        /* Flags : umount and journal_present */
    uint32_t checkPointPackBlockCount;    /* total # of one cp pack */
    uint32_t summaryStartBlock;    /* start block number of data summary */
    uint32_t validNodeCount;    /* Total number of valid nodes */
    uint32_t validInodeCount;    /* Total number of valid inodes */
    uint32_t nextFreeNodeId;        /* Next free node number */
    uint32_t sitVersionBitmapSize;    /* Default value 64 */
    uint32_t natVersionBitmapSize; /* Default value 256 */
    uint32_t checksumOffset;        /* checksum offset inside cp block */
    uint64_t mountElapsedTime;        /* mounted time */
    /* allocation type of current segment */
    uint8_t allocType[HMFS_MAX_ACTIVE_LOGS];

    /* SIT and NAT version bitmap */
    uint8_t sitNatVersionBitmap[];
};

/* a summary entry for a 4KB-sized block in a segment */
struct SummaryEntry {
    uint32_t nodeId; /* parent node id */
    struct {
        uint8_t version;    /* node version number */
        uint16_t nodeBlockOffset; /* block index in parent node */
    } __attribute__((packed));
} __attribute__((packed));

struct NatJournalEntry {
    uint32_t nodeId;
    NatEntry natEntry;
} __attribute__((packed));

struct SummaryFooter {
    uint8_t entryType; /* SUM_TYPE_XXX */
    uint32_t checkSum; /* summary checksum */
} __attribute__((packed));

struct NatJournal {
    NatJournalEntry entries[NAT_JOURNAL_ENTRY_COUNT];
    uint8_t reserved[NAT_JOURNAL_RESERVED_COUNT];
};

struct SitJournalEntry {
    uint32_t sitNumber;
    SitEntry sitEntry;
} __attribute__((packed));

struct SatJournal {
    SitJournalEntry entries[SIT_JOURNAL_ENTRY_COUNT];
    uint8_t reserved[SIT_JOURNAL_RESERVED_COUNT];
};

struct ExtraInfo {
    uint64_t totalBytesWritten;
    uint8_t reserved[EXTRA_INFO_RESERVED_SIZE];
} __attribute__((packed));

struct JournalEntry {
    union {
        uint16_t natCount;
        uint16_t sitCount;
    };
    /* spare area is used by NAT or SIT journals or extra info */
    union {
        NatJournal natJournalArray;
        SatJournal sitJournalArray;
        ExtraInfo info;
    };
} __attribute__((packed));

struct SummaryBlockData {
    SummaryEntry entries[ENTRY_COUNT_IN_SUM];
    JournalEntry journal;
    SummaryFooter footer;
};

struct HmfsExtent {
    uint32_t fileOffset;        /* start file offset of the extent */
    uint32_t blkAddr;    /* start block address of the extent */
    uint32_t len;        /* lengh of the extent */
} __attribute__((packed));

struct HmfsInode {
    uint16_t fileMode;            /* file mode */
    uint8_t fileHints;            /* file hints */
    uint8_t inlineFlags;            /* file inline flags */
    uint32_t userId;            /* user ID */
    uint32_t groupId;            /* group ID */
    uint32_t linkCount;            /* links count */
    uint64_t fileSize;            /* file size in bytes */
    uint64_t blockSize;        /* file size in blocks */
    uint64_t accessTime;            /* access time */
    uint64_t changeTime;            /* change time */
    uint64_t modificationTime;            /* modification time */
    uint32_t accessTimeNsec;        /* access time in nano scale */
    uint32_t changeTimeNsec;        /* change time in nano scale */
    uint32_t modificationTimeNsec;        /* modification time in nano scale */
    uint32_t fileVersion;        /* file version (for NFS) */
    union {
        uint32_t directoryDepth;    /* only for directory depth */
        uint16_t gcFailureCount;    /*
                                    * # of gc failures on pinned file.
                                    * only for regular files.
                                    */
    };
    uint32_t xattrNodeId;        /* nodeId to save xattr */
    uint32_t fileAttributes;            /* file attributes */
    uint32_t parentInodeNumber;            /* parent inode number */
    uint32_t fileNameLength;        /* file name length */
    uint8_t fileName[HMFS_NAME_LEN];    /* file name for SPOR */
    uint8_t directoryLevel;        /* dentry_level for large dir */

    HmfsExtent largestExtent;    /* caching a largest extent */

    union {
        struct {
            uint16_t extraInodeSize;    /* extra inode attribute size */
            uint16_t inlineXattrSize;    /* inline xattr size, unit: 4 bytes */
            uint32_t projectId;    /* project id */
            uint32_t inodeChecksum; /* inode meta checksum */
            uint64_t creationTime;    /* creation time */
            uint32_t creationTimeNsec;    /* creation time in nano scale */
            uint64_t compressedBlockCount;    /* # of compressed blocks */
            uint8_t compressionAlgorithm;    /* compress algrithm */
            uint8_t logClusterSize;    /* log of cluster size */
            uint16_t padding;        /* padding */
            uint32_t extraEnd[0];    /* for attribute size calculation */
        } __attribute__((packed));
        uint32_t dataBlocksAddr[ADDR_COUNT_PER_INODE];    /* Pointers to data blocks */
    };
    uint32_t nodeIds[NODE_ID_COUNT];        /* direct(2), indirect(2),
                        double_indirect(1) node id */
} __attribute__((packed));

struct DirectNode {
    uint32_t addr[DEF_ADDRS_PER_BLOCK];    /* array of data block address */
};

struct IndirectNode {
    uint32_t nodeId[NIDS_PER_BLOCK];    /* array of data block address */
};

struct NodeFooter {
    uint32_t nodeId;         /* node id */
    uint32_t inodeNumber;         /* inode nunmber */
    uint32_t flag;        /* include cold/fsync/dentry marks and offset */
    uint64_t checkPointVersion;       /* checkpoint version */
    uint32_t nextBlockAddr; /* next node page block address */
} __attribute__((packed));

struct NodeData {
    /* can be one of three types: inode, direct, and indirect types */
    union {
        HmfsInode inode;
        DirectNode directNode;
        IndirectNode indirectNode;
    };
    NodeFooter footer;
};

struct DirEntry {
    uint32_t hashCode; /* hash code of file name */
    uint32_t inodeNumber;       /* inode number */
    uint16_t nameLength;   /* lengh of file name */
    uint8_t fileType;   /* file type */
} __attribute__((packed));

struct DentryBlock {
    /* validity bitmap for directory entries in each block */
    uint8_t dentryBitmap[DENTRY_BITMAP_SIZE];
    uint8_t reserved[RESERVED_SIZE];
    DirEntry dentry[DENTRY_COUNT_IN_BLOCK];
    uint8_t filename[DENTRY_COUNT_IN_BLOCK][HMFS_SLOT_LEN];
};

static inline uint32_t NatBlockOffset(uint32_t startNodeId)
{
    return startNodeId / NAT_ENTRY_PER_BLOCK;
}

static inline uint16_t GetSitType(SitEntry *rawSit)
{
    return (LE16_TO_NATIVE(rawSit->usedBlocks) & ~SIT_VBLOCKS_MASK) >> SIT_USER_BLOCK_COUNT_SHIFT;
}

static inline uint32_t GET_SIT_VBLOCKS(SitEntry *rawSit)
{
    return (LE16_TO_NATIVE(rawSit->usedBlocks) & SIT_VBLOCKS_MASK);
}
} // namespace Hmfs
} // namespace OHOS
#endif
