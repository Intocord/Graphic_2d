/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmfs-tools super block
 */

#ifndef HMFS_SUPER_BLOCK_H
#define HMFS_SUPER_BLOCK_H

#include <memory>
#include <string>
#include <sys/types.h>

#include "compare_data.h"
#include "hmfs_fs.h"

namespace OHOS {
namespace Hmfs {
int32_t CompareSuperBlockArea(FsData &srcInfo, FsData &dstInfo);
int32_t GetSuperBlockData(FsData &fsInfo);
int32_t CompareSuperBlockData(SuperBlockData *srcSuperBlock, SuperBlockData *dstSuperBlock);
} // namespace Hmfs
} // namespace OHOS
#endif
