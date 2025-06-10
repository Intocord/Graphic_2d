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

#include "render/rs_render_mask_base.h"

namespace OHOS {
namespace Rosen {

bool RSNGRenderMaskBase::OnMarshalling(Parcel& parcel) const
{
    return true;
}

bool RSNGRenderMaskBase::OnUnmarshalling(Parcel& parcel)
{
    return true;
}

void RSNGRenderMaskBase::OnAttach(const std::shared_ptr<RSRenderNode>& node)
{
}

void RSNGRenderMaskBase::OnDetach(const std::shared_ptr<RSRenderNode>& node)
{
}

void RSNGRenderMaskBase::OnSetModifierType(RSModifierType inType)
{
}

size_t RSNGRenderMaskBase::GetEffectCount() const
{
    size_t count = 1;
    auto current = nextEffect_;
    while (current && count < EFFECTS_COUNT_LIMIT_DEFAULT) {
        count++;
        current = current->nextEffect_;
    }
    if (count >= EFFECTS_COUNT_LIMIT_DEFAULT) {
        ROSEN_LOGW("RSNGRenderMaskBase: GetEffectCount exceeded the limit count");
    }
    return count;
}

void RSNGRenderMaskBase::SetNextEffect(const std::shared_ptr<RSNGRenderMaskBase>& nextEffect)
{
    nextEffect_ = nextEffect;
}

} // namespace Rosen
} // namespace OHOS
