/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "rs_render_service.h"

#include <iservice_registry.h>
#include <malloc.h>
#include <memory>
#include <parameters.h>
#include <platform/common/rs_log.h>
#include <string>
#include <system_ability_definition.h>
#include <unistd.h>

#include "feature/param_manager/rs_param_manager.h"
#include "ge_mesa_blur_shader_filter.h"
#include "hgm_core.h"
#include "parameter.h"
#include "render_process/transaction/rs_service_to_render_connection.h"
#include "rs_profiler.h"
#include "rs_trace.h"
#include "vsync_generator.h"

#include "common/rs_singleton.h"
#include "memory/rs_memory_manager.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "platform/common/rs_system_properties.h"
#include "transaction/rs_client_to_render_connection.h"
#include "transaction/rs_render_to_service_connection.h"
#ifdef RS_ENABLE_RDO
#include "feature/rdo/rs_rdo.h"
#endif
#include "rs_render_to_composer_connection.h"
#include "rs_render_composer_manager.h"
#include "render/rs_render_kawase_blur_filter.h"
#ifdef RS_ENABLE_GPU
#include "feature/round_corner_display/rs_message_bus.h"
#include "feature/round_corner_display/rs_round_corner_display_manager.h"
#endif
#include "gfx/dump/rs_dump_manager.h"
#include "dfx/rs_service_dump_manager.h"
#include "graphic_feature_param_manager.h"
#include "gfx/fps_info/rs_surface_fps_manager.h"
#include "rs_render_mode_config_parser.h"
#include "system/rs_system_parameters.h"

#include "pipeline/rs_surface_render_node.h"
#include "pipeline/rs_uni_render_judgement.h"
#include "platform/ohos/transaction/rs_render_connect_parcel_info.h"
#include "text/font_mgr.h"
#include "transaction/rs_client_to_service_connection.h"
#include "xcollie/watchdog.h"
#include "rs_render_process_manager_agent.h"
#include "feature/hyper_graphic_manager/hgm_context.h"
#include "pipeline/hardware_thread/rs_realtime_refresh_rate_manager.h"

#ifdef TP_FEATURE_ENABLE
#include "screen_manager/touch_screen.h"
#endif

#undef LOG_TAG
#define LOG_TAG "RSRenderService"

namespace OHOS {
namespace Rosen {
namespace {
constexpr int64_t UNI_RENDER_VSYNC_OFFSET = 5000000; // ns
constexpr int64_t UNI_RENDER_VSYNC_OFFSET_DELAY_MODE = -3300000; // ns
const std::string BOOTEVENT_RENDER_SERVICE_READY = "bootevent.renderservice.ready";
constexpr size_t CLIENT_DUMP_TREE_TIMEOUT = 2000; // 2000ms
constexpr uint32_t WATCHDOG_TIMEVAL = 5000;
#ifdef RS_ENABLE_GPU
static const int INT_INIT_VAL = 0;
static const int CREAT_NUM_ONE = 1;
static const int INIT_EGL_VERSION = 3;
static EGLDisplay g_tmpDisplay = EGL_NO_DISPLAY;
static EGLContext g_tmpContext = EGL_NO_CONTEXT;
#endif

uint32_t GenerateTaskId()
{
    static std::atomic<uint32_t> id;
    return id.fetch_add(1, std::memory_order::memory_order_relaxed);
}
}
RSRenderService::RSRenderService() {}

RSRenderService::~RSRenderService() noexcept {}

bool RSRenderService::Init_V2()
{
    // 开机投票设为true
    RS_LOGI("dmulti_process %{public}s: renderService init", __func__);
    system::SetParameter(BOOTEVENT_RENDER_SERVICE_READY.c_str(), "false");

    // 多屏配置xml读取
    RS_LOGI("dmulti_process %{public}s: Parse Render_Mode_Config", __func__);
    ParseMultiProcessXml();

    // runner_, handler_, watchdog initialization
    runner_ = AppExecFwk::EventRunner::Create(false);
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
    uint32_t timeForWatchDog = WATCHDOG_TIMEVAL;
    int ret = HiviewDFX::Watchdog::GetInstance().AddThread("RenderService", handler_, timeForWatchDog);
    if (ret != 0) {
        RS_LOGW("dmulti_process Add watchdog thread failed");
    }

    // enable tcache
    if (RSSystemParameters::GetTcacheEnabled()) {
        mallopt(M_OHOS_CONFIG, M_TCACHE_NORMAL_MODE);
        mallopt(M_OHOS_CONFIG, M_ENABLE_OPT_TCACHE);
        mallopt(M_SET_THREAD_CACHE, M_THREAD_CACHE_ENABLE);
        mallopt(M_DELAYED_FREE, M_DELAYED_FREE_ENABLE);
    }

    // 核心组件创建
    CoreComponentsInit();

    // 多进程/单进程模式创建
    RenderProcessManagerInit();

    // system ability manager注册
    if (!SAMgrRegister()) {
        RS_LOGE("dmulti_process %{public}s: samgr registration failed", __func__);
        return false;
    }

    // 开机投票设为true
    PublishRenderServiceReady();

    RS_LOGI("dmulti_process %{public}s: render service init successfully", __func__);
    return true;
}

void RSRenderService::ParseMultiProcessXml()
{
    RS_LOGI("dmulti_process %{public}s: render_mode_config parse start", __func__);
    std::unique_ptr<RSRenderModeConfigParser> parser = std::make_unique<RSRenderModeConfigParser>();
    renderModeConfig_ = parser->BuildRenderConfig();
    RS_LOGI("dmulti_process %{public}s: isMultiProcess[%{public}d]",
        __func__, renderModeConfig_->GetIsMultiProcessModeEnabled());
    RS_LOGI("dmulti_process %{public}s: renderModeConfig_->GetScreenIdToGroupId() size = %{public}u",
        __func__, renderModeConfig_->GetScreenIdToGroupId().size());
    for (auto [screenId, groupId] : renderModeConfig_->GetScreenIdToGroupId()) {
        RS_LOGI("dmulti_process screenId[%{public}" PRIu64 "] groupId[%{public}d]", screenId, groupId);
    }
}

void RSRenderService::CoreComponentsInit()
{
    RS_LOGI("dmulti_process %{public}s: rsRenderComposerManager_ init", __func__);
    rsRenderComposerManager_ = std::make_shared<RSRenderComposerManager>(handler_);

    RS_LOGI("dmulti_process %{public}s: screenManager_ init", __func__);
    screenManager_ = CreateOrGetScreenManager();
    HgmCore::Instance().SetScreenManager(screenManager_.GetRefPtr());

#ifdef TP_FEATURE_ENABLE
    RS_LOGI("dmulti_process %{public}s: touchScreen init", __func__);
    TOUCH_SCREEN->InitTouchScreen();
#endif

    RS_LOGI("dmulti_process %{public}s: vsync generate init", __func__);
    VsyncComponentInit();

    RS_LOGI("dmulti_process %{public}s: HgmContext init", __func__);
    hgmContext_ = std::make_shared<HgmContext>(handler_);
    std::function<void(bool, bool)> forceUpdateTask = [this](bool idleTimerExpired, bool forceUpdate) -> void {
        handler_->PostTask([this, idleTimerExpired, forceUpdate]() {
            RS_TRACE_NAME_FMT("HgmContext::TimerExpiredCallback Run idleTimerExpiredFlag: %s forceUpdateFlag: %s",
                idleTimerExpired ? "True" : "False", forceUpdate ? "True" : "False");
            RS_LOGI("dmulti_process forceUpdateTaskCallback triggered");
            if (hgmContext_->GetLastForceUpdateVsyncId() != hgmContext_->GetCurrVsyncId()) {
                hgmContext_->SetLastForceUpdateVsyncId(hgmContext_->GetCurrVsyncId());
                renderProcessManager_->HgmForceUpdateTask(forceUpdate, "ltpoForceUpdate");
            }
        });
    };
    hgmContext_->InitHgmTaskHandleThread(
        rsVSyncController_, appVSyncController_, vsyncGenerator_, appVSyncDistributor_, forceUpdateTask);
}

void RSRenderService::VsyncComponentInit()
{
    vsyncGenerator_ = CreateVSyncGenerator();
    // The offset needs to be set
    int64_t offset = 0;
    if (!HgmCore::Instance().GetLtpoEnabled()) {
        if (RSUniRenderJudgement::GetUniRenderEnabledType() == UniRenderEnabledType::UNI_RENDER_ENABLED_FOR_ALL) {
            offset = HgmCore::Instance().IsDelayMode() ? UNI_RENDER_VSYNC_OFFSET_DELAY_MODE : UNI_RENDER_VSYNC_OFFSET;
        }
        rsVSyncController_ = new VSyncController(vsyncGenerator_, offset);
        appVSyncController_ = new VSyncController(vsyncGenerator_, offset);
    } else {
        rsVSyncController_ = new VSyncController(vsyncGenerator_, 0);
        appVSyncController_ = new VSyncController(vsyncGenerator_, 0);
        vsyncGenerator_->SetVSyncMode(VSYNC_MODE_LTPO);
    }
    DVSyncFeatureParam dvsyncParam;
    InitDVSyncParams(dvsyncParam);
    rsVSyncDistributor_ = new VSyncDistributor(rsVSyncController_, "rs", dvsyncParam);
    appVSyncDistributor_ = new VSyncDistributor(appVSyncController_, "app", dvsyncParam);
    vsyncGenerator_->SetRSDistributor(rsVSyncDistributor_);
    vsyncGenerator_->SetAppDistributor(appVSyncDistributor_);
}

void RSRenderService::RenderProcessManagerInit()
{
    RS_LOGI("dmulti_process %{public}s: renderProcessManager_ init", __func__);
    mainThread_ = RSMainThread::Instance();
#ifdef RS_ENABLE_RDO
    EnableRSCodeCache();
#endif
    if (renderModeConfig_->GetIsMultiProcessModeEnabled()) {
        // TODO: renderPipeline_ and mainThread_ need to be removed asap
        renderPipeline_ = RSRenderPipeline::Create(handler_, nullptr);
    }
    renderProcessManager_ = RSRenderProcessManager::Create(*this);
    screenManager_->RegisterCoreListener(renderProcessManager_);
    if (screenManager_->Init_V2(handler_)) {
        RS_LOGE("ScreenManager initV2 Success");
    }
}

bool RSRenderService::SAMgrRegister()
{
    RS_LOGI("dmulti_process samgr registration start");
    // Wait samgr ready for up to 5 seconds to ensure adding service to samgr
    int status = WaitParameter("bootevent.samgr.ready", "true", 5);
    if (status != 0) {
        RS_LOGE("dmulti_process %{public}s: wait SAMGR error, return value [%{public}d]", __func__, status);
        return false;
    }

    auto samgr = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (samgr == nullptr) {
        RS_LOGE("dmulti_process %{public}s: GetSystemAbilityManager fail", __func__);
        return false;
    }

    rsDumper_ = std::make_shared<RSServiceDumper>(handler_);
    rsDumper_->RsDumpInit();
    
    samgr->AddSystemAbility(RENDER_SERVICE, this);
    return true;
}

void RSRenderService::PublishRenderServiceReady()
{
    RS_LOGI("dmulti_process %{public}s: Set boot render service started true", __func__);
    system::SetParameter(BOOTEVENT_RENDER_SERVICE_READY.c_str(), "true");
}

static bool IsInvalidConnectInfo(const sptr<ConnectToServiceInfo>& result)
{
    return !result ||
           !result->serviceToRenderConnection_ ||
           !result->composerToRenderConnection_ ||
           !result->connectToRenderConnection_ ||
           !result->vsyncToken_;
}

sptr<ReplyToRenderInfo> RSRenderService::RegisterRenderProcessConnection(const sptr<ConnectToServiceInfo>& connectToServiceInfo)
{
    RS_LOGI("dmulti_process %{public}s: start", __func__);
    if (IsInvalidConnectInfo(connectToServiceInfo)) {
        RS_LOGE("dmulti_process %{public}s: connectToServiceInfo is invalid", __func__);
        return nullptr;
    }
    const auto remotePid = GetCallingPid();
    auto serviceToRenderConn = iface_cast<RSIServiceToRenderConnection>(connectToServiceInfo->serviceToRenderConnection_);
    auto composerToRenderConn = iface_cast<RSIComposerToRenderConnection>(connectToServiceInfo->composerToRenderConnection_);
    auto connectToRenderConn = iface_cast<RSIConnectToRenderProcess>(connectToServiceInfo->connectToRenderConnection_);
    RS_LOGI("dmulti_process %{public}s: remotePid[%{public}d], connectToRenderConn[%{public}p", __func__,
        remotePid, connectToRenderConn.GetRefPtr());
    RS_LOGI("dmulti_process renderProcessManager_[%{public}p]", renderProcessManager_.GetRefPtr());
    auto renderMultiProcessManager = static_cast<RSMultiRenderProcessManager*>(renderProcessManager_.GetRefPtr());
    renderMultiProcessManager->RecordRenderProcessConnection(remotePid, serviceToRenderConn,
        composerToRenderConn, connectToRenderConn);

    // 准备往回带的信息
    auto rsScreenProperty = renderMultiProcessManager->GetPendingScreenProperty(remotePid);
    RS_LOGI("dmulti_process %{public}s rsScreenProperty.id[%{public}" PRIu64 "] .width[%{public}d] .height[%{public}d]",
        __func__, rsScreenProperty->GetScreenId(), rsScreenProperty->GetWidth(), rsScreenProperty->GetHeight());
    sptr<RSRenderServiceAgent> renderServiceAgent = sptr<RSRenderServiceAgent>::MakeSptr(*this);
    sptr<RSRenderProcessManagerAgent> renderProcessManagerAgent = sptr<RSRenderProcessManagerAgent>::MakeSptr(renderProcessManager_);
    auto renderToServiceConnection = sptr<RSRenderToServiceConnection>::MakeSptr(renderServiceAgent, renderProcessManagerAgent);
    auto composerConn = rsRenderComposerManager_->GetRSComposerConnection(rsScreenProperty->GetScreenId());
    sptr<VSyncConnection> vsyncConn = new VSyncConnection(rsVSyncDistributor_, "render_process", connectToServiceInfo->vsyncToken_);
    RS_LOGI("dmulti_process RSRenderService::RegisterRenderProcessConnection create vsyncConn");
    rsVSyncDistributor_->AddConnection(vsyncConn);
    return sptr<ReplyToRenderInfo>::MakeSptr(renderToServiceConnection->AsObject(), composerConn->AsObject(),
        rsScreenProperty, vsyncConn->AsObject());
}

void RSRenderService::InitDVSyncParams(DVSyncFeatureParam &dvsyncParam)
{
    std::vector<bool> switchParams = {};
    std::vector<uint32_t> bufferCountParams = {};
    std::unordered_map<std::string, std::string> adaptiveConfigs;
    switchParams = {
        DVSyncParam::IsDVSyncEnable(),
        DVSyncParam::IsUiDVSyncEnable(),
        DVSyncParam::IsNativeDVSyncEnable(),
        DVSyncParam::IsAdaptiveDVSyncEnable(),
    };
    bufferCountParams = {
        DVSyncParam::GetUiBufferCount(),
        DVSyncParam::GetRsBufferCount(),
        DVSyncParam::GetNativeBufferCount(),
        DVSyncParam::GetWebBufferCount(),
    };
    adaptiveConfigs = DVSyncParam::GetAdaptiveConfig();
    dvsyncParam = { switchParams, bufferCountParams, adaptiveConfigs };
}

void RSRenderService::Run()
{
    if (runner_) {
        RS_LOGI("dmulti_process MainProcess Run");
        runner_->Run();
    }
}

std::pair<sptr<RSIClientToServiceConnection>, sptr<RSIClientToRenderConnection>> RSRenderService::CreateConnection(const sptr<RSIConnectionToken>& token)
{
    if (!mainThread_ || !token) {
        RS_LOGE("CreateConnection failed, mainThread or token is nullptr");
        return std::make_pair(nullptr, nullptr);
    }
    pid_t remotePid = GetCallingPid();
    RS_PROFILER_ON_CREATE_CONNECTION(remotePid);

    auto tokenObj = token->AsObject();
    // TODO: screenManagerAgent
    sptr<RSScreenManagerAgent> screenManagerAgent = new RSScreenManagerAgent(screenManager_);
    sptr<RSRenderServiceAgent> renderServiceAgent = sptr<RSRenderServiceAgent>::MakeSptr(*this);
    sptr<RSRenderProcessManagerAgent> renderProcessManagerAgent = sptr<RSRenderProcessManagerAgent>::MakeSptr(renderProcessManager_);
    sptr<RSIClientToServiceConnection> newConn(
        new RSClientToServiceConnection(remotePid, this, renderServiceAgent, renderProcessManagerAgent, mainThread_, screenManagerAgent, tokenObj, appVSyncDistributor_));
    // TODO: remove newRenderConn asap.
    sptr<RSRenderPipelineAgent> renderPipelineAgent = new RSRenderPipelineAgent(renderPipeline_);
    sptr<RSIClientToRenderConnection> newRenderConn(
        new RSClientToRenderConnection(remotePid, this, mainThread_, renderPipelineAgent, tokenObj));

    sptr<RSIClientToServiceConnection> tmp;
    std::unique_lock<std::mutex> lock(mutex_);
    // if connections_ has the same token one, replace it.
    auto it = connections_.find(tokenObj);
    if (it != connections_.end()) {
        tmp = it->second;
    }
    connections_[tokenObj] = newConn;
    lock.unlock();
    mainThread_->AddTransactionDataPidInfo(remotePid);
    return std::make_pair(newConn, newRenderConn);
}

bool RSRenderService::RemoveConnection(const sptr<RSIConnectionToken>& token)
{
    if (token == nullptr) {
        RS_LOGE("RemoveConnection: token is nullptr");
        return false;
    }
    // temporarily extending the life cycle
    auto tokenObj = token->AsObject();
    std::unique_lock<std::mutex> lock(mutex_);
    auto iter = connections_.find(tokenObj);
    if (iter == connections_.end()) {
        RS_LOGE("RemoveConnection: connections_ cannot find token");
        return false;
    }
    auto tmp = iter->second;
    connections_.erase(tokenObj);
    lock.unlock();
    return true;
}

int RSRenderService::Dump(int fd, const std::vector<std::u16string>& args)
{
    if (screenManager_ == nullptr || mainThread_ == nullptr) {
        RS_LOGE("DoDump failed, mainThread, screenManager is nullptr");
        return OHOS::INVALID_OPERATION;
    }
    std::string dumpString;
    RSServiceDumpManager::GetInstance().DoDump(args, dumpString, renderProcessManager_->GetServiceToRenderConns());

    if (dumpString.size() == 0) {
        return OHOS::INVALID_OPERATION;
    }
    if (write(fd, dumpString.c_str(), dumpString.size()) < 0) {
        RS_LOGE("DumpNodesNotOnTheTree write failed, string size: %{public}zu", dumpString.size());
        return UNKNOWN_ERROR;
    }
    return OHOS::NO_ERROR;
}

void RSRenderService::DumpSurfaceNode(std::string& dumpString, NodeId id) const
{
    dumpString.append("\n");
    dumpString.append("-- SurfaceNode\n");

    const auto& nodeMap = mainThread_->GetContext().GetNodeMap();
    auto node = nodeMap.GetRenderNode<RSSurfaceRenderNode>(id);
    if (node == nullptr) {
        dumpString +=  std::to_string(id) + " is invalid ID\n";
        return;
    }
    dumpString += "ID: " + std::to_string(node->GetId()) + "\n";
    dumpString += "Name: " + node->GetName() + "\n";
    dumpString += "SrcRect: [" + std::to_string(node->GetSrcRect().left_) + "," +
        std::to_string(node->GetSrcRect().top_) + "," +
        std::to_string(node->GetSrcRect().width_) + "," +
        std::to_string(node->GetSrcRect().height_) + "]\n";
    dumpString += "DstRect: [" + std::to_string(node->GetDstRect().left_) + "," +
        std::to_string(node->GetDstRect().top_) + "," +
        std::to_string(node->GetDstRect().width_) + "," +
        std::to_string(node->GetDstRect().height_) + "]\n";
    dumpString += "CornerRadius: [" + std::to_string(node->GetRenderProperties().GetCornerRadius().x_) + "," +
        std::to_string(node->GetRenderProperties().GetCornerRadius().y_) + "," +
        std::to_string(node->GetRenderProperties().GetCornerRadius().z_) + "," +
        std::to_string(node->GetRenderProperties().GetCornerRadius().w_) + "]\n";
    dumpString += "Bounds: [" + std::to_string(node->GetRenderProperties().GetBoundsWidth()) + "," +
        std::to_string(node->GetRenderProperties().GetBoundsHeight()) + "]\n";
    if (auto& contextClipRegion = node->contextClipRect_) {
        dumpString += "ContextClipRegion: [" + std::to_string(contextClipRegion->GetWidth()) + "," +
                      std::to_string(contextClipRegion->GetHeight()) + "]\n";
    } else {
        dumpString += "ContextClipRegion: [ empty ]\n";
    }
    dumpString += "Zorder: " + std::to_string(node->GetRenderProperties().GetPositionZ()) + "\n";
    dumpString += "IsOnTheTree: " + std::to_string(node->IsOnTheTree()) + "\n";
    dumpString += "Visible: " + std::to_string(node->GetRenderProperties().GetVisible()) + "\n";
    dumpString += "OcclusionBg: " + std::to_string(node->GetAbilityBgAlpha())+ "\n";
    dumpString += "Alpha: " + std::to_string(node->GetRenderProperties().GetAlpha()) +
                  "(include ContextAlpha: " + std::to_string(node->contextAlpha_) + ")\n";
    dumpString += "GlobalAlpha: " + std::to_string(node->GetGlobalAlpha()) + "\n";
    dumpString += node->GetVisibleRegion().GetRegionInfo() + "\n";
    const auto consumer = node->GetRSSurfaceHandler()->GetConsumer();
    if (consumer == nullptr) {
        return;
    }
    dumpString += "Consumer Info: \n";
    consumer->Dump(dumpString);
}

void RSRenderService::ProcessHgmFrameRate(uint64_t timestamp, uint64_t vsyncId,
    const sptr<HgmProcessToServiceInfo>& processToServiceInfo, sptr<HgmServiceToProcessInfo> serviceToProcessInfo)
{
    RS_LOGI("dmulti_process yxp RSRenderService::ProcessHgmFrameRate");
    hgmContext_->ProcessHgmFrameRate(timestamp, rsVSyncDistributor_, vsyncId, processToServiceInfo, serviceToProcessInfo);
}

void RSRenderService::HandleTouchEvent(int32_t touchStatus, int32_t touchCnt)
{
    RS_LOGI("dmulti_process yxp RSRenderService::HandleTouchEvent");
    rsVSyncDistributor_->HandleTouchEvent(touchStatus, touchCnt);
}
} // namespace Rosen
} // namespace OHOS
