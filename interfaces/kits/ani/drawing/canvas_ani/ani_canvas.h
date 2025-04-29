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

#ifndef OHOS_ROSEN_ANI_CANVAS_H
#define OHOS_ROSEN_ANI_CANVAS_H

#include "ani_drawing_utils.h"

#include "draw/canvas.h"
#include "pixel_map_ani.h"

namespace OHOS::Rosen {
namespace Drawing {
class AniCanvas final {
public:
    AniCanvas() = default;
    explicit AniCanvas(Canvas& canvas, bool owned = false) : canvas_(canvas), owned_(owned) {};
    ~AniCanvas() = default;

    static ani_status AniInit(ani_env *env);

    static void Constructor(ani_env* env, ani_object obj, ani_object aniPixelmapObj);
    // static void ConstructorBrush(ani_env* env, ani_object obj, ani_object aniBrushObj);

    static void AttachBrush(ani_env* env, ani_object obj, ani_object aniBrushObj);
    static void Restore(ani_env* env, ani_object obj);
    static void DetachBrush(ani_env* env, ani_object obj);
    static void Rotate(ani_env* env, ani_object obj, ani_double degrees, ani_double sx, ani_double sy);

    Canvas& GetCanvas();

private:
    Canvas canvas_;
    bool owned_ = false;
    std::shared_ptr<Media::PixelMap> mPixelMap_ = nullptr;
};
} // namespace Drawing
} // namespace OHOS::Rosen
#endif // OHOS_ROSEN_ANI_CANVAS_H