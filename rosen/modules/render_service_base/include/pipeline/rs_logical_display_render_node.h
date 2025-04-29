/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_CLIENT_CORE_RENDER_RS_LOGICAL_DISPLAY_RENDER_NODE_H
#define RENDER_SERVICE_CLIENT_CORE_RENDER_RS_LOGICAL_DISPLAY_RENDER_NODE_H

#include <memory>

#include "common/rs_common_def.h"
#include "common/rs_macros.h"

#include "params/rs_logical_display_render_params.h"
#include "pipeline/rs_render_node.h"

namespace OHOS::Rosen {
class RSB_EXPORT RSLogicalDisplayRenderNode : public RSRenderNode {
public:
    using WeakPtr = std::weak_ptr<RSLogicalDisplayRenderNode>;
    using SharedPtr = std::shared_ptr<RSLogicalDisplayRenderNode>;
    static inline constexpr auto Type = RSRenderNodeType::LOGICAL_DISPLAY_NODE;
    
    ~RSLogicalDisplayRenderNode() override;

    void QuickPrepare(const std::shared_ptr<RSNodeVisitor>& visitor) override {}
    void Prepare(const std::shared_ptr<RSNodeVisitor>& visitor) override {}
    void Process(const std::shared_ptr<RSNodeVisitor>& visitor) override {}
    void UpdateRenderParams() override {}

    RSRenderNodeType GetType() const override
    {
        return Type;
    }
protected:
    void OnSync() override;
private:
    explicit RSLogicalDisplayRenderNode(NodeId nodeId,
        const std::weak_ptr<RSContext>& context = {}, bool isTextureExportNode = false);
    void InitRenderParams() override;
};
} // namespace OHOS::Rosen
#endif // RENDER_SERVICE_CLIENT_CORE_RENDER_RS_LOGICAL_DISPLAY_RENDER_NODE_H