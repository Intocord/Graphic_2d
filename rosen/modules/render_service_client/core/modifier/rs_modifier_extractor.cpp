/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "modifier/rs_modifier_extractor.h"

#include <securec.h>

#include "modifier/rs_modifier_type.h"
#include "modifier/rs_property_modifier.h"
#include "modifier_ng/rs_modifier_ng.h"
#include "pipeline/rs_node_map.h"
#include "platform/common/rs_log.h"
#include "property/rs_properties_def.h"
#include "ui/rs_node.h"
#include "ui/rs_ui_context.h"

namespace OHOS {
namespace Rosen {
RSModifierExtractor::RSModifierExtractor(NodeId id, std::shared_ptr<RSUIContext> rsUIContext)
    : id_(id), rsUIContext_(rsUIContext)
{}
constexpr uint32_t DEBUG_MODIFIER_SIZE = 20;
#define GET_PROPERTY_FROM_MODIFIERS(T, propertyType, defaultValue, operator)                                        \
    do {                                                                                                            \
        auto rsUIContextPtr = rsUIContext_.lock();                                                                  \
        auto node = rsUIContextPtr ? rsUIContextPtr->GetNodeMap().GetNode<RSNode>(id_)                              \
                                   : RSNodeMap::Instance().GetNode<RSNode>(id_);                                    \
        if (!node) {                                                                                                \
            return defaultValue;                                                                                    \
        }                                                                                                           \
        std::unique_lock<std::recursive_mutex> lock(node->GetPropertyMutex());                                      \
        T value = defaultValue;                                                                                     \
        if (node->modifiers_.size() > DEBUG_MODIFIER_SIZE) {                                                        \
            RS_LOGE_LIMIT(                                                                                          \
                __func__, __line__, "RSModifierExtractor modifier size is %{public}zu", node->modifiers_.size());   \
        }                                                                                                           \
        for (auto& [_, modifier] : node->modifiers_) {                                                              \
            if (modifier->GetModifierType() == RSModifierType::propertyType) {                                      \
                value operator std::static_pointer_cast<RSProperty<T>>(modifier->GetProperty())->Get();             \
            }                                                                                                       \
        }                                                                                                           \
        return value;                                                                                               \
    } while (0)

#define GET_PROPERTY_FROM_MODIFIERS_EQRETURN(T, propertyType, defaultValue, operator)                               \
    do {                                                                                                            \
        auto rsUIContextPtr = rsUIContext_.lock();                                                                  \
        auto node = rsUIContextPtr ? rsUIContextPtr->GetNodeMap().GetNode<RSNode>(id_)                              \
                                   : RSNodeMap::Instance().GetNode<RSNode>(id_);                                    \
        if (!node) {                                                                                                \
            return defaultValue;                                                                                    \
        }                                                                                                           \
        std::unique_lock<std::recursive_mutex> lock(node->GetPropertyMutex());                                      \
        auto typeIter = node->modifiersTypeMap_.find((int16_t)RSModifierType::propertyType);                        \
        if (typeIter != node->modifiersTypeMap_.end()) {                                                            \
            auto modifier = typeIter->second;                                                                       \
            return std::static_pointer_cast<RSProperty<T>>(modifier->GetProperty())->Get();                         \
        } else {                                                                                                    \
            return defaultValue;                                                                                    \
        }                                                                                                           \
    } while (0)

#define GET_PROPERTY_FROM_MODIFIERS_NG(T, modifierType, propertyType, defaultValue, operator)          \
    do {                                                                                               \
        auto node = rsUIContext_.lock() ? rsUIContext_.lock()->GetNodeMap().GetNode<RSNode>(id_)       \
                                        : RSNodeMap::Instance().GetNode<RSNode>(id_);                  \
        if (!node) {                                                                                   \
            return defaultValue;                                                                       \
        }                                                                                              \
        std::unique_lock<std::recursive_mutex> lock(node->GetPropertyMutex());                         \
        T value = defaultValue;                                                                        \
        if (node->modifiersNG_.size() > DEBUG_MODIFIER_SIZE) {                                         \
            ROSEN_LOGD("RSModifierExtractor modifier size is %{public}zu", node->modifiersNG_.size()); \
        }                                                                                              \
        for (auto& [_, modifier] : node->modifiersNG_) {                                               \
            if (modifier->GetType() == ModifierNG::RSModifierType::modifierType) {                     \
                std::shared_ptr<RSProperty<T>> property = std::static_pointer_cast<RSProperty<T>>(     \
                    modifier->GetProperty(ModifierNG::RSPropertyType::propertyType));                  \
                if (property == nullptr) {                                                             \
                    continue;                                                                          \
                }                                                                                      \
                value operator property->Get();                                                        \
            }                                                                                          \
        }                                                                                              \
        return value;                                                                                  \
    } while (0)

Vector4f RSModifierExtractor::GetBounds() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, BOUNDS, BOUNDS, Vector4f(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, BOUNDS, Vector4f(), =);
}

Vector4f RSModifierExtractor::GetFrame() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, FRAME, FRAME, Vector4f(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, FRAME, Vector4f(), =);
}

float RSModifierExtractor::GetPositionZ() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, POSITION_Z, 0.f, +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, POSITION_Z, 0.f, +=);
}

Vector2f RSModifierExtractor::GetPivot() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector2f, TRANSFORM, PIVOT, Vector2f(0.5f, 0.5f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector2f, PIVOT, Vector2f(0.5f, 0.5f), =);
}

float RSModifierExtractor::GetPivotZ() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, PIVOT_Z, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, PIVOT_Z, 0.f, =);
}

Quaternion RSModifierExtractor::GetQuaternion() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Quaternion, TRANSFORM, QUATERNION, Quaternion(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Quaternion, QUATERNION, Quaternion(), =);
}

float RSModifierExtractor::GetRotation() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, ROTATION, 0.f, +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, ROTATION, 0.f, +=);
}

float RSModifierExtractor::GetRotationX() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, ROTATION_X, 0.f, +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, ROTATION_X, 0.f, +=);
}

float RSModifierExtractor::GetRotationY() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, ROTATION_Y, 0.f, +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, ROTATION_Y, 0.f, +=);
}

float RSModifierExtractor::GetCameraDistance() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, CAMERA_DISTANCE, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, CAMERA_DISTANCE, 0.f, =);
}

Vector2f RSModifierExtractor::GetTranslate() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector2f, TRANSFORM, TRANSLATE, Vector2f(0.f, 0.0f), +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(Vector2f, TRANSLATE, Vector2f(0.f, 0.f), +=);
}

float RSModifierExtractor::GetTranslateZ() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, TRANSLATE_Z, 0.f, +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, TRANSLATE_Z, 0.f, +=);
}

Vector2f RSModifierExtractor::GetScale() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector2f, TRANSFORM, SCALE, Vector2f(1.f, 1.f), *=);
    }
    GET_PROPERTY_FROM_MODIFIERS(Vector2f, SCALE, Vector2f(1.f, 1.f), *=);
}

float RSModifierExtractor::GetScaleZ() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, TRANSFORM, SCALE_Z, 1.f, *=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, SCALE_Z, 1.f, *=);
}

Vector3f RSModifierExtractor::GetSkew() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector3f, TRANSFORM, SKEW, Vector3f(0.f, 0.f, 0.f), +=);
    }
    GET_PROPERTY_FROM_MODIFIERS(Vector3f, SKEW, Vector3f(0.f, 0.f, 0.f), +=);
}

Vector4f RSModifierExtractor::GetPersp() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, TRANSFORM, PERSP, Vector4f(0.f, 0.f, 0.f, 1.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(Vector4f, PERSP, Vector4f(0.f, 0.f, 0.f, 1.f), =);
}

float RSModifierExtractor::GetAlpha() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, ALPHA, ALPHA, 1.f, *=);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, ALPHA, 1.f, *=);
}

bool RSModifierExtractor::GetAlphaOffscreen() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, ALPHA, ALPHA_OFFSCREEN, true, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(bool, ALPHA_OFFSCREEN, true, =);
}

Vector4f RSModifierExtractor::GetCornerRadius() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, CLIP_TO_BOUNDS, CORNER_RADIUS, Vector4f(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, CORNER_RADIUS, Vector4f(), =);
}

Color RSModifierExtractor::GetForegroundColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Color, FOREGROUND_COLOR, FOREGROUND_COLOR, RgbPalette::Transparent(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Color, FOREGROUND_COLOR, RgbPalette::Transparent(), =);
}

Color RSModifierExtractor::GetBackgroundColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Color, BACKGROUND_COLOR, BACKGROUND_COLOR, RgbPalette::Transparent(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Color, BACKGROUND_COLOR, RgbPalette::Transparent(), =);
}

std::shared_ptr<RSShader> RSModifierExtractor::GetBackgroundShader() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(std::shared_ptr<RSShader>, BACKGROUND_SHADER, BACKGROUND_SHADER, nullptr, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(std::shared_ptr<RSShader>, BACKGROUND_SHADER, nullptr, =);
}

std::shared_ptr<RSImage> RSModifierExtractor::GetBgImage() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(std::shared_ptr<RSImage>, BACKGROUND_IMAGE, BG_IMAGE, nullptr, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(std::shared_ptr<RSImage>, BG_IMAGE, nullptr, =);
}

Vector4f RSModifierExtractor::GetBgImageDstRect() const
{
    GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, BACKGROUND_IMAGE, BG_IMAGE_RECT, Vector4f(), =);
}

float RSModifierExtractor::GetBgImageWidth() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        Vector4f imageRect = GetBgImageDstRect();
        return imageRect[2]; // 2 index of width
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, BG_IMAGE_WIDTH, 0.f, =);
}

float RSModifierExtractor::GetBgImageHeight() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        Vector4f imageRect = GetBgImageDstRect();
        return imageRect[3]; // 3 index of height
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, BG_IMAGE_HEIGHT, 0.f, =);
}

float RSModifierExtractor::GetBgImagePositionX() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        Vector4f imageRect = GetBgImageDstRect();
        return imageRect[0]; // 0 index of position x
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, BG_IMAGE_POSITION_X, 0.f, =);
}

float RSModifierExtractor::GetBgImagePositionY() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        Vector4f imageRect = GetBgImageDstRect();
        return imageRect[1]; // 1 index of position y
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, BG_IMAGE_POSITION_Y, 0.f, =);
}

Vector4<Color> RSModifierExtractor::GetBorderColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            Vector4<Color>, BORDER, BORDER_COLOR, Vector4<Color>(RgbPalette::Transparent()), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4<Color>, BORDER_COLOR, Vector4<Color>(RgbPalette::Transparent()), =);
}

Vector4f RSModifierExtractor::GetBorderWidth() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, BORDER, BORDER_WIDTH, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, BORDER_WIDTH, Vector4f(0.f), =);
}

Vector4<uint32_t> RSModifierExtractor::GetBorderStyle() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            Vector4<uint32_t>, BORDER, BORDER_STYLE, Vector4<uint32_t>(static_cast<uint32_t>(BorderStyle::NONE)), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(
        Vector4<uint32_t>, BORDER_STYLE, Vector4<uint32_t>(static_cast<uint32_t>(BorderStyle::NONE)), =);
}

Vector4f RSModifierExtractor::GetBorderDashWidth() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, BORDER, BORDER_DASH_WIDTH, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, BORDER_DASH_WIDTH, Vector4f(0.f), =);
}

Vector4f RSModifierExtractor::GetBorderDashGap() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, BORDER, BORDER_DASH_GAP, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, BORDER_DASH_GAP, Vector4f(0.f), =);
}

Vector4<Color> RSModifierExtractor::GetOutlineColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            Vector4<Color>, OUTLINE, OUTLINE_COLOR, Vector4<Color>(RgbPalette::Transparent()), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4<Color>, OUTLINE_COLOR, Vector4<Color>(RgbPalette::Transparent()), =);
}

Vector4f RSModifierExtractor::GetOutlineWidth() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, OUTLINE, OUTLINE_WIDTH, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, OUTLINE_WIDTH, Vector4f(0.f), =);
}

Vector4<uint32_t> RSModifierExtractor::GetOutlineStyle() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            Vector4<uint32_t>, OUTLINE, OUTLINE_STYLE, Vector4<uint32_t>(static_cast<uint32_t>(BorderStyle::NONE)), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(
        Vector4<uint32_t>, OUTLINE_STYLE, Vector4<uint32_t>(static_cast<uint32_t>(BorderStyle::NONE)), =);
}

Vector4f RSModifierExtractor::GetOutlineDashWidth() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, OUTLINE, OUTLINE_DASH_WIDTH, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, OUTLINE_DASH_WIDTH, Vector4f(0.f), =);
}

Vector4f RSModifierExtractor::GetOutlineDashGap() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, OUTLINE, OUTLINE_DASH_GAP, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, OUTLINE_DASH_GAP, Vector4f(0.f), =);
}

Vector4f RSModifierExtractor::GetOutlineRadius() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, OUTLINE, OUTLINE_RADIUS, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, OUTLINE_RADIUS, Vector4f(0.f), =);
}

float RSModifierExtractor::GetForegroundEffectRadius() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, FOREGROUND_FILTER, FOREGROUND_EFFECT_RADIUS, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, FOREGROUND_EFFECT_RADIUS, 0.f, =);
}

Color RSModifierExtractor::GetShadowColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Color, SHADOW, SHADOW_COLOR, Color::FromArgbInt(DEFAULT_SPOT_COLOR), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Color, SHADOW_COLOR, Color::FromArgbInt(DEFAULT_SPOT_COLOR), =);
}

float RSModifierExtractor::GetShadowOffsetX() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, SHADOW, SHADOW_OFFSET_X, DEFAULT_SHADOW_OFFSET_X, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, SHADOW_OFFSET_X, DEFAULT_SHADOW_OFFSET_X, =);
}

float RSModifierExtractor::GetShadowOffsetY() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, SHADOW, SHADOW_OFFSET_Y, DEFAULT_SHADOW_OFFSET_Y, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, SHADOW_OFFSET_Y, DEFAULT_SHADOW_OFFSET_Y, =);
}

float RSModifierExtractor::GetShadowAlpha() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, SHADOW, SHADOW_ALPHA, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, SHADOW_ALPHA, 0.f, =);
}

float RSModifierExtractor::GetShadowElevation() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, SHADOW, SHADOW_ELEVATION, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, SHADOW_ELEVATION, 0.f, =);
}

float RSModifierExtractor::GetShadowRadius() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, SHADOW, SHADOW_RADIUS, DEFAULT_SHADOW_RADIUS, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, SHADOW_RADIUS, DEFAULT_SHADOW_RADIUS, =);
}

std::shared_ptr<RSPath> RSModifierExtractor::GetShadowPath() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(std::shared_ptr<RSPath>, SHADOW, SHADOW_PATH, nullptr, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(std::shared_ptr<RSPath>, SHADOW_PATH, nullptr, =);
}

int RSModifierExtractor::GetShadowMask() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(int, SHADOW, SHADOW_MASK, SHADOW_MASK_STRATEGY::MASK_NONE, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(int, SHADOW_MASK, SHADOW_MASK_STRATEGY::MASK_NONE, =);
}

bool RSModifierExtractor::GetShadowIsFilled() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, SHADOW, SHADOW_IS_FILLED, false, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(bool, SHADOW_IS_FILLED, false, =);
}

int RSModifierExtractor::GetShadowColorStrategy() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            int, SHADOW, SHADOW_COLOR_STRATEGY, SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_NONE, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(int, SHADOW_COLOR_STRATEGY, SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_NONE, =);
}

Gravity RSModifierExtractor::GetFrameGravity() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Gravity, CLIP_TO_FRAME, FRAME_GRAVITY, Gravity::DEFAULT, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Gravity, FRAME_GRAVITY, Gravity::DEFAULT, =);
}

std::shared_ptr<RSPath> RSModifierExtractor::GetClipBounds() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(std::shared_ptr<RSPath>, CLIP_TO_BOUNDS, CLIP_BOUNDS, nullptr, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(std::shared_ptr<RSPath>, CLIP_BOUNDS, nullptr, =);
}

bool RSModifierExtractor::GetClipToBounds() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, CLIP_TO_BOUNDS, CLIP_TO_BOUNDS, false, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(bool, CLIP_TO_BOUNDS, false, =);
}

bool RSModifierExtractor::GetClipToFrame() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, CLIP_TO_FRAME, CLIP_TO_FRAME, false, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(bool, CLIP_TO_FRAME, false, =);
}

bool RSModifierExtractor::GetVisible() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, VISIBILITY, VISIBLE, true, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(bool, VISIBLE, true, =);
}

std::shared_ptr<RSMask> RSModifierExtractor::GetMask() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(std::shared_ptr<RSMask>, MASK, MASK, nullptr, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(std::shared_ptr<RSMask>, MASK, nullptr, =);
}

float RSModifierExtractor::GetSpherizeDegree() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, FOREGROUND_FILTER, SPHERIZE, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, SPHERIZE, 0.f, =);
}

float RSModifierExtractor::GetHDRUIBrightness() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, HDR_BRIGHTNESS, HDR_UI_BRIGHTNESS, 1.0f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, HDR_UI_BRIGHTNESS, 1.0f, =);
}

float RSModifierExtractor::GetAttractionFractionValue() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, FOREGROUND_FILTER, ATTRACTION_FRACTION, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, ATTRACTION_FRACTION, 0.f, =);
}

Vector2f RSModifierExtractor::GetAttractionDstPointValue() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector2f, FOREGROUND_FILTER, ATTRACTION_DSTPOINT, Vector2f(0.f, 0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(Vector2f, ATTRACTION_DSTPOINT, Vector2f(0.f, 0.f), =);
}

float RSModifierExtractor::GetHDRBrightnessFactor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, HDR_BRIGHTNESS, HDR_BRIGHTNESS_FACTOR, 1.0f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, HDR_BRIGHTNESS_FACTOR, 1.0f, =);
}

float RSModifierExtractor::GetLightUpEffectDegree() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, LIGHT_UP_EFFECT_DEGREE, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, LIGHT_UP_EFFECT, 0.f, =);
}

float RSModifierExtractor::GetDynamicDimDegree() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, DYNAMIC_DIM_DEGREE, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, DYNAMIC_DIM_DEGREE, 0.f, =);
}

float RSModifierExtractor::GetBackgroundBlurRadius() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, BACKGROUND_FILTER, BACKGROUND_BLUR_RADIUS, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, BACKGROUND_BLUR_RADIUS, 0.f, =);
}

float RSModifierExtractor::GetBackgroundBlurSaturation() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, BACKGROUND_FILTER, BACKGROUND_BLUR_SATURATION, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, BACKGROUND_BLUR_SATURATION, 0.f, =);
}

float RSModifierExtractor::GetBackgroundBlurBrightness() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, BACKGROUND_FILTER, BACKGROUND_BLUR_BRIGHTNESS, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, BACKGROUND_BLUR_BRIGHTNESS, 0.f, =);
}

Color RSModifierExtractor::GetBackgroundBlurMaskColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Color, BACKGROUND_FILTER, BACKGROUND_BLUR_MASK_COLOR, RSColor(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(Color, BACKGROUND_BLUR_MASK_COLOR, RSColor(), =);
}

int RSModifierExtractor::GetBackgroundBlurColorMode() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(int, BACKGROUND_FILTER, BACKGROUND_BLUR_COLOR_MODE, BLUR_COLOR_MODE::DEFAULT, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(int, BACKGROUND_BLUR_COLOR_MODE, BLUR_COLOR_MODE::DEFAULT, =);
}

float RSModifierExtractor::GetBackgroundBlurRadiusX() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, BACKGROUND_FILTER, BACKGROUND_BLUR_RADIUS_X, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, BACKGROUND_BLUR_RADIUS_X, 0.f, =);
}

float RSModifierExtractor::GetBackgroundBlurRadiusY() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, BACKGROUND_FILTER, BACKGROUND_BLUR_RADIUS_Y, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, BACKGROUND_BLUR_RADIUS_Y, 0.f, =);
}

bool RSModifierExtractor::GetBgBlurDisableSystemAdaptation() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, BACKGROUND_FILTER, BG_BLUR_DISABLE_SYSTEM_ADAPTATION, true, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(bool, BG_BLUR_DISABLE_SYSTEM_ADAPTATION, true, =);
}

bool RSModifierExtractor::GetAlwaysSnapshot() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, BACKGROUND_FILTER, ALWAYS_SNAPSHOT, false, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(bool, ALWAYS_SNAPSHOT, false, =);
}

float RSModifierExtractor::GetForegroundBlurRadius() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, FOREGROUND_BLUR_RADIUS, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, FOREGROUND_BLUR_RADIUS, 0.f, =);
}

float RSModifierExtractor::GetForegroundBlurSaturation() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, FOREGROUND_BLUR_SATURATION, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, FOREGROUND_BLUR_SATURATION, 0.f, =);
}

float RSModifierExtractor::GetForegroundBlurBrightness() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, FOREGROUND_BLUR_BRIGHTNESS, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, FOREGROUND_BLUR_BRIGHTNESS, 0.f, =);
}

Color RSModifierExtractor::GetForegroundBlurMaskColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Color, COMPOSITING_FILTER, FOREGROUND_BLUR_MASK_COLOR, RSColor(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(Color, FOREGROUND_BLUR_MASK_COLOR, RSColor(), =);
}

int RSModifierExtractor::GetForegroundBlurColorMode() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            int, COMPOSITING_FILTER, FOREGROUND_BLUR_COLOR_MODE, BLUR_COLOR_MODE::DEFAULT, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(int, FOREGROUND_BLUR_COLOR_MODE, BLUR_COLOR_MODE::DEFAULT, =);
}

float RSModifierExtractor::GetForegroundBlurRadiusX() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, FOREGROUND_BLUR_RADIUS_X, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, FOREGROUND_BLUR_RADIUS_X, 0.f, =);
}

float RSModifierExtractor::GetForegroundBlurRadiusY() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, COMPOSITING_FILTER, FOREGROUND_BLUR_RADIUS_Y, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(float, FOREGROUND_BLUR_RADIUS_Y, 0.f, =);
}

bool RSModifierExtractor::GetFgBlurDisableSystemAdaptation() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(bool, COMPOSITING_FILTER, FG_BLUR_DISABLE_SYSTEM_ADAPTATION, true, =);
    }
    GET_PROPERTY_FROM_MODIFIERS(bool, FG_BLUR_DISABLE_SYSTEM_ADAPTATION, true, =);
}

float RSModifierExtractor::GetLightIntensity() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, POINT_LIGHT, LIGHT_INTENSITY, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, LIGHT_INTENSITY, 0.f, =);
}

Vector4f RSModifierExtractor::GetLightPosition() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Vector4f, POINT_LIGHT, LIGHT_POSITION, Vector4f(0.f), =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(Vector4f, LIGHT_POSITION, Vector4f(0.f), =);
}

float RSModifierExtractor::GetIlluminatedBorderWidth() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, POINT_LIGHT, ILLUMINATED_BORDER_WIDTH, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, ILLUMINATED_BORDER_WIDTH, 0.f, =);
}

int RSModifierExtractor::GetIlluminatedType() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(int, POINT_LIGHT, ILLUMINATED_TYPE, 0, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(int, ILLUMINATED_TYPE, 0, =);
}

float RSModifierExtractor::GetBloom() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(float, POINT_LIGHT, BLOOM, 0.f, =);
    }
    GET_PROPERTY_FROM_MODIFIERS_EQRETURN(float, BLOOM, 0.f, =);
}

Color RSModifierExtractor::GetLightColor() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(Color, POINT_LIGHT, LIGHT_COLOR, RgbPalette::White(), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(Color, LIGHT_COLOR, RgbPalette::White(), =);
}

int RSModifierExtractor::GetColorBlendMode() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(int, BLENDER, COLOR_BLEND_MODE, static_cast<int>(RSColorBlendMode::NONE), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(int, COLOR_BLEND_MODE, static_cast<int>(RSColorBlendMode::NONE), =);
}

int RSModifierExtractor::GetColorBlendApplyType() const
{
    if (RSSystemProperties::GetModifierNGEnabled()) {
        GET_PROPERTY_FROM_MODIFIERS_NG(
            int, BLENDER, COLOR_BLEND_APPLY_TYPE, static_cast<int>(RSColorBlendApplyType::FAST), =);
    }
    GET_PROPERTY_FROM_MODIFIERS(int, COLOR_BLEND_APPLY_TYPE, static_cast<int>(RSColorBlendApplyType::FAST), =);
}

std::string RSModifierExtractor::Dump() const
{
    std::string dumpInfo;
    char buffer[UINT8_MAX] = { 0 };
    if (auto rsUIContextPtr = rsUIContext_.lock()) {
        if (sprintf_s(buffer, UINT8_MAX, "modifierExtractor rsUIContext token is %lu",
                      rsUIContextPtr ? rsUIContextPtr->GetToken() : 0) != -1) {
            dumpInfo.append(buffer);
        }
        if (rsUIContextPtr->GetNodeMap().GetNode<RSNode>(id_) != nullptr) {
            sprintf_s(buffer, UINT8_MAX, "node Is %d ", 1);
        } else {
            sprintf_s(buffer, UINT8_MAX, "node Is %d ", 0);
        }
        dumpInfo.append(buffer);
    }

    auto bounds = GetBounds();
    auto frame = GetFrame();
    if (sprintf_s(buffer, UINT8_MAX, "Bounds[%.1f %.1f %.1f %.1f] Frame[%.1f %.1f %.1f %.1f]",
        bounds.x_, bounds.y_, bounds.z_, bounds.w_, frame.x_, frame.y_, frame.z_, frame.w_) != -1) {
        dumpInfo.append(buffer);
    }

    auto ret = memset_s(buffer, UINT8_MAX, 0, UINT8_MAX);
    if (ret != EOK) {
        return "Failed to memset_s for BackgroundColor, ret=" + std::to_string(ret);
    }
    if (!ROSEN_EQ(GetBackgroundColor(), RgbPalette::Transparent()) &&
        sprintf_s(buffer, UINT8_MAX, ", BackgroundColor[#%08X]", GetBackgroundColor().AsArgbInt()) != -1) {
        dumpInfo.append(buffer);
    }

    ret = memset_s(buffer, UINT8_MAX, 0, UINT8_MAX);
    if (ret != EOK) {
        return "Failed to memset_s for Alpha, ret=" + std::to_string(ret);
    }
    if (!ROSEN_EQ(GetAlpha(), 1.f) &&
        sprintf_s(buffer, UINT8_MAX, ", Alpha[%.1f]", GetAlpha()) != -1) {
        dumpInfo.append(buffer);
    }

    // BackgroundFilter
    ret = memset_s(buffer, UINT8_MAX, 0, UINT8_MAX);
    if (ret != EOK) {
        return "Failed to memset_s for BackgroundFilter, ret=" + std::to_string(ret);
    }
    float radius = GetBackgroundBlurRadius();
    if (ROSEN_GNE(radius, 0.0f)) {
        float saturation = GetBackgroundBlurSaturation();
        float brightness = GetBackgroundBlurBrightness();
        Color maskColor = GetBackgroundBlurMaskColor();
        int colorMode = GetBackgroundBlurColorMode();
        if (sprintf_s(buffer, UINT8_MAX, ", BackgroundFilter[radius: %.2f, saturation: %.2f, brightness: %.2f, "
            "maskColor: %08X, colorMode: %d]", radius, saturation, brightness, maskColor.AsArgbInt(),
            colorMode) != -1) {
            dumpInfo.append(buffer);
        }
    }

    if (!GetVisible()) {
        dumpInfo.append(", IsVisible[false]");
    }
    return dumpInfo;
}
} // namespace Rosen
} // namespace OHOS
