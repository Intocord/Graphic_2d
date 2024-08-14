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

#include "canvas_get_image_info.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasGetImageInfo::OnTestFunction(OH_Drawing_Canvas *canvas) {
    int32_t w = 256; // 256 width
    int32_t h = 256; // 256 height
    OH_Drawing_Bitmap *bitmap = OH_Drawing_BitmapCreate();
    void *pixels = OH_Drawing_BitmapGetPixels(bitmap);
    OH_Drawing_Image_Info imageInfo = {w, h, COLOR_FORMAT_ARGB_4444, ALPHA_FORMAT_OPAQUE};
    OH_Drawing_BitmapFormat cFormat = {COLOR_FORMAT_ARGB_4444, ALPHA_FORMAT_OPAQUE};
    OH_Drawing_BitmapBuild(bitmap, w, h, &cFormat);
    OH_Drawing_Bitmap *cPixels = 0;
    cPixels = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, w);
    OH_Drawing_CanvasBind(canvas, cPixels);
    OH_Drawing_Image_Info canvasImageInfo;
    OH_Drawing_CanvasGetImageInfo(canvas, &canvasImageInfo);
    DRAWING_LOGI("CanvasGetImageInfo width is %{public}d", canvasImageInfo.width);
    DRAWING_LOGI("CanvasGetImageInfo height is %{public}d", canvasImageInfo.height);
    DRAWING_LOGI("CanvasGetImageInfo colorType is %{public}d", canvasImageInfo.colorType);
    DRAWING_LOGI("CanvasGetImageInfo alphaType is %{public}d", canvasImageInfo.alphaType);
    OH_Drawing_BitmapDestroy(cPixels);
    OH_Drawing_BitmapDestroy(bitmap);
}

void CanvasGetImageInfo::OnTestPerformance(OH_Drawing_Canvas *canvas) {}