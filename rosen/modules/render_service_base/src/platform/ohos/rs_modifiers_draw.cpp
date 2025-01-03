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

#include "platform/ohos/rs_modifiers_draw.h"

#include "command/rs_command.h"
#include "command/rs_node_command.h"
#include "command/rs_canvas_node_command.h"
#include "render_context/memory_handler.h"
#include "pipeline/rs_modifiers_draw_thread.h"
#include "ffrt_inner.h"
#include "qos.h"

namespace OHOS {
namespace Rosen {

std::mutex RSModifiersDraw::surfaceMutex_;
std::unordered_map<NodeId, std::pair<std::shared_ptr<Drawing::Surface>,
    std::shared_ptr<Media::PixelMap>>> RSModifiersDraw::surfaceMap_;

sptr<SurfaceBuffer> RSModifiersDraw::DmaMemAlloc(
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

std::shared_ptr<Drawing::Surface> RSModifiersDraw::CreateSurface(const std::unique_ptr<Media::PixelMap>& pixelMap,
    const int32_t& width, const int32_t& height)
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
    handler->ConfigureContext(&options, vulkanVersion.c_str(), size,
        RSModifiersDrawThread::Instance().GetCacheDir(), false);

    if (!gpuContext) {
        RS_LOGE("RSModifiersDraw::CreateSurface::CreateDrawingContext fail.");
        delete cleanUpHelper;
        cleanUpHelper = nullptr;
        DestroyNativeWindowBuffer(nativeWindowBufferTmp);
        return nullptr;
    }
    std::shared_ptr<Drawing::Surface> drawingSurface = Drawing::Surface::MakeFromBackendTexture(gpuContext.get(),
        backendTextureTmp.GetTextureInfo(), Drawing::TextureOrigin::TOP_LEFT, 1,
        Drawing::ColorType::COLORTYPE_RGBA_8888, Drawing::ColorSpace::CreateSRGB(), NativeBufferUtils::DeleteVkImage,
        cleanUpHelper);
    if (!drawingSurface) {
        delete cleanUpHelper;
        cleanUpHelper = nullptr;
        RS_LOGE("RSModifiersDraw::CreateSurface::MakeFromBackendTexture fail.");
    }
    DestroyNativeWindowBuffer(nativeWindowBufferTmp);
    return drawingSurface;
}

void RSModifiersDraw::Playback(
    std::shared_ptr<Drawing::Surface>& surface, const std::shared_ptr<Drawing::DrawCmdList>& cmdList, bool isCanvasType)
{
    auto canvas = surface->GetCanvas();
    cmdList->Playback(*canvas);
    if (RSSystemProperties::GetHybridRenderDfxEnabled()) {
        auto matrix = canvas->GetTotalMatrix();
        auto scaleX = matrix.Get(Drawing::Matrix::Index::SCALE_X);
        auto scaleY = matrix.Get(Drawing::Matrix::Index::SCALE_Y);
        matrix.Set(Drawing::Matrix::Index::SCALE_X, 1.f);
        matrix.Set(Drawing::Matrix::Index::SCALE_Y, 1.f);
        canvas->SetMatrix(matrix);
        Drawing::Pen pen;
        pen.SetWidth(10); // DFX border width 10
        pen.SetColor(isCanvasType ? 0xFFFF8000 : Drawing::Color::COLOR_BLUE); // 0xFFFF8000 is orange
        canvas->AttachPen(pen);
        auto rect = Drawing::Rect(0, 0, cmdList->GetWidth(), cmdList->GetHeight());
        canvas->DrawRect(rect);
        canvas->DetachPen();
        matrix.Set(Drawing::Matrix::Index::SCALE_X, scaleX);
        matrix.Set(Drawing::Matrix::Index::SCALE_Y, scaleY);
        canvas->SetMatrix(matrix);
    }
    surface->FlushAndSubmit(isCanvasType);
}

void RSModifiersDraw::AddPixelMapDrawOp(const std::shared_ptr<Drawing::DrawCmdList>& cmdList,
    std::shared_ptr<Media::PixelMap> pixelMap, int32_t width, int32_t height)
{
    Drawing::AdaptiveImageInfo adaptiveImageInfo = { 0, 0, {}, 1.0, 0, width, height };
    auto object = std::make_shared<RSExtendImageObject>(pixelMap, adaptiveImageInfo);
    auto objectHandle = Drawing::CmdListHelper::AddImageObjectToCmdList(*cmdList, object);
    Drawing::PaintHandle paintHandle;
    paintHandle.isAntiAlias = true;
    paintHandle.blenderEnabled = true;
    paintHandle.style = Drawing::Paint::PaintStyle::PAINT_FILL;
    Drawing::SamplingOptions sampling(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::LINEAR);
    cmdList->AddDrawOp<Drawing::DrawPixelMapWithParmOpItem::ConstructorHandle>(
        objectHandle, sampling, paintHandle);
}

void RSModifiersDraw::MakePixelMapDrawCmdListForCanvas(const std::shared_ptr<Drawing::DrawCmdList>& cmdList,
    const NodeId nodeId)
{
    int32_t width = cmdList->GetWidth();
    int32_t height = cmdList->GetHeight();
    RS_TRACE_NAME_FMT("RSModifiersDraw_Canvas W:%d, H:%d, id=%" PRId64, width, height, nodeId);
    auto surfaceAndPixelMap = GetSurfaceAndPixelMapByNodeId(nodeId);
    if (surfaceAndPixelMap.first == nullptr || surfaceAndPixelMap.second == nullptr) {
        ResetSurfaceByNodeId(width, height, nodeId);
        surfaceAndPixelMap = GetSurfaceAndPixelMapByNodeId(nodeId);
    }
    if (surfaceAndPixelMap.second == nullptr) {
        RS_LOGE("RSModifiersDraw::MakePixelMapDrawCmdListForCanvas PixelMap Create fail, %{public}s",
            cmdList->GetOpsWithDesc().c_str());
        return;
    }
    if (surfaceAndPixelMap.first == nullptr) {
        RS_LOGE("RSModifiersDraw::MakePixelMapDrawCmdListForCanvas Surface Create fail, %{public}s",
            cmdList->GetOpsWithDesc().c_str());
        return;
    }
    Playback(surfaceAndPixelMap.first, cmdList, true);
    Media::InitializationOptions opts;
    opts.useDMA = true;
    opts.alphaType = Media::AlphaType::IMAGE_ALPHA_TYPE_PREMUL;
    auto pixelMap = Media::PixelMap::Create(*surfaceAndPixelMap.second.get(), opts);
    if (pixelMap == nullptr) {
        RS_LOGE("RSModifiersDraw::MakePixelMapDrawCmdListForCanvas Clone pixelMap fail, %{public}s",
            cmdList->GetOpsWithDesc().c_str());
        return;
    }
    cmdList->ClearOp();
    AddPixelMapDrawOp(cmdList, std::move(pixelMap), width, height);
}

void RSModifiersDraw::MakePixelMapDrawCmdListForOther(const std::shared_ptr<Drawing::DrawCmdList>& cmdList)
{
    int32_t width = cmdList->GetWidth();
    int32_t height = cmdList->GetHeight();
    RS_TRACE_NAME_FMT("RSModifiersDraw W:%d, H:%d", width, height);
    auto pixelMap = CreatePixelMap(width, height);
    if (pixelMap == nullptr) {
        RS_LOGE("RSModifiersDraw::MakePixelMapDrawCmdListForOther PixelMap Create fail, %{public}s",
            cmdList->GetOpsWithDesc().c_str());
        return;
    }
    auto surface = CreateSurface(pixelMap, width, height);
    if (surface == nullptr) {
        RS_LOGE("RSModifiersDraw::MakePixelMapDrawCmdListForOther Surface Create fail, %{public}s",
            cmdList->GetOpsWithDesc().c_str());
        return;
    }
    Playback(surface, cmdList, false);
    cmdList->ClearOp();
    AddPixelMapDrawOp(cmdList, std::move(pixelMap), width, height);
}

bool RSModifiersDraw::TargetCommad(const std::unique_ptr<RSCommand>& cmd)
{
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
    std::unique_ptr<RSTransactionData>& transactionData)
{
    if (transactionData == nullptr) {
        return transactionData;
    }

    RS_TRACE_NAME("ConvertTransaction");
    SetThreadQos(QOS::QosLevel::QOS_USER_INTERACTIVE);
    for (auto& [nodeId, followType, command] : transactionData->GetPayload()) {
        auto drawCmdList = command == nullptr ? nullptr : command->GetDrawCmdList();
        if (drawCmdList == nullptr) {
            continue;
        }
        if (!TargetCommad(command)) {
            continue;
        }
        auto hybridRenderType = drawCmdList->GetHybridRenderType();
        bool isCanvas = hybridRenderType == Drawing::DrawCmdList::HybridRenderType::CANVAS;
        if (hybridRenderType == Drawing::DrawCmdList::HybridRenderType::NONE || (!isCanvas && drawCmdList->IsEmpty())) {
            continue;
        }

        if (isCanvas) {
            MakePixelMapDrawCmdListForCanvas(drawCmdList, command->GetNodeId());
        } else {
            ffrt::submit([cmdList = std::move(drawCmdList)]() {
                MakePixelMapDrawCmdListForOther(cmdList);
            }, {}, {}, ffrt::task_attr().qos(ffrt::qos_user_interactive));
        }
    }
    ffrt::wait();
    return transactionData;
}

std::unique_ptr<Media::PixelMap> RSModifiersDraw::CreatePixelMap(const int32_t width, const int32_t height)
{
    Media::InitializationOptions options;
    options.size.width = width;
    options.size.height = height;
    options.srcPixelFormat = Media::PixelFormat::RGBA_8888;
    options.pixelFormat = Media::PixelFormat::RGBA_8888;
    options.alphaType = Media::AlphaType::IMAGE_ALPHA_TYPE_PREMUL;
    return Media::PixelMap::Create(options);
}

std::shared_ptr<Drawing::Surface> RSModifiersDraw::CreateSurfaceByNodeId(
    const int32_t width, const int32_t height, const NodeId nodeId)
{
    auto pixelMap = CreatePixelMap(width, height);
    if (pixelMap == nullptr) {
        RS_LOGE("RSModifiersDraw::CreateSurfaceByNodeId Create pixelMap fail, nodeId: %{public}" PRId64, nodeId);
        return nullptr;
    }
    auto surface = CreateSurface(pixelMap, width, height);
    if (surface == nullptr) {
        RS_LOGE("RSModifiersDraw::CreateSurfaceByNodeId Create surface fail, nodeId: %{public}" PRId64, nodeId);
        return nullptr;
    }
    SetSurfaceByNodeId(nodeId, surface, std::move(pixelMap));
    return surface;
}

std::pair<std::shared_ptr<Drawing::Surface>,
    std::shared_ptr<Media::PixelMap>> RSModifiersDraw::GetSurfaceAndPixelMapByNodeId(NodeId nodeId)
{
    std::lock_guard<std::mutex> lock(surfaceMutex_);
    auto it = surfaceMap_.find(nodeId);
    if (it != surfaceMap_.end()) {
        return it->second;
    }
    return std::make_pair(nullptr, nullptr);
}

std::unique_ptr<Media::PixelMap> RSModifiersDraw::GetPixelMapByNodeId(NodeId nodeId)
{
    std::lock_guard<std::mutex> lock(surfaceMutex_);
    auto it = surfaceMap_.find(nodeId);
    if (it == surfaceMap_.end() || it->second.second == nullptr) {
        RS_LOGE("RSModifiersDraw::GetPixelMapByNodeId get pixelMap is nullptr");
        return nullptr;
    }
    Media::InitializationOptions opts;
    opts.useDMA = true;
    opts.alphaType = Media::AlphaType::IMAGE_ALPHA_TYPE_PREMUL;
    auto pixelMap = Media::PixelMap::Create(*it->second.second.get(), opts);
    if (pixelMap == nullptr) {
        RS_LOGE("RSModifiersDraw::GetPixelMapByNodeId get pixelMap fail");
        return nullptr;
    }
    return pixelMap;
}

void RSModifiersDraw::SetSurfaceByNodeId(NodeId nodeId, std::shared_ptr<Drawing::Surface>& surface,
    const std::shared_ptr<Media::PixelMap>& pixelMap)
{
    if (surface == nullptr) {
        RS_LOGE("RSModifiersDraw::SetSurfaceByNodeId Surface is null.");
        return;
    }
    if (pixelMap == nullptr) {
        RS_LOGE("RSModifiersDraw::SetSurfaceByNodeId PixelMap is null.");
        return;
    }
    std::lock_guard<std::mutex> lock(surfaceMutex_);
    surfaceMap_.emplace(nodeId, std::make_pair(surface, pixelMap));
}

void RSModifiersDraw::RemoveSurfaceByNodeId(NodeId nodeId, bool postTask)
{
    if (postTask) {
        RSModifiersDrawThread::Instance().PostTask([nodeId]() { RSModifiersDraw::RemoveSurfaceByNodeId(nodeId); });
        return;
    }
    std::lock_guard<std::mutex> lock(surfaceMutex_);
    auto it = surfaceMap_.find(nodeId);
    if (it != surfaceMap_.end()) {
        surfaceMap_.erase(it);
    }
}

bool RSModifiersDraw::ResetSurfaceByNodeId(int32_t width, int32_t height, NodeId nodeId, bool postTask)
{
    if (postTask) {
        RSModifiersDrawThread::Instance().PostTask(
            [width, height, nodeId]() { RSModifiersDraw::ResetSurfaceByNodeId(width, height, nodeId); });
        return true;
    }
    RemoveSurfaceByNodeId(nodeId);
    auto surface = CreateSurfaceByNodeId(width, height, nodeId);
    if (surface == nullptr) {
        RS_LOGE("RSModifiersDraw::ResetSurfaceByNodeId Create surface fail.");
        return false;
    }
    return true;
}
} // namespace Rosen
} // namespace OHOS