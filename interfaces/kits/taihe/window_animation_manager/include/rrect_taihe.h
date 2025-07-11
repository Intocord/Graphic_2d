/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#ifndef INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_MANAGER_INCLUDE_RRECT_TAIHE_H
#define INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_MANAGER_INCLUDE_RRECT_TAIHE_H

#include <common/rs_rect.h>

#include "ohos.animation.windowAnimationManager.impl.hpp"
#include "ohos.animation.windowAnimationManager.proj.hpp"
#include "taihe/runtime.hpp"

namespace OHOS {
namespace Rosen {

class RRectImpl {
public:
    RRectImpl() {}

    float GetLeft()
    {
        return rrect_.rect_.left_;
    }

    void SetLeft(float left)
    {
        rrect_.rect_.left_ = left;
    }

    float GetTop()
    {
        return rrect_.rect_.top_;
    }

    void SetTop(float top)
    {
        rrect_.rect_.left_ = top;
    }

    float GetWidth()
    {
        return rrect_.rect_.width_;
    }

    void SetWidth(float width)
    {
        rrect_.rect_.width_ = width;
    }

    float GetHeight()
    {
        return rrect_.rect_.height_;
    }

    void SetHeight(float height)
    {
        rrect_.rect_.height_ = height;
    }

    float GetRadius()
    {
        return rrect_.radius_[0].x_;
    }

    void SetRadius(float radius)
    {
        rrect_.radius_[0].x_ = radius;
    }

private:
    OHOS::Rosen::RRect rrect_;
};

} // namespace Rosen
} // namespace OHOS

#endif // INTERFACES_KITS_TAIHE_WINDOW_ANIMATION_MANAGER_INCLUDE_RRECT_TAIHE_H