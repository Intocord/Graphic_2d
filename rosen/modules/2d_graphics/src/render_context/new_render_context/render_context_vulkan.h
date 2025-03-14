/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef RENDER_CONTEXT_VULKAN_H
#define RENDER_CONTEXT_VULKAN_H

#include "../render_context.h"

namespace OHOS {
namespace Rosen {
class RenderContextVulkan : public RenderContext {

public:
    RenderContextVulkan() = default;
    ~RenderContextVulkan() override;

    void Init() override;
    void SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext) override;
    void* GetEGLDisplay() const override { return nullptr; }
    void AbandonContext() override;
    
    std::shared_ptr<Drawing::GPUContext> GetGrContext() const override;
    bool IsValid() const override;

    bool CheckShaderCacheOverSoftLimit() const;

private:
    std::shared_ptr<Drawing::GPUContext> skContext_;
    bool isUniRender_ = false;
};
} // namespace Rosen
} // namespace OHOS
#endif
