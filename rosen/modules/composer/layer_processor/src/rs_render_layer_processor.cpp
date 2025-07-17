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
#include "rs_render_layer_processor.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderLayerProcessor::RSRenderLayerProcessor(std::shared_ptr<HdiOutput> output) : output_(output) {}

void RSRenderLayerProcessor::Start()
{
    RS_LOGI("Start RSRenderLayerProcessor");
    std::string threadName = "RSRenderLayerProcessor_" + std::to_string(output_->GetScreenId());
    runner_ = AppExecFwk::EventRunner::Create(threadName);
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
    
    PostSyncTask([this]() {
        auto context = std::make_shared<RSlayerCompositorContext>(output_);
        layerCompositor_ = std::make_shared<RSLayerCompositor>(context);
        tid_ = gettid();
    });
}


} // namespace Rosen
} // namespace OHOSl