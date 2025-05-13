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

#include "rsrenderhwc_fuzzer.h"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <hilog/log.h>
#include <securec.h>
#include <unistd.h>

#include "pipeline/hwc/rs_uni_hwc_visitor.h"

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

bool UpdateSrcRect(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    NodeId id = GetData<int32_t>();
    RSSurfaceRenderNode node1(id);
    node1.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_NONE);
    int32_t bufferWidth = GetData<int32_t>();
    int32_t bufferHeight = GetData<int32_t>();
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(bufferWidth);
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(bufferHeight);
    node1.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    int32_t boundsWidth = GetData<int32_t>();
    int32_t boundsHeight = GetData<int32_t>();
    node1.renderContent_->renderProperties_.SetBoundsWidth(boundsWidth);
    node1.renderContent_->renderProperties_.SetBoundsHeight(boundsHeight);
    node1.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    int32_t left = GetData<int32_t>();
    int32_t top = GetData<int32_t>();
    int32_t width = GetData<int32_t>();
    int32_t height = GetData<int32_t>();
    node1.SetDstRect({left, top, width, height});
    bool flag1 = GetData<bool>();
    node1.isFixRotationByUser_ = flag1;
    Drawing::Matrix totalMatrix = Drawing::Matrix();
    totalMatrix.SetMatrix(1, 0, 0, 0, 1, 0, 0, 0, 1);
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    ScreenInfo screenInfo;
    int32_t screenWidth = GetData<int32_t>();
    int32_t screenHeight = GetData<int32_t>();
    screenInfo.width = screenWidth;
    screenInfo.height = screenHeight;
    rsUniRenderVisitor->screenInfo_ = screenInfo;
    rsUniHwcVisitor->UpdateSrcRect(node1, totalMatrix);

    return true;
}

bool UpdateDstRect(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    auto rsContext = std::make_shared<RSContext>();
    RSSurfaceRenderNodeConfig config;
    RSDisplayNodeConfig displayConfig;
    config.id = GetData<int32_t>();
    auto rsSurfaceRenderNode = std::make_shared<RSSurfaceRenderNode>(config, rsContext->weak_from_this());
    config.id = GetData<int32_t>();
    auto rsSurfaceRenderNode2 = std::make_shared<RSSurfaceRenderNode>(config, rsContext->weak_from_this());
    rsSurfaceRenderNode->InitRenderParams();
    rsSurfaceRenderNode2->InitRenderParams();
    std::string nodeName = GetStringFromData(STR_LEN); 
    bool flag1 = GetData<bool>();
    rsSurfaceRenderNode2->SetNodeName(nodeName);
    rsSurfaceRenderNode2->SetLayerTop(flag1);

    auto rsDisplayRenderNode = std::make_shared<RSDisplayRenderNode>(GetData<int32_t>(), displayConfig, rsContext->weak_from_this());
    rsDisplayRenderNode->InitRenderParams();
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    rsUniRenderVisitor->InitDisplayInfo(*rsDisplayRenderNode);

    int32_t absRectLeft = GetData<int32_t>();
    int32_t absRectTop = GetData<int32_t>();
    int32_t absRectWidth = GetData<int32_t>();
    int32_t absRectHeight = GetData<int32_t>();
    RectI absRect(absRectLeft, absRectTop, absRectWidth, absRectHeight);
    int32_t clipRectLeft = GetData<int32_t>();
    int32_t clipRectTop = GetData<int32_t>();
    int32_t clipRectWidth = GetData<int32_t>();
    int32_t clipRectHeight = GetData<int32_t>();
    RectI clipRect(clipRectLeft, clipRectTop, clipRectWidth, clipRectHeight);
    rsUniRenderVisitor->curSurfaceNode_ = rsSurfaceRenderNode2;
    rsUniHwcVisitor->UpdateDstRect(*rsSurfaceRenderNode, absRect, clipRect);
    rsUniHwcVisitor->UpdateDstRect(*rsSurfaceRenderNode2, absRect, clipRect);

    return true;
}

bool UpdateTransparentHwcNodeEnable(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    RSSurfaceRenderNodeConfig surfaceConfig;
    surfaceConfig.id = GetData<int32_t>();
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(surfaceConfig);
    int32_t left = GetData<int32_t>();
    int32_t top = GetData<int32_t>();
    int32_t width = GetData<int32_t>();
    int32_t height = GetData<int32_t>();
    surfaceNode->SetDstRect({left, top, width, height});

    std::vector<std::weak_ptr<RSSurfaceRenderNode>> hwcNodes;
    hwcNodes.push_back(std::weak_ptr<RSSurfaceRenderNode>(surfaceNode));
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    bool flag1 = GetData<bool>();
    bool flag2 = GetData<bool>();
    surfaceNode->SetNodeHasBackgroundColorAlpha(flag1);
    surfaceNode->SetHardwareEnableHint(flag2);
    rsUniHwcVisitor->UpdateTransparentHwcNodeEnable(hwcNodes);

    return true;
}

bool UpdateHwcNodeByTransform(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    auto node = RSTestUtil::CreateSurfaceNodeWithBuffer();
    node->surfaceHandler_->consumer_ = nullptr;

    Drawing::Matrix matrix = Drawing::Matrix();
    matrix.SetMatrix(GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(),
        GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>());
    rsUniHwcVisitor->UpdateHwcNodeByTransform(*node, matrix);

    return true;
}

bool UpdateHwcNodeEnableByBufferSize(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    auto node = RSTestUtil::CreateSurfaceNodeWithBuffer();
    node1->name_ = GetStringFromData(STR_LEN);
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    rsUniHwcVisitor->UpdateHwcNodeEnableByBufferSize(*node);

    return true;
}

bool UpdateHwcNodeEnable(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);

    auto surfaceNode = RSTestUtil::CreateSurfaceNodeWithBuffer();

    NodeId displayNodeId = GetData<int32_t>();
    RSDisplayNodeConfig config;
    auto displayNode = std::make_shared<RSDisplayRenderNode>(displayNodeId, config);
    displayNode->curMainAndLeashSurfaceNodes_.push_back(nullptr);
    rsUniRenderVisitor->curDisplayNode_ = displayNode;
    rsUniHwcVisitor->UpdateHwcNodeEnable();

    return true;
}

bool UpdateHwcNodeEnableByHwcNodeBelowSelf(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    auto surfaceNode = RSTestUtil::CreateSurfaceNodeWithBuffer();
    std::vector<RectI> hwcRects;
    NodeId displayNodeId = GetData<int32_t>();
    RSDisplayNodeConfig config;
    rsUniRenderVisitor->curDisplayNode_ = std::make_shared<RSDisplayRenderNode>(displayNodeId, config);
    rsUniHwcVisitor->UpdateHwcNodeEnableByHwcNodeBelowSelf(hwcRects, surfaceNode, GetData<bool>());

    return true;
}

bool UpdateHwcNodeEnableByNodeBelow(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    auto surfaceNode = RSTestUtil::CreateSurfaceNodeWithBuffer();
    NodeId displayNodeId = GetData<int32_t>();
    RSDisplayNodeConfig config;
    auto displayNode = std::make_shared<RSDisplayRenderNode>(displayNodeId, config);

    RSSurfaceRenderNodeConfig surfaceConfig;
    surfaceConfig.id = GetData<int32_t>();
    auto hwcNode1 = std::make_shared<RSSurfaceRenderNode>(surfaceConfig);
    surfaceConfig.id = GetData<int32_t>();
    auto hwcNode2 = std::make_shared<RSSurfaceRenderNode>(surfaceConfig);
    hwcNode1->SetIsOnTheTree(GetData<bool>());
    hwcNode2->SetIsOnTheTree(GetData<bool>());
    surfaceNode->AddChildHardwareEnabledNode(hwcNode1);
    surfaceNode->AddChildHardwareEnabledNode(hwcNode2);
    displayNode->curMainAndLeashSurfaceNodes_.push_back(surfaceNode);
    rsUniRenderVisitor->curDisplayNode_ = displayNode;
    rsUniHwcVisitor->UpdateHwcNodeEnableByNodeBelow();

    return true;
}
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::UpdateSrcRect(data, size);
    OHOS::Rosen::UpdateTransparentHwcNodeEnable(data, size);
    OHOS::Rosen::UpdateHwcNodeByTransform(data, size);
    OHOS::Rosen::UpdateHwcNodeEnableByBufferSize(data, size);
    OHOS::Rosen::UpdateHwcNodeEnable(data, size);
    OHOS::Rosen::UpdateHwcNodeEnableByHwcNodeBelowSelf(data, size);
    OHOS::Rosen::UpdateHwcNodeEnableByNodeBelow(data, size);
    return 0;
}