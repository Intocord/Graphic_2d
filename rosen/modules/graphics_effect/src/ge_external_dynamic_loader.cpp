/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "ge_external_dynamic_loader.h"
#include "ge_log.h"

#ifdef GE_PLATFORM_UNIX
#include <dlfcn.h>
#include <string>
#endif

namespace OHOS {
namespace Rosen {
#ifdef GE_PLATFORM_UNIX
namespace {
const std::string GRAPHICS_EFFECT_EXT_LIB_PATH = "/system/lib64/libgraphics_effect_ext.z.so";
const std::string GRAPHICS_EFFECT_EXT_INREFACE = "CreateGEXObjectByType";
}
#endif

GEExternalDynamicLoader::GEExternalDynamicLoader()
{
    LOGI("GEExternalDynamicLoader load");
#ifdef GE_PLATFORM_UNIX
    libHandle_ = dlopen(GRAPHICS_EFFECT_EXT_LIB_PATH.c_str(), RTLD_LAZY);
    if (!libHandle_) {
        LOGE("GEExternalDynamicLoader lib handle is null");
        return;
    }

    CreateObjectFunc_ = (CreateGEXObjectByTypeFunc)dlsym(libHandle_, GRAPHICS_EFFECT_EXT_INREFACE.c_str());
    if (!CreateObjectFunc_) {
        LOGE("GEExternalDynamicLoader CreateObjectFunc is null");
        return;
    }
    LOGI("GEExternalDynamicLoader load success");
#endif
}

GEExternalDynamicLoader::~GEExternalDynamicLoader()
{
    LOGI("GEExternalDynamicLoader unload");
#ifdef GE_PLATFORM_UNIX
    if (libHandle_) {
        dlclose(libHandle_);
    }
    libHandle_ = nullptr;
#endif
}

GEExternalDynamicLoader& GEExternalDynamicLoader::GetInstance()
{
    static GEExternalDynamicLoader instance;
    return instance;
}

void* GEExternalDynamicLoader::CreateGEXObjectByType(uint32_t type, void* param)
{
    if (!CreateObjectFunc_) {
        LOGD("GEExternalDynamicLoader::CreateGEXObjectByType interface is null");
        return nullptr;
    }
    return CreateObjectFunc_(type, param);
}

} // namespace Rosen
} // namespace OHOS