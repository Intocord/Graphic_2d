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

#include "utils/object_helper.h"
#include "utils/log.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

std::shared_ptr<Object> ObjectHelper::CreateObject(Parcel& parcel, int32_t type, int32_t subType, int32_t depth)
{
    static constexpr int32_t MAX_NESTING_DEPTH = 64; // Prevent stack overflow from malicious nesting
    if (depth >= MAX_NESTING_DEPTH) {
        LOGE("ObjectHelper::CreateObject, maximum nesting depth exceeded: depth=%d, type=%d, subType=%d",
             depth, type, subType);
        return nullptr;
    }
    
    uint64_t key = (static_cast<uint64_t>(type) << 32) | subType;
    auto it = funcMap_.find(key);
    if (it != funcMap_.end()) {
        return it->second(parcel, depth + 1);
    }
    
    LOGE("ObjectHelper::CreateObject, no factory function found for type=%d, subType=%d, depth=%d",
         type, subType, depth);
    return nullptr;
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS