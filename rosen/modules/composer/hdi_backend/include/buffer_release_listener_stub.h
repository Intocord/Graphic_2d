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

#ifndef HDI_BACKEND_BUFFER_RELEASE_LISTENER_STUB_H
#define HDI_BACKEND_BUFFER_RELEASE_LISTENER_STUB_H

#include "ibuffer_release_listener.h"
#include <iremote_stub.h>

namespace OHOS {
namespace Rosen {

class BufferReleaseListenerStub : public IRemoteStub<IBufferReleaseListener> {
public:
    int32_t OnRemoteRequest(uint32_t code, MessageParcel& data,
        MessageParcel& reply, MessageOption& option) override;

protected:
    GSError OnBufferReleasedRemote(MessageParcel& data);
    GSError OnBuffersReleasedWithFenceRemote(MessageParcel& data);
};

class BufferReleaseListener : public BufferReleaseListenerStub {
public:

    explicit BufferReleaseListener(OnReleaseFuncWithFence funcWithFence = nullptr);
    ~BufferReleaseListener() override = default;

    GSError OnBufferReleased(
        const sptr<SurfaceBuffer>& buffer,
        const sptr<SyncFence>& fence) override;

    GSError OnBuffersReleasedWithFence(
        const std::vector<sptr<SurfaceBuffer>>& buffers,
        const std::vector<sptr<SyncFence>>& fences) override;

private:
    OnReleaseFuncWithFence funcWithFence_;
    std::mutex mutex_;
};

} // namespace Rosen
} // namespace OHOS

#endif // HDI_BACKEND_BUFFER_RELEASE_LISTENER_STUB_H 