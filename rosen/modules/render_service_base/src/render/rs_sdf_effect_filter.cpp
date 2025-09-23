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
#include "render/rs_sdf_effect_filter.h"

#include "common/rs_optional_trace.h"
#include "effect/rs_render_mask_base.h"
#include "platform/common/rs_log.h"
#ifdef USE_M133_SKIA
#include "src/core/SkChecksum.h"
#else
#include "src/core/SkOpts.h"
#endif

namespace OHOS {
namespace Rosen {

RSSDFEffectFilter::RSSDFEffectFilter(std::shared_ptr<RSNGRenderMaskBase> SDFMask)
    : RSDrawingFilterOriginal(nullptr)
{
    type_ = FilterType::SDF_EFFECT;
    SDFMask_ = SDFMask;

#ifdef USE_M133_SKIA
    const auto hashFunc = SkChecksum::Hash32;
#else
    const auto hashFunc = SkOpts::hash;
#endif
    hash_ = hashFunc(&type_, sizeof(type_), 0);
    if (SDFMask_) {
        hash_ = hashFunc(&SDFMask_, sizeof(SDFMask_), hash_);
    }
}

RSSDFEffectFilter::~RSSDFEffectFilter() = default;

std::string RSSDFEffectFilter::GetDescription()
{
    return "RSSDFEffect";
}

void RSSDFEffectFilter::DrawImageRect(Drawing::Canvas& canvas, const std::shared_ptr<Drawing::Image>& image,
    const Drawing::Rect& src, const Drawing::Rect& dst) const
{
    if (!image || image->GetWidth() == 0 || image->GetHeight() == 0) {
        ROSEN_LOGE("RSSDFEffectFilter image error");
        return;
    }
    RS_OPTIONAL_TRACE_NAME_FMT("RSSDFEffectFilter::DrawImageRect");
    SDFEffectParam param = SDFEffectParam(src, dst);
}
} // namespace Rosen
} // namespace OHOS
