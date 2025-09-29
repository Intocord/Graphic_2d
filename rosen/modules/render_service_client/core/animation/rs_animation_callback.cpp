/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include "animation/rs_animation_callback.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"
#include "rs_animation_callback.h"
#include "sandbox_utils.h"
#include "ui/rs_ui_context.h"

namespace OHOS {
namespace Rosen {
AnimationCallbackId AnimationCallback::GenerateId()
{ 
    static pid_t pid_ = GetRealPid();
    static std::atomic<uint32_t> currentId_ = 0;

    auto currentId = currentId_.fetch_add(1, std::memory_order_relaxed);
    if (currentId == UINT32_MAX) {
        ROSEN_LOGE("AnimationCallback Id overflow");
    }

    // concat two 32-bit numbers to one 64-bit number
    return ((AnimationCallbackId)pid_ << 32) | (currentId);
}

AnimationCallback::AnimationCallback(const std::function<void()>&& callback)
    : callback_(std::move(callback)), id_(GenerateId())
{
    RS_TRACE_NAME_FMT("AnimationCallback AnimationCallback Id:%" PRIu64 "", id_);
}

AnimationCallback::~AnimationCallback()
{
    RS_TRACE_NAME_FMT("~AnimationCallback AnimationCallback Id:%" PRIu64 "", id_);
    if (callback_ != nullptr) {
        callback_();
    }
}

AnimationFinishCallback::AnimationFinishCallback(
    std::function<void()> callback, Rosen::FinishCallbackType finishCallbackType)
    : AnimationCallback(std::move(callback)), finishCallbackType_(finishCallbackType)
{}

bool AnimationFinishCallback::IsValid()
{
    return callback_ != nullptr;
}

void AnimationFinishCallback::Execute()
{
    if (callback_ != nullptr) {
        callback_();
        // avoid callback_ being called repeatedly.
        callback_ = nullptr;
    }
}

void AnimationFinishCallback::EnsureExecute()
{
    if (callback_ != nullptr) {
        callback_();
        // avoid callback_ being called repeatedly.
        callback_ = nullptr;
        RemoveAnimations();
    }
}

void AnimationFinishCallback::RemoveAnimations()
{
    auto rsUIContext = rsUIContext_.lock();
    if (!rsUIContext) {
        ROSEN_LOGE(
            "AnimationFinishCallback::RemoveAnimations failed: rsUIContext is nullptr, id=%{public}" PRIu64 "", id_);
        return;
    }
    for (const auto& nodeId : relatedNodeIds_) {
        auto target = rsUIContext->GetNodeMap().GetNode<RSNode>(nodeId);
        if (target != nullptr) {
            target->RemoveAnimationByAnimationCallbackId(id_);
        }
    }
    rsUIContext->RemoveAnimationByAnimationCallbackId(id_);
}

void AnimationRepeatCallback::Execute()
{
    if (callback_ != nullptr) {
        callback_();
    }
}

InteractiveAnimatorFinishCallback::InteractiveAnimatorFinishCallback(
    std::function<void()> callback) : AnimationCallback(std::move(callback))
{}
} // namespace Rosen
} // namespace OHOS
