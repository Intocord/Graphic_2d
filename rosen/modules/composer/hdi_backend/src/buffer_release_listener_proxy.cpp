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

#include "buffer_release_listener_proxy.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {

BufferReleaseListenerProxy::BufferReleaseListenerProxy(const sptr<IRemoteObject>& impl)
    : IRemoteProxy<IBufferReleaseListener>(impl)
{
}

GSError BufferReleaseListenerProxy::OnBuffersReleasedWithFence(
    const std::vector<sptr<SurfaceBuffer>>& buffers,
    const std::vector<sptr<SyncFence>>& fences)
{
    MessageOption option;
    MessageParcel data;
    MessageParcel reply;
    
    if (!data.WriteInterfaceToken(IBufferReleaseListener::GetDescriptor())) {
        RS_LOGE("write interface token failed");
        return GSERROR_BINDER;
    }

    if (!data.WriteUint32(buffers.size())) {
        RS_LOGE("write buffer size failed");
        return GSERROR_BINDER;
    }

    for (size_t i = 0; i < buffers.size(); i++) {
        uint32_t sequence = 0;
        if (WriteSurfaceBufferImpl(data, sequence, buffers[i]) != GSERROR_OK) {
            RS_LOGE("write buffer failed");
            return GSERROR_BINDER;
        }
    }

    for (const auto& fence : fences) {
        if (fence != nullptr && !fence->WriteToMessageParcel(data)) {
            RS_LOGE("write fence failed");
            return GSERROR_BINDER;
        }
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    int32_t ret = Remote()->SendRequest(ON_BUFFERS_RELEASED_WITH_FENCE, data, reply, option);
    if (ret != ERR_NONE) {
        RS_LOGE("SendRequest failed, ret = %{public}d", ret);
        return GSERROR_BINDER;
    }
    return GSERROR_OK;
}

GSError BufferReleaseListenerProxy::OnBufferReleased(
    const sptr<SurfaceBuffer>& buffer,
    const sptr<SyncFence>& fence)
{
    MessageOption option;
    MessageParcel data;
    MessageParcel reply;
    
    if (!data.WriteInterfaceToken(IBufferReleaseListener::GetDescriptor())) {
        RS_LOGE("write interface token failed");
        return GSERROR_BINDER;
    }

    uint32_t sequence = 0;
    if (buffer != nullptr && WriteSurfaceBufferImpl(data, buffer->GetSeqNum(), buffer) != GSERROR_OK) {
        RS_LOGE("write buffer failed");
        return GSERROR_BINDER;
    }

    if (fence != nullptr && !fence->WriteToMessageParcel(data)) {
        RS_LOGE("write fence failed");
        return GSERROR_BINDER;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    int32_t ret = Remote()->SendRequest(ON_BUFFER_RELEASED_WITH_FENCE, data, reply, option);
    if (ret != ERR_NONE) {
        RS_LOGE("SendRequest failed, ret = %{public}d", ret);
        return GSERROR_BINDER;
    }
    return GSERROR_OK;
}
} // namespace Rosen
} // namespace OHOS 