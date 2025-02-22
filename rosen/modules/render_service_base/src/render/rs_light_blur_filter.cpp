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

#include "render/rs_light_blur_filter.h"
#include <memory>
#include "draw/canvas.h"
#include "draw/surface.h"
#include "image/image.h"
#include "platform/common/rs_log.h"
#include "utils/matrix.h"
#include "utils/rect.h"
#include "utils/sampling_options.h"
namespace OHOS {
namespace Rosen {
const int MAX_DOWN_SAMPLE_NUM = 12;

bool LightBlurFilter::GetLightBlurEnable()
{
    return true;
}

bool LightBlurFilter::ApplyLightBlur(Drawing::Canvas& canvas,
    const std::shared_ptr<Drawing::Image>& image, const LightBlurParameter& para) const
{
    if (image == nullptr) {
        ROSEN_LOGE("LightBlurFilter apply light blur failed, image is nullptr");
        return false;
    }

    auto width = image->GetWidth();
    auto height = image->GetHeight();
    if (width == 0 || height == 0) {
        ROSEN_LOGE("LightBlurFilter apply light blur failed, image width or height is zero");
        return false;
    }

    Drawing::Surface* surface = canvas.GetSurface();
    if (surface == nullptr) {
        ROSEN_LOGE("LightBlurFilter apply light blur failed, surface is nullptr");
        return false;
    }

    auto downSamplingImage = image;
    static const Drawing::SamplingOptions sampleOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);

    for (int i = 0; i < MAX_DOWN_SAMPLE_NUM; ++i) {
        if (width == 1 && height == 1) {
            break;
        }
        // half downsampling not lose information
        int downSampleWidth = width == 1 ? 1 : width / 2;
        int downSampleHeight = height == 1 ? 1 : height / 2;
        auto offscreenSurface = surface->MakeSurface(downSampleWidth, downSampleHeight);
        if (offscreenSurface == nullptr) {
            ROSEN_LOGE("get offscreen surface failed");
            break;
        }

        Drawing::Rect srcRect(0, 0, width, height);
        Drawing::Rect dstRect(0, 0, downSampleWidth, downSampleHeight);
        auto offscreenCanvas = offscreenSurface->GetCanvas();
        if (offscreenCanvas == nullptr) {
            break;
        }
        offscreenCanvas->AttachBrush(para.brush);
        offscreenCanvas->DrawImageRect(*downSamplingImage, srcRect, dstRect, sampleOptions);
        offscreenCanvas->DetachBrush();
        auto snapshot = offscreenSurface->GetImageSnapshot();
        if (snapshot == nullptr) {
            break;
        }
        downSamplingImage = snapshot;
        width = downSampleWidth;
        height = downSampleHeight;
    }

    if (downSamplingImage == nullptr) {
        return false;
    }
    canvas.AttachBrush(para.brush);
    canvas.DrawImageRect(*downSamplingImage, para.dst, sampleOptions);
    canvas.DetachBrush();
    return true;
}
}
}
