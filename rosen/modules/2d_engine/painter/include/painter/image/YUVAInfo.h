/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_YUVAINFO_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_YUVAINFO_H

// Until Now, YUVColorSpace::E_IDENTITY_YUVCOLORSPACE has some problems, DO NOT USE IT!!!

struct YUVInfo {
    enum class PlaneConfig {
        E_UNKNOWN,
        E_Y_UV,      // Plane 0: Y, Plane 1: UV
        E_Y_VU,      // Plane 0: Y, Plane 1: VU
    };

    enum class SubSampling {
        E_UNKNOWN,
        E_K420,      // 1 set of UV values for each 2x2 block of Y values.
    };

    enum class YUVColorSpace : int {
        E_JPEG_FULL_YUVCOLORSPACE,      // describes full range
        E_BT2020_10BIT_LIMITED_YUVCOLORSPACE,
        E_IDENTITY_YUVCOLORSPACE,       // maps Y->R, U->G, V->B
        E_LASTENUM_YUVCOLORSPACE = E_IDENTITY_YUVCOLORSPACE      // last valid value
    };

    enum class DataType {
        E_UNORM_8,
        E_UNORM_16,
    };

    int width = 0;
    int height = 0;
    PlaneConfig planeConfig = PlaneConfig::E_UNKNOWN;
    SubSampling subSampling = SubSampling::E_UNKNOWN;
    YUVColorSpace yuvColorSpace = YUVColorSpace::E_IDENTITY_YUVCOLORSPACE;
    DataType dataType = DataType::E_UNORM_8;

    YUVInfo() = default;
    YUVInfo(int width, int height, PlaneConfig config,
        SubSampling sampling, YUVColorSpace colorSpace, DataType dataType)
        : width(width), height(height), planeConfig(config), subSampling(sampling),
          yuvColorSpace(colorSpace), dataType(dataType) {}
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_YUVAINFO_H
