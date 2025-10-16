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

#ifndef HGM_RP_CONTEXT_H
#define HGM_RP_CONTEXT_H

#include <set>
#include <unordered_map>
#include "animation/rs_frame_rate_range.h"
#include "hgm_frame_rate_manager.h"
#include "rp_frame_rate_policy.h"
#include "feature/hyper_graphic_manager/hgm_rp_energy.h"
#include "pipeline/rs_render_frame_rate_linker_map.h"
#include "feature/hyper_graphic_manager/hgm_info_parcel.h"

namespace OHOS {
namespace Rosen {
class HgmRPContext {
public:
    HgmRPContext();
    ~HgmRPContext() noexcept = default;

    int32_t InitHgmConfig();
    bool GetIsGameNodeOnTree();

private:
    bool isGameNodeOnTree_ = false;
    std::shared_ptr<PolicyConfigData> configData_;
};
} // namespace OHOS
} // namespace Rosen

#endif // HGM_RP_CONTEXT_H