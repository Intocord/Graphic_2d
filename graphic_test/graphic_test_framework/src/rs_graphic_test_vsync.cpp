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

#include "rs_graphic_test_vsync.h"

#include <chrono>
#include <iostream>
#include <sys/time.h>

#include "rs_graphic_test_utils.h"

namespace OHOS {
namespace Rosen {
RSGraphicTestVsync::~RSGraphicTestVsync()
{
    {
        std::unique_lock lock(mutex_);
        isExit_ = true;
        running_ = true;
        cv_.notify_all();
    }
    if (vsyncThread_) {
        std::cout << "RSGraphicTestVsync vsyncThread_->join()\n";
        vsyncThread_->join();
    }
}

void RSGraphicTestVsync::Init()
{
    if (vsyncThread_ == nullptr) {
        auto func = std::bind(&RSGraphicTestVsync::VsyncThreadMain, this);
        vsyncThread_ = std::make_unique<std::thread>(func);
    }
}

void RSGraphicTestVsync::Start()
{
    std::unique_lock lock(mutex_);
    running_ = true;
    cv_.notify_all();
}

void RSGraphicTestVsync::Stop()
{
    std::unique_lock lock(mutex_);
    running_ = false;
    cv_.notify_all();
}

void RSGraphicTestVsync::SetVsyncCallback(VsyncCallback callback)
{
    std::unique_lock lock(mutex_);
    vsyncCallback_ = callback;
}

void RSGraphicTestVsync::VsyncThreadMain()
{
    while (!isExit_) {
        {
            std::unique_lock lock(mutex_);
            while (!running_) {
                cv_.wait(lock);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(ANIMATION_VSYNC_TIME_MS));
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        int64_t now = ts.tv_sec * SEC_TO_NANOSEC + ts.tv_nsec;
        VsyncCallback vsyncCallbackTmp = nullptr;
        {
            std::unique_lock lock(mutex_);
            vsyncCallbackTmp = vsyncCallback_;
        }
        if (vsyncCallbackTmp) {
            vsyncCallbackTmp(now, 0);
        }
    }
}
} // namespace Rosen
} // namespace OHOS