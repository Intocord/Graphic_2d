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
#include "hmfs_io.h"

#include <algorithm>
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#ifdef HAVE_MNTENT_H
#include <mntent.h>
#endif
#include <inttypes.h>
#include <securec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#ifdef HAVE_SYS_STAT_H
#include <sys/stat.h>
#endif
#ifdef HAVE_SYS_MOUNT_H
#include <sys/mount.h>
#endif
#ifdef HAVE_SYS_IOCTL_H
#include <sys/ioctl.h>
#endif
#ifdef HAVE_LINUX_HDREG_H
#include <linux/hdreg.h>
#endif
#ifdef HAVE_SPARSE_SPARSE_H
#include <sparse/sparse.h>
#endif
#include <unistd.h>

#include "hmfs_utils.h"
#include "device_manager.h"

#ifndef _LARGEFILE64_SOURCE
#define _LARGEFILE64_SOURCE
#endif

namespace OHOS::Hmfs {
#define MIN_NUM_CACHE_ENTRY  1024L
#define MAX_MAX_HASH_COLLISION  16

#define MAX_CHUNK_SIZE        (1 * 1024 * 1024 * 1024ULL)
#define MAX_CHUNK_COUNT        (MAX_CHUNK_SIZE / HMFS_BLOCK_SIZE)

#ifndef HAVE_LSEEK64
static inline off64_t lseek64(int fd, uint64_t offset, int set)
{
    return lseek(fd, offset, set);
}
#endif

static int GetDeviceFd(uint64_t *offset)
{
    uint64_t blockAddr = *offset >> HMFS_BLKSIZE_BITS;
    for (uint32_t i = 0; i < DeviceManager::GetInstance().GetDeviceCount(); i++) {
        DeviceInfo *deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(i);
        if (deviceInfo == nullptr) {
            HMFS_DEBUG("failed to get device info by id %zu", i);
            continue;
        }

        if ((deviceInfo->startBlkId <= blockAddr) && (deviceInfo->endBlkId >= blockAddr)) {
            *offset -= deviceInfo->startBlkId << HMFS_BLKSIZE_BITS;
            return deviceInfo->fd;
        }
    }

    return -1;
}

Dcache& Dcache::GetInstance()
{
    static Dcache instance;
    return instance;
}

// void Dcache::DcachePrintStatistics(void)
// {
//     long useCnt = 0;
//     for (long i = 0; i < dcacheConfig_.numCacheEntry; i++) {
//         if (dcacheValid_[i]) {
//             ++useCnt;
//         }
//     }

//     /*
//     *  c: number of cache entries
//     *  u: used entries
//     *  RA: number of read access blocks
//     *  CH: cache hit
//     *  CM: cache miss
//     *  Repl: read cache replaced
//     */
//     HMFS_INFO("\nc, u, RA, CH, CM, Repl=\n");
//     HMFS_INFO("%ld %ld %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
//             dcacheConfig_.numCacheEntry,
//             useCnt,
//             dcacheReadAccess_,
//             dcacheReadHit_,
//             dcacheReadMiss_,
//             dcacheReadReplace_);
// }

void Dcache::DcacheRelease()
{
    if (!dcacheInitialized_) {
        return;
    }

    dcacheInitialized_ = false;

    if (dcacheBlk_ != nullptr) {
        delete(dcacheBlk_);
    }
    if (dcacheLastused_ != nullptr) {
        delete(dcacheLastused_);
    }
    if (dcacheBuf_ != nullptr) {
        delete(dcacheBuf_);
    }
    if (dcacheValid_ != nullptr) {
        delete(dcacheValid_);
    }

    dcacheConfig_.numCacheEntry = 0;
    dcacheBlk_ = nullptr;
    dcacheLastused_ = nullptr;
    dcacheBuf_ = nullptr;
    dcacheValid_ = nullptr;
}

int Dcache::DcacheAllocAll(long n)
{
    if (n <= 0) {
        return -1;
    }
    if ((dcacheBlk_ = new off64_t[n]) == nullptr ||
        (dcacheLastused_ = new uint64_t[n]) == nullptr ||
        (dcacheBuf_ = new char[HMFS_BLOCK_SIZE * n]) == nullptr ||
        (dcacheValid_ = new bool[n]) == nullptr) {
        DcacheRelease();
        return -1;
    }
    dcacheConfig_.numCacheEntry = n;
    return 0;
}

void Dcache::DcacheRelocateInit(void)
{
    uint32_t n0 = (sizeof(dcacheRelocateOffset0_) / sizeof(dcacheRelocateOffset0_[0]));
    uint32_t n = (sizeof(dcacheRelocateOffset_) / sizeof(dcacheRelocateOffset_[0]));
    if (n0 != n) {
        HMFS_INFO("dcacheRelocateOffset0_ and dcacheRelocateOffset_ size mismatch\n");
    }

    for (uint32_t i = 0; i < n && i < dcacheConfig_.maxHashCollision; i++) {
        if (labs(dcacheRelocateOffset0_[i]) > dcacheConfig_.numCacheEntry / 2) {
            dcacheConfig_.maxHashCollision = i;
            break;
        }
        dcacheRelocateOffset_[i] = dcacheConfig_.numCacheEntry + dcacheRelocateOffset0_[i];
    }
}

void Dcache::DcacheInit(void)
{
    DcacheRelease();

    long n = std::max(MIN_NUM_CACHE_ENTRY, dcacheConfig_.numCacheEntry);
    Dcache& instance = Dcache::GetInstance();

    /* halve alloc size until alloc succeed, or min cache reached */
    while (instance.DcacheAllocAll(n) != 0 && n != MIN_NUM_CACHE_ENTRY) {
        n = std::max(MIN_NUM_CACHE_ENTRY, n/2);
    }

    /* must be the last: data dependent on numCacheEntry */
    instance.DcacheRelocateInit();
    dcacheInitialized_ = true;

    if (!dcacheExitRegistered_) {
        dcacheExitRegistered_ = true;
        std::atexit(Dcache::DcacheRelease);
    }

    dcacheReadAccess_ = 0;
    dcacheReadHit_ = 0;
    dcacheReadMiss_ = 0;
    dcacheReadReplace_ = 0;
}

inline char *Dcache::DcacheAddr(long entry)
{
    return dcacheBuf_ + HMFS_BLOCK_SIZE * entry;
}

/* relocate on (n+1)-th collision */
inline long Dcache::DcacheRelocate(long entry, int n)
{
    return (entry + dcacheRelocateOffset_[n]) % dcacheConfig_.numCacheEntry;
}

long Dcache::DcacheFind(off64_t block)
{
    long min = dcacheConfig_.numCacheEntry;
    unsigned max = dcacheConfig_.maxHashCollision;
    long entry, leastUsed, target;
    unsigned index;

    if (min <= 0) {
        return 0;
    }
    target = leastUsed = entry = block % min; /* simple modulo hash */

    for (index = 0; index < max; index++) {
        if (!dcacheValid_[target] || dcacheBlk_[target] == block) {
            return target;
        }
        if (dcacheLastused_[target] < dcacheLastused_[leastUsed]) {
            leastUsed = target;
        }
        target = DcacheRelocate(entry, index);
    }
    return leastUsed;
}

/* Physical read into cache */
int Dcache::DcacheIoRead(int fd, long entry, off64_t offset, off64_t block)
{
    if (pread64(fd, dcacheBuf_ + entry * HMFS_BLOCK_SIZE, HMFS_BLOCK_SIZE, offset) < 0) {
        HMFS_ERROR("\n Failed to read\n");
        return -1;
    }
    dcacheLastused_[entry] = ++dcacheUsetick_;
    dcacheValid_[entry] = true;
    dcacheBlk_[entry] = block;
    return 0;
}

/*
 *  - Note: Read/Write are not symmetric:
 *       For read, we need to do it block by block, due to the cache nature:
 *           some blocks may be cached, and others don't.
 *       For write, since we always do a write-thru, we can join all writes into one,
 *       and write it once at the caller.  This function updates the cache for write, but
 *       not the do a physical write.  The caller is responsible for the physical write.
 *  - Note: We concentrate read/write together, due to the fact of similar structure to find
 *          the relavant cache entries
 *  - Return values:
 *       0: success
 *       1: cache not available (uninitialized)
 *      -1: error
 */
int Dcache::DcacheUpdateRw(int fd, void *buf, off64_t offset, size_t byteCount, bool isWrite)
{
    HMFS_CHECK(buf != nullptr, return -1, "Buf is nullptr");
    int ret = 0;
    if (!dcacheInitialized_) {
        DcacheInit();
    }
    if (!dcacheInitialized_) {
        return 1;
    }

    off64_t block = offset / HMFS_BLOCK_SIZE;
    int addrInBlock = offset % HMFS_BLOCK_SIZE;
    off64_t start = block * HMFS_BLOCK_SIZE;

    while (byteCount != 0) {
        size_t curSize = std::min(byteCount, (size_t)(HMFS_BLOCK_SIZE - addrInBlock));
        long entry = DcacheFind(block);
        if (!isWrite) {
            ++dcacheReadAccess_;
        }

        if (dcacheValid_[entry] && dcacheBlk_[entry] == block) {
            if (isWrite) {
                ret = memcpy_s(DcacheAddr(entry) + addrInBlock, curSize, buf, curSize);
                HMFS_CHECK(ret == 0, return -1, "Failed to copy cache");
            } else {
                ++dcacheReadHit_;
            }
        } else {
            if (!isWrite) {
                ++dcacheReadMiss_;
                if (dcacheValid_[entry]) {
                    ++dcacheReadReplace_;
                }
                ret = DcacheIoRead(fd, entry, start, block); // read: physical I/O read into cache
                HMFS_CHECK_ONLY_EXPER(!ret, return ret);
            }
        }

        if (!isWrite) {
            ret = memcpy_s(buf, curSize, DcacheAddr(entry) + addrInBlock, curSize);
            HMFS_CHECK(ret == 0, return -1, "Failed to copy cache");
        }

        ++block;
        buf = (uint8_t *)buf + curSize;
        start += HMFS_BLOCK_SIZE;
        byteCount -= curSize;
        addrInBlock = 0;
    }
    return ret;
}

/*
 * DcacheUpdateCache() just update cache, won't do physical I/O.
 * Thus even no error, we need normal non-cache I/O for actual write
 *
 * return value: 1: cache not available
 *               0: success, -1: I/O error
 */
int Dcache::DcacheUpdateCache(int fd, void *buf, off64_t offset, size_t count)
{
    return DcacheUpdateRw(fd, buf, offset, count, true);
}

/* handles read into cache + read into buffer  */
int Dcache::DcacheRead(int fd, void *buf, off64_t offset, size_t count)
{
    return DcacheUpdateRw(fd, buf, offset, count, false);
}

std::unique_ptr<HmfsIo> HmfsIo::instance_ = nullptr;
void HmfsIo::CreateInstance(CmdConfig &cfgPara)
{
    if (instance_ == nullptr) {
        instance_ = std::make_unique<HmfsIo>(cfgPara);
    }
}

HmfsIo& HmfsIo::GetInstance()
{
    return *instance_.get();
}

int HmfsIo::DevRead(void *buf, uint64_t offset, size_t len)
{
    HMFS_CHECK(buf != nullptr, return -1, "Buf is nullptr");
    if (cmdPara_.sparseMode) {
        return SparseReadBlk(offset / HMFS_BLOCK_SIZE, len / HMFS_BLOCK_SIZE, buf);
    }

    int fd = GetDeviceFd(&offset);
    if (fd < 0) {
        return fd;
    }

    /* err = 1: cache not available, fall back to non-cache R/W
     * err = 0: success
     * err=-1: I/O error
    */
    int err = Dcache::GetInstance().DcacheRead(fd, buf, (off64_t)offset, len);
    if (err <= 0) {
        return err;
    }
    if (pread64(fd, buf, len, offset) < 0) {
        return -1;
    }
    return 0;
}

int HmfsIo::DevReadAhead(uint64_t offset)
{
    int fd = GetDeviceFd(&offset);
    if (fd < 0)
        return fd;

    return 0;
}

int HmfsIo::DevWrite(void *buf, uint64_t offset, size_t len)
{
    HMFS_CHECK(buf != nullptr, return -1, "Buf is nullptr");

    if (cmdPara_.sparseMode) {
        return SparseWriteBlk(offset / HMFS_BLOCK_SIZE, len / HMFS_BLOCK_SIZE, buf);
    }

    int fd = GetDeviceFd(&offset);
    if (fd < 0) {
        HMFS_DEBUG("failed to GetDeviceFd offset = %" PRIu64 "", offset);
        return fd;
    }

    /*
    * DcacheUpdateCache() just update cache, won't do I/O.
    * Thus even no error, we need normal non-cache I/O for actual write
    */
    if (Dcache::GetInstance().DcacheUpdateCache(fd, buf, (off64_t)offset, len) < 0) {
        HMFS_DEBUG("failed to DcacheUpdateCache");
        return -1;
    }

    if (pwrite64(fd, buf, len, offset) < 0) {
        HMFS_DEBUG("failed to pwrite64 offset = %" PRIu64 ", len = %zu, buf = %p, error = %s",
            offset, len, buf, strerror(errno));
        return -1;
    }
    return 0;
}

int HmfsIo::DevWriteBlock(void *buf, uint64_t blockAddr)
{
    return DevWrite(buf, blockAddr << HMFS_BLKSIZE_BITS, HMFS_BLOCK_SIZE);
}

int HmfsIo::DevFill(void *buf, uint64_t offset, size_t len)
{
    HMFS_CHECK(buf != nullptr, return -1, "Buf is nullptr");
    if (cmdPara_.sparseMode) {
        return SparseWriteZeroedBlk(offset / HMFS_BLOCK_SIZE, len / HMFS_BLOCK_SIZE);
    }

    int fd = GetDeviceFd(&offset);
    if (fd < 0) {
        return fd;
    }

    /* Only allow fill to zero */
    if (*((uint8_t*)buf)) {
        return -1;
    }

    if (pwrite64(fd, buf, len, offset) < 0) {
        return -1;
    }
    return 0;
}

int HmfsIo::DevFillBlock(void *buf, uint64_t blockAddr)
{
    return DevFill(buf, blockAddr << HMFS_BLKSIZE_BITS, HMFS_BLOCK_SIZE);
}

int HmfsIo::DevReadBlock(void *buf, uint64_t blockAddr)
{
    return DevRead(buf, blockAddr << HMFS_BLKSIZE_BITS, HMFS_BLOCK_SIZE);
}

int HmfsIo::DevReadaBlock(uint64_t blockAddr)
{
    return DevReadAhead(blockAddr << HMFS_BLKSIZE_BITS);
}

#ifdef HAVE_SPARSE_SPARSE_H
int HmfsIo::SparseReadBlk(uint64_t block, int count, void *buf)
{
    HMFS_CHECK(buf != nullprt, return -1, "Buf is nullptr");
    char *out = buf;
    uint64_t curBlock;

    int ret = 0;
    for (int i = 0; i < count; ++i) {
        curBlock = block + i;
        if (blocks_[curBlock]) {
            ret = memcpy_s(out + (i * HMFS_BLOCK_SIZE), HMFS_BLOCK_SIZE, blocks_[curBlock], HMFS_BLOCK_SIZE);
            HMFS_CHECK(ret == 0, return -1, "Failed to copy out");
        } else if (blocks_) {
            auto result = memset_s(out + (i * HMFS_BLOCK_SIZE), HMFS_BLOCK_SIZE, 0, HMFS_BLOCK_SIZE);
            HMFS_CHECK(result == EOK, return -1, "Failed to memset out");
        }
    }
    return ret;
}

int HmfsIo::SparseWriteBlk(uint64_t block, int count, const void *buf)
{
    HMFS_CHECK(buf != nullprt, return -1, "Buf is nullptr");
    uint64_t curBlock;
    const char *tmpBuf = buf;

    int ret = 0;
    for (int i = 0; i < count; ++i) {
        curBlock = block + i;
        if (blocks_[curBlock] == zeroedBlock_) {
            blocks_[curBlock] = nullptr;
        }
        if (blocks_[curBlock] == nullptr) {
            blocks_[curBlock] = calloc(1, HMFS_BLOCK_SIZE);
            if (blocks_[curBlock]  == nullptr) {
                return -ENOMEM;
            }
        }
        ret = memcpy_s(blocks_[curBlock], HMFS_BLOCK_SIZE, tmpBuf + (i * HMFS_BLOCK_SIZE), HMFS_BLOCK_SIZE);
        HMFS_CHECK(ret == 0, return -1, "Failed to copy block");
    }
    return ret;
}

int HmfsIo::SparseWriteZeroedBlk(uint64_t block, int count)
{
    uint64_t curBlock;
    for (int i = 0; i < count; ++i) {
        curBlock = block + i;
        if (blocks_[curBlock]) {
            continue;
        }
        blocks_[curBlock] = zeroedBlock_;
    }
    return 0;
}

static int SparseImportSegment(const void *data, int len, unsigned int block, unsigned int nrBlock)
{
    /* Ignore chunk headers, only write the data */
    if (nrBlock == 0 || len % HMFS_BLOCK_SIZE) {
        return 0;
    }

    return HmfsIo::GetInstance().SparseWriteBlk(block, nrBlock, data);
}

int HmfsIo::SparseMergeBlocks(uint64_t start, uint64_t num, int zero)
{
    if (zero) {
        blocks_[start] = nullptr;
        return sparse_file_add_fill(sparseFile_, 0x0, HMFS_BLOCK_SIZE * num, start);
    }

    char *buf = calloc(num, HMFS_BLOCK_SIZE);
    if (buf == nullptr) {
        fprintf(stderr, "failed to alloc %llu\n", (unsigned long long)num * HMFS_BLOCK_SIZE);
        return -ENOMEM;
    }

    int ret = 0;
    for (uint64_t i = 0; i < num; i++) {
        ret = memcpy_s(buf + i * HMFS_BLOCK_SIZE, HMFS_BLOCK_SIZE, blocks_[start + i], HMFS_BLOCK_SIZE);
        HMFS_CHECK(ret == 0, return -1, "Failed to copy block");
        free(blocks_[start + i]);
        blocks_[start + i] = nullptr;
    }

    /* free_sparse_blocks will release this buf. */
    blocks_[start] = buf;

    return sparse_file_add_data(sparseFile_, blocks_[start], HMFS_BLOCK_SIZE * num, start);
}
#else
int HmfsIo::SparseReadBlk(uint64_t block, int count, void *buf)
{
    return 0;
}

int HmfsIo::SparseWriteBlk(uint64_t block, int count, const void *buf)
{
    return 0;
}

int HmfsIo::SparseWriteZeroedBlk(uint64_t block, int count)
{
    return 0;
}
#endif

int HmfsIo::HmfsFsyncDevice()
{
#ifdef HAVE_FSYNC
    for (uint32_t id = 0; id < DeviceManager::GetInstance().GetDeviceCount(); id++) {
        DeviceInfo* deviceInfo = DeviceManager::GetInstance().GetDeviceInfo(id);
        if (deviceInfo != nullptr) {
            if (fsync(deviceInfo->fd) < 0) {
                HMFS_ERROR("failed to do fsync for %s.", deviceInfo->path.c_str());
                return -1;
            }
        }
    }
#endif
    return 0;
}

int HmfsIo::HmfsInitSparseFile()
{
#ifdef HAVE_SPARSE_SPARSE_H
    if (cmdPara_.func == CmdFunc::MKFS) {
        sparseFile_ = sparse_file_new(HMFS_BLOCK_SIZE, cmdPara_.deviceSize);
        if (sparseFile_ == nullptr) {
            return -1;
        }
    } else {
        sparseFile_ = sparse_file_import(cmdPara_.devices[0].fd, true, false);
        if (sparseFile_ == nullptr) {
            return -1;
        }
        cmdPara_.deviceSize = sparse_file_len(sparseFile_, 0, 0);
        cmdPara_.deviceSize &= (~((uint64_t)(HMFS_BLOCK_SIZE - 1)));
    }

    if (sparse_file_block_size(sparseFile_) != HMFS_BLOCK_SIZE) {
        HMFS_ERROR("Corrupted sparse file\n");
        return -1;
    }
    blocksCount_ = cmdPara_.deviceSize / HMFS_BLOCK_SIZE;
    blocks_ = calloc(blocksCount_, sizeof(char *));
    if (blocks_ == nullptr) {
        HMFS_ERROR("Calloc Failed for blocks!!!\n");
        return -1;
    }

    zeroedBlock_ = calloc(1, HMFS_BLOCK_SIZE);
    if (zeroedBlock_ == nullptr) {
        HMFS_ERROR("Calloc Failed for zeroed block!!!\n");
        return -1;
    }

    return sparse_file_foreach_chunk(sparseFile_, true, false, SparseImportSegment, nullptr);
#else
    HMFS_ERROR("Sparse mode is not supported.");
    return -1;
#endif
}

void HmfsIo::HmfsReleaseSparseResource()
{
#ifdef HAVE_SPARSE_SPARSE_H
    if (cmdPara_.sparseMode) {
        if (sparseFile_ != nullptr) {
            sparse_file_destroy(sparseFile_);
            sparseFile_ = nullptr;
        }
        for (int j = 0; j < blocksCount_; j++) {
            free(blocks_[j]);
        }
        free(blocks_);
        blocks_ = nullptr;
        free(zeroedBlock_);
        zeroedBlock_ = nullptr;
    }
#endif
}

void HmfsIo::HmfsFinalizeDeviceSparse(int &ret)
{
#ifdef HAVE_SPARSE_SPARSE_H
    if (!cmdPara_.sparseMode) {
        return;
    }

    int64_t chunkStart = (blocks_[0] == nullptr) ? -1 : 0;
    DeviceInfo* device = DeviceManager::GetInstance().GetDeviceInfo(0);
    if (device == nullptr) {
        return;
    }

    if (cmdPara_.func != CmdFunc::MKFS) {
        sparse_file_destroy(sparseFile_);
        ret = ftruncate(device->fd, 0);
        CHECK_RETUREN(ret);
        lseek(device->fd, 0, SEEK_SET);
        sparseFile_ = sparse_file_new(HMFS_BLOCK_SIZE, cmdPara_.deviceSize);
    }

    for (uint64_t j = 0; j < blocksCount_; ++j) {
        if (chunkStart != -1) {
            if (j - chunkStart >= MAX_CHUNK_COUNT) {
                ret = SparseMergeBlocks(chunkStart, j - chunkStart, 0);
                CHECK_RETUREN(ret);
                chunkStart = -1;
            }
        }

        if (chunkStart == -1) {
            if (blocks_[j] == nullptr) {
                continue;
            }

            if (blocks_[j] == zeroedBlock) {
                ret = SparseMergeBlocks(j, 1, 1);
                CHECK_RETUREN(ret);
            } else {
                chunkStart = j;
            }
        } else {
            if (blocks_[j] && blocks_[j] != zeroedBlock) {
                continue;
            }

            ret = SparseMergeBlocks(chunkStart, j - chunkStart, 0);
            CHECK_RETUREN(ret);

            if (blocks_[j] == zeroedBlock) {
                ret = SparseMergeBlocks(j, 1, 1);
                CHECK_RETUREN(ret);
            }
            chunkStart = -1;
        }
    }
    if (chunkStart != -1) {
        ret = SparseMergeBlocks(chunkStart, blocksCount_ - chunkStart, 0);
        CHECK_RETUREN(ret);
    }

    sparse_file_write(sparseFile_, device->fd, /*gzip*/0, /*sparse*/1, /*crc*/0);
    HmfsReleaseSparseResource();
#endif
}

int HmfsIo::HmfsFinalizeDevice()
{
    int ret = 0;
    HmfsFinalizeDeviceSparse(ret);

    for (uint32_t id = 0; id < DeviceManager::GetInstance().GetDeviceCount(); id++) {
        DeviceInfo* device = DeviceManager::GetInstance().GetDeviceInfo(id);
        if (device == nullptr) {
            continue;
        }

#ifdef HAVE_FSYNC
        ret = fsync(device->fd);
        if (ret < 0) {
            HMFS_ERROR("Could not conduct fsync.");
            break;
        }
#endif
        ret = close(device->fd);
        if (ret < 0) {
            HMFS_ERROR("Failed to close device file.");
            break;
        }
    }

    return ret;
}
} // namespace HMFS