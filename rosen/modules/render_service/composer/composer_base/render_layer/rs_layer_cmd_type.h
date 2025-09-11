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

#ifndef COMPOSER_BASE_RENDER_LAYER_RS_LAYER_CMD_TYPE_H
#define COMPOSER_BASE_RENDER_LAYER_RS_LAYER_CMD_TYPE_H

#include <bitset>
#include <cstdint>

namespace OHOS {
namespace Rosen {
enum class RSLayerCmdType : uint16_t {
    INVALID = 0,
    ALPHA,
    Z_ORDER,
    TYPE,
    TRANSFORM,
    COMPOSITION_TYPE,
    GRAVITY,
    BLEND_TYPE,
    PRE_MULTI,
    UNI_RENDER_FLAG,
    TUNNEL_HANDLE_CHANGE,
    IS_SUPPORTED_PRESENT_TIMESTAMP,
    LAYER_RECT,
    BOUND_RECT,
    VISIBLE_REGIONS,
    DIRTY_REGIONS,
    CROP_RECT,
    MATRIX,
    COLOR_TRANSFORM_MATRIX,
    LAYER_COLOR,
    BACKGROUND_COLOR,
    COLOR_SPACE,
    HDR_META_DATA,
    HDR_META_DATA_SET,
    TUNNEL_HANDLE,
    WINDOWS_NAME,
    PRESENT_TIMESTAMP,
    NEED_BILINEAR_INTERPOLATION,
    SDR_NIT,
    DISPLAY_NIT,
    BRIGHTNESS_RATIO,
    LAYER_LINEAR_MATRIX,
    TUNNEL_LAYER_ID,
    TUNNEL_LAYER_PROPERTY,
    LAYER_SOURCE,
    ROTATION_FIXED,
    ARSR_TAG,
    COPYBIT_TAG,
    DRM_CORNER_RADIUS_INFO,
    ANCO_FLAGS,
    IS_MASK_LAYER,
    NODE_ID,
    ACQUIRE_FENCE,
    BUFFER,
    PRE_BUFFER,
    LAYER_MASK_INFO,
    ID,

    LAYER_CMD = 254,
    MAX_RS_LAYER_CMD_TYPE = 255,
};
}
}

#endif