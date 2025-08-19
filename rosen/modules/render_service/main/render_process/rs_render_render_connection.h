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

#ifndef RS_RENDER_SERVICE_MAIN_RENDER_PROCESS_RS_RENDER_RENDER_CONNECTION_H
#define RS_RENDER_SERVICE_MAIN_RENDER_PROCESS_RS_RENDER_RENDER_CONNECTION_H

#include <mutex>

#include "rs_render_service.h"
#include "transaction/rs_render_render_connection_stub.h"

namespace OHOS {
namespace Rosen {
class RSRenderRenderConnection : public RSRenderRenderConnectionStub {
public:
    RSRenderRenderConnection(
        pid_t remotePid,
        wptr<RSRenderProcess> renderProcessService,
        sptr<IRemoteObject> token);
    virtual ~RSRenderRenderConnection() noexcept = default

    sptr<IRemoteObject> GetToken() const
    {
        return token_;
    }

private:
    mutalble std::mutex mutex_;
    pid_t remotePid;
    wptr<RSRenderProcess> renderProcessService_;
    sptr<IRemoteObject> token_;
};
} // namespace Rosen
} // namespace OHOS

#endif // RS_RENDER_SERVICE_MAIN_RENDER_PROCESS_RS_RENDER_RENDER_CONNECTION_H