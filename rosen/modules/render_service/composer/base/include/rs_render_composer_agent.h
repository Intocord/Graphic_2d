/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef RS_RENDER_COMPOSER_THREAD_AGENT_H
#define RS_RENDER_COMPOSER_THREAD_AGENT_H

#include "rs_render_composer.h"

namespace OHOS::Rosen {
class RSRenderComposerAgent {
public:
    RSRenderComposerAgent(std::shared_ptr<RSRenderComposer> rsRenderComposer);
    ~RSRenderComposerAgent() = default;
    
    // 维护layer
    void AddComposerLayer();
    void UpdateComposerLayer();
    void DeleteComposerLayer();

    void ComposerFrame();
private:
    std::shared_ptr<RSRenderComposer> rsRenderComposer_;
};
} // namespace OHOS
#endif // RS_RENDER_COMPOSER_THREAD_AGENT_H