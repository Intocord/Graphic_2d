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

#include "command/rs_command.h"
#include "command/rs_node_command.h"
#include "platform/ohos/rs_modifiers_draw.h"
#include "command/rs_canvas_node_command.h"
#include "render_context/memory_handler.h"

namespace OHOS {
namespace Rosen {

#if defined(RS_ENABLE_VK)
static sptr<SurfaceBuffer> DmaMemAlloc(
    const int32_t& width, const int32_t& height, const std::unique_ptr<Media::PixelMap>& pixelMap)
{
#if defined(_WIN32) || defined(_APPLE) || defined(A_PLATFORM) || defined(IOS_PLATFORM)
    RS_LOGE("RSModifiersDraw::DmaMemAlloc::Unsupport dma mem alloc");
    return nullptr;
#else
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    if (!surfaceBuffer) {
        RS_LOGE("RSModifiersDraw::DmaMemAlloc::SurfaceBuffer SurfaceBuffer::Create failed!");
        return nullptr;
    }
    BufferRequestConfig requestConfig = {
        .width = width,
        .height = height,
        .strideAlignment = 0x8,                // set 0x8 as default value to alloc SurfaceBufferImpl
        .format = GRAPHIC_PIXEL_FMT_RGBA_8888, // PixelFormat
        .usage = BUFFER_USAGE_CPU_READ | BUFFER_USAGE_HW_RENDER | BUFFER_USAGE_MEM_MMZ_CACHE | BUFFER_USAGE_MEM_DMA,
        .timeout = 0,
        .colorGamut = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB,
        .transform = GraphicTransformType::GRAPHIC_ROTATE_NONE,
    };
    GSError ret = surfaceBuffer->Alloc(requestConfig);
    if (ret != GSERROR_OK) {
        RS_LOGE("RSModifiersDraw::DmaMemAlloc::SurfaceBuffer Alloc failed, %{public}s", GSErrorStr(ret).c_str());
        return nullptr;
    }
    void* nativeBuffer = surfaceBuffer.GetRefPtr();
    OHOS::RefBase* ref = reinterpret_cast<OHOS::RefBase*>(nativeBuffer);
    ref->IncStrongRef(ref);
    int32_t bufferSize = pixelMap->GetByteCount();
    pixelMap->SetPixelsAddr(
        surfaceBuffer->GetVirAddr(), nativeBuffer, bufferSize, Media::AllocatorType::DMA_ALLOC, nullptr);
    return surfaceBuffer;
#endif
}

static std::shared_ptr<Drawing::Surface> CreateSurface(const std::unique_ptr<Media::PixelMap>& pixelMap,
    const int32_t& width, const int32_t& height, const std::string& cacheDir)
{
    sptr<SurfaceBuffer> surfaceBufferTmp = DmaMemAlloc(width, height, pixelMap);
    if (!surfaceBufferTmp) {
        RS_LOGE("RSModifiersDraw::CreateSurface::DmaMemAlloc fail.");
        return nullptr;
    }

    OHNativeWindowBuffer* nativeWindowBufferTmp = CreateNativeWindowBufferFromSurfaceBuffer(&surfaceBufferTmp);
    if (!nativeWindowBufferTmp) {
        RS_LOGE("RSModifiersDraw::CreateSurface::CreateNativeWindowBufferFromSurfaceBuffer fail");
        return nullptr;
    }

    Drawing::BackendTexture backendTextureTmp = NativeBufferUtils::MakeBackendTextureFromNativeBuffer(
        nativeWindowBufferTmp, surfaceBufferTmp->GetWidth(), surfaceBufferTmp->GetHeight());
    if (!backendTextureTmp.IsValid()) {
        DestroyNativeWindowBuffer(nativeWindowBufferTmp);
        RS_LOGE("RSModifiersDraw::CreateSurface::MakeBackendTextureFromNativeBuffer fail");
        return nullptr;
    }

    auto vkTextureInfo = backendTextureTmp.GetTextureInfo().GetVKTextureInfo();
    vkTextureInfo->imageUsageFlags = vkTextureInfo->imageUsageFlags | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    auto cleanUpHelper = new NativeBufferUtils::VulkanCleanupHelper(
        RsVulkanContext::GetSingleton(), vkTextureInfo->vkImage, vkTextureInfo->vkAlloc.memory);
    if (!cleanUpHelper) {
        DestroyNativeWindowBuffer(nativeWindowBufferTmp);
        RS_LOGE("RSModifiersDraw::CreateSurface::construct VulkanCleanupHelper fail.");
        return nullptr;
    }
    auto gpuContext = RsVulkanContext::GetSingleton().CreateDrawingContext();
    Drawing::GPUContextOptions options;
    auto handler = std::make_shared<MemoryHandler>();
    std::string vulkanVersion = RsVulkanContext::GetSingleton().GetVulkanVersion();
    auto size = vulkanVersion.size();
    handler->ConfigureContext(&options, vulkanVersion.c_str(), size, cacheDir, false);

    if (!gpuContext) {
        RS_LOGE("RSModifiersDraw::CreateSurface::CreateDrawingContext fail.");
        delete cleanUpHelper;
        cleanUpHelper = nullptr;
        DestroyNativeWindowBuffer(nativeWindowBufferTmp);
        return nullptr;
    }
    std::shared_ptr<Drawing::Surface> drawingSurface = Drawing::Surface::MakeFromBackendTexture(gpuContext.get(),
        backendTextureTmp.GetTextureInfo(), Drawing::TextureOrigin::TOP_LEFT, 1,
        Drawing::ColorType::COLORTYPE_RGBA_8888, nullptr, NativeBufferUtils::DeleteVkImage, cleanUpHelper);
    if (!drawingSurface) {
        delete cleanUpHelper;
        cleanUpHelper = nullptr;
        RS_LOGE("RSModifiersDraw::CreateSurface::MakeFromBackendTexture fail.");
    }
    DestroyNativeWindowBuffer(nativeWindowBufferTmp);
    return drawingSurface;
}

std::shared_ptr<Drawing::DrawCmdList> RSModifiersDraw::MakePixelMapDrawCmdList(
    std::shared_ptr<Drawing::DrawCmdList>& recording, const uint64_t nodeId, const std::string& cacheDir,
    const bool makeNewDrawCmdList)
{
    static constexpr float OFFSET_COORDANATE = 0.5f;
    int32_t width = static_cast<int32_t>(recording->GetWidth() + OFFSET_COORDANATE);
    int32_t height = static_cast<int32_t>(recording->GetHeight() + OFFSET_COORDANATE);
    RS_TRACE_NAME_FMT("ModifierDraw W:%d, H:%d, id=%u", width, height, nodeId);
    Media::InitializationOptions options;
    options.size.width = width;
    options.size.height = height;
    options.srcPixelFormat = Media::PixelFormat::RGBA_8888;
    options.pixelFormat = Media::PixelFormat::RGBA_8888;
    auto pixelMap = Media::PixelMap::Create(options);
    if (!pixelMap) {
        RS_LOGE("RSModifersDraw::MakePixelMapDrawCmdList::PixelMap Create fail. %{public}s",
            recording->GetOpsWithDesc().c_str());
        return recording;
    }
    auto drawingSurface = CreateSurface(pixelMap, width, height, cacheDir);
    if (!drawingSurface) {
        RS_LOGE("RSModifersDraw::MakePixelMapDrawCmdList::drawingSurface Create fail. %{public}s",
            recording->GetOpsWithDesc().c_str());
        return recording;
    }
    auto tmpCanvas = drawingSurface->GetCanvas();
    recording->Playback(*tmpCanvas, nullptr);
    if(RSSystemProperties::GetHybridRenderDfxEnabled()) {
        // Enable blue rect border to indicate which is processed by Hybrid rendering.
        Drawing::Pen pen;
        pen.SetWidth(10);
        pen.SetColor(Drawing::Color::COLOR_BLUE);
        tmpCanvas->AttachPen(pen);
        auto rect = Drawing::Rect(0, 0, width, height);
        tmpCanvas->DrawRect(rect);
        tmpCanvas->DetachPen();
    }
    drawingSurface->FlushAndSubmit();

    std::shared_ptr<Drawing::DrawCmdList> pixelMapDrawCmdList = nullptr;
    if (makeNewDrawCmdList) {
        pixelMapDrawCmdList =
            std::make_shared<Drawing::DrawCmdList>(width, height, Drawing::DrawCmdList::UnmarshalMode::IMMEDIATE);
    } else {
        recording->ClearOp();
        pixelMapDrawCmdList = recording;
    }
    Drawing::AdaptiveImageInfo adaptiveImageInfo = { 0, 0, {}, 1.0, 0, width, height };
    auto object = std::make_shared<RSExtendImageObject>(std::move(pixelMap), adaptiveImageInfo);
    auto objectHandle = Drawing::CmdListHelper::AddImageObjectToCmdList(*pixelMapDrawCmdList, object);
    Drawing::PaintHandle paintHandle;
    paintHandle.isAntiAlias = true;
    paintHandle.style = Drawing::Paint::PaintStyle::PAINT_FILL;
    Drawing::SamplingOptions sampling(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::LINEAR);
    pixelMapDrawCmdList->AddDrawOp<Drawing::DrawPixelMapWithParmOpItem::ConstructorHandle>(
        objectHandle, sampling, paintHandle);
    return pixelMapDrawCmdList;
}

static bool targetCommad(const std::unique_ptr<RSCommand>& cmd) {
    if (cmd == nullptr) {
        return false;
    }

    bool targetCmd = false;
    switch (cmd->GetType()) {
        case RSCommandType::RS_NODE:
            if (cmd->GetSubType() == OHOS::Rosen::RSNodeCommandType::UPDATE_MODIFIER_DRAW_CMD_LIST) {
                targetCmd = true;
            }
            break;
        case RSCommandType::CANVAS_NODE:
            if (cmd->GetSubType() == OHOS::Rosen::RSCanvasNodeCommandType::CANVAS_NODE_UPDATE_RECORDING) {
                targetCmd = true;
            }
            break;
        default:
            break;
    }
    return targetCmd;
}

std::unique_ptr<RSTransactionData>& RSModifiersDraw::ConvertTransaction(
    std::unique_ptr<RSTransactionData>& transactionData, const std::string& cacheDir)
{
    if (transactionData == nullptr) {
        return transactionData;
    }

    for (auto& [nodeId, followType, command] : transactionData->GetPayload()) {
        if (!targetCommad(command)) {
            continue;
        }
        auto drawCmdList = command->GetDrawCmdList();
        if (drawCmdList == nullptr || !drawCmdList->GetHybridRender() || drawCmdList->IsEmpty()) {
                continue;
        }

        MakePixelMapDrawCmdList(drawCmdList, nodeId, cacheDir, false);
    }

    return transactionData;
}
#endif
} // namespace Rosen
} // namespace OHOS
