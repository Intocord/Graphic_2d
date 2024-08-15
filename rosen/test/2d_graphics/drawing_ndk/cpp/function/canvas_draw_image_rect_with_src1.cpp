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

#include "canvas_draw_image_rect_with_src1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_bitmap.h>
#include <native_drawing/drawing_sampling_options.h>
#include "common/log_common.h"

void CanvasDrawImageRectWithSrc1::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xffff0000); // 0xff00ff00 color
    OH_Drawing_PenSetWidth(pen, 10);         // 10 pen's width

    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Bitmap *bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = {COLOR_FORMAT_BGRA_8888, ALPHA_FORMAT_OPAQUE};
    OH_Drawing_BitmapBuild(bitmap, 200, 200, &format); // 200, 200 width, height
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_SamplingOptions *samplingOptions =
        OH_Drawing_SamplingOptionsCreate(FILTER_MODE_LINEAR, MIPMAP_MODE_NEAREST);
    OH_Drawing_Rect *src = OH_Drawing_RectCreate(0, 0, 200, 200);     // 0, 0, 200, 200 rectangular parameter
    OH_Drawing_Rect *dst = OH_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 rectangular parameter
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, src, dst, samplingOptions, FAST_SRC_RECT_CONSTRAINT);
    OH_Drawing_CanvasDrawRect(canvas, src);
    OH_Drawing_CanvasDrawRect(canvas, dst);
    OH_Drawing_CanvasDetachPen(canvas);

    OH_Drawing_RectDestroy(src);
    OH_Drawing_RectDestroy(dst);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    OH_Drawing_PenDestroy(pen);
}

void CanvasDrawImageRectWithSrc1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}