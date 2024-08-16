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

#include "pixel_map_test.h"

#include <arm-linux-ohos/bits/alltypes.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_color_space.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_pixel_map.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_window/external_window.h>

#include "test_common.h"

#include "common/log_common.h"

const int32_t NUM_100 = 100;
const int32_t NUM_4 = 4;

void PixelMapGetFromNativePixelMap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        NativePixelMap_* native = nullptr;
        OH_Drawing_PixelMapGetFromNativePixelMap(native);
    }
}

void PixelMapGetFromOhPixelMapNative::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_PixelmapNative* pixelMapNative = nullptr;
        OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMapNative);
    }
}

void PixelMapDissolve::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Pixelmap_InitializationOptions* createOps = nullptr;
    int32_t imageWidth = NUM_100;
    int32_t imageHeight = NUM_100;
    size_t bufferSize = imageWidth * imageHeight * NUM_4;
    void* bitmapAddr = malloc(bufferSize);
    if (bitmapAddr == nullptr) {
        return;
    }
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t*)bitmapAddr)[i] = 0xFF00FF00;
    }
    OH_PixelmapNative* pixelMapNative = nullptr;
    OH_PixelmapNative_CreatePixelmap((uint8_t*)bitmapAddr, bufferSize, createOps, &pixelMapNative);
    OH_Drawing_PixelMap* pixelMap = OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMapNative);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PixelMapDissolve(pixelMap);
    }
    free(bitmapAddr);
    bitmapAddr = nullptr;
}
