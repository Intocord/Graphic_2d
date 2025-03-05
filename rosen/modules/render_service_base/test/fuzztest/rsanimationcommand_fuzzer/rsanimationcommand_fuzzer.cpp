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

#include "rsanimationcommand_fuzzer.h"

#include <securec.h>

#include "command/rs_animation_command.h"
#include "pipeline/rs_render_node_gc.h"
#include "pipeline/rs_render_node_map.h"
#include "pipeline/rs_surface_buffer_callback_manager.h"
#include "pipeline/rs_draw_cmd.h"
#include "pipeline/rs_surface_handle.h"
#include "pipeline/sk_resource_manager.h"

namespace OHOS {
    using namespace Rosen;
    namespace {
        const uint8_t* data_ = nullptr;
        size_t size_ = 0;
        size_t pos;
    }

    /*
    * describe: get data from outside untrusted data(data_) which size is according to sizeof(T)
    * tips: only support basic type
    */
    template<class T>
    T GetData()
    {
        T object {};
        size_t objectSize = sizeof(object);
        if (data_ == nullptr || objectSize > size_ - pos) {
            return object;
        }
        errno_t ret = memcpy_s(&object, objectSize, data_ + pos, objectSize);
        if (ret != EOK) {
            return {};
        }
        pos += objectSize;
        return object;
    }

    /*
    * get a string from data_
    */
    std::string GetStringFromData(int strlen)
    {
        char cstr[strlen];
        cstr[strlen - 1] = '\0';
        for (int i = 0; i < strlen - 1; i++) {
            cstr[i] = GetData<char>();
        }
        std::string str(cstr);
        return str;
    }

    void CreateAnimationFuzzerTest()
    {
        // get data
        RSContext context;
        NodeId targetId = GetData<NodeId>();
        AnimationId animId = GetData<AnimationId>();
        AnimationCallbackEvent event = GetData<AnimationCallbackEvent>();
        uint64_t token = GetData<uint64_t>();
        PropertyId propertyId = GetData<PropertyId>();

        // AnimationCallBack
        auto callback = [](NodeId nodeId, AnimationId animId, uint64_t token, AnimationCallbackEvent event) {};
        AnimationCommandHelper::SetAnimationCallbackProcessor(callback);
        AnimationCommandHelper::AnimationCallback(context, targetId, animId, token, event);

        // test
        std::shared_ptr<RSRenderAnimation> animation = nullptr;
        AnimationCommandHelper::CreateAnimation(context, targetId, animation);

        animation = std::make_shared<RSRenderAnimation>();
        AnimationCommandHelper::CreateAnimation(context, targetId, animation);
        AnimationCommandHelper::CancelAnimation(context, targetId, propertyId);

        std::shared_ptr<RSBaseRenderNode> node = std::make_shared<RSBaseRenderNode>(targetId);
        context.GetMutableNodeMap().RegisterRenderNode(node);
        AnimationCommandHelper::CreateAnimation(context, targetId, animation);
        AnimationCommandHelper::CancelAnimation(context, targetId, propertyId);

        auto property = std::shared_ptr<RSRenderProperty<Drawing::Matrix>>();
        auto modifier = std::make_shared<RSGeometryTransRenderModifier>(property);
        node->modifiers_[propertyId] = modifier;
        AnimationCommandHelper::CreateAnimation(context, targetId, animation);
    }

    void CreateParticleAnimationFuzzerTest()
    {
        // get data
        RSContext context;
        NodeId targetId = GetData<NodeId>();

        // test
        AnimationCommandHelper::CreateParticleAnimation(context, targetId, nullptr);
        std::shared_ptr<RSRenderParticleAnimation> particleAnimation = std::make_shared<RSRenderParticleAnimation>();
        AnimationCommandHelper::CreateParticleAnimation(context, targetId, particleAnimation);
        std::shared_ptr<RSBaseRenderNode> node = std::make_shared<RSBaseRenderNode>(targetId);
        context.GetMutableNodeMap().RegisterRenderNode(node);
        AnimationCommandHelper::CreateParticleAnimation(context, targetId, particleAnimation);
    }

    void InteractiveAnimatiorFuzzerTest()
    {
        // get data
        RSContext context;
        NodeId targetId = GetData<NodeId>();
        AnimationId animationId = GetData<NodeId>();
        InteractiveImplictAnimatorId animatorId = GetData<InteractiveImplictAnimatorId>();
        float fraction = GetData<float>();
        bool isImmediately = GetData<bool>();
        RSInteractiveAnimationPosition position = GetData<RSInteractiveAnimationPosition>();
        std::vector<std::pair<NodeId, AnimationId>> animations;
        animations.emplace_back(targetId, animationId);

        AnimationCommandHelper::DestoryInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::InteractiveAnimatorAddAnimations(context, animatorId, animations);
        AnimationCommandHelper::PauseInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::ContinueInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::FinishInteractiveAnimator(context, animatorId, position);
        AnimationCommandHelper::ReverseInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::SetFractionInteractiveAnimator(context, animatorId, fraction);

        AnimationCommandHelper::CreateInteractiveAnimator(context, targetId, animations, isImmediately);
        AnimationCommandHelper::InteractiveAnimatorAddAnimations(context, animatorId, animations);
        AnimationCommandHelper::PauseInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::ContinueInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::FinishInteractiveAnimator(context, animatorId, position);
        AnimationCommandHelper::ReverseInteractiveAnimator(context, animatorId);
        AnimationCommandHelper::SetFractionInteractiveAnimator(context, animatorId, fraction);
        AnimationCommandHelper::DestoryInteractiveAnimator(context, animatorId);
    }

    void CreateRsContextFuzzerTest()
    {
        RsContext context;
        NodeId targetId = GetData<NodeId>();
        context.UnregisterAnimatingRenderNode(targetId);

        context.HasActiveNode(nullptr);

        std::shared_ptr<RsRenderNode> node = std::make_shared<RSBaseRenderNode>(targetId);
        context.HasActiveNode(node);

        context.SetClearMoment(context.GetClearMoment());
        context.MarkNeedPurge(context.GetClearMoment(), RSContext::PurgeType::GENTLY);
    }

    void CreateRsRenderFrameRateFuzzerTest()
    {
        Rosen::RSRenderFrameRateLinker::ObserverType observer = nullptr;
        std::shared_ptr<RSRenderFrameRateLinker> node = std::make_shared<RSRenderFrameRateLinker>(observer);
        std::shared_ptr<RSRenderFrameRateLinker> node1 = std::make_shared<RSRenderFrameRateLinker>(observer);
        std::shared_ptr<RSRenderFrameRateLinker> node2 = node;
        node2 = node1;
        std::shared_ptr<RSRenderFrameRateLinker> node3 = std::move(node);
    }

    void CreateRsRenderNodeGcFuzzerTest()
    {
        NodeId targetId = GetData<NodeId>();
        std::shared_ptr<RsRenderNode> node = std::make_shared<RSBaseRenderNode>(targetId);
        OHOS::Rosen::RSRenderNodeGC::Instance().AddToOffTreeNodeBucket(node);
        NodeId targetId1 = GetData<NodeId>();
        std::shared_ptr<RsRenderNode> node1 = std::make_shared<RSBaseRenderNode>(targetId1);
        OHOS::Rosen::RSRenderNodeGC::Instance().AddToOffTreeNodeBucket(node1);

        OHOS::Rosen::RSRenderNodeGC::Instance().IsBucketQueueEmpty();
        OHOS::Rosen::RSRenderNodeGC::Instance().ReleaseNodeBucket();
        OHOS::Rosen::RSRenderNodeGC::Instance().ReleaseDrawableMemory();
        OHOS::Rosen::RSRenderNodeGC::Instance().ReleaseOffTreeNodeBucket();
        OHOS::Rosen::RSRenderNodeGC::Instance().ReleaseFromTree();
        OHOS::Rosen::RSRenderNodeGC::Instance().JudgeGCLevel(30);
        OHOS::Rosen::RSRenderNodeGC::Instance().JudgeGCLevel(100);
        OHOS::Rosen::RSRenderNodeGC::Instance().JudgeGCLevel(700);
    }

    void CreateRsRenderNodeMapFuzzerTest()
    {
        std::shared_ptr<RsRenderNodeMap> nodeMap = std::make_shared<RSRenderNodeMap>();
        nodeMap->GetSize();
        NodeId targetId = GetData<NodeId>();
        nodeMap->IsUIExtensionSurfaceNode(targetId);
        nodeMap->RemoveUIExtensionSurfaceNode(nullptr);
        nodeMap->EraseSelfDrawingNodeOfProcess(targetId);
        nodeMap->MoveRenderNodeMap(nullptr, 1);
        std::shared_ptr<std::unordered_map<NodeId, std::shared_ptr<RSBaseRenderNode>>> subRenderNodeMap;
        nodeMap->MoveRenderNodeMap(subRenderNodeMap, 2);

        nodeMap->TraversalNodesByPid(1, [](const std::shared_ptr<RSCanvaDrawingRenderNode>& node) {
            if (node == nullptr) {
                return;
            }
        });

        nodeMap->TraverseCanvasDrawingNodes([](const std::shared_ptr<RSCanvaDrawingRenderNode>& node) {
            if (node == nullptr) {
                return;
            }
        });

        nodeMap->TraverseSurfaceNodes([](const std::shared_ptr<RSSurfaceRenderNode>& node) {
            if (node == nullptr) {
                return;
            }
        });

        nodeMap->TraverseSurfaceBreakOnCondition([](const std::shared_ptr<RSSurfaceRenderNode>& node) {
            if (node == nullptr) {
                return false;
            }

            return true;
        });

        NodeId targetId1 = GetData<NodeId>();
        nodeMap->AddOffTreeNode(targetId1);
        NodeId targetId2 = GetData<NodeId>();
        nodeMap->RemoveOffTreeNode(targetId2);
        nodeMap->GetAndClearPurgeableNodeIds();
        nodeMap->GetSelfDrawingNodeInProcess(1);
        nodeMap->GetSelfDrawSurfaceNameByPid(1);
    }

    void CreateRsRenderNodeMapFuzzerTest()
    {
        RSSurfaceBufferCallbackManager::Instance().SetRunPolicy([](auto task) {
            return;
        });
        NodeId targetId = GetData<NodeId>();
        RSSurfaceBufferCallbackManager::Instance().SetReleaseFenceForVulkan(1, targetId);
        RSSurfaceBufferCallbackManager::Instance().GetSurfaceBufferCallbackSize();
        OHOS::Rosen::Drawing::DrawSurfaceBufferFinishCbData data;
        RSSurfaceBufferCallbackManager::Instance().EnqueueSurfaceBufferId(data);
        RSSurfaceBufferCallbackManager::Instance().RequestNextVSync();
        RSSurfaceBufferCallbackManager::Instance().OnFinish(data);

        OHOS::Rosen::Drawing::DrawSurfaceBufferAfterAcquireCbData data1;
        RSSurfaceBufferCallbackManager::Instance().OnAfterAcquireBuffer(data1);
        std::vector<uint32_t> bufferIdVec{1};
        RSSurfaceBufferCallbackManager::Instance().SerializaBufferIdVec(bufferIdVec);
        RSSurfaceBufferCallbackManager::Instance().RunSurfaceBufferCallback();
        RSSurfaceBufferCallbackManager::Instance().RunSurfaceBufferSubCallbackForVulkan(targetId);
    }

    void CreateRsSurfaceHandleFuzzerTest()
    {
        NodeId targetId = GetData<NodeId>();
        std::shared_ptr<RsSurfaceHandler> surfaceHandler = std::make_shared<RsSurfaceHandler>(targetId);
        surfaceHandler->IncreaseAvailableBuffer();
        surfaceHandler->ReduceAvailableBuffer();
        surfaceHandler->SetGlobalZOrder(1.f);
        surfaceHandler->GetGlobalZOrder();
        OHOS::Rosen::RsSurfaceHandler::SurfaceBufferEntry buffer;
        surfaceHandler->ConsumeAndUpdateBuffer(buffer);
        surfaceHandler->ConsumeAndUpdateBufferInner(buffer);
    }

    void CreateSkResourceManagerFuzzerTest()
    {
        SKResourceManager::Instance().DeleteSharedTextureContext(nullptr);
        std::list<std::shared_ptr<Drawing::Surface>> list;
        SKResourceManager::Instance().HaveReleaseableResourceCheck(list);
    }

    bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
    {
        if (data == nullptr) {
            return false;
        }
        // initialize
        data_ = data;
        size_ = size;
        pos = 0;
        CreateAnimationFuzzerTest();
        CreateParticleAnimationFuzzerTest();
        InteractiveAnimatiorFuzzerTest();
        CreateRsContextFuzzerTest();
        CreateRsRenderFrameRateFuzzerTest();
        CreateRsRenderNodeGcFuzzerTest();
        CreateRsRenderNodeMapFuzzerTest();
        CreateRsRenderNodeMapFuzzerTest();
        CreateRsSurfaceHandleFuzzerTest();
        CreateSkResourceManagerFuzzerTest();
        return true;
    }
}

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}

