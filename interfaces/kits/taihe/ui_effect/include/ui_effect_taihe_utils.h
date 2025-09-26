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

#ifndef TAIHE_INCLUDE_UI_EFFECT_TAIHE_UTILS_H
#define TAIHE_INCLUDE_UI_EFFECT_TAIHE_UTILS_H

#include "ohos.graphics.uiEffect.BrightnessBlender.proj.1.hpp"
#include "ohos.graphics.uiEffect.TileMode.proj.1.hpp"
#include "ohos.graphics.uiEffect.proj.hpp"
#include "effect/include/brightness_blender.h"
#include "effect/shader_effect.h"

namespace ANI::UIEffect {
using namespace taihe;
using namespace ohos::graphics::UIEffect;
namespace Drawing = OHOS::Rosen::Drawing;

Drawing::TileMode ConvertTileModeFromTaiheTileMode(TileMode tileMode);
bool ParseBrightnessBlender(OHOS::Rosen::BrightnessBlender& blender, BrightnessBlender brightnessBlender);

} // namespace ANI::UIEffect

#endif