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

#ifndef LOAD_SIT_H
#define LOAD_SIT_H

#include <iostream>

#include "hmfs_fs.h"
#include "hmfs_log.h"
#include "resize_data.h"
#include "resize_load.h"
#include "resize_utils.h"

namespace OHOS {
namespace Hmfs {
class ResizeLoad;
class LoadSit {
public:
    LoadSit(ResizeLoad *loadPtr);
    ~LoadSit() = default;
    bool IsSyncDataRecord();
    int32_t BuildSitInfo();
    uint32_t GetStartSumBlock();
    uint32_t GetSummaryBlockAddr(int32_t base, int32_t type);
    void ReadCompactSummaries();
    void RestoreNodeSummary(uint32_t sitNumber, SummaryBlockData *summaryBlock);
    void ReadNormalSummaries(int32_t type);
    void UpdateCurSegSummaries();
    int32_t BuildCurSegment();
    int32_t BuildSegmentBegin();
    int32_t BuildSitEntries();
    void InsideSegInfoFromRawSit(SegmentEntry *sitEntry, SitEntry *rawSit);
    void SegInfoFromRawSit(SegmentEntry *sitEntry, SitEntry *rawSit);
    void CheckBlockCount(uint32_t sitNumber, SitEntry *rawSit);
    int32_t LateBuildSegmentManager();

private:
    int32_t InitializeSitInfo(SitInfo *sitInfo, uint32_t mainSegments);
    ResizeLoad *load_ = nullptr;
    std::shared_ptr<HmfsConfigData> config_ = nullptr;
    std::shared_ptr<HmfsSuperBlockInfo> superBlockInfo_ = nullptr;
};
} // namespace Hmfs
} // namespace OHOS
#endif // LOAD_SIT_H
