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

#ifndef RENDER_SERVICE_COMPOSER_BASE_RENDER_LAYER_RS_LAYER_CMD_TYPE_H
#define RENDER_SERVICE_COMPOSER_BASE_RENDER_LAYER_RS_LAYER_CMD_TYPE_H

#include <bitset>
#include <cstdint>

namespace OHOS {
namespace Rosen {
enum class RSLayerCmdType : uint16_t {
    INVALID = 0,
    BOUNDS = 1,
    FRAME = 2,
    PIVOT = 5,
    PIVOT_Z = 6,
    QUATERNION = 7,
    ROTATION = 8,
    ROTATION_X = 9,
    ROTATION_Y = 10,
    CAMERA_DISTANCE = 11,
    SCALE = 12,
    SCALE_Z = 13,
    SKEW = 14,
    PERSP = 15,
    TRANSLATE = 16,
    TRANSLATE_Z = 17,
    SUBLAYER_TRANSFORM = 18,
    CORNER_RADIUS_INFO_FOR_DRM = 19,
    ALPHA = 20,
    ALPHA_OFFSCREEN = 21,
    ZORDER = 22,
    TYPE = 23,
    TRANSFORM =24,
    COMPOSITION_TYPE = 25,
    VISIBLE_REGIONS = 26,
    DIRTY_REGIONS = 27,
    BLEND_TYPE = 28,
    CROP_RECT = 29,
    PRE_MULTI = 30,
    LAYER_SIZE = 31,
    BOUND_SIZE = 32,
    LAYER_COLOR = 33,
    BACKGROUND_COLOR = 34,
    COLOR_TRANSFORM = 35,
    COLOR_DATA_SPACE = 36,
    META_DATA = 37,
    META_DATA_SET = 38,
    MATRIX = 39,
    GRAVITY = 40,
    UNI_RENDER_FLAG = 41,
    TUNNEL_HANDLE_CHANGE = 42,
    TUNNEL_HANDLE = 43,
    TUNNEL_LAYER_ID = 44,
    TUNNEL_LAYER_PROPERTY = 45,
    IS_SUPPORTED_PRESENT_TIMESTAMP = 46,
    PRESENT_TIMESTAMP = 47,
    SDR_NIT = 48,
    DISPLAY_NIT = 49,
    BRIGHTNESS_RATIO = 50,
    LAYER_LINEAR_MATRIX = 51,
    LAYER_SOURCE_TUNING = 52,
    ROTATION_FIXED = 53,
    LAYER_ARSR = 54,
    LAYER_COPYBIT = 55,
    NEED_BILINEAR_INTERPOLATION = 56,
    IS_MASK_LAYER = 57,
    NODE_ID = 58,
    ANCO_FLAGS = 59,
    LAYER_MASK_INFO = 64,
    BUFFER = 60,
    PRE_BUFFER = 61,
    ACQUIRE_FENCE = 62,
    WINDOWS_NAME = 63,
    ID = 65,
    CYCLE_BUFFERS_NUM = 66,
    SURFACE_NAME = 67,
    SURFACE_UNIQUE_ID = 68,
    PIXEL_MAP = 69,

    LAYER_CMD = 254,
    MAX_RS_LAYER_CMD_TYPE = 255,
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_COMPOSER_BASE_RENDER_LAYER_RS_LAYER_CMD_TYPE_H