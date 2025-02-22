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
#ifndef RENDER_SERVICE_BASE_CORE_RENDER_RS_LIGHT_BLUR_H
#define RENDER_SERVICE_BASE_CORE_RENDER_RS_LIGHT_BLUR_H

#include "common/rs_macros.h"
#include "draw/brush.h"
#include "draw/canvas.h"
#include "utils/matrix.h"
#include "utils/rect.h"
namespace OHOS {
namespace Rosen {
struct LightBlurParameter {
    Drawing::Rect src;
    Drawing::Rect dst;
    Drawing::Brush brush;
};

class RSB_EXPORT LightBlurFilter {
public:
    ~LightBlurFilter() = default;
    bool ApplyLightBlur(Drawing::Canvas& canvas, const std::shared_ptr<Drawing::Image>& image,
        const LightBlurParameter& param) const;
    static const LightBlurFilter& GetLightBlurFilter()
    {
        static LightBlurFilter filter;
        return filter;
    }
    static bool GetLightBlurEnable();
private:
    LightBlurFilter() = default;
};
}

}

#endif // RENDER_SERVICE_BASE_CORE_RENDER_RS_LIGHT_BLUR_H