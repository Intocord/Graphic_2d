/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "pipeline/rs_draw_frame.h"

#include <hitrace_meter.h>
#include <parameters.h>

#include "rs_trace.h"

#include "memory/rs_memory_manager.h"
#include "pipeline/rs_main_thread.h"
#include "pipeline/rs_render_node_gc.h"
#include "pipeline/rs_uifirst_manager.h"
#include "pipeline/rs_uni_render_thread.h"
#include "property/rs_filter_cache_manager.h"
#include "rs_frame_report.h"
#include "rs_profiler.h"

namespace OHOS {
namespace Rosen {
RSDrawFrame::RSDrawFrame()
    : unirenderInstance_(RSUniRenderThread::Instance()), rsParallelType_(RSSystemParameters::GetRsParallelType())
{}

RSDrawFrame::~RSDrawFrame() noexcept {}

void RSDrawFrame::SetRenderThreadParams(std::unique_ptr<RSRenderThreadParams>& stagingRenderThreadParams)
{
    stagingRenderThreadParams_ = std::move(stagingRenderThreadParams);
}

bool RSDrawFrame::debugTraceEnabled_ =
    std::atoi((OHOS::system::GetParameter("persist.sys.graphic.openDebugTrace", "0")).c_str()) != 0;

void RSDrawFrame::RenderFrame()
{
    RS_TRACE_NAME("RSDrawFrame::RenderFrame");
    HitracePerfScoped perfTrace(RSDrawFrame::debugTraceEnabled_, HITRACE_TAG_GRAPHIC_AGP, "OnRenderFramePerfCount");
    if (RsFrameReport::GetInstance().GetEnable()) {
        RsFrameReport::GetInstance().RSRenderStart();
    }
    JankStatsRenderFrameStart();
    unirenderInstance_.IncreaseFrameCount();
    RSUifirstManager::Instance().ProcessSubDoneNode();
    Sync();
    const bool doJankStats = IsUniRenderAndOnVsync();
    JankStatsRenderFrameAfterSync(doJankStats);
    RSMainThread::Instance()->ProcessUiCaptureTasks();
    RSUifirstManager::Instance().PostUifistSubTasks();
    UnblockMainThread();

    if (RSNodeOccluder::Instance()->isHDOpened) {        
        UpdateOccluderNode();
    }
        
    Render();
    ReleaseSelfDrawingNodeBuffer();
    NotifyClearGpuCache();
    if (RsFrameReport::GetInstance().GetEnable()) {
        RsFrameReport::GetInstance().RSRenderEnd();
    }
    RSMainThread::Instance()->CallbackDrawContextStatusToWMS(true);
    RSRenderNodeGC::Instance().ReleaseDrawableMemory();
    if (RSSystemProperties::GetPurgeBetweenFramesEnabled()) {
        unirenderInstance_.PurgeCacheBetweenFrames();
    }
    unirenderInstance_.MemoryManagementBetweenFrames();
    MemoryManager::MemoryOverCheck(unirenderInstance_.GetRenderEngine()->GetRenderContext()->GetDrGPUContext());
    JankStatsRenderFrameEnd(doJankStats);
}

void RSDrawFrame::NotifyClearGpuCache()
{
    // RS_TRACE_NAME_FMT("wj NotifyClearGpuCache");
    if (RSFilterCacheManager::GetFilterInvalid()) {
        unirenderInstance_.ClearMemoryCache(ClearMemoryMoment::FILTER_INVALID, true);
        RSFilterCacheManager::SetFilterInvalid(false);
    }
}

void RSDrawFrame::ReleaseSelfDrawingNodeBuffer()
{
    unirenderInstance_.ReleaseSelfDrawingNodeBuffer();
}

void RSDrawFrame::PostAndWait()
{
    RS_TRACE_NAME_FMT("PostAndWait, parallel type %d", static_cast<int>(rsParallelType_));
    uint32_t renderFrameNumber = RS_PROFILER_GET_FRAME_NUMBER();
    switch (rsParallelType_) {
        case RsParallelType::RS_PARALLEL_TYPE_SYNC: { // wait until render finish in render thread
            unirenderInstance_.PostSyncTask([this, renderFrameNumber]() {
                unirenderInstance_.SetMainLooping(true);
                RS_PROFILER_ON_PARALLEL_RENDER_BEGIN();
                RenderFrame();
                unirenderInstance_.RunImageReleaseTask();
                RS_PROFILER_ON_PARALLEL_RENDER_END(renderFrameNumber);
                unirenderInstance_.SetMainLooping(false);
            });
            break;
        }
        case RsParallelType::RS_PARALLEL_TYPE_SINGLE_THREAD: { // render in main thread
            RenderFrame();
            unirenderInstance_.RunImageReleaseTask();
            break;
        }
        case RsParallelType::RS_PARALLEL_TYPE_ASYNC: // wait until sync finish in render thread
        default: {
            std::unique_lock<std::mutex> frameLock(frameMutex_);
            canUnblockMainThread = false;
            unirenderInstance_.PostTask([this, renderFrameNumber]() {
                unirenderInstance_.SetMainLooping(true);
                RS_PROFILER_ON_PARALLEL_RENDER_BEGIN();
                RSMainThread::Instance()->GetRSVsyncRateReduceManager().FrameDurationBegin();
                RenderFrame();
                unirenderInstance_.RunImageReleaseTask();
                RSMainThread::Instance()->GetRSVsyncRateReduceManager().FrameDurationEnd();
                RS_PROFILER_ON_PARALLEL_RENDER_END(renderFrameNumber);
                unirenderInstance_.SetMainLooping(false);
            });

            frameCV_.wait(frameLock, [this] { return canUnblockMainThread; });
        }
    }
}

void RSDrawFrame::PostDirectCompositionJankStats(const JankDurationParams& rsParams)
{
    RS_TRACE_NAME_FMT("PostDirectCompositionJankStats, parallel type %d", static_cast<int>(rsParallelType_));
    switch (rsParallelType_) {
        case RsParallelType::RS_PARALLEL_TYPE_SYNC: // wait until render finish in render thread
        case RsParallelType::RS_PARALLEL_TYPE_SINGLE_THREAD: // render in main thread
        case RsParallelType::RS_PARALLEL_TYPE_ASYNC: // wait until sync finish in render thread
        default: {
            bool isReportTaskDelayed = unirenderInstance_.IsMainLooping();
            auto task = [rsParams, isReportTaskDelayed]() -> void {
                RSJankStats::GetInstance().HandleDirectComposition(rsParams, isReportTaskDelayed);
            };
            unirenderInstance_.PostTask(task);
        }
    }
}

void RSDrawFrame::Sync()
{
    RS_TRACE_NAME_FMT("Sync");
    RSMainThread::Instance()->GetContext().GetGlobalRootRenderNode()->Sync();

    auto& pendingSyncNodes = RSMainThread::Instance()->GetContext().pendingSyncNodes_;
    for (auto& [id, weakPtr] : pendingSyncNodes) {
        if (auto node = weakPtr.lock()) {
            if (!RSUifirstManager::Instance().CollectSkipSyncNode(node)) {
                node->Sync();
            } else {
                node->SkipSync();
            }
        }
    }
    // 同步prepare节点缓存到onDraw节点缓存，为遮挡剔除提供数据源
    if (RSNodeOccluder::Instance()->isHDOpened) {
        SyncOccluderNode();
    }

    pendingSyncNodes.clear();

    unirenderInstance_.Sync(std::move(stagingRenderThreadParams_));
}

void RSDrawFrame::UnblockMainThread()
{
    RS_TRACE_NAME_FMT(" UnlockMainThread");
    std::unique_lock<std::mutex> frameLock(frameMutex_);
    if (!canUnblockMainThread) {
        canUnblockMainThread = true;
        frameCV_.notify_all();
    }
}
// 2024.11.25 递归函数，用于找到子节点链中最后一个没有子节点，且在Vec1中存在的节点
std::shared_ptr<RSRenderNode> RSDrawFrame::FindLastLeafNode(const std::shared_ptr<RSRenderNode>& node, const std::vector<NodeOCInfo>& Vec1)
{
    auto childrenList = node->GetSortedChildren();
    // 如果没有子节点，返回当前节点
    if (childrenList->empty()) {
        return node;
    }

    // 反向遍历 childrenList，找到第一个在 Vec1 中的节点
    for (auto it = childrenList->rbegin(); it != childrenList->rend(); ++it) {
        auto childNode = *it;
        if (!childNode) {
            continue;
        }

        auto childId = childNode->GetId();
        auto findChild = std::find_if(Vec1.begin(), Vec1.end(),
            [childId](const NodeOCInfo& nodeInfo) {
                return nodeInfo.id == childId;
            });

        if (findChild != Vec1.end()) {
            // 递归调用，继续查找子节点链中的最后一个叶子节点
            return FindLastLeafNode(childNode, Vec1);
        }
    }

    // 如果没有找到符合条件的子节点，返回当前节点
    return node;
}

void RSDrawFrame::SyncOccluderNode()
{
    RS_TRACE_NAME(" SyncOccluderNode2");
    int sizeVec0 = RSNodeOccluder::Instance()->nodeVec0.size();
    int sizeVec1 = RSNodeOccluder::Instance()->nodeVec1.size();

    // sizeVec1>0启用sync，sizeVec1==0直接赋值nodeVec0和nodeVecMap0给nodeVec1和nodeVecMap1
    if (sizeVec1 > 0) {
        std::vector<NodeOCInfo>& Vec1 = RSNodeOccluder::Instance()->nodeVec1;
        for (auto& nodeTemp : RSNodeOccluder::Instance()->nodeVec0) {
            RSNodeOccluder::Instance()->nodeVecMap1[nodeTemp.id] = nodeTemp;  // vecmap0更新vecmap1
            nodeTemp.inVec0 = true;   // 标记vec0中的节点
            auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode<RSRenderNode>(nodeTemp.id);
            if (node && node->GetParent().lock()) {
                // 找自己的节点位置
                auto nodeParentTemp = node->GetParent().lock();
                auto childrenList = node->GetParent().lock()->GetSortedChildren();
                auto findChild = std::find_if(childrenList->begin(), childrenList->end(),
                    [&nodeTemp](const std::shared_ptr<RSRenderNode>& ptr) {
                        return ptr && ptr->GetId() == nodeTemp.id;
                    });
                // 找到兄弟节点且递归查找最后一个叶子节点，也就是要找到自己的前一个节点
                // 如果是第一个孩子节点
                std::shared_ptr<OHOS::Rosen::RSRenderNode> lastNode = nullptr;
                if (findChild == childrenList->begin()){
                    lastNode = nodeParentTemp;
                } else if (findChild != childrenList->begin() && findChild != childrenList->end()) {
                    // 找到node且node不是第一个节点，返回前一个兄弟节点
                    auto previousSibling = std::prev(findChild);

                    // 确保 previousSibling 是一个有效的迭代器
                    if (previousSibling != childrenList->end()) {
                        // 递归查找前一个兄弟节点子树中的最后一个叶子节点
                        lastNode = FindLastLeafNode(*previousSibling, Vec1);
                    }
                }
                // 执行插入/更新操作
                auto lastNodeId = lastNode->GetId();
                auto findLastNode = find_if(Vec1.begin(), Vec1.end(), [lastNodeId](const NodeOCInfo& nodeInfo) {
                    return nodeInfo.id == lastNodeId;
                });
                // 在Vec1中插入Vec0的元素
                if (findLastNode != Vec1.end()) {
                    Vec1.insert(findLastNode + 1, nodeTemp);
                    auto it = std::find_if(Vec1.begin(), Vec1.end(), [&nodeTemp](const NodeOCInfo& nodeInfo) {
                        return nodeInfo.id == nodeTemp.id && !nodeInfo.inVec0;
                    });
                    if (it != Vec1.end()) {
                        Vec1.erase(it);
                    }
                } else {
                    auto it = std::find_if(Vec1.begin(), Vec1.end(), [&nodeTemp](const NodeOCInfo& nodeInfo) {
                        return nodeInfo.id == nodeTemp.id;
                    });
                    if (it != Vec1.end()) {
                        // 找到了，原地修改属性
                        it->x = nodeTemp.x;
                        it->y = nodeTemp.y;
                        it->w = nodeTemp.w;
                        it->h = nodeTemp.h;
                        it->opaque = nodeTemp.opaque;
                    } else {
                        // 如果都没有找到，直接插入到 Vec1 的末尾
                        Vec1.push_back(nodeTemp);
                    }
                }
            }
        }

    } else {
        RSNodeOccluder::Instance()->nodeVec1 = RSNodeOccluder::Instance()->nodeVec0;
        RSNodeOccluder::Instance()->nodeVecMap1 = RSNodeOccluder::Instance()->nodeVecMap0;
    }

    RSNodeOccluder::Instance()->nodeVec0.clear();
}

bool RSDrawFrame::compareByMyZ(const NodeOCInfo& a, const NodeOCInfo& b) {
    return a.myZ < b.myZ;
}

// 遮挡剔除
void RSDrawFrame::UpdateOccluderNode()
{
    RS_TRACE_NAME(" RSDrawFrame::UpdateOccluderNode");

    // 删除Vec1中当前不在树上的节点
    std::vector<NodeOCInfo>& Vec1 = RSNodeOccluder::Instance()->nodeVec1;
    auto vec1OldSize = Vec1.size();
    for (auto it = Vec1.begin(); it != Vec1.end(); ) {
        auto popUpChildNode = RSNodeOccluder::Instance()->nodeMap1.find(it->id);  // 删除不在树上的节点、和弹窗上的节点
        if (popUpChildNode != RSNodeOccluder::Instance()->nodeMap1.end()) {
            it = Vec1.erase(it);  // 删除 Vec1 中对应的 node
        } else {
            ++it;  // 当没有删除时增加迭代器
        }
    }

    {
        RS_TRACE_NAME(" RSDrawFrame::UpdateOccluderNode algorithm overhead");
        // 使用算法找出被遮挡的节点
        RSNodeOccluder::HiddenDetectSweep(RSNodeOccluder::Instance()->nodeVec1, RSNodeOccluder::Instance()->nodeMap2);
        RS_TRACE_NAME_FMT(" Finish Calculation, the size of nodeVec1_old is %d , nodeVec1_new is %d ,nodeMap2 is %d",
            vec1OldSize,
            RSNodeOccluder::Instance()->nodeVec1.size(),
            RSNodeOccluder::Instance()->nodeMap2.size());
    }

    RSNodeOccluder::Instance()->nodeVec1.clear();
    RSNodeOccluder::Instance()->nodeMap1.clear();
}

void RSDrawFrame::Render()
{
    RS_TRACE_NAME_FMT("Render vsyncId: %" PRIu64 "", unirenderInstance_.GetVsyncId());
    unirenderInstance_.Render();
}

void RSDrawFrame::JankStatsRenderFrameStart()
{
    unirenderInstance_.SetSkipJankAnimatorFrame(false);
}

bool RSDrawFrame::IsUniRenderAndOnVsync() const
{
    const auto& renderThreadParams = unirenderInstance_.GetRSRenderThreadParams();
    if (!renderThreadParams) {
        return false;
    }
    return renderThreadParams->IsUniRenderAndOnVsync();
}

void RSDrawFrame::JankStatsRenderFrameAfterSync(bool doJankStats)
{
    if (!doJankStats) {
        return;
    }
    RSJankStats::GetInstance().SetStartTime();
    RSJankStats::GetInstance().SetAccumulatedBufferCount(RSBaseRenderUtil::GetAccumulatedBufferCount());
    unirenderInstance_.UpdateDisplayNodeScreenId();
}

void RSDrawFrame::JankStatsRenderFrameEnd(bool doJankStats)
{
    if (!doJankStats) {
        unirenderInstance_.SetDiscardJankFrames(false);
        return;
    }
    const auto& renderThreadParams = unirenderInstance_.GetRSRenderThreadParams();
    if (renderThreadParams == nullptr) {
        return;
    }
    RSJankStats::GetInstance().SetOnVsyncStartTime(
        renderThreadParams->GetOnVsyncStartTime(),
        renderThreadParams->GetOnVsyncStartTimeSteady(),
        renderThreadParams->GetOnVsyncStartTimeSteadyFloat());
    RSJankStats::GetInstance().SetImplicitAnimationEnd(renderThreadParams->GetImplicitAnimationEnd());
    RSJankStats::GetInstance().SetEndTime(
        unirenderInstance_.GetSkipJankAnimatorFrame(),
        unirenderInstance_.GetDiscardJankFrames() || renderThreadParams->GetDiscardJankFrames(),
        unirenderInstance_.GetDynamicRefreshRate());
    unirenderInstance_.SetDiscardJankFrames(false);
}
} // namespace Rosen
} // namespace OHOS
