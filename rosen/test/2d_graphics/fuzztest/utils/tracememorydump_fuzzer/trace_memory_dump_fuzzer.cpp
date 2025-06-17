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
struct CharBuffers {
    char* dumpName;
    char* categoryKey;
    char* valueName;
    char* units;
};

CharBuffers CreateCharBuffers()
{
    CharBuffers buffers;
    uint32_t strSize = GetObject<uint32_t>() % ARRAY_MAX_SIZE + MATH_ONE;
    buffers.dumpName = new char[strSize];
    buffers.categoryKey = new char[strSize];
    buffers.valueName = new char[strSize];
    buffers.units = new char[strSize];
    for (size_t i = 0; i < strSize - 1; i++) {
        buffers.categoryKey[i] = GetObject<char>();
        buffers.dumpName[i] = GetObject<char>();
        buffers.valueName[i] = GetObject<char>();
        buffers.units[i] = GetObject<char>();
    }
    buffers.categoryKey[strSize - 1] = '\0';
    buffers.dumpName[strSize - 1] = '\0';
    buffers.valueName[strSize - 1] = '\0';
    buffers.units[strSize - 1] = '\0';
    return buffers;
}

void DestroyCharBuffers(CharBuffers& buffers)
{
    delete[] buffers.dumpName;
    buffers.dumpName = nullptr;
    delete[] buffers.categoryKey;
    buffers.categoryKey = nullptr;
    delete[] buffers.valueName;
    buffers.valueName = nullptr;
    delete[] buffers.units;
    buffers.units = nullptr;
}

void TraceMemoryDumpFuzzTest000Part1(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    CharBuffers buffers = CreateCharBuffers();

    bool itemizeType = GetObject<bool>();
    TraceMemoryDump dump(buffers.categoryKey, itemizeType);
    dump.DumpNumericValue(buffers.dumpName, buffers.valueName, buffers.units, GetObject<uint64_t>());
    dump.DumpStringValue(buffers.dumpName, buffers.valueName, buffers.units);
    OHOS::Rosen::DfxString log;
    dump.LogOutput(log);
    dump.LogTotals(log);

    BuilderFlags flags = BuilderFlags::HAS_COLORS_BUILDER_FLAG;
    size_t vertCounts = GetObject<size_t>() % 5000;
    size_t indexCount = GetObject<size_t>() % 5000;
    Vertices::Builder builder(VertexMode::TRIANGLEFAN_VERTEXMODE, vertCounts, indexCount, static_cast<uint32_t>(flags));

    Point points[] = { { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() } };
    Point texs[] = { { GetObject<scalar>(), GetObject<scalar>() }, { GetObject<scalar>(), GetObject<scalar>() },
        { GetObject<scalar>(), GetObject<scalar>() } };
    ColorQuad colors[] = { GetObject<ColorQuad>(), GetObject<ColorQuad>(), GetObject<ColorQuad>() };
    auto ver = builder.Detach();
    ver->MakeCopy(VertexMode::TRIANGLEFAN_VERTEXMODE, GetObject<int>(), points, texs, colors);
    uint16_t indices[] = { GetObject<uint16_t>(), GetObject<uint16_t>(), GetObject<uint16_t>() };
    ver->MakeCopy(
        VertexMode::TRIANGLEFAN_VERTEXMODE, GetObject<int>(), points, texs, colors, GetObject<int>(), indices);

    DestroyCharBuffers(buffers);
}

void TraceMemoryDumpFuzzTest000Part2(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    CharBuffers buffers = CreateCharBuffers();

    std::shared_ptr<Data> dataPtr = std::make_shared<Data>();
    std::shared_ptr<Vertices> ver = std::make_shared<Vertices>();
    ver->Deserialize(dataPtr);

    OH_NativeBuffer* NativeBuffer = nullptr;
    size_t pandaSize = GetObject<size_t>();
    std::shared_ptr<Data> imageData = std::make_shared<Data>();
    imageData->BuildFromOHNativeBuffer(NativeBuffer, pandaSize);

    Bitmap bmp;
    BitmapFormat format { COLORTYPE_RGBA_8888, ALPHATYPE_OPAQUE };
    bmp.Build(GetObject<int32_t>(), GetObject<int32_t>(), format);
    bmp.ClearWithColor(GetObject<ColorQuad>());
    Image image;
    image.BuildFromBitmap(bmp);
    size_t rowBytes = image.GetImageInfo().GetBytesPerPixel() * image.GetWidth();
    dataPtr->BuildUninitialized(rowBytes * image.GetHeight());
    GPUContext context {};
    GPUContextOptions opt;
    context.BuildFromGL(opt);
    std::string str("hello");
    context.DumpGpuStats(str);
    TraceMemoryDump traceMemoryDump("category", true);
    traceMemoryDump.DumpNumericValue(buffers.dumpName, buffers.valueName, buffers.units, GetObject<uint64_t>());
    traceMemoryDump.DumpStringValue(buffers.dumpName, buffers.valueName, buffers.units);
    OHOS::Rosen::DfxString log;
    traceMemoryDump.LogOutput(log);
    traceMemoryDump.LogTotals(log);
    context.DumpMemoryStatistics(&traceMemoryDump);

    GPUResourceTag tag(0, 0, 0, 0, "tag");
    context.DumpMemoryStatisticsByTag(&traceMemoryDump, tag);
    DestroyCharBuffers(buffers);
}

void TraceMemoryDumpFuzzTest000(const uint8_t* data, size_t size)
{
    TraceMemoryDumpFuzzTest000Part1(data, size);
    TraceMemoryDumpFuzzTest000Part2(data, size);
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