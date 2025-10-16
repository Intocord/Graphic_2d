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

#ifndef RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_ZIDL_RS_CLIENT_TO_RENDER_CONNECTION_PROXY_H
#define RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_ZIDL_RS_CLIENT_TO_RENDER_CONNECTION_PROXY_H

#include <iremote_proxy.h>
#include <memory>
#include <platform/ohos/transaction/rs_irender_service_connection_ipc_interface_code.h>
#include <platform/ohos/transaction/zidl/rs_iclient_to_render_connection.h>
#include "platform/ohos/transaction/rs_irender_connection_token.h"

#include "sandbox_utils.h"

#include "command/rs_node_showing_command.h"

namespace OHOS {
namespace Rosen {

class RSIConnectionToken;

class RSClientToRenderConnectionProxy : public IRemoteProxy<RSIClientToRenderConnection> {
public:
    explicit RSClientToRenderConnectionProxy(const sptr<IRemoteObject>& impl);
    virtual ~RSClientToRenderConnectionProxy() noexcept = default;

    // chenke fix: IDL
    ErrCode CommitTransaction(std::unique_ptr<RSTransactionData>& transactionData) override;
    ErrCode ExecuteSynchronousTask(const std::shared_ptr<RSSyncTask>& task) override;

    // chenke fix: 缺少getMemoryGraphic几个方法

    ErrCode CreateNode(const RSSurfaceRenderNodeConfig& config, bool& success) override;
    ErrCode CreateNode(const RSDisplayNodeConfig& displayNodeConfig, NodeId nodeId, bool& success) override;
    ErrCode CreateNodeAndSurface(const RSSurfaceRenderNodeConfig& config, sptr<Surface>& sfc,
        bool unobscured = false) override;

    // chenke fix: IDL整改接口, overrides a member function but is not marked 'override'
    ErrCode SetFocusAppInfo(const FocusAppInfo& info, int32_t& repCode) override;

    ErrCode SetLayerTopForHWC(NodeId nodeId, bool isTop, uint32_t zOrder) override;

#ifdef OHOS_BUILD_ENABLE_MAGICCURSOR
    int32_t SetPointerColorInversionConfig(float darkBuffer, float brightBuffer,
        int64_t interval, int32_t rangeSize) override;

    int32_t SetPointerColorInversionEnabled(bool enable) override;

    int32_t RegisterPointerLuminanceChangeCallback(sptr<RSIPointerLuminanceChangeCallback> callback) override;

    int32_t UnRegisterPointerLuminanceChangeCallback() override;
#endif

    ErrCode ForceRefreshOneFrameWithNextVSync() override;

    ErrCode RegisterApplicationAgent(uint32_t pid, sptr<IApplicationAgent> app) override;

    void TakeSurfaceCapture(NodeId id, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig, const RSSurfaceCaptureBlurParam& blurParam,
        const Drawing::Rect& specifiedAreaRect = Drawing::Rect(0.f, 0.f, 0.f, 0.f),
        RSSurfaceCapturePermissions permissions = RSSurfaceCapturePermissions()) override;

    std::vector<std::pair<NodeId, std::shared_ptr<Media::PixelMap>>>
        TakeSurfaceCaptureSoloNode(NodeId id, const RSSurfaceCaptureConfig& captureConfig,
            RSSurfaceCapturePermissions permissions = RSSurfaceCapturePermissions()) override;

    void TakeSelfSurfaceCapture(NodeId id, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig) override;

    ErrCode SetWindowFreezeImmediately(NodeId id, bool isFreeze, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig, const RSSurfaceCaptureBlurParam& blurParam) override;

    void TakeUICaptureInRange(
        NodeId id, sptr<RSISurfaceCaptureCallback> callback, const RSSurfaceCaptureConfig& captureConfig) override;

    bool WriteSurfaceCaptureConfig(const RSSurfaceCaptureConfig& captureConfig, MessageParcel& data);

    bool WriteSurfaceCaptureBlurParam(const RSSurfaceCaptureBlurParam& blurParam, MessageParcel& data);

    bool WriteSurfaceCaptureAreaRect(const Drawing::Rect& specifiedAreaRect, MessageParcel& data);

    ErrCode SetHwcNodeBounds(
        int64_t rsNodeId, float positionX, float positionY, float positionZ, float positionW) override;

    ErrCode RegisterBufferAvailableListener(
        NodeId id, sptr<RSIBufferAvailableCallback> callback, bool isFromRenderThread) override;

    ErrCode RegisterBufferClearListener(
        NodeId id, sptr<RSIBufferClearCallback> callback) override;

    ErrCode SetGlobalDarkColorMode(bool isDark) override;

    ErrCode GetBitmap(NodeId id, Drawing::Bitmap& bitmap, bool& success) override;

    ErrCode GetScreenHDRStatus(ScreenId id, HdrStatus& hdrStatus, int32_t& resCode) override;

    ErrCode GetPixelmap(NodeId id, std::shared_ptr<Media::PixelMap> pixelmap,
        const Drawing::Rect* rect, std::shared_ptr<Drawing::DrawCmdList> drawCmdList, bool& success) override;
    bool RegisterTypeface(uint64_t globalUniqueId, std::shared_ptr<Drawing::Typeface>& typeface) override;
    bool UnRegisterTypeface(uint64_t globalUniqueId) override;

    ErrCode RegisterOcclusionChangeCallback(sptr<RSIOcclusionChangeCallback> callback, int32_t& repCode) override;

    int32_t RegisterSurfaceOcclusionChangeCallback(
        NodeId id, sptr<RSISurfaceOcclusionChangeCallback> callback, std::vector<float>& partitionPoints) override;

    int32_t UnRegisterSurfaceOcclusionChangeCallback(NodeId id) override;

    int32_t RegisterFirstFrameCommitCallback(sptr<RSIFirstFrameCommitCallback> callback) override;

    ErrCode SetAppWindowNum(uint32_t num) override;

    ErrCode SetSystemAnimatedScenes(
        SystemAnimatedScenes systemAnimatedScenes, bool isRegularAnimation, bool& success) override;

    ErrCode ReportJankStats() override;

    ErrCode NotifyLightFactorStatus(int32_t lightFactorStatus) override;

    void NotifyAppStrategyConfigChangeEvent(const std::string& pkgName, uint32_t listSize,
        const std::vector<std::pair<std::string, std::string>>& newConfig) override;

    ErrCode NotifyHgmConfigEvent(const std::string &eventName, bool state) override;

    // chenke fix : 蓝区新增的，需要在client_to_render适配
    // ErrCode NotifyXComponentExpectedFrameRate(const std::string& id, int32_t expectedFrameRate) override;

    ErrCode SetHardwareEnabled(NodeId id, bool isEnabled, SelfDrawingNodeType selfDrawingType,
        bool dynamicHardwareEnable) override;

    ErrCode SetHidePrivacyContent(NodeId id, bool needHidePrivacyContent, uint32_t& resCode) override;

    std::vector<ActiveDirtyRegionInfo> GetActiveDirtyRegionInfo() override;

    GlobalDirtyRegionInfo GetGlobalDirtyRegionInfo() override;

    ErrCode GetHdrOnDuration(int64_t& hdrOnDuration) override;

    // ErrCode SetVmaCacheStatus(bool flag) override;

    ErrCode SetCurtainScreenUsingStatus(bool isCurtainScreenOn) override;

    ErrCode DropFrameByPid(const std::vector<int32_t> pidList) override;

    void SetFreeMultiWindowStatus(bool enable) override;

    ErrCode RegisterSurfaceBufferCallback(pid_t pid, uint64_t uid,
        sptr<RSISurfaceBufferCallback> callback) override;

    ErrCode UnregisterSurfaceBufferCallback(pid_t pid, uint64_t uid) override;

    ErrCode SetWindowContainer(NodeId nodeId, bool value) override;

    bool GetHighContrastTextState() override;

    void ClearUifirstCache(NodeId id) override;

private:
    bool FillParcelWithTransactionData(
        std::unique_ptr<RSTransactionData>& transactionData, std::shared_ptr<MessageParcel>& data);

    int32_t SendRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option);

    ErrCode SetAncoForceDoDirect(bool direct, bool& res) override;

    void SetColorFollow(const std::string &nodeIdStr, bool isColorFollow) override;

    static inline BrokerDelegator<RSClientToRenderConnectionProxy> delegator_;

    ErrCode FreezeScreen(NodeId id, bool isFreeze) override;

    ErrCode TakeSurfaceCaptureWithAllWindows(NodeId id, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig, bool checkDrmAndSurfaceLock,
        RSSurfaceCapturePermissions permissions = RSSurfaceCapturePermissions()) override;

    pid_t pid_ = GetRealPid();
    uint32_t transactionDataIndex_ = 0;		
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_ZIDL_RS_CLIENT_TO_RENDER_CONNECTION_PROXY_H