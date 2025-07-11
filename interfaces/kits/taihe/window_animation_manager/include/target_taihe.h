/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#ifndef INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_MANAGER_INCLUDE_TARGET_TAIHE_H
#define INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_MANAGER_INCLUDE_TARGET_TAIHE_H

#include "ohos.animation.windowAnimationManager.impl.hpp"
#include "ohos.animation.windowAnimationManager.proj.hpp"
#include "rrect_taihe.h"
#include "rs_window_animation_target.h"
#include "taihe/runtime.hpp"

namespace OHOS {
namespace Rosen {

using namespace taihe;
using namespace ohos::animation::windowAnimationManager;
class WindowAnimationTargetImpl {
public:
    WindowAnimationTargetImpl() {}

    int64_t GetImplPtr()
    {
        return reinterpret_cast<uintptr_t>(this);
    }

    string GetBundleName()
    {
        return target_.bundleName_;
    }

    string GetAbilityName()
    {
        return target_.abilityName_;
    }

    ohos::animation::windowAnimationManager::RRect GetWindowBounds()
    {
        return rrect_;
    }

    int32_t GetMissionId()
    {
        return target_.missionId_;
    }

    uint32_t GetWindowId()
    {
        return target_.windowId_;
    }

private:
    RSWindowAnimationTarget target_;
    ohos::animation::windowAnimationManager::RRect rrect_ =
        taihe::make_holder<RRectImpl, ohos::animation::windowAnimationManager::RRect>();
};

} // namespace Rosen
} // namespace OHOS

#endif // INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_MANAGER_INCLUDE_TARGET_TAIHE_H