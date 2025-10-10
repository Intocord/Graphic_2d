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
 
#ifndef HWC_EVENT_DISPATCHER_H
#define HWC_EVENT_DISPATCHER_H

#include <array>
#include <map>
#include <vector>

#include "screen_manager/screen_types.h"
#include "screen_manager/rs_screen_manager.h"
#include "feature/hwc/rs_uni_hwc_prevalidate_common.h"
#include "feature/round_corner_display/rs_rcd_surface_render_node.h"
#include "pipeline/rs_screen_render_node.h"
#include "pipeline/rs_surface_render_node.h"
#include "rs_uni_hwc_prevalidate_util.h"

namespace OHOS {
namespace Rosen {

enum HwcEventCallbackDesc {
    PREVALIDATE_LOW_TEMP = 0,
    PREVALIDATE_DFR_MODE,
    PREVALIDATE_DSI_MODE,
    PREVALIDATE_CALLBACK_MAX,
    DISPLAY_LINK_EXCEPTION = 100,
};

class HwcEventDispatcher {
public:
    void Init();
    static HwcEventDispatcher& GetInstance();
    static void OnHwcEvent(uint32_t devId, uint32_t eventId, const std::vector<int32_t>& eventData, void* data);
};
} // namespace Rosen
} // namespace OHOS
#endif // HWC_EVENT_DISPATCHER_H