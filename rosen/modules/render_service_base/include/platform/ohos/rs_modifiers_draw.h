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

#if defined(RS_ENABLE_VK)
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
#endif

namespace OHOS {
namespace Rosen {

class MemoryHandler;

class RSModifiersDraw {
public:
    static std::shared_ptr<Drawing::DrawCmdList> MakePixelMapDrawCmdList(
        std::shared_ptr<Drawing::DrawCmdList>& recording, const uint64_t nodeId, const std::string& cacheDir,
        const bool makeNewDrawCmdList = true);

    static std::unique_ptr<RSTransactionData>& ConvertTransaction(
        std::unique_ptr<RSTransactionData>& transactionData, const std::string& cacheDir);
};
} // namespace Rosen
} // namespace OHOS
#endif // RS_MODIFIERS_DRAW_H