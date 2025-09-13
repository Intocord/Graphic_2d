/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_GAMUT_COLLECTOR_H
#define RENDER_SERVICE_GAMUT_COLLECTOR_H

#include <climits>
#include <functional>
#include <limits>
#include <memory>
#include <tuple>
#include <queue>
#include "surface_type.h"

namespace OHOS {
namespace Rosen {
class OcclusionNode;
class RSCommand;
class RSDirtyReginManager;
class RSOcclusionHandler;
class RSSurfaceHandler;
class GamutCollector {
public:
    GamutCollector() = default;
    ~GamutCollector() = default;
    static void IncreaseInner(GraphicColorGamut gamut, int& bt200, int& p3);
    static void DecreaseInner(GraphicColorGamut gamut, int& bt200, int& p3);
    void IncreaseGamutCount(GraphicColorGamut gamut);
    void DecreaseGamutCount(GraphicColorGamut gamut);
    void IncreaseSurfaceGamutCount(GraphicColorGamut gamut);
    void DecreaseSurfaceGamutCount(GraphicColorGamut gamut);
    void IncreaseResourceGamutCount(GraphicColorGamut gamut);
    void DecreaseResourceGamutCount(GraphicColorGamut gamut);
    GraphicColorGamut GetCurGamut() const;
    GraphicColorGamut GetFirstLevelNodeGamut() const;
    static GraphicColorGamut MapGamutToStandard(GraphicColorGamut gamut);
    static GraphicColorGamut DetermineGamutStandard(int bt2020Num, int p3Num);
    uint32_t GetBt2020Num() const;
    uint32_t GetP3Num() const;

private:
    int bt2020Num_ = 0;
    int p3Num_ = 0;
    int firstLevelNodeBt2020SurfaceNum_ = 0;
    int firstLevelNodeP3SurfaceNum_ = 0;
    int firstLevelNodeBt2020ResourceNum_ = 0;
    int firstLevelNodeP3ResourceNum_ = 0;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_GAMUT_COLLECTOR_H