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

    void QuickPrepare(const std::shared_ptr<RSNodeVisitor>& visitor) override;
    void Prepare(const std::shared_ptr<RSNodeVisitor>& visitor) override;
    void Process(const std::shared_ptr<RSNodeVisitor>& visitor) override;
    void UpdateRenderParams() override {}

    RSRenderNodeType GetType() const override
    {
        return Type;
    }

    // @brief: This function is used to set the ScreenId of the physical screen
    //         corresponding to the current logical screen.
    // @param screenId: The screen id of the physical screen.
    void SetScreenId(ScreenId screenId)
    {
        screenId_ = screenId;
    }

    ScreenId GetScreenId() const
    {
        return screenId_;
    }

    // @brief: Check if the ScreenId is valid.
    // @return: Returns true if the ScreenId is valid, which means the current logical screen node
    //          is mounted under a physical screen node. Otherwise, returns false.
    bool IsValidScreenId() const
    {
        return screenId_ != INVALID_SCREEN_ID;
    }

    void SetScbNodePid(const std::vector<int32_t>& oldPids, int32_t currentPid)
    {
        oldScbPids_ = oldScbPids;
        lastScbPid_ = currentScbPid_;
        currentScbPid_ = currentScbPid;
        isNeedWaitNewScbPid_ = true;
        isFullChildrenListValid_ = false;
    }

    std::vector<int32_t> GetOldScbPids() const
    {
        return oldScbPids_;
    }

    int32_t GetCurrentScbPid() const
    {
        return currentScbPid_;
    }

    void SetBootAnimation(bool isBootAnimation) override
    {
        ROSEN_LOGD("SetBootAnimation:: id:[%{public}" PRIu64 ", isBootAnimation:%{public}d",
        GetId(), isBootAnimation);
        isBootAnimation_ = isBootAnimation;

        auto parent = GetParent().lock();
        if (parent == nullptr) {
            return;
        }
        if (isBootAnimation) {
            parent->SetContainBootAnimation(true);
        }
    }

    bool GetBootAnimation() const override
    {
        return isBootAnimation_;
    }

    void SetScreenRotation(const ScreenRotation& screenRotation)
    {
        screenRotation_ = screenRotation;
    }

    ScreenRotation GetScreenRotation()
    {
        return screenRotation_;
    }

protected:
    void OnSync() override;
private:
    explicit RSLogicalDisplayRenderNode(NodeId nodeId, const RSDisplayNodeConfig& config,
        const std::weak_ptr<RSContext>& context = {}, bool isTextureExportNode = false);
    void InitRenderParams() override;

    ScreenId screenId_ = INVALID_SCREEN_ID;

    bool isBootAnimation_ = false;

    int32_t currentScbPid_ = -1;
    std::vector<int32_t> oldScbPids_ {};
    mutable bool isNeedWaitNewScbPid_ = false;

    ScreenRotation screenRotation_ = ScreenRotation::ROTATION_0;

    friend class DisplayNodeCommandHelper;
};
} // namespace OHOS::Rosen
#endif // RENDER_SERVICE_CLIENT_CORE_RENDER_RS_LOGICAL_DISPLAY_RENDER_NODE_H