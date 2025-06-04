/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include "rs_egl_image_manager.h"
#include "platform/common/rs_system_properties.h"

namespace OHOS {
namespace Rosen {
std::shared_ptr<ImageResource> ImageResource::CreateInstance(InitParamsVariant params)
{
    auto* eglParams = std::get_if<EGLInitParams>(&params);
    if (eglParams != nullptr) {
        auto obj = std::make_shared<EglImageResource>(*eglParams);
        return obj;
    }
#ifdef RS_ENABLE_VK
    auto* vkParams = std::get_if<VulkanInitParams>(&params);
    if (vkParams != nullptr) {
        auto obj = std::make_shared<VkImageResource>(*vkParams);
        return obj;
    }
#endif // RS_ENABLE_VK
    return nullptr;
}

std::shared_ptr<RSImageManager> RSImageManager::Create(EGLDisplay display)
{
    std::shared_ptr<RSImageManager> imageManager;
    if (RSSystemProperties::IsUseVulkan()) {
#ifdef RS_ENABLE_VK
        imageManager = std::make_shared<RSVkImageManager>();
#endif // RS_ENABLE_VK
    } else {
        imageManager = std::make_shared<RSEglImageManager>();
        imageManager->eglDisplay_ = display;
    }
    return imageManager;
}
} // namespace Rosen
} // namespace OHOS
