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

#ifndef HGM_INTERFACE_H
#define HGM_INTERFACE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "hgm_command.h"

namespace OHOS::Rosen {
class IHgmSafeVoter {
public:
    IHgmSafeVoter() = default;
    virtual ~IHgmSafeVoter() = default;

    virtual bool CheckPidValid(pid_t pid, bool onlyCheckForegroundApp = false) = 0;
    virtual std::unordered_map<pid_t, std::pair<int32_t, std::string>> GetForegroundPidApp() const = 0;
    virtual std::vector<std::string> GetPackages() const = 0;
    virtual PolicyConfigData::ScreenSetting GetScreenSetting() const = 0;
    virtual void SetDisableSafeVoteValue(bool disableSafeVote) = 0
};
} // namespace OHOS::Rosen
#endif // HGM_INTERFACE_H