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

#include "rs_image_manager.h"

#ifdef RS_ENABLE_VK
#include "rs_vk_image_manager.h"
#endif // RS_ENABLE_VK

#include "EGL/egl.h"
#include "rs_egl_image_manager.h"

#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"

namespace OHOS {
namespace Rosen {

std::shared_ptr<ImageResource> ImageResource::Create(const ImagerResourceCreateParams& params)
{
    std::visit([](auto&& arg) {
        std::shared_ptr<ImageResource> imageResource = nullptr;
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, VkImageResourceCreateParams>) {
#ifdef RS_ENABLE_VK
            imageResource = std::make_shared<VkImageResource>(
                                arg.nativeWindowBuffer,
                                arg.backendTexture,
                                arg.vulkanCleanupHelper);
#endif // RS_ENABLE_VK
        } else if constexpr (std::is_same_v<T, EglImageResourceCreateParams>) {
            imageResource = std::make_shared<EglImageResource>(
                                arg.eglDisplay,
                                arg.eglImage,
                                arg.eglClientBuffer);
        } else {
            RS_LOGE("ImageResource::Create: Unsupported ImagerResourceCreateParams type");
        }
        return imageResource;
    }, params);
    return nullptr;
}

std::shared_ptr<RSImageManager> RSImageManager::Create()
{
    std::shared_ptr<RSImageManager> imageManager;
    if (RSSystemProperties::IsUseVulkan()) {
#ifdef RS_ENABLE_VK
        imageManager = std::make_shared<RSVkImageManager>();
#endif
    } else {
        imageManager = std::make_shared<RSEglImageManager>(EGL_NO_DISPLAY);
    }
    return imageManager;
}
} // namespace Rosen
} // namespace OHOS