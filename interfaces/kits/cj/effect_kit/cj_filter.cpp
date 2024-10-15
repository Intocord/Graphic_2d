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
#include "cj_filter.h"

#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include "effect_errors.h"
#include "effect_utils.h"
#include "sk_image_chain.h"
#include "sk_image_filter_factory.h"

namespace OHOS {
namespace CJEffectKit {
using namespace OHOS::Rosen;
using namespace OHOS::Media;
struct CJFilterContext {
    uint32_t status = SUCCESS;
    CJFilter* filter = nullptr;
    bool forceCPU = true;
    std::shared_ptr<Media::PixelMap> dstPixelMap_;
};

thread_local CJFilter* CJFilter::sConstructor_ = nullptr;

void CJFilter::AddNextFilter(sk_sp<SkImageFilter> filter)
{
    skFilters_.emplace_back(filter);
}

sptr<CJFilter> CJFilter::CreateEffect(Media::PixelMapImpl* source)
{
    auto cjFilter = FFIData::Create<CJFilter>();
    if (cjFilter == nullptr) {
        EFFECT_LOG_E("cjFilter is nullptr");
        return nullptr;
    }
    std::shared_ptr<Media::PixelMap> sharPixelPoint = source->GetRealPixelMap();
    cjFilter->srcPixelMap_ = sharPixelPoint;
    sConstructor_ = cjFilter;
    return cjFilter;
}

void CJFilter::Blur(float radius)
{
    SkTileMode tileMode = SkTileMode::kDecal;
    auto blur = Rosen::SKImageFilterFactory::Blur(radius, tileMode);
    sConstructor_->AddNextFilter(blur);
    return;
}

void CJFilter::Invert()
{
    auto invert = Rosen::SKImageFilterFactory::Invert();
    sConstructor_->AddNextFilter(invert);
    return;
}

void CJFilter::Brightness(float bright)
{
    auto brightness = Rosen::SKImageFilterFactory::Brightness(bright);
    sConstructor_->AddNextFilter(brightness);
    return;
}

void CJFilter::Grayscale()
{
    auto grayscale = Rosen::SKImageFilterFactory::Grayscale();
    sConstructor_->AddNextFilter(grayscale);
    return;
}

static uint32_t ParseColorMatrix(std::vector<float> cjColorMatrix, PixelColorMatrix &colorMatrix)
{
    size_t len = cjColorMatrix.size();
    for (size_t i = 0; i < len; i++) {
        colorMatrix.val[i] = cjColorMatrix[i];
    }
    return SUCCESS;
}

void CJFilter::SetColorMatrix(std::vector<float> cjcolorMatrix, int32_t *code)
{
    uint32_t res = 0;
    PixelColorMatrix colorMatrix;
    res = ParseColorMatrix(cjcolorMatrix, colorMatrix);
    if (res != SUCCESS) {
        EFFECT_LOG_E("Color matrix mismatch");
        *code = static_cast<int32_t>(ERR_INVALID_PARAM);
        return;
    }

    auto applyColorMatrix = Rosen::SKImageFilterFactory::ApplyColorMatrix(colorMatrix);
    sConstructor_->AddNextFilter(applyColorMatrix);
    return;
}

DrawError CJFilter::Render(bool forceCPU)
{
    Rosen::SKImageChain skImage(srcPixelMap_);
    for (auto filter : skFilters_) {
        skImage.SetFilters(filter);
    }
    skImage.ForceCPU(forceCPU);
    DrawError ret = skImage.Draw();
    if (ret == DrawError::ERR_OK) {
        dstPixelMap_ =  skImage.GetPixelMap();
    }
    return ret;
}

std::shared_ptr<Media::PixelMap> CJFilter::GetDstPixelMap()
{
    return dstPixelMap_;
}

std::shared_ptr<OHOS::Media::PixelMap> CJFilter::GetEffectPixelMap()
{
    std::unique_ptr<CJFilterContext> ctx = std::make_unique<CJFilterContext>();
    ctx->filter = sConstructor_;
    ctx->filter->Render(ctx->forceCPU);
    ctx->dstPixelMap_ = ctx->filter->GetDstPixelMap();

    return ctx->dstPixelMap_;
}


} // namespace CJEffectKit
} // namespace OHOS