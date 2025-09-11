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

#ifndef COMPOSER_BASE_RENDER_LAYER_RS_LAYER_COMMON_DEF_H
#define COMPOSER_BASE_RENDER_LAYER_RS_LAYER_COMMON_DEF_H

namespace OHOS {
namespace Rosen {

using RSLayerId = uint64_t;
using RSLayerPropertyId = uint64_t;

enum RSLayerParcelType : uint16_t {
    RS_LAYER_CREATE = 0x0001,
    RS_LAYER_DESTROY = 0x0002,
    RS_LAYER_IS_ONTREE = 0x0003,
    RS_LAYER_UPDATE = 0x0004,
};

enum LayerMask: uint16_t {
    LAYER_MASK_NORMAL = 0,
    LAYER_MASK_HBM_SYNC = 1,
};

enum class RSLayerPropertyType : uint8_t {
    INVALID = 0,
    BOOL,
    INT,
    SHORT,
    FLOAT,
    UINT32_T,
    UINT64_T,
    STRING,

    VECTOR_FLOAT,
    VECTOR_STRING,
    VECTOR_IRECT,
    IRECT,
    MATRIX,
    GRAPHIC_MATRIX,
    COLOR,
    ALPHA,
    META_DATA,
    META_DATA_SET,
    TIMESTAMP,
    FENCE,
    BUFFER,
    TUNNEL_HANDLE,

    LAYER_MASK_INFO,
    LAYER_TYPE,
    TRANSFORM,
    COMPOSITION_TYPE,
    BLEND_TYPE,

    MAX_RS_LAYER_PROPERTY_TYPE = 255,
};

}
}

#endif // COMPOSER_BASE_RENDER_LAYER_RS_LAYER_COMMON_DEF_H
 