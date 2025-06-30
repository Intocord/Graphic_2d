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

#include "drawing_canvas_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#include "drawing_bitmap.h"
#include "drawing_canvas.h"
#include "drawing_canvas_utils.h"
#include "pipeline/rs_recording_canvas.h"
#include "pixel_map.h"
#include "render/rs_pixel_map_util.h"
#include "draw/canvas.h"
#include "drawing_pixel_map.h"
#include "native_pixel_map_manager.h"
#include "image/pixelmap_native.h"
#include "pixelmap_native_impl.h"

constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t PATH_DIRECTION_ENUM_SIZE = 2;

namespace OHOS {
namespace Rosen {
namespace Drawing {
void DrawCanvasUtilsFuzzerTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    std::shared_ptr<Media::PixelMap> pixelMap = std::make_shared<Media::PixelMap>();
    const Drawing::Rect* center = new Rect(GetObject<float>(), GetObject<float>(),
        GetObject<float>(), GetObject<float>());
    const Drawing::Rect* dst = new Rect(GetObject<float>(), GetObject<float>(),
        GetObject<float>(), GetObject<float>());
    DrawingCanvasUtils::DrawPixelMapNine(nullptr, pixelMap, center, dst,
        GetObject<Drawing::FilterMode>());

    int32_t width = GetObject<int32_t>();
    int32_t height = GetObject<int32_t>();
    Canvas canvas = Canvas(width, height);
    DrawingCanvasUtils::DrawPixelMapNine(canvas, pixelMap, center, dst,
        GetObject<Drawing::FilterMode>());
    DrawingCanvasUtils::DrawPixelMapNine(canvas, pixelMap, nullptr, dst,
        GetObject<Drawing::FilterMode>());
    DrawingCanvasUtils::DrawPixelMapNine(canvas, nullptr, center, dst,
        GetObject<Drawing::FilterMode>());
    DrawingCanvasUtils::DrawPixelMapNine(canvas, nullptr, nullptr, dst,
        GetObject<Drawing::FilterMode>());
    Canvas canvas2 = Canvas(DrawingType::RECORDING);
    DrawingCanvasUtils::DrawPixelMapNine(canvas2, pixelMap, center, dst,
        GetObject<Drawing::FilterMode>());
    if (center != nullptr) {
        delete center;
    }

    if (dst != nullptr) {
        delete dst;
    }
}

void DrawCanvasUtilsFuzzerTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    std::shared_ptr<Media::PixelMap> pixelMap = std::make_shared<Media::PixelMap>();
    const Drawing::Rect* src = new Rect(GetObject<float>(), GetObject<float>(),
        GetObject<float>(), GetObject<float>());
    const Drawing::Rect* dst = new Rect(GetObject<float>(), GetObject<float>(),
        GetObject<float>(), GetObject<float>());

    DrawingCanvasUtils::DrawPixelMapRect(nullptr, pixelMap, src, dst,
        nullptr);

    int32_t width = GetObject<int32_t>();
    int32_t height = GetObject<int32_t>();
    Canvas canvas = Canvas(width, height);
    DrawingCanvasUtils::DrawPixelMapRect(canvas, pixelMap, src, dst,
        nullptr);
    DrawingCanvasUtils::DrawPixelMapRect(canvas, pixelMap, nullptr, dst,
        nullptr);
    DrawingCanvasUtils::DrawPixelMapRect(canvas, nullptr, src, dst,
        nullptr);
    DrawingCanvasUtils::DrawPixelMapRect(canvas, nullptr, nullptr, dst,
        nullptr);
    Canvas canvas2 = Canvas(DrawingType::RECORDING);
    DrawingCanvasUtils::DrawPixelMapRect(canvas2, pixelMap, src, dst,
        nullptr);
    if (src != nullptr) {
        delete src;
    }

    if (dst != nullptr) {
        delete dst;
    }
}

void DrawCanvasUtilsFuzzerTest003(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;
    std::shared_ptr<Drawing::ColorSpace> colorSpace1 =
        DrawingCanvasUtils::ColorSpaceToDrawingColorSpace(GetObject<Media::ColorSpace>());
}

void DrawCanvasUtilsFuzzerTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;
    Drawing::ColorType type1 =
        DrawingCanvasUtils::PixelFormatToDrawingColorType(GetObject<Media::PixelFormat>());
}

void DrawCanvasUtilsFuzzerTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Drawing::AlphaType type1 =
        DrawingCanvasUtils::AlphaTypeToDrawingAlphaType(GetObject<Media::AlphaType>());
}

void DrawCanvasUtilsFuzzerTest006(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Drawing::Bitmap bitmap;
    bool testBool = ExtractDrawingBitmap(nullptr, bitmap);

    std::shared_ptr<Media::PixelMap> pixelMap = std::make_shared<Media::PixelMap>();
    Drawing::Bitmap bitmap1;
    bool testBool = ExtractDrawingBitmap(pixelMap, bitmap);
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::DrawCanvasUtilsFuzzerTest001(data, size);
    OHOS::Rosen::Drawing::DrawCanvasUtilsFuzzerTest002(data, size);
    OHOS::Rosen::Drawing::DrawCanvasUtilsFuzzerTest003(data, size);
    OHOS::Rosen::Drawing::DrawCanvasUtilsFuzzerTest004(data, size);
    OHOS::Rosen::Drawing::DrawCanvasUtilsFuzzerTest005(data, size);
    OHOS::Rosen::Drawing::DrawCanvasUtilsFuzzerTest006(data, size);
    return 0;
}
