/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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
import windowAnimationManager from "./@ohos.animation.windowAnimationManager"

class WindowAnimationControllerImpl implements windowAnimationManager.WindowAnimationController
{
  onStartAppFromLauncher(startingWindowTarget: windowAnimationManager.WindowAnimationTarget,
    finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onStartAppFromLauncher')
  }
  onStartAppFromRecent(startingWindowTarget: windowAnimationManager.WindowAnimationTarget,
    finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onStartAppFromRecent')
  }
  onStartAppFromOther(startingWindowTarget: windowAnimationManager.WindowAnimationTarget,
    finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onStartAppFromOther')
  }
  onAppTransition(fromWindowTarget: windowAnimationManager.WindowAnimationTarget,
    toWindowTarget: windowAnimationManager.WindowAnimationTarget,
    finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onAppTransition')
  }
  onMinimizeWindow(minimizingWindowTarget: windowAnimationManager.WindowAnimationTarget,
    finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onMinimizeWindow')
  }
  onCloseWindow(closingWindowTarget: windowAnimationManager.WindowAnimationTarget,
    finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onCloseWindow')
  }
  onScreenUnlock(finishCallback: windowAnimationManager.WindowAnimationFinishedCallback): void
  {
    console.log('ANIRSWindowAnimation:ets:onScreenUnlock');
    finishCallback.onAnimationFinish();
  }
  onWindowAnimationTargetsUpdate(fullScreenWindowTarget: windowAnimationManager.WindowAnimationTarget,
    floatingWindowTargets: Array<windowAnimationManager.WindowAnimationTarget>): void
  {
    console.log('ANIRSWindowAnimation:ets:onWindowAnimationTargetsUpdate')
  }
}

function main() {
  let controller = new WindowAnimationControllerImpl();
  windowAnimationManager.setController(controller);
}
