/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmfs-tools nat
 */

#ifndef HMFS_COMPARE_NAT_H
#define HMFS_COMPARE_NAT_H

#include <memory>
#include <string>
#include <sys/types.h>

#include "compare_data.h"
#include "hmfs_fs.h"

namespace OHOS {
namespace Hmfs {
class CompareNat {
public:
    CompareNat(FsData &srcInfo, FsData &dstInfo) : srcInfo_(srcInfo), dstInfo_(dstInfo)
    {

    }
    ~CompareNat() = default;

    int32_t CompareNatArea();

private:
    int32_t ReadNatArea(FsData &fsInfo);
    int32_t CompareNatBlockData(NatBlockData *srcNat, NatBlockData *dstNat);

    FsData& srcInfo_;
    FsData& dstInfo_;
    uint64_t natBufferSize_ = 0;
};
} // namespace Hmfs
} // namespace OHOS
#endif
