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

#include "render_context_vk.h"

#include "drawing_gpu_context_manager.h"
#include "drawing_surface_utils.h"
#include "render_context/render_context_log.h"
#include "platform/ohos/backend/native_buffer_utils.h"
#include "platform/ohos/backend/rs_vulkan_context.h"

namespace OHOS {
namespace Rosen {

static std::unordered_map<Drawing::Surface*, std::tuple<std::shared_ptr<Drawing::Surface>, Drawing::GPUContext*,
    NativeBufferUtils::NativeSurfaceInfo*>> g_vulkanSurfaceMap_;

void CreateVkSemaphore(VkSemaphore& semaphore, RsVulkanContext& vkContext,
    NativeBufferUtils::NativeSurfaceInfo& nativeSurface)
{
    VkSemaphoreCreateInfo semaphoreInfo;
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    semaphoreInfo.pNext = nullptr;
    semaphoreInfo.flags = 0;
    auto& vkInterface = vkContext.GetRsVulkanInterface();
    auto res = vkInterface.vkCreateSemaphore(vkInterface.GetDevice(), &semaphoreInfo, nullptr, &semaphore);
    if (res != VK_SUCCESS) {
        LOGE("DrawingSurfaceUtils: CreateVkSemaphore vkCreateSemaphore failed %{public}d", res);
        semaphore = VK_NULL_HANDLE;
        nativeSurface.fence->Wait(-1);
        return;
    }

    VkImportSemaphoreFdInfoKHR importSemaphoreFdInfo;
    importSemaphoreFdInfo.sType = VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_FD_INFO_KHR;
    importSemaphoreFdInfo.pNext = nullptr;
    importSemaphoreFdInfo.semaphore = semaphore;
    importSemaphoreFdInfo.flags = VK_SEMAPHORE_IMPORT_TEMPORARY_BIT;
    importSemaphoreFdInfo.handleType = VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_SYNC_FD_BIT;
    importSemaphoreFdInfo.fd = nativeSurface.fence->Dup();
    res = vkInterface.vkImportSemaphoreFdKHR(vkInterface.GetDevice(), &importSemaphoreFdInfo);
    if (res != VK_SUCCESS) {
        LOGE("DrawingSurfaceUtils: CreateVkSemaphore vkImportSemaphoreFdKHR failed %{public}d", res);
        vkInterface.vkDestroySemaphore(vkInterface.GetDevice(), semaphore, nullptr);
        semaphore = VK_NULL_HANDLE;
        close(importSemaphoreFdInfo.fd);
        nativeSurface.fence->Wait(-1);
    }
}

RenderContextVK::~RenderContextVK()
{
    AbandonContext();
}

bool RenderContextVK::Init()
{
    return true;
}

bool RenderContextVK::AbandonContext()
{
    if (drGPUContext_ == nullptr) {
        LOGD("grContext is nullptr.");
        return true;
    }
    drGPUContext_->FlushAndSubmit(true);
    drGPUContext_->PurgeUnlockAndSafeCacheGpuResources();
    return true;
}

bool RenderContextVK::SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext)
{
    if (drGPUContext_ != nullptr) {
        LOGD("Drawing GPUContext has already created!!");
        return true;
    }
    if (drawingContext == nullptr) {
        drawingContext = RsVulkanContext::GetSingleton(cacheDir_).CreateDrawingContext();
        if (drawingContext == nullptr) {
            LOGE("Fail to create vulkan GPUContext");
            return false;
        }
    }
    std::shared_ptr<Drawing::GPUContext> drGPUContext(drawingContext);
    drGPUContext_ = std::move(drGPUContext);
    return true;
}

std::string RenderContextVK::GetShaderCacheSize() const
{
    if (RsVulkanContext::GetSingleton().GetMemoryHandler()) {
        return RsVulkanContext::GetSingleton().GetMemoryHandler()->QuerryShader();
    }
    LOGD("GetShaderCacheSize no shader cache");
    return "";
}

std::string RenderContextVK::CleanAllShaderCache() const
{
    if (RsVulkanContext::GetSingleton().GetMemoryHandler()) {
        return RsVulkanContext::GetSingleton().GetMemoryHandler()->ClearShader();
    }
    LOGD("CleanAllShaderCache no shader cache");
    return "";
}

std::shared_ptr<Drawing::Surface> RenderContextVK::CreateFromWindow(Drawing::GPUContext* gpuContext,
        const Drawing::ImageInfo& imageInfo, void* window, std::shared_ptr<Drawing::GPUContext> context)
{
    int fenceFd = -1;
    NativeWindowBuffer* nativeWindowBuffer = nullptr;
    OHNativeWindow *nativeWindow = reinterpret_cast<OHNativeWindow *>(window);
    auto res = NativeWindowRequestBuffer(nativeWindow, &nativeWindowBuffer, &fenceFd);
    if (res != OHOS::GSERROR_OK) {
        LOGE("CreateWindowSurface: RequestBuffer failed %{public}d", res);
        NativeWindowCancelBuffer(nativeWindow, nativeWindowBuffer);
        return nullptr;
    }

    NativeBufferUtils::NativeSurfaceInfo* nativeSurface = new(std::nothrow) NativeBufferUtils::NativeSurfaceInfo();
    if (nativeSurface == nullptr) {
        LOGE("CreateWindowSurface: create nativeSurface failed!");
        NativeWindowCancelBuffer(nativeWindow, nativeWindowBuffer);
        if (fenceFd != -1) {
            close(fenceFd);
            fenceFd = -1;
        }
        return nullptr;
    }

    NativeObjectReference(nativeWindow);
    nativeSurface->window = nativeWindow;
    NativeObjectReference(nativeWindowBuffer);
    nativeSurface->nativeWindowBuffer = nativeWindowBuffer;
    std::shared_ptr<Drawing::Surface> surface = NativeBufferUtils::CreateFromNativeWindowBuffer(
        gpuContext, imageInfo, *nativeSurface);
    if (!surface) {
        LOGE("CreateWindowSurface: create surface failed!");
        NativeWindowCancelBuffer(nativeWindow, nativeWindowBuffer);
        if (fenceFd != -1) {
            close(fenceFd);
            fenceFd = -1;
        }
        delete nativeSurface;
        return nullptr;
    }
    surface->ClearDrawingArea();

    if (fenceFd >= 0) {
        nativeSurface->fence = std::make_unique<SyncFence>(fenceFd);
        auto status = nativeSurface->fence->GetStatus();
        if (status != SIGNALED) {
            auto& vkContext = RsVulkanContext::GetSingleton();
            VkSemaphore semaphore = VK_NULL_HANDLE;
            CreateVkSemaphore(semaphore, vkContext, *nativeSurface);
            if (semaphore != VK_NULL_HANDLE) {
                surface->Wait(1, semaphore);
            }
        }
    }
    std::lock_guard<std::mutex> lock(g_surfaceMutex);
    g_vulkanSurfaceMap_.insert({surface.get(), std::make_tuple(surface, gpuContext, nativeSurface)});
    return surface;
}

bool RenderContextVK::FlushSurface(Drawing::Surface* surface)
{
    std::lock_guard<std::mutex> lock(g_surfaceMutex);
    auto iter = g_vulkanSurfaceMap_.find(surface);
    if (iter == g_vulkanSurfaceMap_.end()) {
        LOGE("FlushVulkanSurface: Can not find surface, surface is valid!");
        return false;
    }

    auto nativeSurface = std::get<2>(iter->second);
    Drawing::GPUContext* gpuContext = std::get<1>(iter->second);
    if (nativeSurface == nullptr) {
        surface->FlushAndSubmit();
        return true;
    }

    auto& vkContext = RsVulkanContext::GetSingleton().GetRsVulkanInterface();
    VkSemaphore semaphore = vkContext.RequireSemaphore();

#ifdef USE_M133_SKIA
    GrBackendSemaphore backendSemaphore = GrBackendSemaphores::MakeVk(semaphore);
#else
    GrBackendSemaphore backendSemaphore;
    backendSemaphore.initVulkan(semaphore);
#endif

    auto* callbackInfo = new RsVulkanInterface::CallbackSemaphoreInfo(vkContext, semaphore, -1);

    Drawing::FlushInfo drawingFlushInfo;
    drawingFlushInfo.backendSurfaceAccess = true;
    drawingFlushInfo.numSemaphores = 1;
    drawingFlushInfo.backendSemaphore = static_cast<void*>(&backendSemaphore);
    drawingFlushInfo.finishedProc = [](void *context) {
        RsVulkanInterface::CallbackSemaphoreInfo::DestroyCallbackRefs(context);
    };
    drawingFlushInfo.finishedContext = callbackInfo;
    {
        surface->Flush(&drawingFlushInfo);
        gpuContext->Submit();
    }
    
    int fenceFd = -1;
    auto queue = vkContext.GetQueue();
    auto err = RsVulkanContext::HookedVkQueueSignalReleaseImageOHOS(
        queue, 1, &semaphore, nativeSurface->image, &fenceFd);
    if (err != VK_SUCCESS) {
        if (err == VK_ERROR_DEVICE_LOST) {
            vkContext.DestroyAllSemaphoreFence();
        }
        RsVulkanInterface::CallbackSemaphoreInfo::DestroyCallbackRefs(callbackInfo);
        callbackInfo = nullptr;
        LOGE("FlushVulkanSurface: QueueSignalReleaseImageOHOS failed %{public}d", err);
        return false;
    }
    callbackInfo->mFenceFd = ::dup(fenceFd);

    auto ret = NativeWindowFlushBuffer(nativeSurface->window, nativeSurface->nativeWindowBuffer, fenceFd, {});
    RsVulkanInterface::CallbackSemaphoreInfo::DestroyCallbackRefs(callbackInfo);
    callbackInfo = nullptr;
    if (ret != OHOS::GSERROR_OK) {
        LOGE("FlushVulkanSurface NativeWindowFlushBuffer failed");
        return false;
    }
    nativeSurface->fence.reset();
    return true;
}

void RenderContextVK::InsertSurface(std::shared_ptr<Drawing::Surface> surface, Drawing::GPUContext* gpuContext)
{
    std::lock_guard<std::mutex> lock(g_surfaceMutex);
    g_vulkanSurfaceMap_.insert({surface.get(), std::make_tuple(surface, gpuContext, nullptr)});
}

void RenderContextVK::RemoveSurface(Drawing::Surface* surface)
{
    std::lock_guard<std::mutex> lock(g_surfaceMutex);
    auto iter = g_vulkanSurfaceMap_.find(surface);
    if (iter == g_vulkanSurfaceMap_.end()) {
        return;
    }

    auto nativeSurface = std::get<2>(iter->second);
    g_vulkanSurfaceMap_.erase(iter);
    if (nativeSurface != nullptr) {
        delete nativeSurface;
        nativeSurface = nullptr;
    }
}
} // namespace Rosen
} // namespace OHOS
