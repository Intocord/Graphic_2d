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
#ifndef RENDER_SERVICE_BASE_RENDER_RENDER_RS_SDF_EFFECT_FILTER_H
#define RENDER_SERVICE_BASE_RENDER_RENDER_RS_SDF_EFFECT_FILTER_H

#include <memory>

#include "render/rs_skia_filter.h"

namespace OHOS {
namespace Rosen {
struct SDFEffectParam {
    Drawing::Rect src;
    Drawing::Rect dst;

    SDFEffectParam(const Drawing::Rect& src, const Drawing::Rect& dst)
        : src(src), dst(dst) {}
};

class RSNGRenderMaskBase;

class RSB_EXPORT RSSDFEffectFilter : public RSDrawingFilterOriginal {
public:
    RSSDFEffectFilter(std::shared_ptr<RSNGRenderMaskBase> SDFMask);
    RSSDFEffectFilter(const RSSDFEffectFilter&) = delete;
    RSSDFEffectFilter operator=(const RSSDFEffectFilter&) = delete;
    ~RSSDFEffectFilter() override;

    std::string GetDescription() override;
    void DrawImageRect(Drawing::Canvas& canvas, const std::shared_ptr<Drawing::Image>& image,
        const Drawing::Rect& src, const Drawing::Rect& dst) const override;
    void PreProcess(std::shared_ptr<Drawing::Image> image) override {};
    void PostProcess(Drawing::Canvas& canvas) override {};

    std::shared_ptr<RSDrawingFilterOriginal> Compose(
        const std::shared_ptr<RSDrawingFilterOriginal>& other) const override
    {
        return nullptr;
    }

private:
    std::shared_ptr<RSNGRenderMaskBase> SDFMask_ = nullptr;

    friend class RSMarshallingHelper;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_RENDER_RENDER_RS_FOREGROUND_EFFECT_FILTER_H
