/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmfs-tools sit
 */

#ifndef HMFS_COMPARE_SIT_H
#define HMFS_COMPARE_SIT_H

#include <memory>
#include <string>
#include <sys/types.h>

#include "compare_data.h"
#include "hmfs_fs.h"

namespace OHOS {
namespace Hmfs {
class CompareSit {
public:
    CompareSit(FsData &srcInfo, FsData &dstInfo) : srcInfo_(srcInfo), dstInfo_(dstInfo)
    {
    }
    ~CompareSit() = default;

    int32_t CompareSitArea();

private:
    int32_t ReadSitArea(FsData &fsInfo);

    FsData& srcInfo_;
    FsData& dstInfo_;
};


} // namespace Hmfs
} // namespace OHOS
#endif
