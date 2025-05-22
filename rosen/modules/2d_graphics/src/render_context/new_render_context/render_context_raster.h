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

#ifndef RENDER_CONTEXT_RASTER_H
#define RENDER_CONTEXT_RASTER_H

#include "render_context.h"

namespace OHOS {
namespace Rosen {
class RenderContextRaster : public RenderContext {
    RenderContextRaster() = default;
    ~RenderContextRaster() override;
    void AbandonContext() override { return; }
    void Init() override { return; }
    bool IsValid() const override { return false; }
    Drawing::GPUContext* GetDrGPUContext() const override
    {
        return nullptr;
    }
    std::shared_ptr<Drawing::GPUContext> GetSharedDrGPUContext() const override { return nullptr; }
    void SetDrGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext) override
    {
        return;
    }
    bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext = nullptr) override
    {
        return false;
    }
};
} // namespace Rosen
} // namespace OHOS
#endif
