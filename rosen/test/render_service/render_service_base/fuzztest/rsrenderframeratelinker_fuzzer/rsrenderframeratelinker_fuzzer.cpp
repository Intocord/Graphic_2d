<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<!-- Copyright (c) 2023 Device Co., Ltd.
    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
-->
<HgmConfig version="1.0" xmlns:xi="http://www.w3.org/2001/XInclude">
  <Param name="default_refreshrate_mode" value="-1"/>
  <Params name="refresh_rate_4settings">
    <Setting name="-1" id="-1"/>
    <Setting name="60" id="1"/>
    <Setting name="120" id="2"/>
  </Params>
  <Params name="additional_touch_rate_config">
    <Strategy name="AceAnimato"/>
    <Strategy name="Other_SF"/>
    <Strategy name="oh_flutter_"/>
    <Strategy name="oh_rn_"/>
  </Params>
  <Params name="refreshRate_strategy_config">
    <Strategy name="1" min="30" max="30" dynamicMode="0"/>
    <Strategy name="2" min="30" max="120" dynamicMode="0"/>
    <Strategy name="3" min="30" max="120" dynamicMode="1"/>
    <Strategy name="4" min="60" max="60" dynamicMode="0"/>
    <Strategy name="5" min="60" max="90" dynamicMode="0"/>
    <Strategy name="6" min="60" max="120" dynamicMode="0"/>
    <Strategy name="7" min="60" max="90" dynamicMode="1"/>
    <Strategy name="8" min="60" max="120" dynamicMode="1"/>
    <Strategy name="9" min="90" max="90" dynamicMode="0"/>
    <Strategy name="10" min="90" max="120" dynamicMode="0"/>
    <Strategy name="11" min="90" max="120" dynamicMode="1"/>
    <Strategy name="12" min="120" max="120" dynamicMode="0"/>
    <Strategy name="13" min="30" max="45" dynamicMode="0"/>
    <Strategy name="14" min="60" max="120" dynamicMode="2"/>
    <Strategy name="15" min="30" max="120" dynamicMode="2"/>
    <Strategy name="16" min="60" max="120" dynamicMode="2" AceAnimato="0"/>
    <Strategy name="19" min="30" max="120" dynamicMode="2" Other_SF="0" AceAnimato="0" down="60"/>
    <Strategy name="20" min="30" max="120" dynamicMode="2" supportAS="2"/>
  </Params>
  <Params name="refreshRate_virtual_display_config" switch="1"></Params>
  <Params name="screen_strategy_config">
    <Strategy name="screen0_LTPO" type="LTPO-DEFAULT"/>
  </Params>
  <Params name="screen_config" type="LTPO-DEFAULT">
    <Setting id="-1" strategy="8">
      <Category name="LTPO_config">
        <Ltpo name="switch" value="1"/>
        <Ltpo name="maxTE" value="360"/>
        <Ltpo name="alignRate" value="120"/>
        <Ltpo name="pipelineOffsetPulseNum" value="6"/>
      </Category>
      <Category name="rs_animation_power_config">
        <Setting name="animation_energy_assurance_enable" value="true"/>
        <Setting name="animation_idle_fps" value="60"/>
        <Setting name="animation_idle_duration" value="2000"/>
      </Category>
      <Category name="ui_power_config">
        <Setting name="ui_animation" value="60"/>
        <Setting name="display_sync" value="60"/>
        <Setting name="ace_component" value="60"/>
        <Setting name="display_soloist" value="60"/>
      </Category>
      <Category name="component_power_config">
        <Setting name="SWIPER_FLING" value="60"/>
      </Category>
      <Category name="property_animation_dynamic_settings">
        <DynamicSettings name="translate">
          <SpeedThresholds name="1" min="77" max="-1" preferred_fps="120"/>
          <SpeedThresholds name="2" min="5" max="77" preferred_fps="90"/>
          <SpeedThresholds name="3" min="0" max="5" preferred_fps="60"/>
        </DynamicSettings>
        <DynamicSettings name="scale">
          <SpeedThresholds name="1" min="154" max="-1" preferred_fps="120"/>
          <SpeedThresholds name="2" min="50" max="154" preferred_fps="90"/>
          <SpeedThresholds name="3" min="0" max="50" preferred_fps="60"/>
        </DynamicSettings>
        <DynamicSettings name="rotation">
          <SpeedThresholds name="1" min="77" max="-1" preferred_fps="120"/>
          <SpeedThresholds name="2" min="25" max="77" preferred_fps="90"/>
          <SpeedThresholds name="3" min="0" max="25" preferred_fps="60"/>
        </DynamicSettings>
      </Category>
      <Category name="ace_scene_dynamic_settings">
        <DynamicSettings name="refresh_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="swiper_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scrollable_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scrollBar_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="split_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="picker_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scrollable_multi_task_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="translate">
          <SpeedThresholds name="1" min="77" max="-1" preferred_fps="120"/>
          <SpeedThresholds name="2" min="5" max="77" preferred_fps="90"/>
          <SpeedThresholds name="3" min="0" max="5" preferred_fps="60"/>
        </DynamicSettings>
      </Category>
      <Category name="small_size_property_animation_dynamic_settings" area="200" length="100">
        <DynamicSettings name="translate">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
        </DynamicSettings>
        <DynamicSettings name="scale">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
        </DynamicSettings>
        <DynamicSettings name="rotation">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
        </DynamicSettings>
      </Category>
      <Category name="scene_list">
        <Scene name="START_APP_ANIMATION" strategy="12" priority="1"/>
        <Scene name="BACK_APP_ANIMATION" strategy="12" priority="1"/>
        <Scene name="GALLERY_GRID_SCROLLBAR_SCROLL" strategy="13" priority="1"/>
        <Scene name="CAMERA_SETTING_VIEW" strategy="12" priority="1"/>
        <Scene name="CAMERA_TREASURE_BOX" strategy="12" priority="1"/>
        <Scene name="CAMERA_PHOTO_BROWSER" strategy="12" priority="1"/>
        <Scene name="UNLOCK_TO_ENTER_DESKTOP" strategy="12" priority="1"/>
        <Scene name="MULTIPLE_TASK" strategy="12" priority="1"/>
        <Scene name="BANNER_NOTIFICATION" strategy="12" priority="1"/>
        <Scene name="INTO_FLOAT_WINDOW" strategy="12" priority="1"/>
        <Scene name="INTO_FLOAT_WINDOW_WITH_BAR" strategy="12" priority="1"/>
        <Scene name="FLOAT_WINDOW_SCALE" strategy="12" priority="1"/>
        <Scene name="FLOAT_WINDOW_MOVE" strategy="12" priority="1"/>
        <Scene name="FLOAT_WINDOW_TO_FULL" strategy="12" priority="1"/>
        <Scene name="INTO_SPLIT_VIEW" strategy="12" priority="1"/>
        <Scene name="RECOVER_SPLIT_VIEW" strategy="12" priority="1"/>
      </Category>
      <Category name="game_scene_list">
        <Scene name="START_APP_ANIMATION" value="1"/>
        <Scene name="BACK_APP_ANIMATION" value="1"/>
        <Scene name="FOLLOW_HAND" value="1"/>
        <Scene name="S_DDN" value="1"/>
      </Category>
      <Category name="anco_scene_list">
        <Scene name="START_APP_ANIMATION" value="1"/>
        <Scene name="S_DDN" value="1"/>
        <Scene name="IME_SCENE" value="1"/>
	<Scene name="BANNER_NOTIFICATION" value="1"/>
      </Category>
      <Category name="app_list" multi_app_strategy="focus">
        <App name="com.camera" strategy="4"/>
        <App name="com.totemweather" strategy="3"/>
        <App name="com.xhs_hos" strategy="15"/>
        <App name="com.aweme" strategy="19"/>
        <App name="com.settings" strategy="14"/>
        <App name="cn.cnrnetohos" strategy="16"/>
        <App name="com.hw" strategy="20" />
      </Category>
      <Category name="app_types">
        <App name="com.hw" strategy="20" />
      </Category> 
    </Setting>
    <Setting id="1" strategy="4">
      <Category name="scene_list">
        <Scene name="START_APP_ANIMATION" strategy="4" priority="1"/>
        <Scene name="BACK_APP_ANIMATION" strategy="4" priority="1"/>
        <Scene name="GALLERY_GRID_SCROLLBAR_SCROLL" strategy="13" priority="1"/>
      </Category>
      <Category name="game_scene_list">
        <Scene name="START_APP_ANIMATION" value="1"/>
        <Scene name="BACK_APP_ANIMATION" value="1"/>
        <Scene name="FOLLOW_HAND" value="1"/>
        <Scene name="S_DDN" value="1"/>
      </Category>
      <Category name="app_list" multi_app_strategy="focus"></Category>
    </Setting>
    <Setting id="2" strategy="8">
      <Category name="LTPO_config">
        <Ltpo name="switch" value="1"/>
        <Ltpo name="maxTE" value="360"/>
        <Ltpo name="alignRate" value="120"/>
        <Ltpo name="pipelineOffsetPulseNum" value="6"/>
        <Ltpo name="adaptiveSync" value="1" />
      </Category>
      <Category name="rs_animation_power_config">
        <Setting name="animation_energy_assurance_enable" value="true"/>
        <Setting name="animation_idle_fps" value="60"/>
        <Setting name="animation_idle_duration" value="2000"/>
      </Category>
      <Category name="ui_power_config">
        <Setting name="ui_animation" value="60"/>
          <Setting name="display_sync" value="60"/>
          <Setting name="ace_component" value="60"/>
          <Setting name="display_soloist" value="60"/>
      </Category>
      <Category name="property_animation_dynamic_settings">
        <DynamicSettings name="translate">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scale">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="rotation">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
      </Category>
      <Category name="ace_scene_dynamic_settings">
        <DynamicSettings name="refresh_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="swiper_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scrollable_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scrollBar_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="split_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="picker_drag_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="scrollable_multi_task_scene">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
        <DynamicSettings name="translate">
          <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
        </DynamicSettings>
      </Category>
      <Category name="scene_list">
        <Scene name="START_APP_ANIMATION" strategy="12" priority="1"/>
        <Scene name="BACK_APP_ANIMATION" strategy="12" priority="1"/>
        <Scene name="GALLERY_GRID_SCROLLBAR_SCROLL" strategy="13" priority="1"/>
        <Scene name="CAMERA_SETTING_VIEW" strategy="12" priority="1"/>
        <Scene name="CAMERA_TREASURE_BOX" strategy="12" priority="1"/>
        <Scene name="CAMERA_PHOTO_BROWSER" strategy="12" priority="1"/>
        <Scene name="UNLOCK_TO_ENTER_DESKTOP" strategy="12" priority="1"/>
        <Scene name="MULTIPLE_TASK" strategy="12" priority="1"/>
	<Scene name="BANNER_NOTIFICATION" strategy="12" priority="1"/>
        <Scene name="INTO_FLOAT_WINDOW" strategy="12" priority="1"/>
        <Scene name="INTO_FLOAT_WINDOW_WITH_BAR" strategy="12" priority="1"/>
        <Scene name="FLOAT_WINDOW_SCALE" strategy="12" priority="1"/>
        <Scene name="FLOAT_WINDOW_MOVE" strategy="12" priority="1"/>
        <Scene name="FLOAT_WINDOW_TO_FULL" strategy="12" priority="1"/>
        <Scene name="INTO_SPLIT_VIEW" strategy="12" priority="1"/>
        <Scene name="RECOVER_SPLIT_VIEW" strategy="12" priority="1"/>
      </Category>
      <Category name="game_scene_list">
        <Scene name="START_APP_ANIMATION" value="1"/>
        <Scene name="BACK_APP_ANIMATION" value="1"/>
        <Scene name="FOLLOW_HAND" value="1"/>
        <Scene name="S_DDN" value="1"/>
      </Category>
      <Category name="anco_scene_list">
        <Scene name="START_APP_ANIMATION" value="1"/>
        <Scene name="S_DDN" value="1"/>
        <Scene name="IME_SCENE" value="1"/>
	<Scene name="BANNER_NOTIFICATION" value="1"/>
      </Category>
      <Category name="app_list" multi_app_strategy="focus">
        <App name="com.camera" strategy="4"/>
      </Category>
    </Setting>
  </Params>
  <Params name="rs_video_frame_rate_vote_config" switch="1">
    <App name="com.xhs_hos" value="1"/>
    <App name="com.stage" value="1"/>
  </Params>
  <Params name="source_tuning_for_yuv420">
    <App name="com.video" value="2"/>
    <App name="com.videohm" value="2"/>
  </Params>
</HgmConfig>

/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "rsrenderframeratelinker_fuzzer.h"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <hilog/log.h>
#include <securec.h>
#include <unistd.h>

#include "pipeline/rs_render_frame_rate_linker.h"

namespace OHOS {
namespace Rosen {
namespace {
const uint8_t* DATA = nullptr;
size_t g_size = 0;
size_t g_pos;
} // namespace

template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (DATA == nullptr || objectSize > g_size - g_pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, DATA + g_pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    g_pos += objectSize;
    return object;
}
bool DoGetId(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    uint64_t id = GetData<uint64_t>();
    RSRenderFrameRateLinker rsRenderFrameRateLinker(id);
    rsRenderFrameRateLinker.GetId();
    return true;
}
bool DoSetExpectedRange(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    uint64_t id = GetData<uint64_t>();
    int min = GetData<int>();
    int max = GetData<int>();
    int preferred = GetData<int>();
    FrameRateRange range(min, max, preferred);
    RSRenderFrameRateLinker rsRenderFrameRateLinker(id);
    rsRenderFrameRateLinker.SetExpectedRange(range);
    return true;
}
bool DoGetExpectedRange(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    uint64_t id = GetData<uint64_t>();
    RSRenderFrameRateLinker rsRenderFrameRateLinker(id);
    rsRenderFrameRateLinker.GetExpectedRange();
    return true;
}
bool DoSetFrameRate(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    uint64_t id = GetData<uint64_t>();
    uint32_t rate = GetData<uint32_t>();
    RSRenderFrameRateLinker rsRenderFrameRateLinker(id);
    rsRenderFrameRateLinker.SetFrameRate(rate);
    return true;
}
bool DoGetFrameRate(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    uint64_t id = GetData<uint64_t>();
    RSRenderFrameRateLinker rsRenderFrameRateLinker(id);
    rsRenderFrameRateLinker.GetFrameRate();
    return true;
}
bool DoSetAnimatorExpectedFrameRate(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    int32_t animatorExpectedFrameRate = GetData<int32_t>();
    RSRenderFrameRateLinker rsRenderFrameRateLinker;
    rsRenderFrameRateLinker.SetAnimatorExpectedFrameRate(animatorExpectedFrameRate);
    return true;
}
bool DoGenerateId(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    RSRenderFrameRateLinker::GenerateId();
    return true;
}
bool DoRSRenderFrameRateLinker(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    DATA = data;
    g_size = size;
    g_pos = 0;
    RSRenderFrameRateLinker::ObserverType observer = [](const RSRenderFrameRateLinker& linker) {};
    RSRenderFrameRateLinker rsRenderFrameRateLinker(observer);
    RSRenderFrameRateLinker rsRenderFrameRateLinker1(rsRenderFrameRateLinker);
    RSRenderFrameRateLinker rsRenderFrameRateLinker2(std::move(rsRenderFrameRateLinker1));
    rsRenderFrameRateLinker = rsRenderFrameRateLinker2;
    return true;
}
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::DoGetId(data, size);
    OHOS::Rosen::DoSetExpectedRange(data, size);
    OHOS::Rosen::DoGetExpectedRange(data, size);
    OHOS::Rosen::DoSetFrameRate(data, size);
    OHOS::Rosen::DoGetFrameRate(data, size);
    OHOS::Rosen::DoGenerateId(data, size);
    OHOS::Rosen::DoSetAnimatorExpectedFrameRate(data, size);
    OHOS::Rosen::DoRSRenderFrameRateLinker(data, size);
    return 0;
}
