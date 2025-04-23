/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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
#include "staticFactory_fuzzer.h"
#include <cstddef>
#include <cstdint>
#include "get_object.h"
#include "text/font_arguments.h"
#include "text/typeface.h"
#include "image/gpu_context.h"
#include "include/gpu/vk/GrVkBackendContext.h"
#include "static_factory.h"

namespace OHOS {
namespace Rosen {
namespace {
} // namespace
namespace Drawing {
CMSTransferFuncType GetCmsTransferFuncType()
{
    CMSTransferFuncType cmsTransferFuncType = CMSTransferFuncType::SRGB;
    // 4 is the number of CMSTransferFuncType
    switch (GetObject<std::uint32_t>() % 4) {
        case 0:
            cmsTransferFuncType = CMSTransferFuncType::SRGB;
            break;
        case 1:
            cmsTransferFuncType = CMSTransferFuncType::DOT2;
            break;
        // 2 is index of LINEAR in CMSTransferFuncType
        case 2:
            cmsTransferFuncType = CMSTransferFuncType::LINEAR;
            break;
        // 3 is index of REC2020 in CMSTransferFuncType
        case 3:
            cmsTransferFuncType = CMSTransferFuncType::REC2020;
            break;
    }
    return cmsTransferFuncType;
}
CMSMatrixType GetCmsMatrixType()
{
    CMSMatrixType cmsMatrixType = CMSMatrixType::SRGB;
    // 5 is the number of CMSMatrixType
    switch (GetObject<std::uint32_t>() % 5) {
        case 0:
            cmsMatrixType = CMSMatrixType::SRGB;
            break;
        case 1:
            cmsMatrixType = CMSMatrixType::ADOBE_RGB;
            break;
        // 2 is index of DCIP3 in CMSMatrixType
        case 2:
            cmsMatrixType = CMSMatrixType::DCIP3;
            break;
        // 3 is index of REC2020 in CMSMatrixType
        case 3:
            cmsMatrixType = CMSMatrixType::REC2020;
            break;
        // 4 is index of XYZ in CMSMatrixType
        case 4:
            cmsMatrixType = CMSMatrixType::XYZ;
            break;
    }
    return cmsMatrixType;
}
bool StaticFactoryFuzzTest001Part1(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    GPUContext gpuContext;
    GrVkBackendContext grVkBackendContext;
    gpuContext.BuildFromVK(grVkBackendContext);
    TextureInfo info;
    info.SetWidth(GetObject<int>());

    CMSTransferFuncType cmsTransferFuncType = GetCmsTransferFuncType();

    CMSMatrixType cmsMatrixType = GetCmsMatrixType();

    std::shared_ptr<ColorSpace> colorSpace = ColorSpace::CreateRGB(cmsTransferFuncType, cmsMatrixType);
    TextureOrigin origin = GetObject<bool>() ? TextureOrigin::TOP_LEFT : TextureOrigin::BOTTOM_LEFT;
    // 11 is number of colortype
    ColorType colorType1 = (ColorType)(GetObject<std::uint32_t>() % 11);

    std::shared_ptr<Surface> surface1 =
        Surface::MakeFromBackendRenderTarget(&gpuContext, info, origin, colorType1, colorSpace, nullptr, nullptr);

    std::shared_ptr<Surface> surface2 = Drawing::StaticFactory::MakeFromBackendTexture(
        &gpuContext, info, origin, GetObject<int>(), colorType1, colorSpace, nullptr, nullptr);

    return true;
}

bool StaticFactoryFuzzTest001Part2(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    GPUContext gpuContext;
    GrVkBackendContext grVkBackendContext;
    gpuContext.BuildFromVK(grVkBackendContext);

    YUVInfo yuvInfo;
    std::shared_ptr<Image> image1 = Drawing::StaticFactory::MakeFromYUVAPixmaps(gpuContext, yuvInfo, nullptr);
    // 11 is number of colortype
    ColorType colorType2 = (ColorType)(GetObject<std::uint32_t>() % 11);
    // 4 is number of alphatype
    AlphaType alphaType = (AlphaType)(GetObject<std::uint32_t>() % 4);
    Drawing::ImageInfo imageInfo = { GetObject<int>(), GetObject<int>(), colorType2, alphaType };

    std::shared_ptr<Surface> surface3 = Drawing::StaticFactory::MakeRaster(imageInfo);

    std::shared_ptr<Data> pixels = std::make_shared<Data>();
    pixels->BuildWithCopy(data, size);
    std::shared_ptr<Image> image2 = Drawing::StaticFactory::MakeRasterData(imageInfo, pixels, GetObject<size_t>());

    std::shared_ptr<Surface> surface4 =
        Drawing::StaticFactory::MakeRasterDirect(imageInfo, nullptr, GetObject<size_t>());

    std::shared_ptr<Surface> surface5 =
        Drawing::StaticFactory::MakeRasterN32Premul(GetObject<int32_t>(), GetObject<int32_t>());

    std::shared_ptr<Surface> surface6 =
        Drawing::StaticFactory::MakeRenderTarget(&gpuContext, GetObject<bool>(), imageInfo);

    return true;
}

bool StaticFactoryFuzzTest001(const uint8_t* data, size_t size)
{
    return StaticFactoryFuzzTest001Part1(data, size) && StaticFactoryFuzzTest001Part2(data, size);
}

/*
 * 测试以下 StaticFactory 接口：
 * 1. DeserializeTypeface(const void* data, size_t size)
 * 2. DeserializeTextBlob(const void* data, size_t size, void* ctx)
 */
bool StaticFactoryFuzzTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    std::shared_ptr<Typeface> typeface = Drawing::StaticFactory::DeserializeTypeface(data, size);
    TextBlob::Context context = TextBlob::Context(typeface, GetObject<bool>());
    std::shared_ptr<TextBlob> textblob = Drawing::StaticFactory::DeserializeTextBlob(data, size, &context);
    return true;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::StaticFactoryFuzzTest001(data, size);
    OHOS::Rosen::Drawing::StaticFactoryFuzzTest002(data, size);
    return 0;
}
