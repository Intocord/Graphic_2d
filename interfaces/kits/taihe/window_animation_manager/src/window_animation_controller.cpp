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

#include <rs_window_animation_log.h>

#include "accesstoken_kit.h"
#include "ipc_skeleton.h"
#include "rs_trace.h"
#include "window_animation_controller_taihe.h"

namespace OHOS {
namespace Rosen {

bool RSWindowAnimationController::IsSystemApp()
{
    uint64_t tokenId = OHOS::IPCSkeleton::GetCallingFullTokenID();
    return Security::AccessToken::AccessTokenKit::IsSystemAppByFullTokenID(tokenId);
}

void RSWindowAnimationController::OnStartApp(StartingAppType type,
    const sptr<RSWindowAnimationTarget>& startingWindowTarget,
    const sptr<RSIWindowAnimationFinishedCallback>& finishedCallback)
{
    WALOGD("Window animation controller on start app.");
    wptr<RSWindowAnimationController> controllerWptr = this;
    auto task = [controllerWptr, type, startingWindowTarget, finishedCallback]() {
        RS_TRACE_NAME("RSWindowAnimationController::OnStartApp");
        auto controllerSptr = controllerWptr.promote();
        if (controllerSptr == nullptr) {
            WALOGE("Controller is null!");
            return;
        }
        if (!IsSystemApp()) {
            WALOGE("OnStartApp is not system app, not call js function.");
            return;
        }
        controllerSptr->HandleOnStartApp(type, startingWindowTarget, finishedCallback);
    };

    if (handler_ == nullptr) {
        WALOGE("Window animation controller on start app error, handler is nullptr.");
        return;
    }
    handler_->PostTask(task);
}

void RSWindowAnimationController::HandleOnStartApp(StartingAppType type,
    const sptr<RSWindowAnimationTarget>& startingWindowTarget,
    const sptr<RSIWindowAnimationFinishedCallback>& finishedCallback)
{
    WALOGD("Handle on start app.");
    if (controllerImpl_ == nullptr) {
        WALOGE("HandleOnStartApp controllerImpl_ is nullptr");
        return;
    }

    // switch (type) {
    //     case StartingAppType::FROM_LAUNCHER:
    //     // WindowAnimationController::OnStartAppFromLauncher(startingWindowTarget, finishedCallback);
    //         controllerImpl_->OnStartAppFromLauncher(startingWindowTarget, finishedCallback);
    //         break;
    //     case StartingAppType::FROM_RECENT:
    //         controllerImpl_->OnStartAppFromRecent(startingWindowTarget, finishedCallback);
    //         break;
    //     case StartingAppType::FROM_OTHER:
    //         controllerImpl_->OnStartAppFromOther(startingWindowTarget, finishedCallback);
    //         break;
    //     default:
    //         WALOGE("Unknow starting app type.");
    //         break;
    // }
}

} // namespace Rosen
} // namespace OHOS
