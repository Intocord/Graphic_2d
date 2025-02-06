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

#include "display_manager.h"
#include "rs_graphic_test_director.h"
#include "rs_graphic_test_utils.h"
#include "rs_trace.h"
#include "rs_parameter_parse.h"
#include "transaction/rs_interfaces.h"
#include "ui/rs_root_node.h"
#include "ui/rs_surface_node.h"
#include "ui/rs_ui_director.h"

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <filesystem>

namespace OHOS {
namespace Rosen {
namespace {
constexpr float TOP_LEVEL_Z = 1000000.0f;
constexpr uint32_t SCREEN_COLOR = 0;
constexpr int64_t WAIT_ANIMATION_SYNC_TIME_OUT = 100;

class TestSurfaceCaptureCallback : public SurfaceCaptureCallback {
public:
    void OnSurfaceCapture(std::shared_ptr<Media::PixelMap> pixelMap) override
    {
        {
            std::unique_lock lock(mutex_);
            ready_ = true;
            pixelMap_ = pixelMap;
        }
        cv_.notify_all();

        if (pixelMap == nullptr) {
            LOGE("RSGraphicTestDirector pixelMap == nullptr");
        }
    }

    void Wait(int ms)
    {
        std::unique_lock lock(mutex_);
        cv_.wait_for(lock, std::chrono::milliseconds(ms), [&] { return ready_; });
    }

    std::mutex mutex_;
    std::condition_variable cv_;
    bool ready_ = false;
    std::shared_ptr<Media::PixelMap> pixelMap_;
};
}

class VSyncWaiter {
public:
    VSyncWaiter(std::shared_ptr<OHOS::AppExecFwk::EventHandler> handler, int32_t rate)
    {
        frameCallback_ = {
            .userData_ = this,
            .callback_ = [this](int64_t, void*) { this->OnVSync(); },
        };
        vsyncReceiver_ = RSInterfaces::GetInstance().CreateVSyncReceiver("RSGraphicTest", handler);
        vsyncReceiver_->Init();
        vsyncReceiver_->SetVSyncRate(frameCallback_, rate);
    }

    void OnVSync()
    {
        {
            std::unique_lock lock(mutex_);
            ++counts_;
        }
        cv_.notify_all();
    }

    void WaitForVSync(size_t count)
    {
        std::unique_lock lock(mutex_);
        count += counts_;
        cv_.wait(lock, [this, count] { return counts_ >= count; });
    }

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    size_t counts_ = 0;
    std::shared_ptr<OHOS::Rosen::VSyncReceiver> vsyncReceiver_;
    Rosen::VSyncReceiver::FrameCallback frameCallback_;
};

class VSyncCallback {
public:
    void OnVSync(int64_t time)
    {
        {
            std::unique_lock lock(mutex_);
            ready_ = true;
            time_ = time_ + ANIMATION_VSYNC_TIME_MS * UNIT_MS_TO_NS;
        }
        RS_TRACE_NAME_FMT("VSyncCallback Send OnVSync time is %llu", time_);
        cv_.notify_all();
    }

    void WaitForAnimationRunning(int timeout)
    {
        bool hasRunningAnimation = true;
        while (hasRunningAnimation) {
            hasRunningAnimation = RSGraphicTestDirector::Instance().FlushAnimation(time_);
            if (hasRunningAnimation) {
                std::unique_lock lock(mutex_);
                cv_.wait_for(lock, std::chrono::milliseconds(timeout), [&] { return ready_; });
                ready_ = false;
            }
        }
    }

    void InitStartTime()
    {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        time_ = ts.tv_sec * SEC_TO_NANOSEC + ts.tv_nsec;
    }

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    bool ready_ = false;
    int64_t time_;
};

RSGraphicTestDirector& RSGraphicTestDirector::Instance()
{
    static RSGraphicTestDirector instance;
    return instance;
}

RSGraphicTestDirector::~RSGraphicTestDirector()
{
    rootNode_->screenSurfaceNode_->RemoveFromTree();
    rsUiDirector_->SendMessages();
    sleep(1);
}

void RSGraphicTestDirector::Run()
{
    rsUiDirector_ = RSUIDirector::Create();
    rsUiDirector_->Init();

    rsUiDirector_->SetUITaskRunner([](const std::function<void()>& task, uint32_t delay) {
        if (task) {
            task();
        }
    });
    vsyncCallback_ = std::make_shared<VSyncCallback>();
    // init vsync thread
    vsyncThread_ = std::make_shared<RSGraphicTestVsync>();
    vsyncThread_->Init();
    auto func = [&](int64_t time, int64_t frameCount) {
        if (vsyncCallback_) {
            vsyncCallback_->OnVSync(time);
        }
    };
    vsyncThread_->SetVsyncCallback(func);

    screenId_ = RSInterfaces::GetInstance().GetDefaultScreenId();

    auto defaultDisplay = DisplayManager::GetInstance().GetDefaultDisplay();
    Vector4f defaultScreenBounds = {0, 0, defaultDisplay->GetWidth(), defaultDisplay->GetHeight()};
    screenBounds_ = defaultScreenBounds;

    rootNode_ = std::make_shared<RSGraphicRootNode>();
    rootNode_->screenSurfaceNode_->SetBounds(defaultScreenBounds);
    rootNode_->screenSurfaceNode_->SetFrame(defaultScreenBounds);
    rootNode_->screenSurfaceNode_->SetBackgroundColor(SCREEN_COLOR);
    rootNode_->screenSurfaceNode_->AttachToDisplay(screenId_);
    rootNode_->screenSurfaceNode_->SetPositionZ(TOP_LEVEL_Z);

    rsUiDirector_->SetRSSurfaceNode(rootNode_->screenSurfaceNode_);
    rsUiDirector_->SendMessages();
    sleep(1);

    ResetImagePath();
}

void RSGraphicTestDirector::FlushMessage()
{
    rsUiDirector_->SendMessages();
}

std::shared_ptr<Media::PixelMap> RSGraphicTestDirector::TakeScreenCaptureAndWait(int ms)
{
    auto callback = std::make_shared<TestSurfaceCaptureCallback>();
    if (!RSInterfaces::GetInstance().TakeSurfaceCaptureForUI(rootNode_->screenSurfaceNode_, callback)) {
        return nullptr;
    }

    callback->Wait(ms);
    return callback->pixelMap_;
}

void RSGraphicTestDirector::ResetImagePath()
{
    namespace fs = std::filesystem;
    const auto& path = RSParameterParse::Instance().imageSavePath;
    if (!fs::exists(path)) {
        if (!fs::create_directories(path)) {
            LOGE("RSGraphicTestDirector create dir failed %{public}s", path.c_str());
        }
    } else {
        if (!fs::is_directory(path) || !fs::is_empty(path)) {
            LOGE("RSGraphicTestDirector path is not dir or not empty %{public}s", path.c_str());
        }
    }
}

std::shared_ptr<RSGraphicRootNode> RSGraphicTestDirector::GetRootNode() const
{
    return rootNode_;
}

Vector2f RSGraphicTestDirector::GetScreenSize() const
{
    return {screenBounds_.GetWidth(), screenBounds_.GetHeight()};
}

void RSGraphicTestDirector::SetSurfaceBounds(const Vector4f& bounds)
{
    if (rootNode_->testSurfaceNode_) {
        rootNode_->testSurfaceNode_->SetBounds(bounds);
    }
}

void RSGraphicTestDirector::SetScreenSurfaceBounds(const Vector4f& bounds)
{
    if (rootNode_->screenSurfaceNode_) {
        rootNode_->screenSurfaceNode_->SetBounds(bounds);
    }
}

void RSGraphicTestDirector::SetSurfaceColor(const RSColor& color)
{
    if (rootNode_->testSurfaceNode_) {
        rootNode_->testSurfaceNode_->SetBackgroundColor(color.AsRgbaInt());
    }
}

void RSGraphicTestDirector::WaitForVSync(size_t count)
{
    if (vsyncWaiter_) {
        vsyncWaiter_->WaitForVSync(count);
    }
}

void RSGraphicTestDirector::StartRunUIAnimation()
{
    if (vsyncThread_ && vsyncCallback_) {
        vsyncThread_->Start();
        vsyncCallback_->InitStartTime();
        vsyncCallback_->WaitForAnimationRunning(WAIT_ANIMATION_SYNC_TIME_OUT);
    }
}

void RSGraphicTestDirector::StopAnimationVsyncThread()
{
    if (vsyncThread_) {
        vsyncThread_->Stop();
    }
}

bool RSGraphicTestDirector::FlushAnimation(int64_t time)
{
    RS_TRACE_NAME_FMT("RSGraphicTestDirector FlushAnimation time is %llu", time);
    rsUiDirector_->FlushAnimation(time);
    auto hasRunningAnimation = rsUiDirector_->HasUIRunningAnimation();
    rsUiDirector_->FlushModifier();
    return hasRunningAnimation;
}
} // namespace Rosen
} // namespace OHOS
