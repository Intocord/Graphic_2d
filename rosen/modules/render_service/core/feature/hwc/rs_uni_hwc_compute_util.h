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
#ifndef RS_UNI_HWC_COMPUTE_UTIL_H
#define RS_UNI_HWC_COMPUTE_UTIL_H

#include "pipeline/render_thread/rs_uni_render_util.h"

#include <utility>

namespace OHOS {
namespace Rosen {
class RSUniHwcComputeUtil {
public:
    static GraphicTransformType GetConsumerTransform(const RSSurfaceRenderNode& node,
        const sptr<SurfaceBuffer> buffer, const sptr<IConsumerSurface> consumer);
        static void DealWithNodeGravityOldVersion(RSSurfaceRenderNode& node, const ScreenInfo& screenInfo);
        static void DealWithNodeGravity(RSSurfaceRenderNode& node, const Drawing::Matrix& totalMatrix);
        static void CheckForceHardwareAndUpdateDstRect(RSSurfaceRenderNode& node);
        static Drawing::Rect CalcSrcRectByBufferRotation(const SurfaceBuffer& buffer,
            const GraphicTransformType consumerTransformType, Drawing::Rect newSrcRect);
            static void UpdateHwcNodeProperty(std::shared_ptr<RSSurfaceRenderNode> hwcNode);
            template<typename... Callbacks>
            static void TraverseParentNodeAndReduce(std::shared_ptr<RSSurfaceRenderNode> hwcNode, Callbacks&&... callbacks)
            {
                static_assert((std::is_invocable<Callbacks, std::shared_ptr<RSRenderNode>>::value && ...),
                "uninvocable callback");
                if (!hwcNode) {
                    return;
                }
                auto parent = std::static_pointer_cast<RSRenderNode>(hwcNode);
                while ((parent = parent->GetParent().lock())) {
                    (std::invoke(callbacks, parent), ...);
                    if (parent->GetType() == RSRenderNodeType::DISPLAY_NODE) {
                        break;
                    }
                }
            }
            static std::optional<Drawing::Matrix> GetMatrix(std::shared_ptr<RSRenderNode> hwcNode);
            static bool IsBlendNeedBackground(RSRenderNode& node);
            static bool IsBlendNeedChildNode(RSRenderNode& node);
        };

private:
    static bool IsHwcEnabledByGravity(RSSurfaceRenderNode& node, const Gravity frameGravity);
} // namespace Rosen
} // namespace OHOS
#endif // RS_UNI_HWC_COMPUTE_UTIL_H