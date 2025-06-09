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

#include "simple_performance_pixel_map_test.h"
#include <multimedia/image_framework/image/pixelmap_native.h>
#include "test_common.h"

const int32_t NUM_100 = 100;
const int32_t NUM_4 = 4;

void SimplePerformancePixelMapGetFromNativePixelMap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        NativePixelMap_* native = nullptr;
        OH_Drawing_PixelMapGetFromNativePixelMap(native);
    }
}

void SimplePerformancePixelMapGetFromOhPixelMapNative::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_PixelmapNative* pixelMapNative = nullptr;
        OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMapNative);
    }
}

void SimplePerformancePixelMapDissolve::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Pixelmap_InitializationOptions* options = nullptr;
    OH_PixelmapNative* pixelMap = nullptr;
    OH_PixelmapInitializationOptions_Create(&options);
    // 4 means width
    OH_PixelmapInitializationOptions_SetWidth(options, 4);
    // 4 means height
    OH_PixelmapInitializationOptions_SetHeight(options, 4);
    // 3 means RGBA format
    OH_PixelmapInitializationOptions_SetPixelFormat(options, 3);
    // 2 means ALPHA_FORMAT_PREMUL format
    OH_PixelmapInitializationOptions_SetAlphaType(options, 2);
    // 255 means rgba data
    uint8_t data[] = { 255, 255, 0, 255, 255, 255, 0, 255, 255, 255, 0, 255, 255, 255, 0, 255 };
    // 16 means data length
    size_t dataLength = 16;
    OH_PixelmapNative_CreatePixelmap(data, dataLength, options, &pixelMap);
    OH_Drawing_PixelMap* drPixelMap = OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMap);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PixelMapDissolve(drPixelMap);
    }
    OH_PixelmapNative_Release(pixelMap);
    OH_PixelmapInitializationOptions_Release(options);
}
