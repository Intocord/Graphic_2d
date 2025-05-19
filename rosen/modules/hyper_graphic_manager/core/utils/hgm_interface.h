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
 
 #include <functional>
 #include <memory>
 #include <string>
 #include <vector>
 
 #include "variable_frame_rate/rs_variable_frame_rate.h"
 
 namespace OHOS::Rosen {
 class IHgmVote {
 public:
     IHgmVote() = default;
     virtual ~IHgmVote() = default;
     virtual bool DeliverVote(pid_t pid, const EventInfo& eventInfo) = 0;
 };
 
 class IHgmSafeVoter {
 public:
     IHgmSafeVoter() = default;
     virtual ~IHgmSafeVoter() = default;
     virtual bool CheckPidValid(pid_t pid, bool onlyCheckForegroundApp) = 0;
 };
 } // namespace OHOS::Rosen
 #endif // HGM_INTERFACE_H