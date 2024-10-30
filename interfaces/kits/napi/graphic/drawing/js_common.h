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

#ifndef OHOS_ROSEN_JS_COMMON_H
#define OHOS_ROSEN_JS_COMMON_H

#include <native_engine/native_engine.h>
#include <native_engine/native_value.h>

#include "draw/color.h"
#include "image_type.h"
#ifdef ROSEN_OHOS
#include "pixel_map.h"
#include "pixel_map_napi.h"
#endif
namespace OHOS::Rosen {
using namespace Media;
namespace Drawing {
class Bitmap;
class ColorSpace;
struct JsRect {
    float left = 0.0f;
    float right = 0.0f;
    float top = 0.0f;
    float bottom = 0.0f;
};

struct JsColor {
    uint32_t alpha;
    uint32_t red;
    uint32_t green;
    uint32_t blue;
};

struct JsTextBlobRunBuffer {
    uint16_t glyphs;
    float positionX;
    float positionY;
};

#ifdef ROSEN_OHOS
extern std::shared_ptr<Drawing::ColorSpace> ColorSpaceToDrawingColorSpace(Media::ColorSpace colorSpace);
extern Drawing::ColorType PixelFormatToDrawingColorType(Media::PixelFormat pixelFormat);
extern Drawing::AlphaType AlphaTypeToDrawingAlphaType(Media::AlphaType alphaType);
extern bool ExtracetDrawingBitmap(std::shared_ptr<Media::PixelMap> pixelMap, Drawing::Bitmap& bitmap);
extern std::shared_ptr<Drawing::Image> ExtractDrawingImage(std::shared_ptr<Media::PixelMap> pixelMap);
#endif
} // namespace Drawing
} // namespace OHOS::Rosen
#endif // OHOS_ROSEN_JS_COMMON_H