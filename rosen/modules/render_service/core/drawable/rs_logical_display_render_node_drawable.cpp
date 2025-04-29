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

#include "drawable/rs_logical_display_render_node_drawable.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"

namespace OHOS::Rosen::DrawableV2 {
RSLogicalDisplayRenderNodeDrawable::Registrar RSLogicalDisplayRenderNodeDrawable::instance_;

RSLogicalDisplayRenderNodeDrawable::RSLogicalDisplayRenderNodeDrawable(std::shared_ptr<const RSRenderNode>&& node)
    : RSRenderNodeDrawable(std::move(node))
{
}

RSLogicalDisplayRenderNodeDrawable::~RSLogicalDisplayRenderNodeDrawable()
{
}

RSRenderNodeDrawable::Ptr RSLogicalDisplayRenderNodeDrawable::OnGenerate(std::shared_ptr<const RSRenderNode> node)
{
    return new RSLogicalDisplayRenderNodeDrawable(std::move(node));
}

void RSLogicalDisplayRenderNodeDrawable::OnDraw(Drawing::Canvas& canvas)
{
    SetDrawSkipType(DrawSkipType::NONE);
    if (!ShouldPaint()) {
        SetDrawSkipType(DrawSkipType::SHOULD_NOT_PAINT);
        RS_TRACE_NAME_FMT("RSLogicalDisplayRenderNodeDrawable::OnDraw %s should not paint", name_.c_str());
        return;
    }
    Drawing::GPUResourceTag::SetCurrentNodeId(GetId());
    auto rscanvas = reinterpret_cast<RSPaintFilterCanvas*>(&canvas);
    if (!rscanvas) {
        SetDrawSkipType(DrawSkipType::CANVAS_NULL);
        RS_LOGE("RSLogicalDisplayRenderNodeDrawable::OnDraw, rscanvas us nullptr");
        return;
    }
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (UNLIKELY(!uniParam)) {
        SetDrawSkipType(DrawSkipType::RENDER_THREAD_PARAMS_NULL);
        RS_LOGE("RSLogicalDisplayRenderNodeDrawable::OnDraw uniParam is nullptr");
        return;
    }
    auto params = static_cast<RSSurfaceRenderParams*>(GetRenderParams().get());
    if (!params) {
        SetDrawSkipType(DrawSkipType::RENDER_PARAMS_NULL);
        RS_LOGE("RSLogicalDisplayRenderNodeDrawable::OnDraw params is nullptr");
        return;
    }
    auto logicalDisplayParams = static_cast<RSLogicalDisplayRenderParams*>(GetRenderParams().get());

    (void)rscanvas;
    (void)uniParam;
    (void)params;
    (void)logicalDisplayParams;

    RSRenderNodeDrawable::OnDraw(canvas);
}

void RSLogicalDisplayRenderNodeDrawable::OnCapture(Drawing::Canvas& canvas)
{
    RSRenderNodeDrawable::OnCapture(canvas);
}
} // namespace OHOS::Rosen::DrawableV2