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

#include "hmfs_common.h"

#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fcntl.h>
#include <fstream>
#include <libgen.h>
#include <mntent.h>
#include <sstream>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/sysmacros.h>
#include <sys/utsname.h>
#include <linux/limits.h>
#include <unistd.h>
#include <unordered_map>

#ifdef _WIN32
#include "windows.h"
#include "winioctl.h"
#endif

#include "securec.h"
#include "hmfs_encoding.h"
#include "hmfs_fs.h"
#include "hmfs_io.h"
#include "hmfs_zoned.h"
#include "hmfs_log.h"

namespace OHOS {
namespace Hmfs {

#if defined(__linux__) && defined(_IO) && !defined(BLKGETSIZE)
#define BLKGETSIZE    _IO(0x12, 96)
#endif

#if defined(__linux__) && defined(_IOR) && !defined(BLKGETSIZE64)
#define BLKGETSIZE64    _IOR(0x12, 114, size_t)
#endif

#if defined(__linux__) && defined(_IO) && !defined(BLKSSZGET)
#define BLKSSZGET    _IO(0x12, 104)
#endif

#ifndef _WIN32 /* O_BINARY is windows-specific flag */
#define O_BINARY 0
#else
#define wchar_t    int
#endif

#ifdef _WIN32
#if (_WIN32_WINNT >= 0x0500)
#define HAVE_GET_FILE_SIZE_EX 1
#endif
#endif

inline uint8_t BitmapFirstByteMask(uint64_t start)
{
    return (0xff << static_cast<uint8_t>((start & (BITS_PER_BYTE - 1))));
}

/*
 * CRC32
 */
#define CRCPOLY_LE 0xedb88320

const uint8_t CRC_BITS = 8;

const double CASE1_CANDIDATE = 10;
const double CASE1_END = 95;
const double CASE1_DIFF = 5;

const double CASE2_CANDIDATE = 0.01;
const double CASE2_END = 10;
const double CASE2_DIFF = 0.01;

const int32_t NUM_COEFFICIENT = 4;

const uint8_t POS_STEP = 16;

const uint32_t SEED1 = 0x67452301;
const uint32_t SEED2 = 0xefcdab89;
const uint32_t SEED3 = 0x98badcfe;
const uint32_t SEED4 = 0x10325476;

const uint8_t NUM_SHIFT = 3;
const uint8_t NUM_MASK = 0x07;
const uint8_t NUM_OFFSET = 4;

const uint8_t VAR_NUM = 2;
const uint8_t VALUE_SHIFT = 8;

const uint8_t HASH_MAX_LEN = 4;
const uint8_t PAD_SHIFT = 16;
const uint8_t DENTRIES_MAX_LEN = 2;

const uint16_t SEGMENT_MAX_COUNT = 256;
const uint8_t CANDIDATE_COEFFICIENT = 2;
const uint16_t KB_TO_BYTES = 1024;

/*
 * bit operations
 */
static const int32_t bitsInByte[256] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8,
};

HmfsCommon& HmfsCommon::GetInstance()
{
    static HmfsCommon instance(CmdParser::GetSingleton().GetCmdConfig());
    return instance;
}

int32_t HmfsCommon::LogBase2(uint32_t num)
{
    if (num <= 0 || (num & (num - 1)) != 0) {
        return -1;
    }

    int ret = 0;
    while (num >>= 1) {
        ret++;
    }
    return ret;
}

int32_t HmfsCommon::GetBitsInByte(unsigned char num)
{
    if (num > UINT8_MAX) {
        return -1;
    }
    return bitsInByte[num];
}

int32_t HmfsCommon::TestAndSetBitLe(uint32_t num, uint8_t *addr)
{
    if (addr == nullptr) {
        return -1;
    }

    addr += num >> NUM_SHIFT;
    int mask = 1 << ((num & 0x07));
    int resVal = mask & *addr;
    *addr |= mask;
    return resVal;
}

int32_t HmfsCommon::TestAndClearBitLe(uint32_t num, uint8_t *addr)
{
    if (addr == nullptr) {
        return -1;
    }
    addr += num >> NUM_SHIFT;
    int mask = 1 << ((num & NUM_MASK));
    int resVal = mask & *addr;
    *addr &= ~mask;
    return resVal;
}

int32_t HmfsCommon::TestBitLe(uint32_t num, const uint8_t *addr)
{
    if (addr == nullptr) {
        return -1;
    }
    return ((1 << (num & NUM_MASK)) & (addr[num >> NUM_SHIFT]));
}

int32_t HmfsCommon::VerifyBit(uint32_t num, const uint8_t *ch)
{
    if (ch == nullptr) {
        return -1;
    }
    uint8_t *addr = const_cast<uint8_t *>(ch);
    addr += (num >> NUM_SHIFT);
    int32_t mask = 1 << (NUM_MASK - (num & NUM_MASK));
    return (mask & *addr) != 0;
}

int32_t HmfsCommon::SetBit(uint32_t num, uint8_t *addr)
{
    if (addr == nullptr) {
        return -1;
    }
    addr += (num >> NUM_SHIFT);
    int32_t mask = 1 << (NUM_MASK - (num & NUM_MASK));
    int32_t ret = mask & *addr;
    *addr |= mask;
    return ret;
}

int32_t HmfsCommon::ClearBit(uint32_t num, uint8_t *addr)
{
    if (addr == nullptr) {
        return -1;
    }
    addr += (num >> NUM_SHIFT);
    int32_t mask = 1 << (NUM_MASK - (num & NUM_MASK));
    int32_t ret = mask & *addr;
    *addr &= ~mask;
    return ret;
}

uint64_t HmfsCommon::FindFirstSet(uint8_t word)
{
    uint64_t num = 0;
    if ((word & 0xf) == 0) {
        num += NUM_OFFSET;
        word >>= NUM_OFFSET;
    }
    if ((word & 0x3) == 0) {
        num += VAR_NUM;
        word >>= VAR_NUM;
    }
    if ((word & 0x1) == 0) {
        num += 1;
    }
    return num;
}

uint64_t HmfsCommon::FindNextBitLeFunc(const uint8_t *addr, uint64_t size, uint64_t start, char invert)
{
    if (size == 0 || start >= size || addr == nullptr) {
        return size;
    }

    uint8_t tmp = addr[start / BITS_PER_BYTE] ^ invert;

    /* Handle 1st word. */
    tmp &= BitmapFirstByteMask(start);
    start = ROUND_DOWN(start, BITS_PER_BYTE);

    while (tmp == 0) {
        start += BITS_PER_BYTE;
        if (start >= size) {
            return size;
        }

        tmp = addr[start / BITS_PER_BYTE] ^ invert;
    }

    return std::min(start + FindFirstSet(tmp), size);
}

uint64_t HmfsCommon::FindNextBitLe(const uint8_t *addr, uint64_t size, uint64_t offset)
{
    return FindNextBitLeFunc(addr, size, offset, 0);
}

uint64_t HmfsCommon::FindNextZeroBitL(const uint8_t *addr, uint64_t size, uint64_t offset)
{
    return FindNextBitLeFunc(addr, size, offset, 0xff);
}

bool HmfsCommon::HasExtraIsize(HmfsInode *inode)
{
    if (inode == nullptr) {
        return false;
    }
    return (inode->inlineFlags & static_cast<uint8_t>(HmfsExtType::HMFS_EXTRA_ATTR));
}

int32_t HmfsCommon::GetExtraIsize(HmfsInode *inode)
{
    if (inode == nullptr) {
        return 0;
    }
    if (HasExtraIsize(inode)) {
        return LE16_TO_NATIVE(inode->extraInodeSize) / sizeof(uint32_t);
    }
    return 0;
}

int32_t HmfsCommon::GetInlineXattrAddrs(HmfsInode *inode)
{
    if (inode == nullptr) {
        return 0;
    }
    if (cfgPara_.features & HMFS_FEATURE_FLEXIBLE_INLINE_XATTR) {
        return LE16_TO_NATIVE(inode->inlineXattrSize);
    } else if (inode->inlineFlags & static_cast<uint8_t>(HmfsExtType::HMFS_INLINE_XATTR) ||
        inode->inlineFlags & static_cast<uint8_t>(HmfsExtType::HMFS_INLINE_DENTRY)) {
        return DEFAULT_INLINE_XATTR_ADDRS;
    } else {
        return 0;
    }
}

uint32_t HmfsCommon::AddrsPerInode(HmfsInode *inode)
{
    if (inode == nullptr) {
        return 0;
    }
    uint32_t addrs = CUR_ADDRS_PER_INODE(inode) - GetInlineXattrAddrs(inode);

    if (!LINUX_S_ISREG(LE16_TO_NATIVE(inode->fileMode)) ||
        !(LE32_TO_NATIVE(inode->fileAttributes) & HMFS_COMPR_FL)) {
        return addrs;
    }
    return AlignDown(addrs, 1 << inode->logClusterSize);
}

uint32_t HmfsCommon::AddrsPerBlock(HmfsInode *inode)
{
    if (inode == nullptr) {
        return 0;
    }
    if (!LINUX_S_ISREG(LE16_TO_NATIVE(inode->fileMode)) ||
        !(LE32_TO_NATIVE(inode->fileAttributes) & HMFS_COMPR_FL)) {
        return DEF_ADDRS_PER_BLOCK;
    }
    return AlignDown(DEF_ADDRS_PER_BLOCK, 1 << inode->logClusterSize);
}

uint32_t HmfsCommon::GetMaxFileOffset(HmfsInode *inode)
{
    if (!LINUX_S_ISREG(LE16_TO_NATIVE(inode->fileMode)) ||
        !(LE32_TO_NATIVE(inode->fileAttributes) & HMFS_COMPR_FL)) {
        return LE64_TO_NATIVE(inode->fileSize);
    }
    return AlignUp(LE64_TO_NATIVE(inode->fileSize), 1 << inode->logClusterSize);
}

uint32_t HmfsCommon::CalculateCrc32(uint32_t crc, void *buf, size_t len)
{
    if (buf == nullptr) {
        return 0;
    }
    unsigned char *pos = static_cast<unsigned char*>(buf);
    while (len--) {
        crc ^= *pos++;
        for (uint8_t i = 0; i < CRC_BITS; i++) {
            crc = (crc >> 1) ^ ((crc & 1) ? CRCPOLY_LE : 0);
        }
    }
    return crc;
}

int32_t HmfsCommon::CheckCrcValid(uint32_t blkCrc, void *buf, size_t len)
{
    if (buf == nullptr) {
        return -1;
    }
    uint32_t calCrc = CalculateCrc32(HMFS_MAGIC_NUMBER, buf, len);
    if (calCrc != blkCrc) {
        HMFS_OUTPUT(0, "CRC validation failed: calCrc = %u, blkCrc = %u buff_size = 0x%x\n",
            calCrc, blkCrc, len);
        return -1;
    }
    return 0;
}

uint32_t HmfsCommon::GetInodeChksum(NodeData *node, uint32_t crcSeed)
{
    if (node == nullptr) {
        return 0;
    }
    HmfsInode *inode = &node->inode;
    uint32_t inodeNum = node->footer.inodeNumber;
    uint32_t generation = inode->fileVersion;
    uint32_t dummyCs = 0;
    uint32_t offset = offsetof(HmfsInode, inodeChecksum);
    uint32_t csSize = sizeof(dummyCs);

    uint32_t chksum = CalculateCrc32(crcSeed, reinterpret_cast<uint8_t *>(&inodeNum), sizeof(inodeNum));
    uint32_t checksumSeed = CalculateCrc32(chksum, reinterpret_cast<uint8_t *>(&generation), sizeof(generation));

    chksum = CalculateCrc32(checksumSeed, reinterpret_cast<uint8_t *>(inode), offset);
    chksum = CalculateCrc32(chksum, reinterpret_cast<uint8_t *>(&dummyCs), csSize);
    offset += csSize;
    chksum = CalculateCrc32(chksum, reinterpret_cast<uint8_t *>(inode) + offset, HMFS_BLOCK_SIZE - offset);
    return chksum;
}

uint32_t HmfsCommon::GetCheckpointChksum(CheckPointData *chkPoint)
{
    if (chkPoint == nullptr) {
        return 0;
    }
    uint32_t chksumOffset = LE32_TO_NATIVE(chkPoint->checksumOffset);

    uint32_t chksum = CalculateCrc32(HMFS_MAGIC_NUMBER, chkPoint, chksumOffset);
    if (chksumOffset < CP_CHECKSUM_OFFSET) {
        chksumOffset += sizeof(chksum);
        chksum = CalculateCrc32(chksum, reinterpret_cast<uint8_t *>(chkPoint) + chksumOffset,
            HMFS_BLOCK_SIZE - chksumOffset);
    }
    return chksum;
}

uint32_t HmfsCommon::CalcExtraIsize(void)
{
    uint32_t size = offsetof(HmfsInode, projectId);
    if (cfgPara_.features & HMFS_FEATURE_FLEXIBLE_INLINE_XATTR) {
        size = offsetof(HmfsInode, projectId);
    }
    if (cfgPara_.features & HMFS_FEATURE_PRJQUOTA) {
        size = offsetof(HmfsInode, inodeChecksum);
    }
    if (cfgPara_.features & HMFS_FEATURE_INODE_CHKSUM) {
        size = offsetof(HmfsInode, creationTime);
    }
    if (cfgPara_.features & HMFS_FEATURE_INODE_CRTIME) {
        size = offsetof(HmfsInode, compressedBlockCount);
    }
    if (cfgPara_.features & HMFS_FEATURE_COMPRESSION) {
        size = offsetof(HmfsInode, extraEnd);
    }
    return size - HMFS_EXTRA_ISIZE_OFFSET;
}

void HmfsCommon::InitQfInode(NodeData *rawNode, uint32_t inodeId, time_t mtime)
{
    if (rawNode == nullptr) {
        return;
    }

    SetLeValue(rawNode->footer.nodeId, inodeId);
    rawNode->footer.inodeNumber = rawNode->footer.nodeId;
    rawNode->footer.checkPointVersion = NATIVE_TO_LE64(1);
    rawNode->inode.fileMode = NATIVE_TO_LE16(S_IFREG | S_IRUSR | S_IWUSR);
    rawNode->inode.linkCount = NATIVE_TO_LE32(1);
    rawNode->inode.userId = NATIVE_TO_LE32(cfgPara_.rootUid);
    rawNode->inode.groupId = NATIVE_TO_LE32(cfgPara_.rootGid);
    rawNode->inode.fileSize = NATIVE_TO_LE64(KB_TO_BYTES * 6);
    rawNode->inode.blockSize = NATIVE_TO_LE64(1);
    rawNode->inode.accessTime = NATIVE_TO_LE32(mtime);
    rawNode->inode.accessTimeNsec = 0;
    rawNode->inode.changeTime = NATIVE_TO_LE32(mtime);
    rawNode->inode.changeTimeNsec = 0;
    rawNode->inode.modificationTime = NATIVE_TO_LE32(mtime);
    rawNode->inode.modificationTimeNsec = 0;
    rawNode->inode.fileVersion = 0;
    rawNode->inode.xattrNodeId = 0;
    rawNode->inode.fileAttributes = FS_IMMUTABLE_FL;
    rawNode->inode.directoryDepth = NATIVE_TO_LE32(0);
    rawNode->inode.directoryLevel = 0;

    if (cfgPara_.features & HMFS_FEATURE_EXTRA_ATTR) {
        rawNode->inode.inlineFlags = static_cast<uint8_t>(HmfsExtType::HMFS_EXTRA_ATTR);
        rawNode->inode.extraInodeSize = NATIVE_TO_LE16(CalcExtraIsize());
    }

    if (cfgPara_.features & HMFS_FEATURE_PRJQUOTA) {
        rawNode->inode.projectId = NATIVE_TO_LE32(DEFAULT_PROJECT_ID);
    }

    rawNode->inode.largestExtent.fileOffset = 0;
    rawNode->inode.largestExtent.blkAddr = 0;
    rawNode->inode.largestExtent.len = 0;
}

int32_t HmfsCommon::WriteInode(NodeData *inode, uint64_t blkaddr, uint32_t crcSeed)
{
    if (inode == nullptr) {
        return -1;
    }
    if (cfgPara_.features & HMFS_FEATURE_INODE_CHKSUM) {
        inode->inode.inodeChecksum = NATIVE_TO_LE32(GetInodeChksum(inode, crcSeed));
    }
    return HmfsIo::GetInstance().DevWriteBlock(inode, blkaddr);
}

int32_t HmfsCommon::ReadKernelVersionFromDev(const std::string& path, char* buf, size_t len)
{
    std::ifstream file(path, std::ifstream::in);
    if (!file || buf == nullptr) {
        HMFS_INFO("%s not exist or buf is null", path.c_str());
        return -1;
    }

    file.read(buf, len);
    for (size_t i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            buf[i] = 0;
            break;
        }
    }

    return 0;
}

int32_t HmfsCommon::ReadKernelVersion(char *version, size_t len)
{
    if (version == nullptr || len <= VERSION_TIMESTAMP_LEN) {
        return -1;
    }
    size_t copyLen = len - VERSION_TIMESTAMP_LEN;

    if (ReadKernelVersionFromDev("/proc/version", version, len) == 0) {
        return 0;
    }

    struct utsname buf;
    if (uname(&buf)) {
        HMFS_ERROR("Failed to get uname.");
        return -1;
    }
    return snprintf_s(version, len, copyLen, "%s", buf.release);
}

void HmfsCommon::GetKernelVersion(uint8_t *version)
{
    uint32_t i = 0;
    for (i = 0; i < VERSION_STRING_LEN; i++) {
        if (version[i] == '\n') {
            break;
        }
    }
    if (memset_s(version + i, VERSION_TOTAL_LEN + 1 - i, 0, VERSION_TOTAL_LEN + 1 - i) != EOK) {
        HMFS_ERROR("Failed to set the version using memset.");
    }
}

bool HmfsCommon::KernelVersionOver(uint32_t minMajor, uint32_t minMinor)
{
    uint32_t major, minor;
    struct utsname uts;

    if ((uname(&uts) != 0) || (sscanf_s(uts.release, "%u.%u", &major, &minor) != VAR_NUM)) {
        return false;
    }

    if (major > minMajor) {
        return true;
    }

    if (major == minMajor && minor >= minMinor) {
        return true;
    }
    return false;
}

#ifdef __linux__
int32_t HmfsCommon::IsPowerOf2(unsigned long n)
{
    return (n != 0 && ((n & (n - 1)) == 0));
}
#endif

std::vector<std::string> HmfsCommon::SplitStringList(const std::string &srcString, char delimiter)
{
    std::vector<std::string> list;
    std::stringstream strStream(srcString);
    std::string subString;
    while (std::getline(strStream, subString, delimiter)) {
        size_t start = subString.find_first_not_of(" ");
        if (start == std::string::npos) {
            continue;
        }
        size_t end = subString.find_last_not_of(" ");
        list.emplace_back(subString.substr(start, end - start + 1));
    }
    return list;
}

double HmfsCommon::GetBestOverProvision(SuperBlockData *superBlock)
{
    double reserved;
    double overprovision;
    double candidate;
    double end;
    double diff;
    double space;
    double maxOvp = 0;
    double maxSpace = 0;
    uint32_t usableSegs = HmfsZoned::GetInstance().HmfsGetUsableSegments(superBlock);

    if (GetLeValue(superBlock->segmentCountInMain) < SEGMENT_MAX_COUNT) {
        candidate = CASE1_CANDIDATE;
        end = CASE1_END;
        diff = CASE1_DIFF;
    } else {
        candidate = CASE2_CANDIDATE;
        end = CASE2_END;
        diff = CASE2_DIFF;
    }

    for (; candidate <= end; candidate += diff) {
        reserved = (CANDIDATE_COEFFICIENT * (PERCENT_TIMES / candidate + 1) + 6) *
                RountUp(usableSegs, GetLeValue(superBlock->sectionCount));
        overprovision = (usableSegs - reserved) * candidate / PERCENT_TIMES;
        space = usableSegs - reserved - overprovision;
        if (maxSpace < space) {
            maxSpace = space;
            maxOvp = candidate;
        }
    }
    return maxOvp;
}


#define DELTA 0x9E3779B9
static void TeaTransform(uint32_t buf[4], uint32_t const in[])
{
    if (buf == nullptr || in == nullptr) {
        return;
    }
    uint32_t sum = 0;
    uint32_t b0 = buf[0];
    uint32_t b1 = buf[1];
    uint32_t a = in[0];
    uint32_t b = in[1];
    uint32_t c = in[2];
    uint32_t d = in[3];
    int num = 16;

    do {
        sum += DELTA;
        b0 += ((b1 << NUM_OFFSET) + a) ^ (b1 + sum) ^ ((b1 >> 5) + b);
        b1 += ((b0 << NUM_OFFSET) + c) ^ (b0 + sum) ^ ((b0 >> 5) + d);
    } while (--num);

    buf[0] += b0;
    buf[1] += b1;
}

static void Str2Hashbuf(const unsigned char *msg, int len, uint32_t *buf, int num)
{
    if (msg == nullptr || buf == nullptr) {
        return;
    }
    unsigned pad = static_cast<uint32_t>(len) | (static_cast<uint32_t>(len) << 8);
    pad |= pad << PAD_SHIFT;

    unsigned val = pad;
    if (len > num * NUM_COEFFICIENT) {
        len = num * NUM_COEFFICIENT;
    }

    for (int i = 0; i < len; i++) {
        if ((i % NUM_COEFFICIENT) == 0) {
            val = pad;
        }
        val = msg[i] + (val << VALUE_SHIFT);
        if ((i % NUM_COEFFICIENT) == NUM_SHIFT) {
            *buf++ = val;
            val = pad;
            num--;
        }
    }
    if (--num >= 0) {
        *buf++ = val;
    }
    while (--num >= 0) {
        *buf++ = pad;
    }
}

static uint32_t ExecDentryHashFunc(const unsigned char *name, int len)
{
    /* special hash codes for special dentries */
    if (name == nullptr || ((len <= DENTRIES_MAX_LEN) && (name[0] == '.') &&
        (name[1] == '.' || name[1] == '\0'))) {
        return 0;
    }

    uint32_t hash;
    uint32_t hashRes;
    const unsigned char *pos;
    uint32_t in[8];
    uint32_t buf[4];

    /* Initialize the default seed for the hash checksum functions */
    buf[0] = SEED1;
    buf[1] = SEED2;
    buf[2] = SEED3;
    buf[3] = SEED4;

    pos = name;
    while (1) {
        Str2Hashbuf(pos, len, in, HASH_MAX_LEN);
        TeaTransform(buf, in);
        pos += POS_STEP;
        if (len <= POS_STEP) {
            break;
        }
        len -= POS_STEP;
    }
    hash = buf[0];

    hashRes = NATIVE_TO_LE32(hash & ~HMFS_HASH_COL_BIT);
    return hashRes;
}

uint32_t HmfsCommon::ExecDentryHash(int32_t encoding, int32_t casefolded, const unsigned char *name, size_t len)
{
    bool isNeedEncoding = IsNeedEncoding(encoding);
    if (!isNeedEncoding) {
        return ExecDentryHashFunc(name, len);
    }

    if (len != 0 && casefolded != 0) {
        auto buff = std::make_unique<unsigned char[]>(HMFS_NAME_LEN);
        if (!buff) {
            return -ENOMEM;
        }
        int dlen = CaseFold(name, len, buff.get(), HMFS_NAME_LEN);
        if (dlen <= 0) {
            return ExecDentryHashFunc(name, len);
        }
        return ExecDentryHashFunc(buff.get(), dlen);
    }
    return ExecDentryHashFunc(name, len);
}

} // namespace Hmfs
} // namespace OHOS