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

#ifndef RENDER_SERVICE_BASE_TRANSACTION_IBUFFER_RELEASE_LISTENER_H
#define RENDER_SERVICE_BASE_TRANSACTION_IBUFFER_RELEASE_LISTENER_H

#include <refbase.h>
#include <iremote_broker.h>
#include "surface_buffer.h"
#include "sync_fence.h"

namespace OHOS {
namespace Rosen {

class IBufferReleaseListener : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"ohos.rosen.IBufferReleaseListener");

    enum {
        ON_BUFFER_RELEASED_WITH_FENCE = 1
    };

    virtual GSError OnBufferReleased(
        sptr<SurfaceBuffer>& buffer,
        const sptr<SyncFence>& fence) = 0;
};

using LayerBufferReleaseWithFence = std::function<GSError(
    sptr<SurfaceBuffer>&, const sptr<SyncFence>&)>;
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_TRANSACTION_IBUFFER_RELEASE_LISTENER_H 