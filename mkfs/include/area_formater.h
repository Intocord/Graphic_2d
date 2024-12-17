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

#ifndef HMFS_AREA_FORMATER_H
#define HMFS_AREA_FORMATER_H

#include <string>
#include <sys/types.h>

namespace OHOS {
namespace Hmfs {

class HmfsDataAreaFormater {
public:
    virtual ~HmfsDataAreaFormater() = default;

    virtual int32_t Prepare() = 0;
    virtual int32_t Write() = 0;
};

} // namespace Hmfs
} // namespace OHOS
#endif
