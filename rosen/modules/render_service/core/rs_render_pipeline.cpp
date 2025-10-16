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

#include "rs_render_pipeline.h"

#include <iservice_registry.h>
#include <malloc.h>
#include <parameters.h>
#include <string>
#include <unistd.h>

#include "common/rs_singleton.h"
#include "common/rs_background_thread.h"
#include "command/rs_surface_node_command.h"
#include "dirty_region/rs_gpu_dirty_collector.h"
#include "drawable/rs_canvas_drawing_render_node_drawable.h"
#include "feature/hwc/rs_uni_hwc_prevalidate_util.h"
#ifdef RS_ENABLE_GPU
#include "feature/round_corner_display/rs_message_bus.h"
#include "feature/round_corner_display/rs_rcd_render_manager.h"
#include "feature/round_corner_display/rs_round_corner_display_manager.h"
#include "feature/uifirst/rs_sub_thread_manager.h"
#include "feature/uifirst/rs_uifirst_frame_rate_control.h"
#include "feature/uifirst/rs_uifirst_manager.h"
#include "feature/capture/rs_ui_capture.h"
#endif
#ifdef RS_ENABLE_OVERLAY_DISPLAY
#include "feature/overlay_display/rs_overlay_display_manager.h"
#endif

#include "ge_mesa_blur_shader_filter.h"
#include "graphic_feature_param_manager.h"
#include "parameter.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/main_thread/rs_render_service_listener.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/rs_uni_render_judgement.h"
#include "pixel_map_from_surface.h"
#include <platform/common/rs_log.h>
#include "platform/common/rs_system_properties.h"
#include "render/rs_render_kawase_blur_filter.h"
#include "rs_profiler.h"
#include "rs_trace.h"
#include "screen_manager/rs_screen_property.h"
#include "system/rs_system_parameters.h"
#include "text/font_mgr.h"
#include "pipeline/hwc/rs_hwc_context.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderPipeline"

namespace OHOS{
namespace Rosen {
namespace {
constexpr int SLEEP_TIME_US = 1000;
const std::string REGISTER_NODE = "RegisterNode";
constexpr uint32_t MEM_BYTE_TO_MB = 1024 * 1024;
constexpr uint64_t BUFFER_USAGE_GPU_RENDER_DIRTY = BUFFER_USAGE_HW_RENDER | BUFFER_USAGE_AUXILLARY_BUFFER0;
}

std::shared_ptr<RSRenderPipeline> RSRenderPipeline::Create(const std::shared_ptr<AppExecFwk::EventHandler>& handler,
    const std::shared_ptr<VSyncReceiver>& receiver)
{
    std::shared_ptr<RSRenderPipeline> render = std::make_shared<RSRenderPipeline>();
    render->Init(handler, receiver);
    return render;
}

void RSRenderPipeline::Init(const std::shared_ptr<AppExecFwk::EventHandler>& handler,
    const std::shared_ptr<VSyncReceiver>& receiver)
{
    InitEnvironment();

    InitUniRenderThread();

    // init CCM config
    InitCCMConfig();

    InitUniRenderThread();

    // todo
    RegisterRcdMsg();

    InitMainThread(handler, receiver);

    // Gfx init
    InitDumper();

    // todo
    // RS_PROFILER_INIT(this);

    RS_LOGI("render pipeline int success.");
}

void RSRenderPipeline::OnScreenConnected(const sptr<RSScreenProperty>& rsScreenProperty,
    const std::shared_ptr<RSRenderComposerClient>& composerClient, const std::shared_ptr<HgmClient>& hgmClient)
{
    RS_LOGI("RSRenderPipeline %{public}s, screen id: %{public}" PRIu64, __func__,
        rsScreenProperty ? rsScreenProperty->GetScreenId() : INVALID_SCREEN_ID);
    if (!mainThread_) {
        RS_LOGE("%{public}s mainThread_ is nullptr, return", __func__);
        return;
    }
    mainThread_->OnScreenConnected(rsScreenProperty, hgmClient);

    if (rsScreenProperty->IsVirtual()) {
        RS_LOGI("dmulti_process RSRenderPipeline %{public}s, virtual screen connected.", __func__);
        return;
    }
    if (!uniRenderThread_) {
        RS_LOGE("%{public}s uniRenderThread_ is nullptr, return", __func__);
        return;
    }
    uniRenderThread_->OnScreenConnected(rsScreenProperty->GetScreenId(), composerClient);
}

void RSRenderPipeline::OnScreenDisconnected(ScreenId screenId)
{
    if (!mainThread_) {
        RS_LOGE("%{public}s mainThread_ is nullptr, return", __func__);
        return;
    }
    mainThread_->OnScreenDisconnected(screenId);
    if (!uniRenderThread_) {
        RS_LOGE("%{public}s uniRenderThread_ is nullptr, return", __func__);
        return;
    }
    uniRenderThread_->OnScreenDisconnected(screenId);
}

void RSRenderPipeline::OnScreenPropertyChanged(const sptr<RSScreenProperty>& rsScreenProperty)
{
    if (!mainThread_) {
        RS_LOGE("%{public}s mainThread_ is nullptr, return", __func__);
        return;
    }
    mainThread_->OnScreenPropertyChanged(rsScreenProperty);
    RS_LOGD("RSRenderPipeline %{public}s, screen id: %{public}" PRIu64, __func__,
        rsScreenProperty ? rsScreenProperty->GetScreenId() : INVALID_SCREEN_ID);
    mainThread_->RequestNextVSync();
}

void RSRenderPipeline::OnScreenRefresh(ScreenId screenId)
{
    if (mainThread_) {
        mainThread_->PostTask([mainThread = mainThread_]() {
            mainThread->SetForceUpdateUniRenderFlag(true);
            mainThread->RequestNextVSync();
        });
    }
}

void RSRenderPipeline::InitEnvironment()
{
    std::thread preLoadSysTTFThread([]() {
        Drawing::FontMgr::CreateDefaultFontMgr();
    });
    preLoadSysTTFThread.detach();

#ifdef RS_ENABLE_VK
if (Drawing::SystemProperties::IsUseVulkan()) {
    RsVulkanContext::SetRecyclable(false);
}
#endif
}

void RSRenderPipeline::InitUniRenderConfig()
{
    RSUniRenderJudgement::InitUniRenderConfig();
}

void RSRenderPipeline::InitCCMConfig()
{
    // feature param parse
    GraphicFeatureParamManager::GetInstance().Init();

    // need called after GraphicFeatureParamManager::GetInstance().Init();
    FilterCCMInit();

    hwcContext_ = std::make_shared<RSHwcContext>();
}

void RSRenderPipeline::FilterCCMInit()
{
    RSFilterCacheManager::isCCMFilterCacheEnable_ = FilterParam::IsFilterCacheEnable();
    RSFilterCacheManager::isCCMEffectMergeEnable_ = FilterParam::IsEffectMergeEnable();
    RSProperties::SetFilterCacheEnabledByCCM(RSFilterCacheManager::isCCMFilterCacheEnable_);
    RSProperties::SetBlurAdaptiveAdjustEnabledByCCM(FilterParam::IsBlurAdaptiveAdjust());
    RSKawaseBlurShaderFilter::SetMesablurAllEnabledByCCM(FilterParam::IsMesablurAllEnable());
    GEMESABlurShaderFilter::SetMesaModeByCCM(FilterParam::GetSimplifiedMesaMode());
}

void RSRenderPipeline::RegisterRcdMsg()
{
    if (RSSingleton<RoundCornerDisplayManager>::GetInstance().GetRcdEnable()) {
        RS_LOGD("RSRenderPipeline::RegisterRcdMsg");
        if (isRcdServiceRegister_) {
            auto& rcdInstance = RSSingleton<RoundCornerDisplayManager>::GetInstance();
            auto& rcdHardManager = RSRcdRenderManager::GetInstance();
            auto& msgBus = RSSingleton<RsMessageBus>::GetInstance();
            msgBus.RegisterTopic<NodeId, uint32_t, uint32_t, uint32_t, uint32_t>(
                TOPIC_RCD_DISPLAY_SIZE, &rcdInstance,
                &RoundCornerDisplayManager::UpdateDisplayParameter);
            msgBus.RegisterTopic<NodeId, ScreenRotation>(
                TOPIC_RCD_DISPLAY_ROTATION, &rcdInstance,
                &RoundCornerDisplayManager::UpdateOrientationStatus);
            msgBus.RegisterTopic<NodeId, int>(
                TOPIC_RCD_DISPLAY_NOTCH, &rcdInstance,
                &RoundCornerDisplayManager::UpdateNotchStatus);
            msgBus.RegisterTopic<NodeId, bool>(
                TOPIC_RCD_DISPLAY_HWRESOURCE, &rcdInstance,
                &RoundCornerDisplayManager::UpdateHardwareResourcePrepared);
            RS_LOGD("RSRenderPipeline::RegisterRcdMsg Registed rcd renderservice end.");
            return;
        }
        RS_LOGD("RSRenderPipeline::RegisterRcdMsg Registed rcd renderservice already.");
    }
}

void RSRenderPipeline::InitMainThread(const std::shared_ptr<AppExecFwk::EventHandler>& handler,
    const std::shared_ptr<VSyncReceiver>& receiver)
{
    mainThread_ = RSMainThread::Instance();
    mainThread_->Init(handler, receiver);
}

void RSRenderPipeline::InitUniRenderThread()
{
    uniRenderThread_ = &(RSUniRenderThread::Instance());
    uniRenderThread_->Start();


    uniBufferThread_ = &(RSBufferThread::Instance());
    uniBufferThread_->Start();
}

void RSRenderPipeline::InitDumper()
{
    // rsDumper_ = std::make_shared<RSRenderServiceDumper>();
    // rsDumper_->Init();
}

bool RSRenderPipeline::GetHighContrastTextState()
{
    return RSBaseRenderEngine::IsHighContrastEnabled();
}

ErrCode RSRenderPipeline::SetCurtainScreenUsingStatus(bool isCurtainScreenOn)
{
    if (!mainThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [weakThis = wptr<RSRenderPipeline>(this), isCurtainScreenOn]() -> void {
        sptr<RSRenderPipeline> renderPipeline = weakThis.promote();
        if (renderPipeline == nullptr || renderPipeline->mainThread_ == nullptr) {
            return;
        }
        renderPipeline->mainThread_->SetCurtainScreenUsingStatus(isCurtainScreenOn);
    };
    mainThread_->PostTask(task);
    return ERR_OK;
}

ErrCode RSRenderPipeline::GetBitmap(NodeId id, Drawing::Bitmap& bitmap, bool& success)
{
    if (!mainThread_) {
        success = false;
        return ERR_INVALID_VALUE;
    }
    std::promise<bool> result;
    std::future<bool> future = result.get_future();
    RSMainThread* mainThread = mainThread_;
#ifdef RS_ENABLE_GPU
    RSUniRenderThread* renderThread = uniRenderThread_;
    auto getBitmapTask = [id, &bitmap, mainThread, renderThread, &result]() {
        auto node = mainThread->GetContext().GetNodeMap().GetRenderNode<RSCanvasDrawingRenderNode>(id);
        if (node == nullptr) {
            RS_LOGE("GetBitmap cannot find NodeId: [%{public}" PRIu64 "]", id);
            result.set_value(false);
            return;
        }
        if (node->GetType() != RSRenderNodeType::CANVAS_DRAWING_NODE) {
            RS_LOGE("GetBitmap RenderNodeType != RSRenderNodeType::CANVAS_DRAWING_NODE");
            result.set_value(false);
            return;
        }
        auto grContext = renderThread->GetRenderEngine()->GetRenderContext()->GetDrGPUContext();
        auto drawableNode = DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(node);
        auto getDrawableBitmapTask = [drawableNode, &bitmap, grContext, &result]() {
            bitmap = std::static_pointer_cast<DrawableV2::RSCanvasDrawingRenderNodeDrawable>(drawableNode)
                ->GetBitmap(grContext);
            result.set_value(!bitmap.IsEmpty());
        };
        renderThread->PostTask(getDrawableBitmapTask);
    };
    mainThread_->PostTask(getBitmapTask);
#endif
    success = future.get();
    return ERR_OK;
}

ErrCode RSRenderPipeline::ReportJankStats()
{
    if (!uniRenderThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = []() -> void { RSJankStats::GetInstance().ReportJankStats(); };
    uniRenderThread_->PostTask(task);
    return ERR_OK;
}

ErrCode RSRenderPipeline::ReportEventResponse(DataBaseRs info)
{
    if (!mainThread_ || !uniRenderThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [this, info]() -> void {
        RSJankStats::GetInstance().SetReportEventResponse(info);
        mainThread_->SetForceRsDVsync(info.sceneId);
    };
    uniRenderThread_->PostTask(task);
    RSUifirstManager::Instance().OnProcessEventResponse(info);
    RSUifirstFrameRateControl::Instance().SetAnimationStartInfo(info);
    return ERR_OK;
}

ErrCode RSRenderPipeline::ReportEventComplete(DataBaseRs info)
{
    if (!uniRenderThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [info]() -> void {
        RSJankStats::GetInstance().SetReportEventComplete(info);
    };
    uniRenderThread_->PostTask(task);
    RSUifirstManager::Instance().OnProcessEventComplete(info);
    return ERR_OK;
}

ErrCode RSRenderPipeline::ReportEventJankFrame(DataBaseRs info)
{
    if (!uniRenderThread_) {
        return ERR_INVALID_VALUE;
    }
    bool isReportTaskDelayed = uniRenderThread_->IsMainLooping();
    auto task = [info, isReportTaskDelayed]() -> void {
        RSJankStats::GetInstance().SetReportEventJankFrame(info, isReportTaskDelayed);
    };
    uniRenderThread_->PostTask(task);
    RSUifirstFrameRateControl::Instance().SetAnimationEndInfo(info);
    return ERR_OK;
}

ErrCode RSRenderPipeline::ReportRsSceneJankStart(AppInfo info)
{
    if (!uniRenderThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [info]() -> void {
        RSJankStats::GetInstance().SetReportRsSceneJankStart(info);
    };
    uniRenderThread_->PostTask(task);
    return ERR_OK;
}

ErrCode RSRenderPipeline::ReportRsSceneJankEnd(AppInfo info)
{
    if (!uniRenderThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [info]() -> void {
        RSJankStats::GetInstance().SetReportRsSceneJankEnd(info);
    };
    uniRenderThread_->PostTask(task);
    return ERR_OK;
}

ErrCode RSRenderPipeline::AvcodecVideoStart(const std::vector<uint64_t>& uniqueIdList,
    const std::vector<std::string>& surfaceNameList, uint32_t fps, uint64_t reportTime)
{
    if (!mainThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [uniqueIdList, surfaceNameList, fps, reportTime]() -> void {
        RSJankStats::GetInstance().AvcodecVideoStart(uniqueIdList, surfaceNameList, fps, reportTime);
    };
    mainThread_->PostTask(task);
    return ERR_OK;
}

ErrCode RSRenderPipeline::AvcodecVideoStop(const std::vector<uint64_t>& uniqueIdList,
    const std::vector<std::string>& surfaceNameList, uint32_t fps)
{
    if (!mainThread_) {
        return ERR_INVALID_VALUE;
    }
    auto task = [uniqueIdList, surfaceNameList, fps]() -> void {
        RSJankStats::GetInstance().AvcodecVideoStop(uniqueIdList, surfaceNameList, fps);
    };
    mainThread_->PostTask(task);
    return ERR_OK;
}

ErrCode RSRenderPipeline::CreateNodeAndSurface(const RSSurfaceRenderNodeConfig& config,
    sptr<Surface>& sfc, bool unobscured)
{
    if (!mainThread_) {
        return ERR_INVALID_VALUE;
    }
    std::shared_ptr<RSSurfaceRenderNode> node =
        SurfaceNodeCommandHelper::CreateWithConfigInRS(config, mainThread_->GetContext(), unobscured);
    if (node == nullptr) {
        RS_LOGE("RSRenderPipeline::CreateNodeAndSurface CreateNode fail");
        return ERR_INVALID_VALUE;
    }
    sptr<IConsumerSurface> surface = IConsumerSurface::Create(config.name);
    if (surface == nullptr) {
        RS_LOGE("RSRenderPipeline::CreateNodeAndSurface get consumer surface fail");
        return ERR_INVALID_VALUE;
    }
    const std::string& surfaceName = surface->GetName();
    RS_LOGI("RsDebug RSRenderPipeline::CreateNodeAndSurface node"
        "id:%{public}" PRIu64 " name:%{public}s surface id:%{public}" PRIu64 " name:%{public}s",
        node->GetId(), node->GetName().c_str(),
        surface->GetUniqueId(), surfaceName.c_str());
    auto defaultUsage = surface->GetDefaultUsage();
    auto nodeId = node->GetId();
    bool isUseSelfDrawBufferUsage = RSSystemProperties::GetSelfDrawingDirtyRegionEnabled() &&
        RSGpuDirtyCollector::GetInstance().IsGpuDirtyEnable(nodeId) &&
        config.nodeType == RSSurfaceNodeType::SELF_DRAWING_NODE;
    if (isUseSelfDrawBufferUsage) {
        defaultUsage |= BUFFER_USAGE_GPU_RENDER_DIRTY;
    }
    surface->SetDefaultUsage(defaultUsage | BUFFER_USAGE_MEM_DMA | BUFFER_USAGE_HW_COMPOSER);
    node->GetRSSurfaceHandler()->SetConsumer(surface);
    RSMainThread* mainThread = mainThread_;
    std::function<void()> registerNode = [node, mainThread]() -> void {
        if (auto preNode = mainThread->GetContext().GetNodeMap().GetRenderNode(node->GetId())) {
            if (auto preSurfaceNode = node->ReinterpretCastTo<RSSurfaceRenderNode>()) {
                RS_LOGE("CreateNodeAndSurface same id node:%{public}" PRIu64 ", name:%{public}s, type:%{public}d",
                    node->GetId(), preSurfaceNode->GetName().c_str(), preNode->GetType());
            } else {
                RS_LOGE("CreateNodeAndSurface same id node:%{public}" PRIu64 ", type:%{public}d", node->GetId(),
                    preNode->GetType());
            }
            usleep(SLEEP_TIME_US);
        }
        RS_LOGI("CreateNodeAndSurface RegisterRenderNode id:%{public}" PRIu64 ", name:%{public}s", node->GetId(),
            node->GetName().c_str());
        mainThread->GetContext().GetMutableNodeMap().RegisterRenderNode(node);
    };
    if (config.isSync) {
        mainThread_->PostSyncTask(registerNode);
    } else {
        mainThread_->PostTask(registerNode, REGISTER_NODE, 0, AppExecFwk::EventQueue::Priority::VIP);
    }
    std::weak_ptr<RSSurfaceRenderNode> surfaceRenderNode(node);
    sptr<IBufferConsumerListener> listener = new RSRenderServiceListener(surfaceRenderNode, uniRenderThread_);
    SurfaceError ret = surface->RegisterConsumerListener(listener);
    if (ret != SURFACE_ERROR_OK) {
        RS_LOGE("RSRenderService::CreateNodeAndSurface Register Consumer Listener fail");
        return ERR_INVALID_VALUE;
    }
    sptr<IBufferProducer> producer = surface->GetProducer();
    sfc = Surface::CreateSurfaceAsProducer(producer);
    return ERR_OK;
}

void RSRenderPipeline::RegisterOcclusionChangeCallback(pid_t pid, sptr<RSIOcclusionChangeCallback> callback)
{
    if (mainThread_ != nullptr) {
        mainThread_->RegisterOcclusionChangeCallback(pid, callback);
    }
}

void RSRenderPipeline::RegisterSurfaceOcclusionChangeCallback(
    NodeId id, pid_t pid, sptr<RSISurfaceOcclusionChangeCallback> callback, std::vector<float>& partitionPoints)
{
    if (mainThread_ != nullptr) {
        mainThread_->RegisterSurfaceOcclusionChangeCallback(id, pid, callback, partitionPoints);
    }
}

void RSRenderPipeline::UnRegisterSurfaceOcclusionChangeCallback(NodeId id)
{
    if (mainThread_ != nullptr) {
        mainThread_->UnRegisterSurfaceOcclusionChangeCallback(id);
    }
}

ErrCode RSRenderPipeline::GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic)
{
    if (!mainThread_ || !mainThread_->GetContext().GetNodeMap().ContainPid(pid)) {
        return ERR_INVALID_VALUE;
    }
    if (uniRenderThread_ == nullptr || uniRenderThread_->GetRenderEngine() == nullptr ||
        uniRenderThread_->GetRenderEngine()->GetRenderContext() == nullptr) {
        return ERR_INVALID_VALUE;
    }
    auto context = uniRenderThread_->GetRenderEngine()->GetRenderContext()->GetDrGPUContext();
    uniRenderThread_->PostSyncTask(
        [&context, &memoryGraphic, &pid] { memoryGraphic = MemoryManager::CountPidMemory(pid, context); });
    return ERR_OK;
}

void RSRenderPipeline::HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList)
{
    RS_LOGI("RSHwcContext RSRenderPipeline::HandleHwcPackageEvent start");
    hwcContext_->CheckPackageInConfigList(packageList);
}
} // namespace Rosen
} // namespace OHOS