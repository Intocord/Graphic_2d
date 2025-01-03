/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmfs-tools compare
 */

#ifndef HMFS_COMPARE_H
#define HMFS_COMPARE_H

#include <memory>
#include <string>
#include <sys/types.h>

#include "compare_data.h"
#include "hmfs_fs.h"

namespace OHOS {
namespace Hmfs {

int32_t FsBinaryCompare(const std::string &src, const std::string &dst);

} // namespace Hmfs
} // namespace OHOS
#endif
