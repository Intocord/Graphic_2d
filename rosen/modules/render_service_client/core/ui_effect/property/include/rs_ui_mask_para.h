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

#ifndef ROSEN_ENGINE_CORE_RENDER_MASK_PROPERTY_H
#define ROSEN_ENGINE_CORE_RENDER_MASK_PROPERTY_H

#include "ui_effect/mask/include/mask_para.h"
#include "ui_effect/property/include/rs_ui_filter_para_base.h"

namespace OHOS {
namespace Rosen {

class RSB_EXPORT RSUIMaskPara : public RSUIFilterParaBase {
public:
    RSUIMaskPara(RSUIFilterType type) : RSUIFilterParaBase(type) {}
    virtual ~RSUIMaskPara() = default;

    // 比较两个filter对象是否结构相同
    virtual bool Equals(const std::share_ptr<RSUIFilterParaBase>& other);

    virtual void SetProperty(const std::share_ptr<RSUIFilterParaBase>& other) {}

    virtual void SetPara(const std::share_ptr<MaskPara>& para) {}

    std::shared_ptr<RSRenderMaskPara> CreateMaskRenderProperty(RSUIFilterTpye type);
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_ENGINE_CORE_RENDER_MASK_PROPERTY_H