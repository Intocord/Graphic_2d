/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "cj_visual_effect.h"

namespace OHOS {
namespace Rosen {
    using namespace UIEffect;
    CJVisualEffect::CJVisualEffect(int32_t *errcode)
    {
        VisualEffect* effectObj = new(std::nothrow) VisualEffect();
        int32_t CJ_ERR_NULL_PTR = -2;
        if (effectObj == nullptr) {
            *errcode = CJ_ERR_NULL_PTR;
            UIEFFECT_LOG_E("CJVisualEffect CreateEffect effectObj is nullptr");
            return;
        }
        m_EffectObj = effectObj;
    }

}
}