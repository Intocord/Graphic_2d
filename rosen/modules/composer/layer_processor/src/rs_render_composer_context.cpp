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
#include "rs_render_composer_context.h"

namespace OHOS {
namespace Rosen {
RSRenderComposerContext::RSRenderComposerContext(std::shared_ptr<HdiOutput>& output) : hdiOutput_(output)
{
    hdiBackend_ = HdiBackend::GetInstance();
    screenId_ = output->GetScreenId();
    threadTid_ = gettid();
}

void RSRenderComposerContext::AddRenderLayer()
{

}

void RSRenderComposerContext::UpdateRenderLayer()
{

}

void RSRenderComposerContext::DeleteRenderLayer()
{
    
}

std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>>& RSRenderComposerContext::GetLayersMap()
{
    return layersMap_;
}

std::vector<LayerInfoPtr> RSRenderComposerContext::GetLayersVec()
{

}

HdiBackend* RSRenderComposerContext::GetHdiBackend()
{
    return hdiBackend_;
}

std::shared_ptr<HdiOutput>& RSRenderComposerContext::GetOutput()
{
    return hdiOutput_;
}

int32_t RSRenderComposerContext::GetThreadId()
{
    return threadTid_;
}

ScreenId RSRenderComposerContext::GetScreenId()
{
    return screenId_;
}
} // namespace Rosen
} // namespace OHOSl