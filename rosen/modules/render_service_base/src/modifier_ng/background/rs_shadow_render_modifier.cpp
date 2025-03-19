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

 #include "modifier_ng/background/rs_shadow_render_modifier.h"

 #include "drawable/rs_property_drawable_utils.h"
 #include "platform/common/rs_log.h"
 
 namespace OHOS::Rosen::ModifierNG {
 
 void RSShadowRenderModifier::onApply(RSModifierContext& context)
 {
     if (!IsShadowValid()) {
         return;
     }
 
     std::shared_ptr<RSPath> rsPath = Getter<std::shared_ptr<RSPath>>(RSPropertyType::SHADOW_PATH, nullptr);
     statingShadowParams_.path =
         RSPropertyDrawableUtils::CreateShadowPath(rsPath, context.clipBounds_, context.GetRRect());
     statingShadowParams_.offsetX = Getter<float>(RSPropertyType::SHADOW_OFFSET_X, 0.f);
     statingShadowParams_.offsetY = Getter<float>(RSPropertyType::SHADOW_OFFSET_Y, 0.f);
     statingShadowParams_.elevation = Getter<float>(RSPropertyType::SHADOW_ELEVATION, 0.f);
     statingShadowParams_.color = Getter<Color>(RSPropertyType::SHADOW_COLOR, Color());
     statingShadowParams_.isFilled = Getter<bool>(RSPropertyType::SHADOW_IS_FILLED, true);
     statingShadowParams_.colorStrategy = Getter<int>(RSPropertyType::SHADOW_COLOR_STRATEGY, 0);
     statingShadowParams_.radius = Getter<float>(RSPropertyType::SHADOW_RADIUS, 0.f);
     statingShadowParams_.mask = Getter<bool>(RSPropertyType::SHADOW_MASK, false);
     statingShadowParams_.alpha = Getter<bool>(RSPropertyType::SHADOW_ALPHA, 1.f);
     needSync_ = true;
 }
 
 void RSShadowRenderModifier::onSync()
 {
     if (!needSync_) {
         return;
     }
 
     renderShadowParams_.path = std::move(statingShadowParams_.path);
     renderShadowParams_.color = std::move(statingShadowParams_.color);
     renderShadowParams_.offsetX = statingShadowParams_.offsetX;
     renderShadowParams_.offsetY = statingShadowParams_.offsetY;
     renderShadowParams_.elevation = statingShadowParams_.elevation;
     renderShadowParams_.isFilled = statingShadowParams_.isFilled;
     renderShadowParams_.radius = statingShadowParams_.radius;
     renderShadowParams_.colorStrategy = statingShadowParams_.colorStrategy;
     renderShadowParams_.alpha = statingShadowParams_.alpha;
     renderShadowParams_.mask = statingShadowParams_.mask;
     needSync_ = false;
 }
 
 bool RSShadowRenderModifier::IsShadowValid()
 {
     return (HasProperty(RSPropertyType::SHADOW_PATH) || HasProperty(RSPropertyType::SHADOW_OFFSET_X) ||
             HasProperty(RSPropertyType::SHADOW_OFFSET_Y) || HasProperty(RSPropertyType::SHADOW_ELEVATION) ||
             HasProperty(RSPropertyType::SHADOW_COLOR) || HasProperty(RSPropertyType::SHADOW_IS_FILLED) ||
             HasProperty(RSPropertyType::SHADOW_COLOR_STRATEGY) || HasProperty(RSPropertyType::SHADOW_RADIUS) ||
             HasProperty(RSPropertyType::SHADOW_MASK) || HasProperty(RSPropertyType::SHADOW_ALPHA));
 }
 
 void RSShadowRenderModifier::Draw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
 {
     // skip shadow if cache is enabled
     if (canvas.GetCacheType() == Drawing::CacheType::ENABLED) {
         ROSEN_LOGD("RSShadowRenderModifier::Draw cache type enabled.");
         return;
     }
     Drawing::Path path = renderShadowParams_.path;
     Color shadowColor = renderShadowParams_.color;
     if (renderShadowParams_.colorStrategy != SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_NONE) {
         shadowColor = RSPropertyDrawableUtils::GetColorForShadowSyn(
             &canvas, path, renderShadowParams_.color, renderShadowParams_.colorStrategy);
     }
 
     if (ROSEN_GNE(renderShadowParams_.elevation, 0.f)) {
         RSPropertyDrawableUtils::DrawShadow(&canvas, path, renderShadowParams_.offsetX, renderShadowParams_.offsetY,
             renderShadowParams_.elevation, renderShadowParams_.isFilled, shadowColor);
         return;
     }
     if (ROSEN_GNE(renderShadowParams_.radius, 0.f)) {
         RSPropertyDrawableUtils::DrawShadowMaskFilter(&canvas, path, renderShadowParams_.offsetX,
             renderShadowParams_.offsetY, renderShadowParams_.radius, renderShadowParams_.isFilled, shadowColor);
         return;
     }
 }
 
 } // namespace OHOS::Rosen::ModifierNG
 