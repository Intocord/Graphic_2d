/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "rs_vk_image_manager.h"

#include "include/core/SkColorSpace.h"
#include "native_buffer_inner.h"
#include "platform/common/rs_log.h"
#include "include/gpu/GrBackendSurface.h"
#include "pipeline/rs_hardware_thread.h"
#include "pipeline/rs_task_dispatcher.h"
#include "rs_trace.h"
#include "common/rs_optional_trace.h"
#include "params/rs_surface_render_params.h"

namespace OHOS {
namespace Rosen {
namespace {
void WaitAcquireFence(const sptr<SyncFence>& acquireFence)
{
    if (acquireFence == nullptr) {
        return;
    }
    acquireFence->Wait(3000); // 3000ms
}

constexpr size_t MAX_CACHE_SIZE = 16;
}

NativeVkImageRes::~NativeVkImageRes()
{
    NativeBufferUtils::DeleteVkImage(mVulkanCleanupHelper);
}

std::shared_ptr<NativeVkImageRes> NativeVkImageRes::Create(sptr<OHOS::SurfaceBuffer> buffer)
{
    if (buffer == nullptr) {
        ROSEN_LOGE("NativeVkImageRes::Create buffer is nullptr");
        return nullptr;
    }
    auto width = buffer->GetSurfaceBufferWidth();
    auto height = buffer->GetSurfaceBufferHeight();
    NativeWindowBuffer* nativeWindowBuffer = CreateNativeWindowBufferFromSurfaceBuffer(&buffer);
    bool isProtected = (buffer->GetUsage() & BUFFER_USAGE_PROTECTED) != 0;
    auto backendTexture = NativeBufferUtils::MakeBackendTextureFromNativeBuffer(nativeWindowBuffer,
        width, height, isProtected);
    if (!backendTexture.IsValid() || !backendTexture.GetTextureInfo().GetVKTextureInfo()) {
        DestroyNativeWindowBuffer(nativeWindowBuffer);
        return nullptr;
    }
    DestroyNativeWindowBuffer(nativeWindowBuffer);
    return std::make_unique<NativeVkImageRes>(
        backendTexture,
        new NativeBufferUtils::VulkanCleanupHelper(RsVulkanContext::GetSingleton(),
            backendTexture.GetTextureInfo().GetVKTextureInfo()->vkImage,
            backendTexture.GetTextureInfo().GetVKTextureInfo()->vkAlloc.memory));
}

RSVkImageManager::~RSVkImageManager()
{
    std::vector<uint32_t> buffersToClean;
    {
        std::unique_lock writeLock(rwMutex_);
        for (const auto& pair : imageCacheSeqs_) {
            buffersToClean.push_back(pair.first);  // pair.first是seqNum
        }
    }

    for (auto seqNum : buffersToClean) {
        UnMapVkImageFromSurfaceBuffer(seqNum);
    }
}

std::shared_ptr<NativeVkImageRes> RSVkImageManager::MapVkImageFromSurfaceBuffer(
    const sptr<OHOS::SurfaceBuffer>& buffer,
    const sptr<SyncFence>& acquireFence,
    pid_t threadIndex)
{
    if (buffer == nullptr) {
        ROSEN_LOGE("RSVkImageManager::MapVkImageFromSurfaceBuffer buffer is nullptr");
        return nullptr;
    }

    WaitAcquireFence(acquireFence);
    auto bufferId = buffer->GetSeqNum();

    {
        std::shared_lock readLock(rwMutex_);
        auto it = imageCacheSeqs_.find(bufferId);
        if (it != imageCacheSeqs_.end() && !(buffer->GetUsage() & BUFFER_USAGE_PROTECTED)) {
            return it->second;
        }
    }

    return NewImageCacheFromBuffer(buffer, threadIndex);
}

std::shared_ptr<NativeVkImageRes> RSVkImageManager::CreateImageCacheFromBuffer(sptr<OHOS::SurfaceBuffer> buffer,
    const sptr<SyncFence>& acquireFence)
{
    WaitAcquireFence(acquireFence);
    std::weak_ptr<RSVkImageManager> weakThis = shared_from_this();
    auto callback = [weakThis](uint32_t sequence) {
        if (auto strongThis = weakThis.lock()) {
            strongThis->UnMapVkImageFromSurfaceBuffer(sequence);
        }
    };
    buffer->RegisterDeleteBufferCallback(callback);
    auto bufferId = buffer->GetSeqNum();
    auto imageCache = NativeVkImageRes::Create(buffer);
    if (imageCache == nullptr) {
        ROSEN_LOGE(
            "RSVkImageManager::CreateImageCacheFromBuffer: failed to create ImageCache for buffer id %{public}d.",
            bufferId);
        return nullptr;
    }
    return imageCache;
}

std::shared_ptr<NativeVkImageRes> RSVkImageManager::NewImageCacheFromBuffer(
    const sptr<OHOS::SurfaceBuffer>& buffer, pid_t threadIndex)
{
    std::weak_ptr<RSVkImageManager> weakThis = shared_from_this();
    auto callback = [weakThis](uint32_t sequence) {
        if (auto strongThis = weakThis.lock()) {
            strongThis->UnMapVkImageFromSurfaceBuffer(sequence);
        }
    };
    buffer->RegisterDeleteBufferCallback(callback);
    auto bufferId = buffer->GetSeqNum();
    RS_TRACE_NAME_FMT("RSVkImageManager::NewImageCacheFromBuffer, seq = %u", bufferId);
    auto imageCache = NativeVkImageRes::Create(buffer);
    if (imageCache == nullptr) {
        ROSEN_LOGE("RSVkImageManager::NewImageCacheFromBuffer: failed to create ImageCache for buffer id %{public}d.",
            bufferId);
        return {};
    }

    imageCache->SetThreadIndex(threadIndex);
    if (buffer->GetUsage() & BUFFER_USAGE_PROTECTED) {
        return imageCache;
    }

    {
        std::unique_lock writeLock(rwMutex_);
        imageCacheSeqs_.emplace(bufferId, imageCache);
        cacheQueue_.push(bufferId);
    }
    return imageCache;
}

void RSVkImageManager::ShrinkCachesIfNeeded()
{
    std::vector<uint32_t> toClean;
    {
        std::unique_lock writeLock(rwMutex_);
        while (cacheQueue_.size() > MAX_CACHE_SIZE) {
            toClean.push_back(cacheQueue_.front());
            cacheQueue_.pop();
        }
    }

    for (auto id : toClean) {
        UnMapVkImageFromSurfaceBuffer(id);
    }
}

void RSVkImageManager::UnMapVkImageFromSurfaceBuffer(uint32_t seqNum)
{
    RS_TRACE_NAME_FMT("RSVkImageManager::UnMapVkImageFromSurfaceBuffer, seq = %u", seqNum);
    pid_t threadIndex = UNI_RENDER_THREAD_INDEX;
    std::shared_ptr<NativeVkImageRes> imageCache;
    {
        std::unique_lock writeLock(rwMutex_);
        auto it = imageCacheSeqs_.find(seqNum);
        if (it == imageCacheSeqs_.end()) {
            return;
        }
        threadIndex = it->second->GetThreadIndex();
        imageCache = std::move(it->second);  // 转移所有权
        imageCacheSeqs_.erase(it);  // 立即移除映射
    }

    // 提交清理任务到对应线程
    auto func = [imageCache]() {
        // imageCache在任务完成后自动释放
    };
    RSTaskDispatcher::GetInstance().PostTask(threadIndex, func);
}

} // namespace Rosen
} // namespace OHOS