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

#include "sandbox_utils.h"

#include "command/rs_node_showing_command.h"

namespace OHOS {
namespace Rosen {
class RSClientToRenderConnectionProxy : public IRemoteProxy<RSIClientToRenderConnection> {
public:
    explicit RSClientToRenderConnectionProxy(const sptr<IRemoteObject>& impl);
    virtual ~RSClientToRenderConnectionProxy() noexcept = default;

    sptr<RSIClientToRenderConnection> ForkConnection(sptr<RSIConnectionToken> token) override;

    void CommitTransaction(std::unique_ptr<RSTransactionData>& transactionData) override;
    void ExecuteSynchronousTask(const std::shared_ptr<RSSyncTask>& task) override;

    bool CreateNode(const RSSurfaceRenderNodeConfig& config) override;
    bool CreateNode(const RSDisplayNodeConfig& displayNodeConfig, NodeId nodeId) override;
    sptr<Surface> CreateNodeAndSurface(const RSSurfaceRenderNodeConfig& config, bool unobscured = false) override;

    int32_t GetPixelMapByProcessId(std::vector<PixelMapInfo>& pixelMapInfoVector, pid_t pid) override;

    std::shared_ptr<Media::PixelMap> CreatePixelMapFromSurface(sptr<Surface> surface, const Rect &srcRect) override;

    int32_t SetFocusAppInfo(
        int32_t pid, int32_t uid, const std::string &bundleName, const std::string &abilityName,
        uint64_t focusNodeId) override;

    bool SetWatermark(const std::string& name, std::shared_ptr<Media::PixelMap> watermark) override;

#ifdef OHOS_BUILD_ENABLE_MAGICCURSOR
    int32_t SetPointerColorInversionConfig(float darkBuffer, float brightBuffer,
        int64_t interval, int32_t rangeSize) override;

    int32_t SetPointerColorInversionEnabled(bool enable) override;

    int32_t RegisterPointerLuminanceChangeCallback(sptr<RSIPointerLuminanceChangeCallback> callback) override;

    int32_t UnRegisterPointerLuminanceChangeCallback() override;
#endif

    ErrCode GetShowRefreshRateEnabled(bool& enable) override;

    void SetShowRefreshRateEnabled(bool enabled, int32_t type) override;

    ErrCode MarkPowerOffNeedProcessOneFrame() override;

    void ForceRefreshOneFrameWithNextVSync() override;

    void RegisterApplicationAgent(uint32_t pid, sptr<IApplicationAgent> app) override;

    void TakeSurfaceCapture(NodeId id, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig, const RSSurfaceCaptureBlurParam& blurParam,
        const Drawing::Rect& specifiedAreaRect = Drawing::Rect(0.f, 0.f, 0.f, 0.f),
        RSSurfaceCapturePermissions permissions = RSSurfaceCapturePermissions()) override;

    std::vector<std::pair<NodeId, std::shared_ptr<Media::PixelMap>>>
        TakeSurfaceCaptureSoloNode(NodeId id, const RSSurfaceCaptureConfig& captureConfig,
            RSSurfaceCapturePermissions permissions = RSSurfaceCapturePermissions()) override;

    void TakeSelfSurfaceCapture(NodeId id, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig) override;

    void SetWindowFreezeImmediately(NodeId id, bool isFreeze, sptr<RSISurfaceCaptureCallback> callback,
        const RSSurfaceCaptureConfig& captureConfig, const RSSurfaceCaptureBlurParam& blurParam) override;

    void TakeUICaptureInRange(
        NodeId id, sptr<RSISurfaceCaptureCallback> callback, const RSSurfaceCaptureConfig& captureConfig) override;

    bool WriteSurfaceCaptureConfig(const RSSurfaceCaptureConfig& captureConfig, MessageParcel& data);

    bool WriteSurfaceCaptureBlurParam(const RSSurfaceCaptureBlurParam& blurParam, MessageParcel& data);

    bool WriteSurfaceCaptureAreaRect(const Drawing::Rect& specifiedAreaRect, MessageParcel& data);

    ErrCode SetHwcNodeBounds(
        int64_t rsNodeId, float positionX, float positionY, float positionZ, float positionW) override;

    void RegisterBufferAvailableListener(
        NodeId id, sptr<RSIBufferAvailableCallback> callback, bool isFromRenderThread) override;

    void RegisterBufferClearListener(
        NodeId id, sptr<RSIBufferClearCallback> callback) override;

    ErrCode SetGlobalDarkColorMode(bool isDark) override;

    bool GetBitmap(NodeId id, Drawing::Bitmap& bitmap) override;
    bool GetPixelmap(NodeId id, std::shared_ptr<Media::PixelMap> pixelmap,
        const Drawing::Rect* rect, std::shared_ptr<Drawing::DrawCmdList> drawCmdList) override;
    bool RegisterTypeface(uint64_t globalUniqueId, std::shared_ptr<Drawing::Typeface>& typeface) override;
    bool UnRegisterTypeface(uint64_t globalUniqueId) override;

    int32_t RegisterOcclusionChangeCallback(sptr<RSIOcclusionChangeCallback> callback) override;

    int32_t RegisterSurfaceOcclusionChangeCallback(
        NodeId id, sptr<RSISurfaceOcclusionChangeCallback> callback, std::vector<float>& partitionPoints) override;

    int32_t UnRegisterSurfaceOcclusionChangeCallback(NodeId id) override;

    int32_t RegisterHgmConfigChangeCallback(sptr<RSIHgmConfigChangeCallback> callback) override;

    int32_t RegisterHgmRefreshRateModeChangeCallback(sptr<RSIHgmConfigChangeCallback> callback) override;

    int32_t RegisterHgmRefreshRateUpdateCallback(sptr<RSIHgmConfigChangeCallback> callback) override;

    int32_t RegisterFirstFrameCommitCallback(sptr<RSIFirstFrameCommitCallback> callback) override;

    ErrCode AvcodecVideoStart(
        uint64_t uniqueId, const std::string& surfaceName, uint32_t fps, uint64_t reportTime) override;

    ErrCode AvcodecVideoStop(uint64_t uniqueId, const std::string& surfaceName, uint32_t fps) override;

    void SetAppWindowNum(uint32_t num) override;

    bool SetSystemAnimatedScenes(SystemAnimatedScenes systemAnimatedScenes, bool isRegularAnimation) override;

    void ShowWatermark(const std::shared_ptr<Media::PixelMap> &watermarkImg, bool isShow) override;

    ErrCode ReportJankStats() override;

    ErrCode NotifyLightFactorStatus(int32_t lightFactorStatus) override;

    void NotifyPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList) override;

    ErrCode NotifyAppStrategyConfigChangeEvent(const std::string& pkgName, uint32_t listSize,
        const std::vector<std::pair<std::string, std::string>>& newConfig) override;

    ErrCode NotifyHgmConfigEvent(const std::string &eventName, bool state) override;

    void ReportEventResponse(DataBaseRs info) override;

    void ReportEventComplete(DataBaseRs info) override;

    void ReportEventJankFrame(DataBaseRs info) override;

    void ReportRsSceneJankStart(AppInfo info) override;

    void ReportRsSceneJankEnd(AppInfo info) override;

    void ReportGameStateData(GameStateData info) override;

    void SetHardwareEnabled(NodeId id, bool isEnabled, SelfDrawingNodeType selfDrawingType,
        bool dynamicHardwareEnable) override;

    uint32_t SetHidePrivacyContent(NodeId id, bool needHidePrivacyContent) override;

    ErrCode SetCacheEnabledForRotation(bool isEnabled) override;

    std::vector<ActiveDirtyRegionInfo> GetActiveDirtyRegionInfo() override;

    GlobalDirtyRegionInfo GetGlobalDirtyRegionInfo() override;

    ErrCode GetHdrOnDuration(int64_t& hdrOnDuration) override;

    ErrCode SetVmaCacheStatus(bool flag) override;

    int32_t RegisterUIExtensionCallback(uint64_t userId, sptr<RSIUIExtensionCallback> callback,
        bool unobscured = false) override;

    void SetCurtainScreenUsingStatus(bool isCurtainScreenOn) override;

    void DropFrameByPid(const std::vector<int32_t> pidList) override;

    void SetFreeMultiWindowStatus(bool enable) override;

    void RegisterSurfaceBufferCallback(pid_t pid, uint64_t uid,
        sptr<RSISurfaceBufferCallback> callback) override;

    void UnregisterSurfaceBufferCallback(pid_t pid, uint64_t uid) override;

    void SetWindowContainer(NodeId nodeId, bool value) override;

    bool GetHighContrastTextState() override;

    ErrCode SetBehindWindowFilterEnabled(bool enabled) override;

    ErrCode GetBehindWindowFilterEnabled(bool& enabled) override;

    int32_t GetPidGpuMemoryInMB(pid_t pid, float &gpuMemInMB) override;

    void ClearUifirstCache(NodeId id) override;

private:
    bool FillParcelWithTransactionData(
        std::unique_ptr<RSTransactionData>& transactionData, std::shared_ptr<MessageParcel>& data);

    void ReportDataBaseRs(MessageParcel& data, MessageParcel& reply, MessageOption& option, DataBaseRs info);

    void WriteAppInfo(MessageParcel& data, MessageParcel& reply, MessageOption& option, AppInfo info);

    void ReportGameStateDataRs(MessageParcel& data, MessageParcel& reply, MessageOption& option, GameStateData info);

    int32_t SendRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option);

    ErrCode SetAncoForceDoDirect(bool direct, bool& res) override;

    ErrCode SetForceRefresh(const std::string &nodeIdStr, bool isForceRefresh) override;

    void SetColorFollow(const std::string &nodeIdStr, bool isColorFollow) override;

    static inline BrokerDelegator<RSClientToRenderConnectionProxy> delegator_;

    pid_t pid_ = GetRealPid();

    uint32_t transactionDataIndex_ = 0;	
	
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_ZIDL_RS_CLIENT_TO_RENDER_CONNECTION_PROXY_H
