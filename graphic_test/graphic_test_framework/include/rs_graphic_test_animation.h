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

#ifndef RS_GRAPHIC_TEST_ANIMATION_H
#define RS_GRAPHIC_TEST_ANIMATION_H

#include "rs_graphic_test.h"

#include "modifier/rs_extended_modifier.h"
#include "modifier/rs_modifier.h"

namespace OHOS {
namespace Rosen {
class AnimationCustomModifier : public OHOS::Rosen::RSContentStyleModifier {
public:
    ~AnimationCustomModifier() = default;

    void Draw(OHOS::Rosen::RSDrawingContext& context) const;
    void SetPosition(float position);
    // Set the horizontal pixel unit of an animation graph
    void SetTimeInterval(float timeInterval);

    void DrawAfterAnimationFinish();
private:
    std::shared_ptr<OHOS::Rosen::RSAnimatableProperty<float>> position_;
    float timeInterval_ = 1.0f;
    mutable std::vector<float> positionVec_ = {};
    mutable bool isAnimationFinishDraw_ = false;
};
} // namespace Rosen
} // namespace OHOS

#endif