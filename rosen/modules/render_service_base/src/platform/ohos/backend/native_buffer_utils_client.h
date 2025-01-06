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

#ifndef NATIVE_BUFFER_UTILS_CLIENT_H
#define NATIVE_BUFFER_UTILS_CLIENT_H

#include <atomic>

#include "native_buffer_inner.h"
#include "sync_fence.h"
#include "rs_vulkan_context_client.h"
#include "native_window.h"
#include "native_buffer_utils.h"
#include "include/gpu/GrDirectContext.h"
#include "include/gpu/GrBackendSemaphore.h"
#include "include/core/SkSurface.h"
#include "draw/surface.h"
#include "image/image.h"
#include "drawing/engine_adapter/skia_adapter/skia_color_space.h"

namespace OHOS::Rosen {
namespace NativeBufferUtils {
void DeleteVkImageClient(void* context);
class VulkanCleanupHelperClient {
public:
    VulkanCleanupHelperClient(RsVulkanContextClient& vkContext, VkImage image, VkDeviceMemory memory,
        const std::string& statName = "")
        : fDevice_(vkContext.GetDevice()),
          fImage_(image),
          fMemory_(memory),
          fDestroyImage_(vkContext.GetRsVulkanInterface().vkDestroyImage),
          fFreeMemory_(vkContext.GetRsVulkanInterface().vkFreeMemory),
          fStatName(statName),
          fRefCnt_(1) {}
    ~VulkanCleanupHelperClient()
    {
        if (!fStatName.empty()) {
            RsVulkanMemStat& memStat = RsVulkanContextClient::GetSingleton().GetRsVkMemStat();
            memStat.DeleteResource(fStatName);
        }
        fDestroyImage_(fDevice_, fImage_, nullptr);
        fFreeMemory_(fDevice_, fMemory_, nullptr);
    }

    VulkanCleanupHelperClient* Ref()
    {
        (void)fRefCnt_.fetch_add(+1, std::memory_order_relaxed);
        return this;
    }

    void UnRef()
    {
        if (fRefCnt_.fetch_add(-1, std::memory_order_acq_rel) == 1) {
            delete this;
        }
    }

private:
    VkDevice fDevice_;
    VkImage fImage_;
    VkDeviceMemory fMemory_;
    PFN_vkDestroyImage fDestroyImage_;
    PFN_vkFreeMemory fFreeMemory_;
    std::string fStatName;
    mutable std::atomic<int32_t> fRefCnt_;
};

bool MakeFromNativeWindowBufferClient(std::shared_ptr<Drawing::GPUContext> skContext, NativeWindowBuffer* nativeWindowBuffer,
    NativeSurfaceInfo& nativeSurface, int width, int height, bool isProtected = false);

Drawing::BackendTexture MakeBackendTextureFromNativeBufferClient(NativeWindowBuffer* nativeWindowBuffer,
    int width, int height, bool isProtected = false);
}
} // OHOS::Rosen
#endif