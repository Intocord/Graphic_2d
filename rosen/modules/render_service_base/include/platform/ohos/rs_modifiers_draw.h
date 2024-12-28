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

#ifndef RS_MODIFIERS_DRAW_H
#define RS_MODIFIERS_DRAW_H

#include <unordered_map>

#include "image_source.h"
#include "native_window.h"
#include "recording/cmd_list_helper.h"
#include "recording/draw_cmd.h"
#include "recording/draw_cmd_list.h"
#include "rs_trace.h"
#include "surface_buffer.h"

#include "common/rs_optional_trace.h"
#include "image/image.h"
#include "pipeline/rs_draw_cmd.h"
#include "platform/ohos/backend/native_buffer_utils.h"
#include "transaction/rs_transaction_data.h"

namespace OHOS {
namespace Rosen {

class MemoryHandler;

class RSModifiersDraw {
public:
    static std::unique_ptr<RSTransactionData>& ConvertTransaction(std::unique_ptr<RSTransactionData>& transactionData);

    static void MakePixelMapDrawCmdListForCanvas(
        const std::shared_ptr<Drawing::DrawCmdList>& cmdList, const NodeId nodeId);

    static void MakePixelMapDrawCmdListForOther(const std::shared_ptr<Drawing::DrawCmdList>& cmdList);

    static void RemoveSurfaceByNodeId(NodeId nodeId, bool postTask = false);

    static bool ResetSurfaceByNodeId(int32_t width, int32_t height, NodeId nodeId, bool postTask = false);

    static std::unique_ptr<Media::PixelMap> GetPixelMap(NodeId nodeId);

private:
    static sptr<SurfaceBuffer> DmaMemAlloc(
        const int32_t& width, const int32_t& height, const std::unique_ptr<Media::PixelMap>& pixelMap);

    static std::shared_ptr<Drawing::Surface> CreateSurface(const std::unique_ptr<Media::PixelMap>& pixelMap,
        const int32_t& width, const int32_t& height);

    static void Playback(std::shared_ptr<Drawing::Surface>& surface,
        const std::shared_ptr<Drawing::DrawCmdList>& cmdList, bool isCanvasType);

    static void AddPixelMapDrawOp(const std::shared_ptr<Drawing::DrawCmdList>& cmdList,
        std::shared_ptr<Media::PixelMap> pixelMap, int32_t width, int32_t height);

    static bool TargetCommad(const std::unique_ptr<RSCommand>& cmd);

    static std::unique_ptr<Media::PixelMap> CreatePixelMap(const int32_t width, const int32_t height);

    static std::shared_ptr<Drawing::Surface> CreateSurfaceByNodeId(
        const int32_t width, const int32_t height, const NodeId nodeId);

    static std::pair<std::shared_ptr<Drawing::Surface>,
        std::shared_ptr<Media::PixelMap>> GetSurfaceAndPixelMapByNodeId(NodeId nodeId);

    static std::shared_ptr<Media::PixelMap> GetPixelMapByNodeId(NodeId nodeId);

    static void SetSurfaceByNodeId(NodeId nodeId, std::shared_ptr<Drawing::Surface>& surface,
        const std::shared_ptr<Media::PixelMap>& pixelMap);

    static std::unordered_map<NodeId, std::pair<std::shared_ptr<Drawing::Surface>,
        std::shared_ptr<Media::PixelMap>>> surfaceMap_;

    static std::mutex surfaceMutex_;
};
} // namespace Rosen
} // namespace OHOS
#endif // RS_MODIFIERS_DRAW_H