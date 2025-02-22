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
#ifndef RENDER_SERVICE_BASE_CORE_RENDER_RS_LIGHT_BLUR_H
#define RENDER_SERVICE_BASE_CORE_RENDER_RS_LIGHT_BLUR_H

#include "common/rs_macros.h"
#include "render/rs_filter_cache_manager.h"
namespace OHOS {
namespace Rosen {
struct LightBlurParameter {
    Drawing::Rect src;
    Drawing::Rect dst;
    Drawing::Brush brush;
    RSFilterCacheManager* manager;
};

class RSB_EXPORT LightBlurFilter {
public:
    ~LightBlurFilter() = default;
    void ApplyLightBlur(Drawing::Canvas& canvas, const std::shared_ptr<Drawing::Image>& image,
        const LightBlurParameter& param) const;
    static const LightBlurFilter& GetLightBlurFilter()
    {
        static LightBlurFilter filter;
        return filter;
    }
    static bool GetLightBlurEnable();
    static bool isCCMBlurAdaptiveAdjust;
private:
    LightBlurFilter() = default;
    Drawing::Rect GetDownSampleRect(int width, int height) const;
    std::shared_ptr<Drawing::Image> GetDownSampleImage(Drawing::Image& srcImage,
        Drawing::Surface& surface, Drawing::Rect& src, Drawing::Rect& dst) const;
    RSColor MixColor(RSColor twoFrameBefore, RSColor oneFrameBefore, RSColor curColor) const;
    bool GetAverageColorFromImageAndCache(Drawing::Image& image, RSFilterCacheManager* manager, RSColor& color) const;
};
}
}

#endif // RENDER_SERVICE_BASE_CORE_RENDER_RS_LIGHT_BLUR_H