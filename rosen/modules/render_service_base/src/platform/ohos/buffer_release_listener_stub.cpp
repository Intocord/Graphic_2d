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

#include "transaction/buffer_release_listener_stub.h"
#include "buffer_utils.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {

int32_t BufferReleaseListenerStub::OnRemoteRequest(
    uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    auto remoteDescriptor = data.ReadInterfaceToken();
    if (GetDescriptor() != remoteDescriptor) {
        return ERR_INVALID_STATE;
    }

    int32_t ret = ERR_NONE;
    switch (code) {
        case ON_BUFFER_RELEASED_WITH_FENCE: {
            auto result = OnBufferReleasedRemote(data);
            reply.WriteInt32(result);
            break;
        }
        default: {
            ret = ERR_UNKNOWN_TRANSACTION;
            break;
        }
    }
    return ret;
}

GSError BufferReleaseListenerStub::OnBufferReleasedRemote(MessageParcel& data)
{
    uint32_t sequence = 0;
    sptr<SurfaceBuffer> buffer = nullptr;
    if (ReadSurfaceBufferImpl(data, sequence, buffer) != GSERROR_OK || buffer == nullptr) {
        RS_LOGE("read buffer failed");
        return GSERROR_BINDER;
    }

    auto fence = SyncFence::ReadFromMessageParcel(data);
    if (fence == nullptr) {
        RS_LOGE("read fence failed");
        return GSERROR_BINDER;
    }
    return OnBufferReleased(buffer, fence);
}

BufferReleaseListener::BufferReleaseListener(LayerBufferReleaseWithFence funcWithFence)
    : funcWithFence_(funcWithFence)
{
}

GSError BufferReleaseListener::OnBufferReleased(
    sptr<SurfaceBuffer>& buffer,
    const sptr<SyncFence>& fence)
{
    LayerBufferReleaseWithFence funcWithFence = nullptr;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (funcWithFence_ != nullptr) {
            funcWithFence = funcWithFence_;
        }
    }
    if (funcWithFence != nullptr) {
        return funcWithFence(buffer, fence);
    }
    return GSERROR_INTERNAL;
}

} // namespace Rosen
} // namespace OHOS 