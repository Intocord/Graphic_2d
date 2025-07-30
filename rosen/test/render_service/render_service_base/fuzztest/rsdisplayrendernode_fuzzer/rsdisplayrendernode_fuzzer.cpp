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

#include "rsdisplayrendernode_fuzzer.h"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <hilog/log.h>
#include <memory>
#include <securec.h>
#include <unistd.h>

#include "params/rs_logical_display_render_params.h"
#include "pipeline/rs_logical_display_render_node.h"
#include "render_thread/rs_render_thread_visitor.cpp"
#include "screen_manager/screen_types.h"

namespace OHOS {
namespace Rosen {
namespace {
const uint8_t* DATA = nullptr;
size_t g_size = 0;
size_t g_pos;
} // namespace

template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (DATA == nullptr || objectSize > g_size - g_pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, DATA + g_pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    g_pos += objectSize;
    return object;
}
bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    NodeId id = GetData<uint64_t>();
    ScreenId screenId = GetData<uint64_t>();
    std::shared_ptr<RSRenderThreadVisitor> visitor;
    ScreenRotation screenRotation = (ScreenRotation)(GetData<uint32_t>());
    RSDisplayNodeConfig config;
    config.mirrorNodeId = id;
    config.screenId = id;
    config.isMirrored = true;
    RSLogicalDisplayRenderNode rsDisplayRenderNode(id, config);
    rsDisplayRenderNode.stagingRenderParams_ = std::make_unique<RSLogicalDisplayRenderParams>(id);
    auto sptr = std::make_shared<RSLogicalDisplayRenderNode>(id, config);
    rsDisplayRenderNode.SetScreenRotation(screenRotation);
    rsDisplayRenderNode.SetScreenId(screenId);
    rsDisplayRenderNode.QuickPrepare(visitor);
    rsDisplayRenderNode.Prepare(visitor);
    rsDisplayRenderNode.Process(visitor);
    rsDisplayRenderNode.SetMirrorSource(sptr);
    return true;
}

bool DoOnSync(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    NodeId id = GetData<uint64_t>();
    RSDisplayNodeConfig config;
    config.mirrorNodeId = id;
    config.screenId = id;
    config.isMirrored = true;
    RSLogicalDisplayRenderNode rsDisplayRenderNode(id, config);
    rsDisplayRenderNode.stagingRenderParams_ = std::make_unique<RSLogicalDisplayRenderParams>(id);
    rsDisplayRenderNode.GetScreenId();
    rsDisplayRenderNode.GetScreenRotation();
    rsDisplayRenderNode.GetType();
    rsDisplayRenderNode.IsMirrorDisplay();
    rsDisplayRenderNode.ResetMirrorSource();
    rsDisplayRenderNode.GetSecurityDisplay();
    rsDisplayRenderNode.GetBootAnimation();
    rsDisplayRenderNode.GetMirrorSource();
    rsDisplayRenderNode.GetRotation();
    rsDisplayRenderNode.UpdateRenderParams();
    rsDisplayRenderNode.IsRotationChanged();
    rsDisplayRenderNode.IsLastRotationChanged();
    rsDisplayRenderNode.GetPreRotationStatus();
    rsDisplayRenderNode.GetCurRotationStatus();
    return true;
}

bool DoGetCurAllSurfaces(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    NodeId id = GetData<uint64_t>();
    RSDisplayNodeConfig config;
    config.mirrorNodeId = id;
    config.screenId = id;
    config.isMirrored = true;
    RSLogicalDisplayRenderNode rsDisplayRenderNode(id, config);
    rsDisplayRenderNode.stagingRenderParams_ = std::make_unique<RSLogicalDisplayRenderParams>(id);
    rsDisplayRenderNode.SetIsOnTheTree(true);
    rsDisplayRenderNode.SetIsMirrorDisplay(true);
    rsDisplayRenderNode.SetSecurityDisplay(true);
    rsDisplayRenderNode.SetBootAnimation(true);
    rsDisplayRenderNode.SetScreenId(id);
    rsDisplayRenderNode.OnSync();
    return true;
}

bool DoUpdateScreenRenderParams(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    NodeId id = GetData<uint64_t>();
    RSDisplayNodeConfig config;
    config.mirrorNodeId = id;
    config.screenId = id;
    config.isMirrored = true;
    RSLogicalDisplayRenderNode rsDisplayRenderNode(id, config);
    rsDisplayRenderNode.stagingRenderParams_ = std::make_unique<RSLogicalDisplayRenderParams>(id);
    rsDisplayRenderNode.UpdateOffscreenRenderParams(GetData<bool>());
    rsDisplayRenderNode.UpdateRotation();
    rsDisplayRenderNode.GetSortedChildren();
    return true;
}

bool DoGetSortedChildren(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    NodeId id = GetData<NodeId>();
    uint64_t screenId = GetData<uint64_t>();
    bool isMirrored = GetData<bool>();
    NodeId mirrorNodeId = GetData<NodeId>();
    RSDisplayNodeConfig config = { screenId, isMirrored, mirrorNodeId };
    RSLogicalDisplayRenderNode rsDisplayRenderNode(id, config);
    auto oldScbPids = std::vector<int32_t>();
    int32_t currentScbPid = GetData<int32_t>();
    rsDisplayRenderNode.SetScbNodePid(oldScbPids, currentScbPid);
    rsDisplayRenderNode.GetSortedChildren();
    rsDisplayRenderNode.isNeedWaitNewScbPid_ = false;
    rsDisplayRenderNode.GetSortedChildren();
    return true;
}

bool DoOnSyncWithDrawable(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    NodeId id = GetData<NodeId>();
    uint64_t screenId = GetData<uint64_t>();
    bool isMirrored = GetData<bool>();
    NodeId mirrorNodeId = GetData<NodeId>();
    RSDisplayNodeConfig config = { screenId, isMirrored, mirrorNodeId };
    auto rsDisplayRenderNode = std::make_shared<RSLogicalDisplayRenderNode>(id, config);
    rsDisplayRenderNode->stagingRenderParams_ = std::make_unique<RSLogicalDisplayRenderParams>(id);
    auto node = std::static_pointer_cast<RSRenderNode>(rsDisplayRenderNode);
    rsDisplayRenderNode->renderDrawable_ = DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(node);
    rsDisplayRenderNode->OnSync();
    return true;
}
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::DoSomethingInterestingWithMyAPI(data, size);
    OHOS::Rosen::DoOnSync(data, size);
    OHOS::Rosen::DoGetCurAllSurfaces(data, size);
    OHOS::Rosen::DoUpdateScreenRenderParams(data, size);
    OHOS::Rosen::DoGetSortedChildren(data, size);
    OHOS::Rosen::DoOnSyncWithDrawable(data, size);
    return 0;
}
