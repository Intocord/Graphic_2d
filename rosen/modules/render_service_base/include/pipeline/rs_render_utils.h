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
#ifndef RS_RENDER_UTILS_H
#define RS_RENDER_UTILS_H
namespace OHOS {
namespace Rosen {
class RSB_EXPORT RSRenderUtils {
public:
#ifdef RS_ENABLE_VK
    static uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    static void SetVkImageInfo(std::shared_ptr<OHOS::Rosen::Drawing::VKTextureInfo> vkImageInfo,
        const VkImageCreateInfo& imageInfo);
    static Drawing::BackendTexture MakeBackendTexture(uint32_t width, uint32_t height, pid_t pid,
        RSTagTracker::TAGTYPE tag, VkFormat format = VK_FORMAT_R8G8B8A8_UNORM);
    Drawing::BackendTexture SetBackendTexture(Drawing::BackendTexture& backendTexture, pid_t pid,
        OHOS::Rosen::RSTagTracker::TAGTYPE tag);
#endif
};
} // namespace Rosen
} // namespace OHOS
#endif // RS_RENDER_UTILS_H