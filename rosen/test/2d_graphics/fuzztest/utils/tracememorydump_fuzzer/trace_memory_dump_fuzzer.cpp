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

#include "trace_memory_dump_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "get_object.h"
#include "skia_adapter/skia_canvas.h"
#include "utils/memory_stream.h"
#include "image/trace_memory_dump.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr size_t MATH_ONE = 1;
constexpr size_t ARRAY_MAX_SIZE = 5000;
} // namespace

namespace Drawing {
void TraceMemoryDumpFuzzTest000(const uint8_t* data, size_t size)
{
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t strSize = GetObject<uint32_t>() % ARRAY_MAX_SIZE + MATH_ONE;

    char* dumpName = new char[strSize];
    char* categoryKey = new char[strSize];
    char* valueName = new char[strSize];
    char* units = new char[strSize];
    for (size_t i = 0; i < strSize - 1; i++) {
        categoryKey[i] = GetObject<char>();
        dumpName[i] = GetObject<char>();
        valueName[i] = GetObject<char>();
        units[i] = GetObject<char>();
    }
    categoryKey[strSize - MATH_ONE] = '\0';
    dumpName[strSize - MATH_ONE] = '\0';
    valueName[strSize - MATH_ONE] = '\0';
    units[strSize - MATH_ONE] = '\0';
    bool itemizeType = GetObject<bool>();
    TraceMemoryDump dump(categoryKey, itemizeType);
    dump.DumpNumericValue(dumpName, valueName, units, GetObject<uint64_t>());
    dump.DumpStringValue(dumpName, valueName, units);
    OHOS::Rosen::DfxString log;
    dump.LogOutput(log);
    dump.LogTotals(log);

    // DDGRBuilder::Init
    BuilderFlags flags = BuilderFlags::HAS_COLORS_BUILDER_FLAG;
    size_t vertCounts = GetObject<size_t>() % 5000;
    size_t indexCount = GetObject<size_t>() % 5000;
    Vertices::Builder builder(VertexMode::TRIANGLEFAN_VERTEXMODE, vertCounts, indexCount, static_cast<uint32_t>(flags));
    // MakeCopy
    Point points[] = {{GetObject<scalar>(), GetObject<scalar>()}, {GetObject<scalar>(), GetObject<scalar>()},
        {GetObject<scalar>(), GetObject<scalar>()}};
    Point texs[] = {{GetObject<scalar>(), GetObject<scalar>()}, {GetObject<scalar>(), GetObject<scalar>()},
        {GetObject<scalar>(), GetObject<scalar>()}};
    ColorQuad colors[] = {GetObject<ColorQuad>(), GetObject<ColorQuad>(), GetObject<ColorQuad>()};
    auto ver = builder.Detach();
    ver->MakeCopy(VertexMode::TRIANGLEFAN_VERTEXMODE, GetObject<int>(), points, texs, colors);
    uint16_t indices[] = {GetObject<uint16_t>(), GetObject<uint16_t>(), GetObject<uint16_t>()};
    ver->MakeCopy(VertexMode::TRIANGLEFAN_VERTEXMODE, GetObject<int>(), points, texs, colors, GetObject<int>(),
        indices);
    // Deserialize
    std::shared_ptr<Data> dataPtr = std::make_shared<Data>();
    ver->Deserialize(dataPtr);

    // DDGRData::BuildFromOHNativeBuffer
    OH_NativeBuffer *NativeBuffer = nullptr;
    size_t pandaSize = GetObject<size_t>();
    std::shared_ptr<Data> imageData = std::make_shared<Data>();
    imageData->BuildFromOHNativeBuffer(NativeBuffer, pandaSize);
    // DDGRData::BuildUninitialized
    Bitmap bmp;
    BitmapFormat format {COLORTYPE_RGBA_8888, ALPHATYPE_OPAQUE};
    bmp.Build(GetObject<int32_t>(), GetObject<int32_t>(), format); // bitmap width and height
    bmp.ClearWithColor(GetObject<ColorQuad>());
    Image image;
    image.BuildFromBitmap(bmp);
    size_t rowBytes = image.GetImageInfo().GetBytesPerPixel() * image.GetWidth();
    dataPtr->BuildUninitialized(rowBytes * image.GetHeight());
    // DDGRGPUContext::DumpGpuStats
    GPUContext context {};
    GPUContextOptions opt;
    context.BuildFromGL(opt);
    std::string str("hello");
    context.DumpGpuStats(str);
    // DDGRGPUContext::DumpMemoryStatistics
    TraceMemoryDump traceMemoryDump("category", true);
    traceMemoryDump.DumpNumericValue(dumpName, valueName, units, GetObject<uint64_t>());
    traceMemoryDump.DumpStringValue(dumpName, valueName, units);
    traceMemoryDump.LogOutput(log);
    traceMemoryDump.LogTotals(log);
    context.DumpMemoryStatistics(&traceMemoryDump);
    // DDGRGPUContext::DumpMemoryStatisticsByTag
    GPUResourceTag tag(0, 0, 0, 0, "tag");
    context.DumpMemoryStatisticsByTag(&traceMemoryDump, tag);
    delete [] dumpName;
    dumpName = nullptr;
    delete [] categoryKey;
    categoryKey = nullptr;
    delete [] valueName;
    valueName = nullptr;
    delete [] units;
    units = nullptr;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::TraceMemoryDumpFuzzTest000(data, size);

    return 0;
}