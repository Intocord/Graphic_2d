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

#include "drawing_gpu_context_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#ifdef RS_ENABLE_GPU
#include "drawing_gpu_context_manager.h"
#endif

#include "drawing_gpu_context.h"
#include "pipeline/rs_recording_canvas.h"
#include "image/gpu_context.h"

constexpr size_t DATA_MIN_SIZE = 2;

namespace OHOS {
namespace Rosen {
namespace Drawing {
void DrawGpuContextFuzzerTest001(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;
    OH_Drawing_GpuContextOptions ops1;
    ops.allowPathMaskCaching = GetObject<bool>();
    OH_Drawing_GpuContext* gpuContext1 =  OH_Drawing_GpuContextCreateFromGL(ops1);
    OH_Drawing_GpuContextDestroy(gpuContext1);

    OH_Drawing_GpuContextOptions ops2;
    ops2.allowPathMaskCaching = GetObject<bool>();

    OH_Drawing_GpuContext* gpuContext2 =  OH_Drawing_GpuContextCreate(ops2);
    OH_Drawing_GpuContextDestroy(gpuContext2);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::DrawGpuContextFuzzerTest001(data, size);
    return 0;
}
