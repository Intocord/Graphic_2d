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
 #include "render/rs_portrait_lighting_filter.h"

 #include "common/rs_common_def.h"
 #include "common/rs_optional_trace.h"
 #include "platform/common/rs_log.h"
 #include "src/core/SkOpts.h"
 
 namespace OHOS {
 namespace Rosen {
//  RSPortraitLightingFilter::RSPortraitLightingFilter(const std::array<Drawing::Point, BEZIER_WARP_POINT_NUM>& destinationPatch)
//      :destinationPatch_(destinationPatch)
//  {
//      type_ = ShaderFilterType::BEZIER_WARP;
//      hash_ = SkOpts::hash(&destinationPatch_, sizeof(destinationPatch_), hash_);
//  }
 
 RSPortraitLightingFilter::~RSPortraitLightingFilter() = default;
 
//  const std::array<Drawing::Point, BEZIER_WARP_POINT_NUM>& RSPortraitLightingFilter::GetPortraitLightingPoints() const
//  {
//      return destinationPatch_;
//  }
 
 void RSPortraitLightingFilter::GenerateGEVisualEffect(
     std::shared_ptr<Drawing::GEVisualEffectContainer> visualEffectContainer)
 {
     auto PortraitLightingFilter = std::make_shared<Drawing::GEVisualEffect>("PORTRAIT_LIGHTING",
         Drawing::DrawingPaintType::BRUSH);
 
     PortraitLightingFilter->SetParam("PORTRAIT_LIGHTING_DESTINATION_PATCH", destinationPatch_);
     visualEffectContainer->AddToChainedFilter(PortraitLightingFilter);
 }
 } // namespace Rosen
 } // namespace OHOS
 