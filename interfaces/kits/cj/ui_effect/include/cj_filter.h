/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef CJ_FILTER_H
#define CJ_FILTER_H

#include <hilog/log.h>
#include <iostream>
#include <cstdint>
#include <vector>
#include "cj_common_ffi.h"
#include "ffi_remote_data.h"
#include "ui_effect_ffi.h"
#include "filter/include/filter.h"
#include "filter/include/filter_bezier_warp_para.h"
#include "filter/include/filter_blur_para.h"
#include "filter/include/filter_color_gradient_para.h"
#include "filter/include/filter_hdr_para.h"
#include "filter/include/filter_pixel_stretch_para.h"
#include "filter/include/filter_water_ripple_para.h"
#include "filter/include/filter_fly_out_para.h"
#include "filter/include/filter_displacement_distort_para.h"
#include "filter/include/filter_distort_para.h"
#include "filter/include/filter_radius_gradient_blur_para.h"
#include "filter/include/filter_edge_light_para.h"
#include "filter/include/filter_dispersion_para.h"

namespace OHOS {
namespace Rosen {
#undef LOG_DOMAIN
#define LOG_DOMAIN 0xD001405

#undef LOG_TAG
#define LOG_TAG "UiEffect_Filter"
#define FILTER_LOG_D(fmt, ...) HILOG_DEBUG(LOG_CORE, fmt, ##__VA_ARGS__)
#define FILTER_LOG_I(fmt, ...) HILOG_INFO(LOG_CORE, fmt, ##__VA_ARGS__)
#define FILTER_LOG_E(fmt, ...) HILOG_ERROR(LOG_CORE, fmt, ##__VA_ARGS__)

class CJFilter : public OHOS::FFI::FFIData {
    DECL_TYPE(CJFilter, OHOS::FFI::FFIData)
public:
    explicit CJFilter(int32_t *errcode);
    ~CJFilter() override = default;
    int64_t SetBlur(float blur, int32_t*errcode);
    std::shared_ptr<Filter> m_FilterObj = nullptr;
};
}
}

#endif