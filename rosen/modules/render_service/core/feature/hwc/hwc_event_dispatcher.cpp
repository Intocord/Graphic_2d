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

#include "hwc_event_dispatcher.h"
#include <dlfcn.h>
#include <functional>
#include <string>

#include "pipeline/render_thread/rs_base_render_util.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/rs_pointer_window_manager.h"
#include "feature/hwc/rs_uni_hwc_compute_util.h"

#include "common/rs_common_hook.h"
#include "common/rs_obj_abs_geometry.h"
#include "drawable/rs_screen_render_node_drawable.h"
#include "feature_cfg/graphic_feature_param_manager.h"
#include "pipeline/rs_surface_render_node.h"
#include "platform/common/rs_log.h"
#include "screen_manager/rs_screen_manager.h"
#include "rs_uni_hwc_prevalidate_util.h"

#undef LOG_TAG
#define LOG_TAG "HwcEventDispatcher"

namespace OHOS {
namespace Rosen {

HwcEventDispatcher& HwcEventDispatcher::GetInstance()
{
    static HwcEventDispatcher instance;
    return instance;
}

void HwcEventDispatcher::Init()
{
    auto hdiBackend = HdiBackend::GetInstance();
    if (hdiBackend && hdiBackend->RegHwcEventCallback(&HwcEventDispatcher::OnHwcEvent, this) != 0) {
        RS_LOGW("[%{public}s]:Failed to register OnHwcEvent Func", __func__);
    } else {
        RS_LOGI("[%{public}s]:register OnHwcEvent Func success", __func__);
    }
}
 
void HwcEventDispatcher::OnHwcEvent(
    uint32_t devId, uint32_t eventId, const std::vector<int32_t>& eventData, void* data)
{
    if (eventId <= PREVALIDATE_CALLBACK_MAX) {
        RSUniHwcPrevalidateUtil::GetInstance().OnHwcEvent(devId, eventId, eventData, data);
    } else if (eventId == DISPLAY_LINK_EXCEPTION) {
        std::shared_ptr<HdiOutput> output = HdiOutput::CreateHdiOutput(static_cast<ScreenId>(devId));
        OHOS::Rosen::impl::RSScreenManager::OnDpError(output, eventId, eventData, data);
    }
}
} //Rosen
} //OHOS