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

#ifndef OHOS_HMFS_RESIZE_LOAD_CP_H
#define OHOS_HMFS_RESIZE_LOAD_CP_H

#include <iostream>
#include "hmfs_fs.h"
#include "hmfs_utils.h"
#include "resize_data.h"
#include "resize_utils.h"
#include "resize_load.h"

namespace OHOS {
namespace Hmfs {
class ResizeLoad;
class ResizeLoadCp {
public:
    ResizeLoadCp(ResizeLoad *loadPtr);
    ~ResizeLoadCp() = default;
    int32_t verifyCpchecksum(struct CheckPointData *cpData);
    void *GetCheckpoint(uint32_t cpStartBlkId);
    void *ValidateCheckpoint(uint32_t cpStartBlkId, unsigned long long *version);
    int32_t GetAvailCheckpoint();
    int32_t HmfsCheckCheckPoint();
    int32_t HmfsLoadCpData();
private:
    ResizeLoad *load_;
    std::shared_ptr<HmfsConfigData> config_; /** config */
    std::shared_ptr<HmfsSbInfo> sbInfo_; /** sbi */
};
}
}
#endif
