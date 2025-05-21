/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "render_context_vulkan.h"

#include "render_context/render_context_log.h"
namespace OHOS {
namespace Rosen {
RenderContextVulkan::~RenderContextVulkan()
{
    AbandonContext();
}

void RenderContextVulkan::Init()
{
    // Vulkan initialization is handled by RsVulkanContext
    return;
}

bool RenderContextVulkan::SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext)
{
    if (skContext_ != nullptr) {
        LOGD("Drawing GPUContext has already created!!");
        return true;
    }
#ifdef RS_ENABLE_VK
    if (drawingContext == nullptr) {
        drawingContext = RsVulkanContext::GetSingleton(cacheDir_).CreateDrawingContext();
    }
    std::shared_ptr<Drawing::GPUContext> drGPUContext(drawingContext);
    skContext_ = std::move(drGPUContext);
    return true;
#endif
    return false;
}

void RenderContextVulkan::AbandonContext()
{
    if (skContext_ == nullptr) {
        LOGD("grContext is nullptr.");
        return;
    }
    skContext_->FlushAndSubmit(true);
    skContext_->PurgeUnlockAndSafeCacheGpuResources();
}

bool RenderContextVulkan::CheckShaderCacheOverSoftLimit() const
{
    auto& shaderCache = ShaderCache::Instance();
    if (!shaderCache.IfInitialized()) {
        LOGE("CheckShaderCacheOverSoftLimit shaderCache not Initialized");
        return false;
    }
    return shaderCache.CheckShaderCacheOverSoftLimit();
}

std::string RenderContextVulkan::GetShaderCacheSize() const
{
#ifdef RS_ENABLE_VK
    if (RsVulkanContext::GetSingleton().GetMemoryHandler()) {
        return RsVulkanContext::GetSingleton().GetMemoryHandler()->QuerryShader();
    }
#endif
    LOGD("GetShaderCacheSize no shader cache");
    return "";
}

std::string RenderContextVulkan::CleanAllShaderCache() const
{
#ifdef RS_ENABLE_VK
    if (RsVulkanContext::GetSingleton().GetMemoryHandler()) {
        return RsVulkanContext::GetSingleton().GetMemoryHandler()->ClearShader();
    }
#endif
    LOGD("CleanAllShaderCache no shader cache");
    return "";
}

bool RenderContextVulkan::IsValid() const
{
    return skContext_ != nullptr;
}
} // namespace Rosen
} // namespace OHOS
