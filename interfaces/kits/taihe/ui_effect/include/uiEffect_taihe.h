/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#ifndef TAIHE_INCLUDE_UIEFFECT_TAIHE_H
#define TAIHE_INCLUDE_UIEFFECT_TAIHE_H

#include "ohos.graphics.uiEffect.BrightnessBlender.proj.1.hpp"
#include "ohos.graphics.uiEffect.VisualEffect.proj.1.hpp"
#include "effect/include/visual_effect.h"
#include "filter/include/filter.h"
#include "ohos.graphics.uiEffect.TileMode.proj.1.hpp"
#include "ohos.graphics.uiEffect.proj.hpp"
#include "ohos.graphics.uiEffect.impl.hpp"
#include "taihe/array.hpp"
#include "taihe/runtime.hpp"
#include <hilog/log.h>
#include "stdexcept"

namespace ANI::UIEffect {
using namespace taihe;
using namespace ohos::graphics::uiEffect;

#undef LOG_TAG
#define LOG_TAG "UiEffect_TaiHe"

#define UIEFFECT_LOG_D(fmt, ...) HILOG_DEBUG(LOG_CORE, fmt, ##__VA_ARGS__)
#define UIEFFECT_LOG_I(fmt, ...) HILOG_INFO(LOG_CORE, fmt, ##__VA_ARGS__)
#define UIEFFECT_LOG_E(fmt, ...) HILOG_ERROR(LOG_CORE, fmt, ##__VA_ARGS__)

class FilterImpl {
public:
    FilterImpl();
    explicit FilterImpl(std::shared_ptr<OHOS::Rosen::Filter> filter);
    ~FilterImpl();
    void* GetImplPtr();
    std::shared_ptr<OHOS::Rosen::Filter> GetNativePtr();
    void Release();

    Filter blur(double blurRadius);
    Filter pixelStretch(taihe::array_view<double> stretchSizes, TileMode tileMode);

private:
    std::shared_ptr<OHOS::Rosen::Filter> nativeFilter_;
    bool isRelease = false;
};

class VisualEffectImpl {
public:
    VisualEffectImpl();
    explicit VisualEffectImpl(std::shared_ptr<OHOS::Rosen::VisualEffect> visualEffect);
    ~VisualEffectImpl();
    void* GetImplPtr();
    std::shared_ptr<OHOS::Rosen::VisualEffect> GetNativePtr();
    void Release();

    VisualEffect backgroundColorBlender(BrightnessBlender brightnessBlender);

private:
    std::shared_ptr<OHOS::Rosen::VisualEffect> nativeVisualEffect_;
    bool isRelease = false;
};
} // namespace ANI::UIEffect

#endif