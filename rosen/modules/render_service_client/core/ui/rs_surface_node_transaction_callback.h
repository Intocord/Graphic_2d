/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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
#ifndef RENDER_SERVICE_PIPELINE_RS_SURFACE_NODE_TRANSACTION_CALLBACK_H
#define RENDER_SERVICE_PIPELINE_RS_SURFACE_NODE_TRANSACTION_CALLBACK_H

#include <ibuffer_consumer_listener.h>
#include <memory> // 包含 std::weak_ptr 的定义
#include "pipeline/rs_surface_render_node.h"
#include "platform/common/rs_log.h"
#include "ui/rs_node.h"
#include "transaction/rs_render_service_client.h"
#include "rs_surface_node.h"

namespace OHOS {
namespace Rosen {
class RSSurfaceNodeTransactionCallback : public RSTransactionCallback {
public:
    RSSurfaceNodeTransactionCallback(std::weak_ptr<RSSurfaceNode>& surfaceNode);
    ~RSSurfaceNodeTransactionCallback() override;
    int32_t OnCompleted(const OnCompletedRet& ret) override;
    int32_t GoBackground() override;
    int32_t CleanCache(const CleanCacheRet& ret) override;
private:
    std::weak_ptr<RSSurfaceNode> surfaceNode_;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_PIPELINE_RS_SURFACE_NODE_TRANSACTION_CALLBACK_H