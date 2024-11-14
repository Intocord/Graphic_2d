/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef CJ_COLOR_PICKER_H
#define CJ_COLOR_PICKER_H

#include <vector>
#include "color.h"
#include "color_picker.h"
#include "pixel_map_impl.h"
#include "cj_common_ffi.h"

namespace OHOS {
namespace CJEffectKit {
class FFI_EXPORT CJColorPicker : public OHOS::FFI::FFIData {
    DECL_TYPE(CJColorPicker, OHOS::FFI::FFIData)
public:
    CJColorPicker();
    ~CJColorPicker();
    static void Destructor();
    CJColorPicker(std::shared_ptr<Rosen::ColorPicker> ptr_);
    static int64_t CreatColorPicker(Media::PixelMapImpl* source, int32_t* code);
    static int64_t CreatColorPicker(Media::PixelMapImpl* source, std::vector<double> region, int32_t* code);
    static ColorManager::Color GetMainColor(int32_t* code);
    static ColorManager::Color GetLargestProportionColor(int32_t* code);
    static ColorManager::Color GetHighestSaturationColor(int32_t* code);
    static ColorManager::Color GetAverageColor(int32_t* code);
    static bool IsBlackOrWhiteOrGrayColor(uint32_t color);
    static std::vector<ColorManager::Color> GetTopProportionColors(double colorCount);
    std::shared_ptr<Rosen::ColorPicker> nativeColorPicker_;
    static thread_local CJColorPicker* sConstructor_;
    static thread_local std::shared_ptr<Rosen::ColorPicker> sColorPicker_;
private:
    std::shared_ptr<Rosen::ColorPicker> real_;
};

} // namespace CJEffectKit
} // namespace OHOS

#endif /* CJ_COLOR_PICKER_H */