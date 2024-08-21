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

#include "rsanimationbase_fuzzer.h"

#include <securec.h>

#include "animation/rs_animation_fraction.h"
#include "animation/rs_animation_manager.h"
#include "animation/rs_animation_timing_protocol.h"
#include "animation/rs_cubic_bezier_interpolator.h"
#include "animation/rs_interpolator.h"
#include "animation/rs_render_curve_animation.h"
#include "animation/rs_render_keyframe_animation.h"
#include "animation/rs_render_path_animation.h"
#include "animation/rs_render_spring_animation.h"
#include "animation/rs_render_transition_effect.h"
#include "animation/rs_render_transition.h"
#include "animation/rs_spring_interpolator.h"
#include "animation/rs_spring_model.h"
#include "animation/rs_steps_interpolator.h"
#include "animation/rs_value_estimator.h"

namespace OHOS {
    using namespace Rosen;
    namespace {
        constexpr size_t STR_LEN = 10;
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

    void RSAnimationFractionFuzzerTest()
    {
        // get data
        float animationScale = GetData<float>();
        int64_t time = GetData<int64_t>();
        bool isInStartDelay = GetData<bool>();
        bool isFinished = GetData<bool>();
        bool isRepeatFinished = GetData<bool>();
        float fraction = GetData<float>();
        int remainTime = GetData<int>();
        ForwardDirection direction = GetData<ForwardDirection>();
        int64_t lastFrameTime = GetData<int64_t>();

        // test
        RSAnimationFraction::Init();
        RSAnimationFraction::GetAnimationScale();
        RSAnimationFraction::SetAnimationScale(animationScale);
        auto animationFraction = std::make_shared<RSAnimationFraction>();
        std::tie(fraction, isInStartDelay, isFinished, isRepeatFinished) =
            animationFraction->GetAnimationFraction(time);
        animationFraction->UpdateRemainTimeFraction(fraction, remainTime);
        animationFraction->GetStartFraction();
        animationFraction->GetEndFraction();
        animationFraction->SetDirectionAfterStart(direction);
        animationFraction->SetLastFrameTime(lastFrameTime);
    }

    void RSAnimationManagerFuzzerTest()
    {
        // get data
        AnimationId keyId = GetData<AnimationId>();
        AnimationId id = GetData<AnimationId>();
        pid_t pid = GetData<pid_t>();
        int64_t time = GetData<int64_t>();

        PropertyId propertyId = GetData<PropertyId>();
        AnimationId animId = GetData<AnimationId>();

        // test
        auto animationManager = std::make_shared<RSAnimationManager>();
        animationManager->RemoveAnimation(keyId);
        animationManager->GetAnimation(id);
        animationManager->FilterAnimationByPid(pid);
        animationManager->Animate(time, false);
        animationManager->RegisterSpringAnimation(propertyId, animId);
        animationManager->UnregisterSpringAnimation(propertyId, animId);
        animationManager->QuerySpringAnimation(propertyId);
    }

    void RSAnimationTimingProtocolFuzzerTest()
    {
        // get data
        int duration = GetData<int>();
        int startDelay = GetData<int>();
        float speed = GetData<float>();
        int repeatCount = GetData<int>();
        bool autoReverse = GetData<bool>();
        FillMode fillMode = GetData<FillMode>();
        bool isForward = GetData<bool>();

        // test
        auto animationTimeProtocol = std::make_shared<RSAnimationTimingProtocol>();
        animationTimeProtocol->SetDuration(duration);
        animationTimeProtocol->SetStartDelay(startDelay);
        animationTimeProtocol->SetSpeed(speed);
        animationTimeProtocol->SetRepeatCount(repeatCount);
        animationTimeProtocol->SetAutoReverse(autoReverse);
        animationTimeProtocol->SetFillMode(fillMode);
        animationTimeProtocol->SetDirection(isForward);
        animationTimeProtocol->GetDuration();
        animationTimeProtocol->GetStartDelay();
        animationTimeProtocol->GetSpeed();
        animationTimeProtocol->GetRepeatCount();
        animationTimeProtocol->GetAutoReverse();
        animationTimeProtocol->GetFillMode();
        animationTimeProtocol->GetDirection();
    }

    void RSCubicBezierInterpolatorFuzzerTest()
    {
        // get data
        float x1 = GetData<float>();
        float x2 = GetData<float>();
        float y1 = GetData<float>();
        float y2 = GetData<float>();
        float input = GetData<float>();
        Parcel parcel;

        // test
        auto interpolator = std::make_shared<RSCubicBezierInterpolator>(x1, y1, x2, y2);
        interpolator->Interpolate(input);
        interpolator->Marshalling(parcel);
        auto copyInterpolator =
            std::shared_ptr<RSCubicBezierInterpolator>(RSCubicBezierInterpolator::Unmarshalling(parcel));
    }

    void RSSpringInterpolatorFuzzerTest()
    {
        // get data
        float response = GetData<float>();
        float dampingRatio = GetData<float>();
        float initialVelocity = GetData<float>();
        float fraction = GetData<float>();

        // test
        auto animation = std::make_shared<RSSpringInterpolator>(response, dampingRatio, initialVelocity);
        Parcel parcel;
        animation->Marshalling(parcel);
        auto copyInterpolator = std::shared_ptr<RSSpringInterpolator>(RSSpringInterpolator::Unmarshalling(parcel));
        animation->Interpolate(fraction);
    }

    void RSStepsInterpolatorFuzzerTest()
    {
        // get data
        int32_t steps = GetData<int32_t>();
        StepsCurvePosition position = GetData<StepsCurvePosition>();
        float fraction = GetData<float>();

        // test
        auto animation = std::make_shared<RSStepsInterpolator>(steps, position);
        Parcel parcel;
        animation->Marshalling(parcel);
        auto copyInterpolator = std::shared_ptr<RSStepsInterpolator>(RSStepsInterpolator::Unmarshalling(parcel));
        animation->Interpolate(fraction);
        animation->InterpolateImpl(fraction);
        animation->GetType();
    }

    void RSCurveValueEstimatorFuzzerTest()
    {
        // get data
        bool isAdditive = GetData<bool>();
        float fraction = GetData<float>();
        int32_t steps = GetData<int32_t>();
        int duration = GetData<int>();
        StepsCurvePosition position = GetData<StepsCurvePosition>();
        auto property = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto startValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto endValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto lastValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());

        // test
        auto curveValueEstimator = std::make_shared<RSCurveValueEstimator<float>>();
        curveValueEstimator->InitCurveAnimationValue(property, startValue, endValue, lastValue);
        curveValueEstimator->UpdateAnimationValue(fraction, isAdditive);
        curveValueEstimator->GetAnimationValue(fraction, isAdditive);
        auto interpolator = std::make_shared<RSStepsInterpolator>(steps, position);
        curveValueEstimator->EstimateFraction(interpolator);
        curveValueEstimator->EstimateFraction(interpolator, fraction, duration);
    }

    void RSKeyframeValueEstimatorFuzzerTest()
    {
        // get data
        bool isAdditive = GetData<bool>();
        float fraction = GetData<float>();
        int32_t steps = GetData<int32_t>();
        StepsCurvePosition position = GetData<StepsCurvePosition>();
        auto property = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto startValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto endValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto lastValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        std::vector<std::tuple<float, std::shared_ptr<RSRenderPropertyBase>, std::shared_ptr<RSInterpolator>>>
            keyframes;
        std::vector<std::tuple<float, float, std::shared_ptr<RSRenderPropertyBase>, std::shared_ptr<RSInterpolator>>>
            durationKeyframes;

        // test
        auto keyFrameValueEstimator = std::make_shared<RSKeyframeValueEstimator<float>>();
        auto interpolator = std::make_shared<RSStepsInterpolator>(steps, position);
        keyframes.push_back({ fraction, property, interpolator });
        durationKeyframes.push_back({ fraction, fraction, property, interpolator });
        keyFrameValueEstimator->InitKeyframeAnimationValue(property, keyframes, lastValue);
        keyFrameValueEstimator->InitDurationKeyframeAnimationValue(property, durationKeyframes, lastValue);
        keyFrameValueEstimator->UpdateAnimationValue(fraction, isAdditive);
        keyFrameValueEstimator->GetAnimationValue(fraction, isAdditive);
        keyFrameValueEstimator->GetDurationKeyframeAnimationValue(fraction, isAdditive);
    }

    void RSSpringValueEstimatorFuzzerTest()
    {
        // get data
        bool isAdditive = GetData<bool>();
        auto property = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto startValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto endValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto lastValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        float response = GetData<float>();
        float dampingRatio = GetData<float>();
        float time = GetData<float>();

        // test
        auto springBaseValueEstimator = std::make_shared<RSSpringValueEstimatorBase>();
        springBaseValueEstimator->SetResponse(response);
        springBaseValueEstimator->SetDampingRatio(dampingRatio);
        springBaseValueEstimator->GetResponse();
        springBaseValueEstimator->GetDampingRatio();
        springBaseValueEstimator->SetInitialVelocity(property);
        springBaseValueEstimator->InitRSSpringValueEstimator(property, startValue, endValue, lastValue);
        springBaseValueEstimator->UpdateStartValueAndLastValue(startValue, lastValue);
        springBaseValueEstimator->UpdateAnimationValue(time, isAdditive);
        springBaseValueEstimator->GetPropertyVelocity(time);
        springBaseValueEstimator->UpdateDuration();
        springBaseValueEstimator->UpdateSpringParameters();

        auto springValueEstimator = std::make_shared<RSSpringValueEstimator<float>>();
        springValueEstimator->InitSpringModel();
        springValueEstimator->SetResponse(response);
        springValueEstimator->SetDampingRatio(dampingRatio);
        springValueEstimator->GetResponse();
        springValueEstimator->GetDampingRatio();
        springValueEstimator->SetInitialVelocity(property);
        springValueEstimator->InitRSSpringValueEstimator(property, startValue, endValue, lastValue);
        springValueEstimator->UpdateStartValueAndLastValue(startValue, lastValue);
        springValueEstimator->UpdateAnimationValue(time, isAdditive);
        springValueEstimator->GetAnimationValue(time, isAdditive);
        springValueEstimator->GetAnimationProperty();
        springValueEstimator->GetPropertyVelocity(time);
        springValueEstimator->UpdateDuration();
        springValueEstimator->UpdateSpringParameters();
    }

    void RSSpringModelFuzzerTest()
    {
        // get data
        float initialOffset = GetData<float>();
        float initialVelocity = GetData<float>();
        float response = GetData<float>();
        float dampingRatio = GetData<float>();
        float minimumAmplitude = GetData<float>();
        double time = GetData<double>();

        // test
        std::make_shared<RSSpringModel<float>>();
        auto model1 = std::make_shared<RSSpringModel<float>>(
            response, dampingRatio, initialOffset, initialVelocity, minimumAmplitude);
        model1->CalculateDisplacement(time);
        model1->EstimateDuration();
    }

    void RSRenderTransitionFuzzerTest()
    {
        // get data
        AnimationId animationId = GetData<AnimationId>();

        bool isTransitionIn = GetData<bool>();
        std::string str = GetStringFromData(STR_LEN);
        int32_t steps = GetData<int32_t>();
        StepsCurvePosition position = GetData<StepsCurvePosition>();
        float alpha = GetData<float>();

        // test
        auto interpolator = std::make_shared<RSStepsInterpolator>(steps, position);
        std::shared_ptr<RSRenderTransitionEffect> child = std::make_shared<RSTransitionFade>(alpha);
        std::vector<std::shared_ptr<RSRenderTransitionEffect>> vec = { child };
        auto renderTransition = std::make_shared<RSRenderTransition>(animationId, vec, isTransitionIn);
        renderTransition->DumpAnimationType(str);
        renderTransition->SetInterpolator(interpolator);
        Parcel parcel;
        renderTransition->Marshalling(parcel);
        auto copyRenderTransition = std::shared_ptr<RSRenderTransition>(RSRenderTransition::Unmarshalling(parcel));
    }

    void RSRenderTransitionEffectFuzzerTest()
    {
        // get data
        float scaleX = GetData<float>();
        float scaleY = GetData<float>();
        float scaleZ = GetData<float>();
        float dx = GetData<float>();
        float dy = GetData<float>();
        float dz = GetData<float>();
        float radian = GetData<float>();
        float translateX = GetData<float>();
        float translateY = GetData<float>();
        float translateZ = GetData<float>();
        float alpha = GetData<float>();
        float fraction = GetData<float>();
        auto property = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto startValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto endValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        Parcel parcel;

        // test
        auto transitionFade = std::make_shared<RSTransitionFade>(alpha);
        transitionFade->UpdateFraction(fraction);
        transitionFade->Marshalling(parcel);
        auto copyTransitionFade =
            std::shared_ptr<RSRenderTransitionEffect>(RSRenderTransitionEffect::Unmarshalling(parcel));

        auto transitionScale = std::make_shared<RSTransitionScale>(scaleX, scaleY, scaleZ);
        transitionScale->UpdateFraction(fraction);
        transitionScale->Marshalling(parcel);
        auto copyTransitionScale = std::shared_ptr<RSRenderTransitionEffect>(RSTransitionScale::Unmarshalling(parcel));

        auto transitionTranslate = std::make_shared<RSTransitionTranslate>(translateX, translateY, translateZ);
        transitionTranslate->UpdateFraction(fraction);
        transitionTranslate->Marshalling(parcel);
        auto copyTransitionTranslate =
            std::shared_ptr<RSRenderTransitionEffect>(RSTransitionTranslate::Unmarshalling(parcel));

        auto transitionRotate = std::make_shared<RSTransitionRotate>(dx, dy, dz, radian);
        transitionRotate->UpdateFraction(fraction);
        transitionRotate->Marshalling(parcel);
        auto copyTransitionRotate =
            std::shared_ptr<RSRenderTransitionEffect>(RSTransitionRotate::Unmarshalling(parcel));

        auto transitionCustom = std::make_shared<RSTransitionCustom>(property, startValue, endValue);
        transitionCustom->UpdateFraction(fraction);
    }

    void RSRenderSpringAnimationFuzzerTest()
    {
        // get data
        float response = GetData<float>();
        float dampingRatio = GetData<float>();
        float blendDuration = GetData<float>();
        float zeroThreshold = GetData<float>();
        AnimationId animationId = GetData<AnimationId>();
        PropertyId propertyId = GetData<PropertyId>();
        auto originValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto startValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto endValue = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        auto velocity = std::make_shared<RSRenderAnimatableProperty<float>>(GetData<float>());
        std::string str = GetStringFromData(STR_LEN);

        // test
        std::shared_ptr<RSRenderCurveAnimation> animation =
            std::make_shared<RSRenderCurveAnimation>(animationId, propertyId, originValue, startValue, endValue);
        auto springAnimation =
            std::make_shared<RSRenderSpringAnimation>(animationId, propertyId, originValue, startValue, endValue);
        springAnimation->DumpAnimationType(str);
        springAnimation->SetSpringParameters(response, dampingRatio, blendDuration);
        springAnimation->SetZeroThreshold(zeroThreshold);
        springAnimation->SetInitialVelocity(velocity);
        springAnimation->InheritSpringAnimation(animation);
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

        RSAnimationFractionFuzzerTest();
        RSAnimationManagerFuzzerTest();
        RSAnimationTimingProtocolFuzzerTest();
        RSCubicBezierInterpolatorFuzzerTest();
        RSSpringInterpolatorFuzzerTest();
        RSStepsInterpolatorFuzzerTest();
        RSCurveValueEstimatorFuzzerTest();
        RSKeyframeValueEstimatorFuzzerTest();
        RSSpringValueEstimatorFuzzerTest();
        RSSpringModelFuzzerTest();
        RSRenderTransitionFuzzerTest();
        RSRenderTransitionEffectFuzzerTest();
        RSRenderSpringAnimationFuzzerTest();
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

