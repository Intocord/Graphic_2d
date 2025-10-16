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

#include "rs_render_composer_agent.h"
#include "platform/common/rs_log.h"
#include "rs_layer_transaction_data.h"
#include "rs_trace.h"

#undef LOG_TAG
#define LOG_TAG "OHOS::ComposerAgent"

namespace OHOS {
namespace Rosen {
RSRenderComposerAgent::RSRenderComposerAgent(std::shared_ptr<RSRenderComposer> rsRenderComposer) :
    rsRenderComposer_(rsRenderComposer) {}

void RSRenderComposerAgent::SetComposerToRenderConnection(sptr<RSIComposerToRenderConnection> conn)
{
    rsRenderComposer_->SetComposerToRenderConnection(conn);
}

void RSRenderComposerAgent::ComposerProcess(std::shared_ptr<RSLayerTransactionData> transactionData)
{
    if (transactionData == nullptr) {
        RS_LOGE("ComposerProcess transactionData is nullptr");
        return;
    }
    RS_TRACE_NAME_FMT("ComposerProcess post task");
    RefreshRateParam param;
    uint32_t currentRate = 0;
    bool hasGameScene = false;
    int64_t delayTime = 0;

    rsRenderComposer_->ComposerPrepare(param, currentRate, hasGameScene, delayTime,
        transactionData->GetPipelineParam());
    std::function<void()> task = [this, param = param, currentRate = currentRate, hasGameScene = hasGameScene,
        transactionData = transactionData]() {
        rsRenderComposer_->ComposerProcess(param, currentRate, hasGameScene, transactionData);
    };
    rsRenderComposer_->PostDelayTask(task, delayTime);
}

void RSRenderComposerAgent::ClearFrameBuffers()
{
    rsRenderComposer_->PostTask([this]() {
        rsRenderComposer_->ClearFrameBuffers();
    });
}

void RSRenderComposerAgent::OnScreenConnected(const std::shared_ptr<HdiOutput>& output,
    const sptr<RSScreenProperty>& property)
{
    rsRenderComposer_->OnScreenConnected(output, property);
}

void RSRenderComposerAgent::OnScreenDisconnected()
{
    rsRenderComposer_->OnScreenDisconnected();
}

void RSRenderComposerAgent::CleanLayerBufferBySurfaceId(uint64_t surfaceId)
{
    std::function<void()> task = [this, surfaceId = surfaceId]() {
        rsRenderComposer_->CleanLayerBufferBySurfaceId(surfaceId);
    };
    rsRenderComposer_->PostTask(task);
}

void RSRenderComposerAgent::OnScreenVBlankIdleCallback(ScreenId screenId, uint64_t timestamp)
{
    std::function<void()> task = [this, screenId = screenId, timestamp = timestamp]() {
        rsRenderComposer_->OnScreenVBlankIdleCallback(screenId, timestamp);
    };
    rsRenderComposer_->PostTask(task);
}

void RSRenderComposerAgent::SurfaceDump(std::string& dumpString)
{
    rsRenderComposer_->SurfaceDump(dumpString);
}

void RSRenderComposerAgent::FpsDump(std::string& dumpString, std::string& arg)
{
    rsRenderComposer_->FpsDump(dumpString, arg);
}

void RSRenderComposerAgent::ClearFpsDump(std::string& dumpString, std::string& arg)
{
    rsRenderComposer_->ClearFpsDump(dumpString, arg);
}

void RSRenderComposerAgent::HitchsDump(std::string& dumpString, std::string& arg)
{
    rsRenderComposer_->HitchsDump(dumpString, arg);
}
} // namespace Rosen
} // namespace OHOS
