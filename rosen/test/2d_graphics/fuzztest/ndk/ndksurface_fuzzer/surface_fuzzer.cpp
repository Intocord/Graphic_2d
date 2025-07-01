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

#include "surface_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "get_object.h"
#include "EGL/egl.h"
#include "EGL/eglext.h"
#include "GLES3/gl32.h"

#include "drawing_canvas.h"
#include "drawing_gpu_context.h"
#include "drawing_surface.h"
#include "ui/rs_surface_node.h"
#include "ui/rs_display_node.h"
#include "native_window.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
constexpr int MAX_ARRAY_SIZE = 10;
void SurfaceFuzzTest000(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    // Due to conflicts between libfuzzer and dlclose, effective use cases cannot be provided.
    OH_Drawing_SurfaceGetCanvas(nullptr);
    OH_Drawing_SurfaceDestroy(nullptr);

    return;
}

void SurfaceFuzzTest001(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;
    OH_Drawing_GpuContextOptions ops1;
    ops1.allowPathMaskCaching = GetObject<bool>();
    OH_Drawing_GpuContext* gpuContext1 =  OH_Drawing_GpuContextCreateFromGL(ops1);

    int32_t width = GetObject<int32_t>() % MAX_ARRAY_SIZE;
    int32_t height = GetObject<int32_t>() % MAX_ARRAY_SIZE;
    OH_Drawing_Image_Info imageInfo = {width, height,
        GetObject<OH_Drawing_ColorFormat>(), GetObject<OH_Drawing_AlphaFormat>()};
    OH_Drawing_Surface* surface =
        OH_Drawing_SurfaceCreateFromGpuContext(gpuContext1, GetObject<bool>(), imageInfo);

    Drawing::Surface* drawSurface = reinterpret_cast<Drawing::Surface*>(surface);
    if (drawSurface != nullptr) {
        delete drawSurface;
    }
    OH_Drawing_SurfaceDestroy(surface);
    OH_Drawing_GpuContextDestroy(gpuContext1);
}

void SurfaceFuzzTest002(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;
    OH_Drawing_GpuContextOptions ops1;
    ops1.allowPathMaskCaching = GetObject<bool>();
    OH_Drawing_GpuContext* gpuContext1 =  OH_Drawing_GpuContextCreateFromGL(ops1);

    int32_t width = GetObject<int32_t>() % MAX_ARRAY_SIZE;
    int32_t height = GetObject<int32_t>() % MAX_ARRAY_SIZE;
    OH_Drawing_Image_Info imageInfo = {width, height,
        GetObject<OH_Drawing_ColorFormat>(), GetObject<OH_Drawing_AlphaFormat>()};
    OH_Drawing_Surface* surface =
        OH_Drawing_SurfaceCreateOnScreen(gpuContext1, imageInfo, nullptr);
    OH_Drawing_GpuContextDestroy(gpuContext1);
    OH_Drawing_SurfaceDestroy(surface);
    RSSurfaceNodeConfig config;
    std::shared_ptr<RSSurfaceNode> surfaceNode = RSSurfaceNode::Create(config);
    if (surfaceNode != nullptr) {
        sptr<OHOS::Surface> surf = surfaceNode->GetSurface();
        OHNativeWindow *window = CreateNativeWindowFromSurface(&surf);
        OH_Drawing_GpuContextOptions ops2;
        ops2.allowPathMaskCaching = GetObject<bool>();
        OH_Drawing_GpuContext* gpuContext2 =  OH_Drawing_GpuContextCreateFromGL(ops2);

        int32_t width1 = GetObject<int32_t>() % MAX_ARRAY_SIZE;
        int32_t height1 = GetObject<int32_t>() % MAX_ARRAY_SIZE;
        OH_Drawing_Image_Info imageInfo2 = {width1, height1,
            GetObject<OH_Drawing_ColorFormat>(), GetObject<OH_Drawing_AlphaFormat>()};

        OH_Drawing_Surface* surface2 =
            OH_Drawing_SurfaceCreateOnScreen(gpuContext2, imageInfo2, window);
        OH_Drawing_Canvas* canvas = OH_Drawing_SurfaceGetCanvas(surface2);
        OH_Drawing_GpuContextDestroy(gpuContext2);
        OH_Drawing_SurfaceDestroy(surface2);
        if (window != nullptr) {
            delete window;
        }
        OH_Drawing_CanvasDestroy(canvas);
    }

    OH_Drawing_SurfaceFlush(nullptr);
    OH_Drawing_SurfaceDestroy(nullptr);
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::SurfaceFuzzTest000(data, size);
    OHOS::Rosen::Drawing::SurfaceFuzzTest001(data, size);
    OHOS::Rosen::Drawing::SurfaceFuzzTest002(data, size);
    return 0;
}