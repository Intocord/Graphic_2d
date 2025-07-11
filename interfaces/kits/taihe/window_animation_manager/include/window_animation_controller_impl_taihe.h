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

#ifndef INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_CONTROLLER_IMPL_TAIHE_H
#define INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_CONTROLLER_IMPL_TAIHE_H

#include "ohos.animation.windowAnimationManager.impl.hpp"
#include "ohos.animation.windowAnimationManager.proj.hpp"
#include "rs_window_animation_log.h"
#include "taihe/runtime.hpp"

namespace OHOS {
namespace Rosen {

using namespace taihe;
using namespace ohos::animation::windowAnimationManager;

class WindowAnimationControllerImpl : public RefBase {
public:
    WindowAnimationControllerImpl()
    {
        // Don't forget to implement the constructor.
    }

    ~WindowAnimationControllerImpl() = default;

    void OnStartAppFromLauncher(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        WALOGD("Window animation controller on start app.");
        TH_THROW(std::runtime_error, "onStartAppFromLauncher not implemented");
    }

    void OnStartAppFromRecent(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        TH_THROW(std::runtime_error, "onStartAppFromRecent not implemented");
    }

    void OnStartAppFromOther(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        TH_THROW(std::runtime_error, "onStartAppFromOther not implemented");
    }

    void OnAppTransition(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {}

    virtual void OnAppTransition(const sptr<RSWindowAnimationTarget>& from, const sptr<RSWindowAnimationTarget>& to,
        const sptr<RSIWindowAnimationFinishedCallback>& finishedCallback) = 0;

    void OnMinimizeWindow(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        TH_THROW(std::runtime_error, "onMinimizeWindow not implemented");
    }

    void OnCloseWindow(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        TH_THROW(std::runtime_error, "onCloseWindow not implemented");
    }

    void OnScreenUnlock(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        TH_THROW(std::runtime_error, "onScreenUnlock not implemented");
    }

    void OnWindowAnimationTargetsUpdate(
        weak::WindowAnimationTarget startingWindowTarget, weak::WindowAnimationFinishedCallback finishCallback)
    {
        TH_THROW(std::runtime_error, "onWindowAnimationTargetsUpdate not implemented");
    }
};

} // namespace Rosen
} // namespace OHOS

#endif // INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_CONTROLLER_IMPL_TAIHE_H