/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#ifdef RS_ENABLE_VK
#include "include/gpu/GrBackendSurface.h"
#include "platform/ohos/backend/native_buffer_utils.h"
#include "platform/ohos/backend/rs_vulkan_context.h"
#endif
namespace OHOS {
namespace Rosen {
    
#ifdef RS_ENABLE_VK
    uint32_t RSRenderUtils::FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties)
    {
        if (OHOS::Rosen::RSSystemProperties::GetGpuApiType() != OHOS::Rosen::GpuApiType::VULKAN &&
            OHOS::Rosen::RSSystemProperties::GetGpuApiType() != OHOS::Rosen::GpuApiType::DDGR) {
            return UINT32_MAX;
        }
        auto& vkContext = OHOS::Rosen::RsVulkanContext::GetSingleton().GetRsVulkanInterface();
        VkPhysicalDevice physicalDevice = vkContext.GetPhysicalDevice();
    
        VkPhysicalDeviceMemoryProperties memProperties;
        vkContext.vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);
    
        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
            if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
                return i;
            }
        }
    
        return UINT32_MAX;
    }
    
    void RSRenderUtils::SetVkImageInfo(std::shared_ptr<OHOS::Rosen::Drawing::VKTextureInfo> vkImageInfo,
        const VkImageCreateInfo& imageInfo)
    {
        if (vkImageInfo == nullptr) {
            return;
        }
        vkImageInfo->imageTiling = imageInfo.tiling;
        vkImageInfo->imageLayout = imageInfo.initialLayout;
        vkImageInfo->format = imageInfo.format;
        vkImageInfo->imageUsageFlags = imageInfo.usage;
        vkImageInfo->levelCount = imageInfo.mipLevels;
        vkImageInfo->currentQueueFamily = VK_QUEUE_FAMILY_EXTERNAL;
        vkImageInfo->ycbcrConversionInfo = {};
        vkImageInfo->sharingMode = imageInfo.sharingMode;
    }
    
    Drawing::BackendTexture RSRenderUtils::MakeBackendTexture(uint32_t width, uint32_t height, pid_t pid,
        OHOS::Rosen::RSTagTracker::TAGTYPE tag, VkFormat format)
    {
        VkImageTiling tiling = VK_IMAGE_TILING_OPTIMAL;
        VkImageUsageFlags usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
            VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        VkImageCreateInfo imageInfo {
            .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .imageType = VK_IMAGE_TYPE_2D,
            .format = format,
            .extent = {width, height, 1},
            .mipLevels = 1,
            .arrayLayers = 1,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .tiling = tiling,
            .usage = usage,
            .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
        };
    
        auto& vkContext = OHOS::Rosen::RsVulkanContext::GetSingleton().GetRsVulkanInterface();
        VkDevice device = vkContext.GetDevice();
        VkImage image = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
    
        if (height != 0 && width > OHOS::Rosen::NativeBufferUtils::VKIMAGE_LIMIT_SIZE / height) {
            ROSEN_LOGE("NativeBufferUtils: vkCreateImag failed, image is too large, width:%{public}u, height::%{public}u",
                width, height);
            return {};
        }
    
        if (vkContext.vkCreateImage(device, &imageInfo, nullptr, &image) != VK_SUCCESS) {
            return {};
        }
        SetBackendTexture(backendTexture, pid, tag);
        return backendTexture;
    }
    Drawing::BackendTexture SetBackendTexture(Drawing::BackendTexture& backendTexture, pid_t pid,
        OHOS::Rosen::RSTagTracker::TAGTYPE tag)
    {
        VkMemoryRequirements memRequirements;
        vkContext.vkGetImageMemoryRequirements(device, image, &memRequirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        if (allocInfo.memoryTypeIndex == UINT32_MAX) {
            return {};
        }

        if (vkContext.vkAllocateMemory(device, &allocInfo, nullptr, &memory) != VK_SUCCESS) {
            return {};
        }

        vkContext.vkBindImageMemory(device, image, memory, 0);

        OHOS::Rosen::RsVulkanMemStat& memStat = vkContext.GetRsVkMemStat();
        auto time = std::chrono::time_point_cast<std::chrono::microseconds>(std::chrono::system_clock::now());
        std::string timeStamp = std::to_string(static_cast<uint64_t>(time.time_since_epoch().count()));
        memStat.InsertResource(timeStamp, pid, tag, static_cast<uint64_t>(memRequirements.size));
        OHOS::Rosen::Drawing::BackendTexture backendTexture(true);
        OHOS::Rosen::Drawing::TextureInfo textureInfo;
        textureInfo.SetWidth(width);
        textureInfo.SetHeight(height);

        std::shared_ptr<OHOS::Rosen::Drawing::VKTextureInfo> vkImageInfo =
            std::make_shared<OHOS::Rosen::Drawing::VKTextureInfo>();
        vkImageInfo->vkImage = image;
        vkImageInfo->vkAlloc.memory = memory;
        vkImageInfo->vkAlloc.size = memRequirements.size;
        vkImageInfo->vkAlloc.statName = timeStamp;

        SetVkImageInfo(vkImageInfo, imageInfo);
        textureInfo.SetVKTextureInfo(vkImageInfo);
        backendTexture.SetTextureInfo(textureInfo);
    }
    #endif
} // namespace Rosen
} // namespace OHOS