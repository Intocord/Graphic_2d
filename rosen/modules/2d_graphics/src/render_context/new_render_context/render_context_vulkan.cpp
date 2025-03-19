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

namespace OHOS {
namespace Rosen {

RenderContextVulkan::~RenderContextVulkan()
{
    AbandonContext();
}

void RenderContextVulkan::Init()
{
    // Vulkan initialization is handled by RsVulkanContext
}

void RenderContextVulkan::SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext)
{
    if (drawingContext != nullptr) {
        drGPUContext_ = drawingContext;
        return;
    }

    drGPUContext_ =RsVulkanContext::GetSingletonWithCacheDir(cacheDir_).CreateDrawingContext(); // TODO: confirm cacheDir_
    if (!drGPUContext_) {
        RS_LOGE("RenderContextVulkan::SetUpGpuContext: Failed to create Vulkan context");
    }
}

bool RenderContextVulkan::SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext)
{
    if (drGPUContext_ != nullptr) {
        LOGD("Drawing GPUContext has already created!!");
        return true;
    }

    drGPUContext_ =RsVulkanContext::GetSingletonWithCacheDir(cacheDir_).CreateDrawingContext(); // TODO: confirm cacheDir_
    if (!drGPUContext_) {
        RS_LOGE("RenderContextVulkan::SetUpGpuContext: Failed to create Vulkan context");
    }
    return true;
}

void RenderContextVulkan::AbandonContext()
{
    if (drGPUContext_ == nullptr) {
        LOGD("grContext is nullptr.");
        return;
    }
    drGPUContext_->FlushAndSubmit(true);
    drGPUContext_->PurgeUnlockAndSafeCacheGpuResources();
}

std::shared_ptr<Drawing::GPUContext> RenderContextVulkan::GetGrContext() const
{
    return skContext_;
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

    if (RsVulkanContext::GetSingleton().GetMemoryHandler()) {
        return RsVulkanContext::GetSingleton().GetMemoryHandler()->QuerryShader();
    }

    LOGD("GetShaderCacheSize no shader cache");
    return "";
}


std::string RenderContextVulkan::CleanAllShaderCache() const
{

    if (RsVulkanContext::GetSingleton().GetMemoryHandler()) {
        return RsVulkanContext::GetSingleton().GetMemoryHandler()->ClearShader();
    }

    LOGD("CleanAllShaderCache no shader cache");
    return "";
}


bool RenderContextVulkan::IsValid() const
{
    return skContext_ != nullptr;
}
} // namespace Rosen
} // namespace OHOS
