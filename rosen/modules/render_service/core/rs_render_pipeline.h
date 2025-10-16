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

 #ifndef RS_RENDER_PIPELINE_H
 #define RS_RENDER_PIPELINE_H

 #include <event_handler.h>
 #include <map>
 #include <unordered_set>
 #include "common/rs_common_def.h"
 #include "common/rs_thread_handler.h"
 #include "ipc_callbacks/rs_iocclusion_change_callback.h"
 #include "ipc_callbacks/rs_isurface_occlusion_change_callback.h"
 #include "irs_render_to_composer_connection.h"
 #include "memory/rs_memory_manager.h"
 #include "platform/ohos/transaction/zidl/rs_iclient_to_service_connection.h"
 #include "rs_render_composer_client.h"
 #include "vsync_receiver.h"
 #include "screen_manager/screen_types.h"
 #include "feature/hyper_graphic_manager/hgm_client.h"
 #include "memory/rs_memory_manager.h"

namespace OHOS {
namespace Rosen {
class RSMainThread;
class RSUniRenderThread;
class RSBufferThread;
class RSScreenProperty;
class RSHwcContext;
class RSRenderPipeline final : public RefBase {
public:
    static std::shared_ptr<RSRenderPipeline> Create(const std::shared_ptr<AppExecFwk::EventHandler>& handler,
        const std::shared_ptr<VSyncReceiver>& receiver);

    void OnScreenConnected(const sptr<RSScreenProperty>& rsScreenProperty,
        const std::shared_ptr<RSRenderComposerClient>& composerClient, const std::shared_ptr<HgmClient>& hgmClient);
    void OnScreenDisconnected(ScreenId screenId);
    void OnScreenPropertyChanged(const sptr<RSScreenProperty>& rsScreenProperty);
    void OnScreenRefresh(ScreenId screenId);

#ifdef RS_ENABLE_OVERLAY_DISPLAY
    ErrCode SetOverlayDisplayMode(int32_t mode);
#endif
    bool GetHighContrastTextState();
    ErrCode SetCurtainScreenUsingStatus(bool isCurtainScreenOn);
    ErrCode GetBitmap(NodeId id, Drawing::Bitmap& bitmap, bool& success);
    ErrCode CreateNodeAndSurface(const RSSurfaceRenderNodeConfig& config, sptr<Surface>& sfc,
        bool unobscured = false);

    ErrCode GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic);

    void HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList);

private:
    void Init(const std::shared_ptr<AppExecFwk::EventHandler>& handler,
        const std::shared_ptr<VSyncReceiver>& receiver);
    void InitEnvironment();
    void InitUniRenderConfig();
    void InitCCMConfig();
    // RS Filter CCM init
    void FilterCCMInit();
    void RegisterRcdMsg();
    void InitMainThread(const std::shared_ptr<AppExecFwk::EventHandler>& handler,
        const std::shared_ptr<VSyncReceiver>& receiver);
    void InitUniRenderThread();
    void InitDumper();

    bool isRcdServiceRegister_ = false;

    RSMainThread* mainThread_ = nullptr;
    RSUniRenderThread* uniRenderThread_ = nullptr;
    RSBufferThread* uniBufferThread_ = nullptr;

    std::shared_ptr<RSHwcContext> hwcContext_ = nullptr;

    friend class RSServiceToRenderConnection;
    friend class RSRenderProcessAgent;
    friend class RSRenderServiceAgent;

#ifdef RS_PROFILER_ENABLED
    friend class RSProfiler;
#endif
};
} // Rosen
} // OHOS

#endif // RS_RENDER_PIPELINE_H