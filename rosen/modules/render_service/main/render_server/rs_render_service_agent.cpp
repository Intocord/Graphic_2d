/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "rs_render_service_agent.h"
#include "rs_trace.h"
#include "hgm_core.h"

#include <vector>

#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "rs_layer_context.h"
#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderServiceAgent"

namespace OHOS {
namespace Rosen {
RSRenderServiceAgent::RSRenderServiceAgent(RSRenderService& renderService) :
    renderService_(renderService) {}

// sptr<IRemoteObject> RSRenderServiceAgent::GetConnectToRender(ScreenId screenId)
// {
//     auto renderProcessManager = renderService_.renderProcessManager_;
//     if (auto remoteObj = renderProcessManager->GetConnectToRenderConnection(screenId)) {
//         return remoteObj->AsObject();
//     }
//     RS_LOGE("ccc: RSRenderServiceAgent::GetConnectToRender nullptr");
//     return nullptr;
// }

} // namespace Rosen
} // namespace OHOS
