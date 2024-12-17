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

#ifndef HMFS_CP_WRITER_H
#define HMFS_CP_WRITER_H

#include <string>
#include <sys/types.h>
#include <memory>

#include "area_formater.h"
#include "hmfs_data.h"
#include "hmfs_command.h"

namespace OHOS {
namespace Hmfs {

union CpOnDisk {
    struct CheckPointData cp;
    uint8_t size[HMFS_BLOCK_SIZE];
};

class HmfsMkfs;
class CpWriter : public HmfsDataAreaFormater {
public:
    CpWriter(HmfsMkfs* mkfs);
    ~CpWriter() = default;

    int32_t Prepare();
    int32_t Write();

private:
    HmfsMkfs* mkfs_;
    std::unique_ptr<CpOnDisk> cp_;
    std::unique_ptr<uint8_t[]> activeSegments_;
    std::unique_ptr<SummaryBlockData> hotNodeSumary_;
    std::unique_ptr<SummaryBlockData> warmColdNodeSumary_;
    std::unique_ptr<uint8_t[]> natBits_;
    std::unique_ptr<uint8_t[]> emptyBlock_;
    uint64_t writeBlockId_ = 0;
    uint32_t natBitmapSize_;
    uint32_t natBitsAreablocks_;

    int32_t InitBasicInfo();
    int32_t ClacCheckSum();
    int32_t PrepareCheckPointData();
    void MakeCheckPointCrc();
    int32_t PrepareActiveSegments();
    int32_t PrepareNodeSummary();
    int32_t PrepareNatBit();
    int32_t PrepareEmptyBlock();
    int32_t WriteCpStruct();
    int32_t WriteCpPayload();
    int32_t WriteActiveSegments();
    int32_t WriteNatBit();
};

} // namespace Hmfs
} // namespace OHOS
#endif
