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
#ifndef RS_UNI_HWC_VISITOR_H
#define RS_UNI_HWC_VISITOR_H

#include "pipeline/main_thread/rs_uni_render_visitor.h"

namespace OHOS {
namespace Rosen {
enum HWCDisabledSrcType : int32_t
{
    HWC_FILTER_RECT              = 0,
    TRANSPARENT_CLEAN_FILTER = 1,
    TRANSPARENT_DIRTY_FILTER = 2,
    ACCUMULATED_ALPHA        = 3,
    ROTATION                 = 4,
    HWC_NODE_ABOVE           = 5,
    BACKGROUND_ALPHA         = 6,
    INVALID_PARAM            = 7,
    HWC_PREVALIDATE          = 8,
    SRC_PIXEL                = 9,
    BUFFER_NONMATCH          = 10,
    RENDER_HDR_SURFACE       = 11,
    SOLID_BACKGROUND_ALPHA   = 12,
    HARD_CURSOR              = 13,
    ANCO                     = 14,
};

class RSUniRenderVisitor;
class RSUniHwcVisitor {
    const static std::map<HWCDisabledSrcType, std::string> disabledSrcToStringMap;

public:
    explicit RSUniHwcVisitor(RSUniRenderVisitor& visitor);
    ~RSUniHwcVisitor();
    void DFXForHWC(std::shared_ptr<RSSurfaceRenderNode>& hwcNodePtr, HWCDisabledSrcType disabledReason,
        std::string metaData = "");
    void HWCHiperfLog(std::shared_ptr<RSSurfaceRenderNode>& node, std::string disabledContext,
        std::string metaData = "");
    void UpdateSrcRect(RSSurfaceRenderNode& node, const Drawing::Matrix& absMatrix, const RectI& absRect);
    void UpdateDstRect(RSSurfaceRenderNode& node, const RectI& absRect, const RectI& clipRect);
    void UpdateHwcNodeByTransform(RSSurfaceRenderNode& node, const Drawing::Matrix& totalMatrix);

private:
    RSUniRenderVisitor& uniRenderVisitor_;
    HwcDisabledReasonCollection& hwcDisabledReasonCollection_ = HwcDisabledReasonCollection::GetInstance();
};
} // namespace Rosen
} // namespace OHOS
#endif // RS_UNI_HWC_VISITOR_H