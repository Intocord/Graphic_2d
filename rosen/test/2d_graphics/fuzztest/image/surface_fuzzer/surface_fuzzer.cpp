/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include <memory>

#include "surface_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "get_object.h"
#include "image_native/pixel_map.h"
#include "image/bitmap.h"
#include "image/image.h"
#include "image/gpu_context.h"
#include "include/gpu/vk/GrVkBackendContext.h"
#include "utils/rect.h"
#include "draw/surface.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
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

bool BuildSurfaceFuzzTest000Part1(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    int32_t width = GetObject<int32_t>();
    int32_t height = GetObject<int32_t>();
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
    // 11 is number of colortype
    ColorType colorType2 = (ColorType)(GetObject<std::uint32_t>() % 11);
    // 4 is number of alphaType1
    AlphaType alphaType1 = (AlphaType)(GetObject<std::uint32_t>() % 4);
    if (width <= 0 || height <= 0) {
        return false;
    }
    Drawing::ImageInfo imageInfo = { width, height, colorType2, alphaType1 };
    std::shared_ptr<Surface> surface2 = Drawing::Surface::MakeRaster(imageInfo);
    std::shared_ptr<Surface> surface3 = Drawing::Surface::MakeRasterDirect(imageInfo, nullptr, GetObject<size_t>());
    std::shared_ptr<Surface> surface4 = Drawing::Surface::MakeRasterN32Premul(width, height);
    std::shared_ptr<Surface> surface5 =
        Drawing::Surface::MakeRenderTarget(&gpuContext, GetObject<bool>(), ImageInfo::MakeN32Premul(width, height));

    return true;
}

BackendAccess GetBackendAccess()
{
    BackendAccess backendAccess = BackendAccess::FLUSH_READ;
    // 3 is the number of BackendAccess
    switch (GetObject<std::uint32_t>() % 3) {
        case 0:
            backendAccess = BackendAccess::FLUSH_READ;
            break;
        case 1:
            backendAccess = BackendAccess::FLUSH_WRITE;
            break;
        // 2 is index of DISCARD_WRITE in BackendAccess
        case 2:
            backendAccess = BackendAccess::DISCARD_WRITE;
            break;
    }
    return backendAccess;
}

bool BuildSurfaceFuzzTest000Part2(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return false;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;
    int32_t width = GetObject<int32_t>();
    int32_t height = GetObject<int32_t>();
    Bitmap bitmap;
    // 11 is number of colortype
    ColorType colorType3 = (ColorType)(GetObject<std::uint32_t>() % 11);
    // 4 is number of alphaType
    AlphaType alphaType2 = (AlphaType)(GetObject<std::uint32_t>() % 4);
    BitmapFormat bitmapFormat = { colorType3, alphaType2 };
    bitmap.Build(width, height, bitmapFormat);
    if (bitmap.GetWidth() != width || bitmap.GetHeight() != height) {
        return false;
    }
    bitmap.ClearWithColor(GetObject<ColorQuad>());
    GPUContext gpuContext;
    std::shared_ptr<Surface> surface1 = Surface::MakeFromBackendRenderTarget(
        &gpuContext, TextureInfo(), TextureOrigin::TOP_LEFT, colorType3, nullptr, nullptr, nullptr);
    if (surface1 == nullptr) {
        return false;
    }
    Drawing::Surface surface(*surface1);
    surface.Bind(bitmap);
    Drawing::FlushInfo drawingFlushInfo = GetObject<Drawing::FlushInfo>();
    drawingFlushInfo.finishedProc = nullptr;
    drawingFlushInfo.submittedProc = nullptr;
    surface.Flush(&drawingFlushInfo);

    BackendAccess backendAccess = GetBackendAccess();
    surface.GetBackendTexture(backendAccess);
    std::shared_ptr<Image> image = surface.GetImageSnapshot();
    RectI rect(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>());
    image = surface.GetImageSnapshot(rect, GetObject<bool>());
    surface.GetCanvas();
    const std::vector<RectI> rects = { RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(),
                                           GetObject<int32_t>()),
        RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>()),
        RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>()) };
    surface.SetDrawingArea(rects);
    int32_t waitTime = GetObject<int32_t>() / 2;
    VkSemaphore semaphore { VK_NULL_HANDLE };
    surface.Wait(waitTime, semaphore);
    return true;
}

bool BuildSurfaceFuzzTest000(const uint8_t* data, size_t size)
{
    return BuildSurfaceFuzzTest000Part1(data, size) && BuildSurfaceFuzzTest000Part2(data, size);
}

/*
 * 测试以下 Surface 接口：
 * 1. Flush
 * 2. MakeSurface
 * 3. GetBackendTexture
 * 4. SetDrawingArea
 * 5. Wait
 */
bool BuildSurfaceFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    int32_t width = GetObject<int32_t>();
    int32_t height = GetObject<int32_t>();
    ColorType colorType1 = (ColorType) (GetObject<std::uint32_t>() % 11);
    AlphaType alphaType1 = (AlphaType) (GetObject<std::uint32_t>() % 4);
    if (width <= 0 || height <= 0) {
        return false;
    }
    Drawing::ImageInfo imageInfo = {width, height, colorType1, alphaType1};
    Drawing::Surface surface;
    std::shared_ptr<Surface> surface1 = std::make_shared<Surface>(surface);
    std::shared_ptr<Surface> surface3 = Drawing::Surface::MakeRaster(imageInfo);
    if (surface1 == nullptr || surface3 == nullptr) {
        return false;
    }
    Drawing::Surface surface2(*surface1);
    surface2.MakeSurface(width, height);
    Bitmap bitmap;
    surface2.Bind(bitmap);
    std::shared_ptr<Image> image = surface2.GetImageSnapshot();
    RectI rect(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>());
    image = surface2.GetImageSnapshot(rect, GetObject<bool>());
    surface3->MakeSurface(imageInfo);
    BackendAccess access = GetObject<BackendAccess>();
    surface3->GetBackendTexture(access);
    Drawing::FlushInfo drawingFlushInfo = GetObject<Drawing::FlushInfo>();
    drawingFlushInfo.finishedProc = nullptr;
    drawingFlushInfo.submittedProc = nullptr;
    surface3->Flush(&drawingFlushInfo);
    const std::vector<RectI> rects = {
        RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>()),
        RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>()),
        RectI(GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>(), GetObject<int32_t>())
    };
    surface3->SetDrawingArea(rects);
    int32_t waitTime = GetObject<int32_t>() / 2;
    VkSemaphore semaphore { VK_NULL_HANDLE };
    surface3->Wait(waitTime, semaphore);
    return true;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::BuildSurfaceFuzzTest000(data, size);
    OHOS::Rosen::Drawing::BuildSurfaceFuzzTest001(data, size);
    return 0;
}