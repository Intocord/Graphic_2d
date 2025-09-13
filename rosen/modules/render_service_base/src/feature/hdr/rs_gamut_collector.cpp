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

#include "feature/hdr/rs_gamut_collector.h"
#include "platform/common/rs_system_properties.h"
#include "common/rs_common_hook.h"

namespace OHOS {
namespace Rosen {
void GamutCollector::IncreaseInner(GraphicColorGamut gamut, int& bt200, int& p3)
{
    if (gamut == GRAPHIC_COLOR_GAMUT_DISPLAY_P3) {
        ++p3;
    } else if (gamut == GRAPHIC_COLOR_GAMUT_BT2020) {
        ++bt2020;
    }
}

void GamutCollector::DecreaseInner(GraphicColorGamut gamut, int& bt200, int& p3)
{
    if (gamut == GRAPHIC_COLOR_GAMUT_DISPLAY_P3) {
        --p3;
    } else if (gamut == GRAPHIC_COLOR_GAMUT_BT2020) {
        --bt2020;
    }
}

void GamutCollector::IncreaseGamutCount(GraphicColorGamut gamut)
{
    IncreaseInner(gamut, bt2020Num_, p3Num_);
}

void GamutCollector::DecreaseGamutCount(GraphicColorGamut gamut)
{
    DecreaseInner(gamut, bt2020Num_, p3Num_);
}

void GamutCollector::IncreaseSurfaceGamutCount(GraphicColorGamut gamut)
{
    IncreaseInner(gamut, firstLevelNodeBt2020SurfaceNum_, firstLevelNodeP3SurfaceNum_);
}

void GamutCollector::DecreaseSurfaceGamutCount(GraphicColorGamut gamut)
{
    DecreaseInner(gamut, firstLevelNodeBt2020SurfaceNum_, firstLevelNodeP3SurfaceNum_);
}

void GamutCollector::IncreaseResourceGamutCount(GraphicColorGamut gamut)
{
    IncreaseInner(gamut, firstLevelNodeBt2020ResourceNum_, firstLevelNodeP3ResourceNum_);
}

void GamutCollector::DecreaseResourceGamutCount(GraphicColorGamut gamut)
{
    DecreaseInner(gamut, firstLevelNodeBt2020ResourceNum_, firstLevelNodeP3ResourceNum_);
}

GraphicColorGamut GamutCollector::GetCurGamut() const
{
    return DetermineGamutStandard(bt2020Num_, p3Num_);
}

GraphicColorGamut GamutCollector::GetFirstLevelNodeGamut() const
{
    if (!RSSystemProperties::GetWideColorSpaceEnabled()) {
        return GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB
    }
    int bt2020Num = firstLevelNodeBt2020SurfaceNum_;
    int p3Num = firstLevelNodeP3SurfaceNum_;
    if (RsCommonHook::Instance().IsAdaptiveColorGamutEnabled()) {
        bt2020Num += firstLevelNodeBt2020ResourceNum_;
        p3Num += firstLevelNodeP3ResourceNum_;
    }
    GraphicColorGamut finalGamut = DetermineGamutStandard(bt2020Num, p3Num);
    return finalGamut;
}

GraphicColorGamut GamutCollector::MapGamutToStandard(GraphicColorGamut gamut)
{
    switch (gamut) {
        case GRAPHIC_COLOR_GAMUT_ADOBE_RGB:
        case GRAPHIC_COLOR_GAMUT_DCI_P3:
        case GRAPHIC_COLOR_GAMUT_DISPLAY_P3:
            return GRAPHIC_COLOR_GAMUT_DISPLAY_P3;
        case GRAPHIC_COLOR_GAMUT_BT2020:
        case GRAPHIC_COLOR_GAMUT_BT2100_PQ:
        case GRAPHIC_COLOR_GAMUT_BT2100_HLG:
        case GRAPHIC_COLOR_GAMUT_DISPLAY_BT2020:
            return GRAPHIC_COLOR_GAMUT_BT2020;
        default:
            return GRAPHIC_COLOR_GAMUT_SRGB;
    }
}

GraphicColorGamut GamutCollector::DetermineGamutStandard(int bt2020Num, int p3Num)
{
    if (bt2020Num > 0) {
        return GRAPHIC_COLOR_GAMUT_BT2020;
    } else if (p3Num > 0) {
        return GRAPHIC_COLOR_GAMUT_DISPLAY_P3;
    } else {
        return GRAPHIC_COLOR_GAMUT_SRGB;
    }
}

uint32_t GetBt2020Num() const
{
    return bt2020Num_;
}

uint32_t GetP3Num() const
{
    return p3Num_;
}
} // namespace Rosen
} // namespace OHOS


