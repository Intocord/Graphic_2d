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

#ifndef RENDER_SERVICE_MAIN_RENDER_PROCESS_TRANSACTION_RS_SERVICE_TO_RENDER_CONNECTION_H
#define RENDER_SERVICE_MAIN_RENDER_PROCESS_TRANSACTION_RS_SERVICE_TO_RENDER_CONNECTION_H

#include "rs_render_process_agent.h"
#include "render_server/rs_render_service_agent.h"
#include "rs_render_pipeline_agent.h"

#include "transaction/zidl/rs_service_to_render_connection_stub.h"

namespace OHOS {
namespace Rosen {
class RSServiceToRenderConnection : public RSServiceToRenderConnectionStub {
public:
    RSServiceToRenderConnection(sptr<RSRenderServiceAgent> renderServiceAgent, sptr<RSRenderPipelineAgent> renderPipelineAgent) :
        renderServiceAgent_(renderServiceAgent), renderPipelineAgent_(renderPipelineAgent) {}
    RSServiceToRenderConnection(sptr<RSRenderProcessAgent> renderProcessAgent, sptr<RSRenderPipelineAgent> renderPipelineAgent) :
        renderProcessAgent_(renderProcessAgent), renderPipelineAgent_(renderPipelineAgent) {}
    virtual ~RSServiceToRenderConnection() noexcept = default;

    int32_t ReleaseLayerBuffers(uint64_t screenId,
        std::vector<std::tuple<RSLayerId, bool, GraphicPresentTimestamp>>& timestampVec,
        std::vector<std::pair<uint64_t, sptr<SyncFence>>>& releaseBufferFenceVec) override;
    int32_t NotifyScreenConnectInfoToRender(const sptr<RSScreenProperty>& screenProperty, sptr<IRSComposerConnection> composerConn) override;
    int32_t NotifyScreenDisconnectInfoToRender(ScreenId screenId) override;
    int32_t NotifyScreenPropertyChangedInfoToRender(const sptr<RSScreenProperty>& screenProperty) override;

    ErrCode GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic) override;
    void HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList);

private:
    sptr<RSRenderProcessAgent> renderProcessAgent_ = nullptr;
    sptr<RSRenderServiceAgent> renderServiceAgent_ = nullptr;
    sptr<RSRenderPipelineAgent> renderPipelineAgent_ = nullptr;
};

} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_MAIN_RENDER_PROCESS_TRANSACTION_RS_SERVICE_TO_RENDER_CONNECTION_H