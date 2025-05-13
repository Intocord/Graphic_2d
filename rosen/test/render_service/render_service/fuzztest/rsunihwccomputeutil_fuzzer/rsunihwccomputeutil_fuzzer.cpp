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

#include "rsunihwccomputeutil_fuzzer.h"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <hilog/log.h>
#include <securec.h>
#include <unistd.h>

#include "feature/hwc/rs_uni_hwc_compute_util.h"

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

bool CalcSrcRectBufferFlip(const uint8_t* data, size_t size)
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
    RSSurfaceRenderNode node(id);
    node.surfaceHandler_ = std::make_shared<RSSurfaceHandler>(id);
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.GetRSSurfaceHandler()->consumer_ = IConsumerSurface::Create();
    constexpr uint32_t DEFAULT_FRAME_WIDTH = GetData<int32_t>();
    constexpr uint32_t DEFAULT_FRAME_HEIGHT = GetData<int32_t>();
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(DEFAULT_FRAME_WIDTH);
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(DEFAULT_FRAME_HEIGHT);
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_FLIP_H);
    ScreenInfo screenInfo;
    screenInfo.width = GetData<int32_t>();
    screenInfo.height = GetData<int32_t>();
    int left = GetData<int32_t>();
    int top = GetData<int32_t>();
    int width = GetData<int32_t>();
    int height = GetData<int32_t>();
    RectI dstRect(left, top, width, height);
    RectI srcRect(left, top, width, height);
    node.SetDstRect(dstRect);
    node.SetSrcRect(srcRect);
    RSUniHwcComputeUtil::CalcSrcRectByBufferFlip(node, screenInfo);
    RectI newSrcRect = node.GetSrcRect();
    RectI desiredSrcRect(DEFAULT_FRAME_WIDTH - left - width, top, width, height);
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_FLIP_H_ROT90);
    node.SetSrcRect({left, top, width, height});
    RSUniHwcComputeUtil::CalcSrcRectByBufferFlip(node, screenInfo);
    newSrcRect = node.GetSrcRect();
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_FLIP_V);
    node.SetSrcRect({left, top, width, height});
    RSUniHwcComputeUtil::CalcSrcRectByBufferFlip(node, screenInfo);
    newSrcRect = node.GetSrcRect();
    desiredSrcRect = {left, DEFAULT_FRAME_HEIGHT - top - height, width, height};
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_FLIP_V_ROT90);
    node.SetSrcRect({left, top, width, height});
    RSUniHwcComputeUtil::CalcSrcRectByBufferFlip(node, screenInfo);
    newSrcRect = node.GetSrcRect();

    return true;
}

bool CalcSrcRectByBufferRotation(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    constexpr uint32_t default_frame_width = GetData<int32_t>();
    constexpr uint32_t default_frame_height = GetData<int32_t>();
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    surfaceBuffer->SetSurfaceBufferWidth(default_frame_width);
    surfaceBuffer->SetSurfaceBufferHeight(default_frame_height);
    GraphicTransformType consumerTransformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    int left = GetData<int32_t>();
    int top = GetData<int32_t>();
    int width = GetData<int32_t>();
    int height = GetData<int32_t>();
    Drawing::Rect srcRect(left, top, left + width, top + height);
    Drawing::Rect newSrcRect;
    newSrcRect = RSUniHwcComputeUtil::CalcSrcRectByBufferRotation(*surfaceBuffer, consumerTransformType, srcRect);

    return true;
}

bool CheckForceHardwareAndUpdateDstRect(const uint8_t* data, size_t size)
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
    RSSurfaceRenderNode node(id);
    node.isFixRotationByUser_ = GetData<bool>();
    node.isInFixedRotation_ = GetData<bool>();
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.GetRSSurfaceHandler()->consumer_ = IConsumerSurface::Create();
    RSUniHwcComputeUtil::CheckForceHardwareAndUpdateDstRect(node);

    return true;
}

bool DealWithNodeGravityOldVersion(const uint8_t* data, size_t size)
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
    RSSurfaceRenderNode node(id);
    ScreenInfo screenInfo;
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::DEFAULT;
    node.renderContent_->renderProperties_.boundsGeo_->SetHeight(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screneInfo);
    node.renderContent_->renderProperties_.boundsGeo_->SetWidth(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    screenInfo.rotation = ScreenRotation::ROTATION_270;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);

    return true;
}

bool DealWithNodeGravity(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;

    //test
    Drawing::Matrix matrix = Drawing::Matrix();
    matrix.SetMatrix(GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(),
                     GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(),
                     GetData<int32_t>());
    NodeId id = GetData<int32_t>();
    RSSurfaceRenderNode node(id);
    ScreenInfo screenInfo;
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::DEFAULT;
    node.renderContent_->renderProperties_.boundsGeo_->SetHeight(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    node.renderContent_->renderProperties_.boundsGeo_->SetWidth(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    screenInfo.rotation = ScreenRotation::ROTATION_270;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);

    return true;
}

bool DealWithScalingMode(const uint8_t* data, size_t size)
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
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferScalingMode(ScalingMode::SCALING_MODE_SCALE_TO_WINDOW);
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(GetData<int32_t>());
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(GetData<int32_t>());
    node1.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    node1.renderContent_->renderProperties_.SetBoundsWidth(GetData<int32_t>());
    node1.renderContent_->renderProperties_.SetBoundsHeight(GetData<int32_t>());
    node1.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    node1.SetDstRect({GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>()});
    node1.SetSrcRect({GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>()});
    node1.isFixRotationByUser_ = false;
    Drawing::Matrix totalMatrix = Drawing::Matrix();
    totalMatrix.SetMatrix(GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(),
                          GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(), GetData<int32_t>(),
                          GetData<int32_t>());
    RSUniHwcComputeUtil::DealWithScalingMode(node1, totalMatrix);

    return true;
}

bool IsHwcEnabledByGravity(const uint8_t* data, size_t size)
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
    RSSurfaceRenderNode node(id);
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE));
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::TOP_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::CENTER));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::TOP));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::BOTTOM));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::TOP_RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::BOTTOM_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::BOTTOM_RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_TOP_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_BOTTOM_RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_FILL));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_FILL_TOP_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_FILL_BOTTOM_RIGHT));

    return true;
}

bool IsHwcEnabledByScalingMode(const uint8_t* data, size_t size)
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
    RSSurfaceRenderNode node(id);
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByScalingMode(node, ScalingMode::SCALING_MODE_FREEZE));
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByScalingMode(node, ScalingMode::SCALING_MODE_SCALE_TO_WINDOW));
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByScalingMode(node, ScalingMode::SCALING_MODE_SCALE_CROP));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByScalingMode(node, ScalingMode::SCALING_MODE_NO_SCALE_CROP));
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByScalingMode(node, ScalingMode::SCALING_MODE_SCALE_FIT));

    return true;
}
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::CalcSrcRectBufferFlip(data, size);
    OHOS::Rosen::CalcSrcRectByBufferRotation(data, size);
    OHOS::Rosen::CheckForceHardwareAndUpdateDstRect(data, size);
    OHOS::Rosen::DealWithNodeGravityOldVersion(data, size);
    OHOS::Rosen::DealWithNodeGravity(data, size);
    OHOS::Rosen::DealWithScalingMode(data, size);
    OHOS::Rosen::IsHwcEnabledByGravity(data, size);
    OHOS::Rosen::IsHwcEnabledByScalingMode(data, size);
    return 0;
}