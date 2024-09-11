/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#ifndef RENDER_SERVICE_CLIENT_CORE_COMMON_RS_SPECIAL_LAYER_MANAGER_H
#define RENDER_SERVICE_CLIENT_CORE_COMMON_RS_SPECIAL_LAYER_MANAGER_H

#include "common/rs_common_def.h"
#include "common/rs_macros.h"

namespace OHOS {
namespace Rosen {

enum SpecialLayerType : uint32_t {
    NODe = 0,
    SECURITY = 1 << 1,
    SKIP = 1 << 2,
    PROTECTED = 1 << 3,
    SNAPSHOT_SKIP = 1 << 4,

    SECURITY_EXEMPTION = 1 << 10,
    HAS_SECURITY = 1 << 11,
    HAS_SKIP = 1 << 12,
    HAS_PROTECTED = 1 << 13,
};

class RSSpecialLayerManager {
public:
    RSSpecialLayerManager() = default;
    ~RSSpecialLayerManager() = default;
    RSSpecialLayerManager& operator=(const RSSpecialLayerManager& other) noexcept
    {
        specialLayerType_ = other.specialLayerType_;
        return *this;
    }

    bool IsSecurityLayer();
private:
    uint32_t specialLayerType_;
};

} // namespace Rosen
} // namespace OHOS
#endif // RENDER_SERVICE_CLIENT_CORE_COMMON_RS_SPECIAL_LAYER_MANAGER_H
