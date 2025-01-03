/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmfs-tools main
 */

#include "compare.h"

int32_t main(int32_t argc, char *argv[])
{
    if (argc < 3) {
        return -1;
    }

    std::string src = argv[1];
    std::string dst = argv[2];
    return OHOS::Hmfs::FsBinaryCompare(src, dst);
}