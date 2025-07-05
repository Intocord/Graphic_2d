/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "touch_screen.h"

#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr std::string_view TOUCHSCREEN_WRAPPER_PATH = "libthp_extra_innerapi.z.so";
constexpr int32_t SYMBOL_NULLPTR = -1;
template<typename Handle>
bool GetHandleBySymbol(void* dlHandle, Handle& handle, const char* symbol)
{
    handle = reinterpret_cast<Handle>(dlsym(dlHandle, symbol));
    if (handle == nullptr) {
        RS_LOGE("touch screen get handle by %{public}s failed, error: %{public}s",
            symbol, dlerror());
        return false;
    } else {
        RS_LOGI("touch screen get handle by %{public}s success", symbol);
        return true;
    }
}
} // namespace

TouchScreen::TouchScreen() {}
TouchScreen::~TouchScreen()
{
    if (touchScreenHandle_ != nullptr) {
        dlclose(touchScreenHandle_);
        touchScreenHandle_ = nullptr;
        setFeatureConfigHandle_ = nullptr;
        setAftConfigHandle_ = nullptr;
    }
}

void TouchScreen::InitTouchScreen()
{
    touchScreenHandle_ = dlopen(TOUCHSCREEN_WRAPPER_PATH.data(), RTLD_NOW);
    if (touchScreenHandle_ == nullptr) {
        RS_LOGE("%{public}s load library failed, error: %{public}s", __func__, dlerror());
        return;
    }

    bool loadSetFeatureHadnle = GetHandleBySymbol(touchScreenHandle_, setFeatureConfigHandle_, "SetFeatureConfig");
    bool loadSetAftHadnle = GetHandleBySymbol(touchScreenHandle_, setAftConfigHandle_, "SetAftConfig");
    if (!loadSetFeatureHadnle && !loadSetAftHadnle) {
        dlclose(touchScreenHandle_);
        touchScreenHandle_ = nullptr;
    }
}

int32_t TouchScreen::SetFeatureConfig(int32_t feature, const char *config)
{
    if (setFeatureConfigHandle_ == nullptr) {
        RS_LOGW("%{public}s setFeatureConfigHandle_ is nullptr", __func__);
        return SYMBOL_NULLPTR;
    }
    return setFeatureConfigHandle_(feature, config);
}

int32_t TouchScreen::SetAftConfig(const char *config)
{
    if (setAftConfigHandle_ == nullptr) {
        RS_LOGW("%{public}s setAftConfigHandle_ is nullptr", __func__);
        return SYMBOL_NULLPTR;
    }
    return setAftConfigHandle_(config);
}
} // namespace Rosen
} // namespace OHOS
