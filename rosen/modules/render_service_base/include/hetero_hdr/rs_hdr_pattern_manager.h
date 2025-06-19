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

#ifndef RS_HDR_PATTERN_MANAGER_H
#define RS_HDR_PATTERN_MANAGER_H
#include <vector>
#include <stdexcept>
#include <memory>
#include <utility>
#include "rs_trace.h"
#include "ffrt_inner.h"
#include "common/rs_common_def.h"
#include "common/rs_macros.h"
#include "platform/common/rs_log.h"

typedef enum {
    PATTERN_HDR,  // 对应 PatternType::HDR
    PATTERN_BLUR  // 对应 PatternType::BLUR
} PatternType_C;

typedef enum {
    MHC_PATTERN_TASK_HDR_HPAE = 0,
    MHC_PATTERN_TASK_HDR_GPU,
    MHC_PATTERN_TASK_HDR_MAX,
    MHC_PATTERN_TASK_BLUR_GPU0 = MHC_PATTERN_TASK_HDR_MAX,
    MHC_PATTERN_TASK_BLUR_HPAE,
    MHC_PATTERN_TASK_BLUR_GPU1,
    MHC_PATTERN_TASK_BLUR_MAX
} MHC_PatternTaskName;

namespace OHOS::Rosen {
struct FunctionHeader {
    void (*execute)(void *);  // 执行函数指针
    void (*destroy)(void *);  // 销毁函数指针
    void *data;               // 用户数据（存储lambda）
};

template <typename F>
FunctionHeader *create_function_wrapper(F &&func)
{
    if (func == nullptr) {
        return nullptr;
    }
    // 1. 复制/移动 lambda 到堆内存
    auto *func_copy = new std::decay_t<F>(std::forward<F>(func));

    // 2. 创建 C 接口需要的头结构
    auto *header = new FunctionHeader;

    // 3. 设置执行函数：调用 lambda
    header->execute = [](void *data) {
        auto *f = static_cast<std::decay_t<F> *>(data);
        (*f)();  // 调用 operator()
    };

    // 4. 设置销毁函数：释放内存
    header->destroy = [](void *data) {
        auto *f = static_cast<std::decay_t<F> *>(data);
        delete f;
    };

    // 5. 保存 lambda 指针
    header->data = func_copy;
    return header;
}

class RSB_EXPORT RSHDRPatternManager final {
public:
    static RSHDRPatternManager &Instance();
    RSHDRPatternManager(const RSHDRPatternManager &) = delete;
    RSHDRPatternManager(RSHDRPatternManager &&) = delete;
    RSHDRPatternManager &operator=(const RSHDRPatternManager &) = delete;
    RSHDRPatternManager &operator=(RSHDRPatternManager &&) = delete;

    void SetisDelayDisplay(bool delaydisplay)
    {
        isDelayDisplayOn.store(delaydisplay);
    }

    void SetThreadId()
    {
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        if (processConsumed_) {
            return;
        }
        if (flushedBuffer) {  // one HDR buffer can be consumed only onece
            flushedBuffer = false;
            processConsumed_ = true;
            tid_ = gettid();
        }
    }

    void SetBufferFlushed()
    {
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        flushedBuffer = true;
    }

    bool TryConsumeBuffer(std::function<void()> &&consumingFunc)
    {
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        if (flushedBuffer && lastFrameConsumed_) {
            return false;
        }
        if (flushedBuffer) {
            RS_LOGE("mdc_so enter TryConsumeBuffer and flushedBuffer is true, lastFrameId_: %{public}lu, "
                    "lastFrameConsumed_: %{public}d",
                lastFrameId_,
                lastFrameConsumed_);
            consumingFunc();
            flushedBuffer = false;
            lastFrameConsumed_ = true;
        }
        return true;
    }

    bool MHCDlOpen();

    bool MHCGraphPatternInit(size_t size);

    bool MHCRequestEGraph(uint64_t frameId);

    bool MHCSubmitHDRTask(uint64_t frameId, MHC_PatternTaskName taskName, std::function<void()> &&preFunc,
        void **taskHandle, std::function<void()> &&afterFunc);

    bool MHCSubmitVulkanTask(uint64_t frameId, MHC_PatternTaskName taskName, std::function<void()> &&preFunc,
        std::function<void()> &&afterFunc);

    bool MHCWait(uint64_t frameId, MHC_PatternTaskName taskName);

    uint16_t MHCGetVulkanTaskWaitEvent(uint64_t frameId, MHC_PatternTaskName taskName);

    uint16_t MHCGetVulkanTaskNotifyEvent(uint64_t frameId, MHC_PatternTaskName taskName);

    int32_t MHCQueryTaskError(uint64_t frameId, MHC_PatternTaskName taskName);

    bool MHCReleaseEGraph(uint64_t frameId);

    bool MHCReleaseAll();

    bool MHCCheck(const std::string logTag, uint64_t frameId);

    bool MHCSetCurFrameId(uint64_t frameId)
    {
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        if (!lastFrameIdUsed_) {
            return false;
        }
        lastFrameId_ = curFrameId_;
        curFrameId_ = frameId;
        lastFrameIdUsed_ = curFrameIdUsed_;
        curFrameIdUsed_ = false;
        return true;
    }

    void MHCReSetCurFrameId()
    {
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        curFrameId_ = lastFrameId_;
        curFrameIdUsed_ = lastFrameIdUsed_;
        lastFrameIdUsed_ = true;
        lastFrameId_ = 0;
    }

    void MHCSetVsyncId(uint64_t frameId)
    {
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        vsyncId_ = frameId;
    }

    std::vector<uint64_t> MHCGetFrameIdForGpuTask()
    {
        std::vector<uint64_t> frameIdVec{};
        std::unique_lock<std::mutex> lock(frameIdMutex_);
        if (lastFrameIdUsed_ && curFrameIdUsed_) {
            return frameIdVec;
        }
        RS_TRACE_NAME_FMT("msy MHCGetFrameIdForGpuTask() isDelayDisplayOn [%d]", isDelayDisplayOn.load());
        if (isDelayDisplayOn.load() == false) {
            if (lastFrameIdUsed_ == false && lastFrameConsumed_) {
                RS_LOGD("mdc_so MHCConsumeLastFrame, lastFrameId_: %{public}lu, lastFrameIdUsed_: %{public}d",
                    lastFrameId_,
                    lastFrameIdUsed_);
                lastFrameIdUsed_ = true;
                lastFrameConsumed_ = false;
                frameIdVec.emplace_back(lastFrameId_);
            }
            if (curFrameIdUsed_ == false && IsThreadIdMatch()) {
                RS_LOGD("mdc_so MHCGetFrameIdForGpuTask, curFrameId_: %{public}lu, curFrameIdUsed_: %{public}d",
                    curFrameId_,
                    curFrameIdUsed_);
                curFrameIdUsed_ = true;
                processConsumed_ = false;
                frameIdVec.emplace_back(curFrameId_);
            }
            return frameIdVec;
        }

        if ((MHCCheckIsFirstFrame()) && IsThreadIdMatch()) {  // FirstFrame
            curFrameIdUsed_ = true;
            frameIdVec.push_back(curFrameId_);
        } else if (MHCCheckIsNextFrame() && IsThreadIdMatch()) {  // NextFrame
            lastFrameIdUsed_ = true;
            frameIdVec.push_back(lastFrameId_);
        } else if ((curFrameId_ != vsyncId_) && (curFrameIdUsed_ == false) && IsThreadIdMatch()) {  // 非视频更新帧生效
            curFrameIdUsed_ = true;
            frameIdVec.push_back(curFrameId_);
        }
        return frameIdVec;
    }

    bool IsDelayDisplaying()
    {
        return isDelayDisplayOn.load();
    }

protected:
    RSHDRPatternManager();
    ~RSHDRPatternManager();

    bool IsThreadIdMatch()
    {
        return processConsumed_ && tid_ == gettid();
    }

    bool MHCCheckIsFirstFrame()
    {
        return (curFrameIdUsed_ == false) && (lastFrameIdUsed_ == true);
    }

    bool MHCCheckIsNextFrame()
    {
        return lastFrameIdUsed_ == false;
    }

    void *g_instance = nullptr;
    bool processConsumed_ = false;
    bool lastFrameConsumed_ = false;
    bool flushedBuffer = false;
    pid_t tid_ = -1;
    std::mutex frameIdMutex_;
    uint64_t curFrameId_ = 0;
    uint64_t lastFrameId_ = 0;
    bool curFrameIdUsed_ = true;
    bool lastFrameIdUsed_ = true;
    uint64_t vsyncId_ = 0;
    bool isFinishDLOpen_ = false;
    std::atomic<bool> isDelayDisplayOn{false};
};

}  // namespace OHOS::Rosen
#endif  // RS_HDR_PATTERN_MANAGER_H