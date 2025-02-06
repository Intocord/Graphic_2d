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

#ifndef RS_GRAPHIC_TEST_VSYNC_H
#define RS_GRAPHIC_TEST_VSYNC_H

#include "platform/drawing/rs_vsync_client.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>

namespace OHOS {
namespace Rosen {
class RSGraphicTestVsync : public RSVsyncClient {
public:
    RSGraphicTestVsync() = default;
    ~RSGraphicTestVsync() override;

    void RequestNextVsync() override {};
    void SetVsyncCallback(VsyncCallback callback) override;

    void Init();
    void Start();
    void Stop();
private:
    void VsyncThreadMain();

    VsyncCallback vsyncCallback_ = nullptr;
    std::unique_ptr<std::thread> vsyncThread_ = nullptr;
    bool running_ {false};
    bool isExit_ {false};
    std::mutex mutex_;
    std::condition_variable cv_;
};
} // namespace Rosen
} // namespace OHOS

#endif