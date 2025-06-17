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
#ifndef RENDER_WATER_RIPPLE_UI_FILTER_H
#define RENDER_WATER_RIPPLE_UI_FILTER_H
#include "ui_effect/property/include/rs_ui_filter_para_base.h"

#include "render/rs_render_water_ripple_filter.h"

namespace OHOS {
namespace Rosen {

class RSWaterRippleFilterPara : public RSUIFilterParaBase {
public:
    RSWaterRippleFilterPara() : RSUIFilterParaBase(RSUIFilterType::WATER_RIPPLE) {}
    virtual ~RSWaterRippleFilterPara() = default;

    virtual bool Equals(const std::shared_ptr<RSUIFilterParaBase>& other) override;

    virtual void SetProperty(const std::shared_ptr<RSUIFilterParaBase>& other) override;

    void SetWaterRippleFilterPara(std::shared_ptr<WaterRipplePara>& waterRipplePara);

    void SetProgress(float progress);

    void SetRSWaterRipplePara(const RSWaterRipplePara& para);

    virtual std::shared_ptr<RSRenderFilterParaBase> CreateRSRenderFilter() override;

    void Dump(std::string& out) const override;
};
} // namespace Rosen
} // namespace OHOS
#endif // RENDER_WATER_RIPPLE_UI_FILTER_H