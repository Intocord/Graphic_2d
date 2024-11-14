/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "cj_color_picker.h"
#include "effect_errors.h"
#include "effect_utils.h"
#include "color_picker.h"
namespace OHOS {
namespace CJEffectKit {
using namespace OHOS::ColorManager;
using namespace OHOS::Media;
using namespace OHOS::Rosen;
namespace {
    constexpr uint32_t NUM_0 = 0;
    constexpr uint32_t NUM_1 = 1;
    constexpr uint32_t NUM_2 = 2;
    constexpr uint32_t NUM_3 = 3;
    constexpr int32_t MALLOC_FAILED = -1;
    constexpr double PROPORTION_COLORS_NUM_LIMIT = 10.0; // proportion colors limit num 10
}
thread_local CJColorPicker* CJColorPicker::sConstructor_ = nullptr;
thread_local std::shared_ptr<ColorPicker> CJColorPicker::sColorPicker_ = nullptr;

CJColorPicker::CJColorPicker() {};

CJColorPicker::~CJColorPicker()
{
    if (nativeColorPicker_ != nullptr) {
        nativeColorPicker_ = nullptr;
    }

    Destructor();
};

void CJColorPicker::Destructor()
{
    if (sConstructor_ != nullptr) {
        delete sConstructor_;
        sConstructor_ = nullptr;
    }
}

CJColorPicker::CJColorPicker(std::shared_ptr<Rosen::ColorPicker> ptr)
{
    real_ = ptr;
}

struct ColorPickerContext {
    uint32_t status;
    CJColorPicker *nConstructor = {nullptr};
    std::shared_ptr<ColorPicker> rColorPicker = {nullptr};
    std::shared_ptr<Media::PixelMap> rPixelMap = {nullptr};
    ColorManager::Color color;
    bool regionFlag = {false};
    double coordinatesBuffer[4];
};

int64_t CJColorPicker::CreatColorPicker(Media::PixelMapImpl* source, int32_t* code)
{
    auto context = std::make_unique<ColorPickerContext>();
    if (context == nullptr) {
        EFFECT_LOG_E("CJColorPicker::CreateColorPicker Context is nullptr");
        *code = MALLOC_FAILED;
        return -1;
    }

    context->rPixelMap = source->GetRealPixelMap();
    uint32_t temp = ERR_INVALID_PARAM;
    context->rColorPicker = ColorPicker::CreateColorPicker(context->rPixelMap, temp);
    *code = static_cast<int32_t>(temp);
    if (temp != SUCCESS) {
        return -1;
    }
    sColorPicker_ = context->rColorPicker;

    auto native = FFIData::Create<CJColorPicker>(context->rColorPicker);
    return native->GetID();
}

int64_t CJColorPicker::CreatColorPicker(Media::PixelMapImpl* source, std::vector<double> region, int32_t* code)
{
    auto context = std::make_unique<ColorPickerContext>();
    if (context == nullptr) {
        EFFECT_LOG_E("CJColorPicker::CreateColorPicker Context is nullptr");
        *code = MALLOC_FAILED;
        return -1;
    }

    context->rPixelMap = source->GetRealPixelMap();
    context->status = ERROR;
    context->coordinatesBuffer[NUM_0] = std::clamp<double>(region[NUM_0], 0.0, 1.0);
    context->coordinatesBuffer[NUM_1] = std::clamp<double>(region[NUM_1], 0.0, 1.0);
    context->coordinatesBuffer[NUM_2] = std::clamp<double>(region[NUM_2], 0.0, 1.0);
    context->coordinatesBuffer[NUM_3] = std::clamp<double>(region[NUM_3], 0.0, 1.0);
    uint32_t temp =  ERR_INVALID_PARAM;
    context->rColorPicker = ColorPicker::CreateColorPicker(context->rPixelMap, context->coordinatesBuffer, temp);
    *code = static_cast<int32_t>(temp);
    if (temp != SUCCESS) {
        return -1;
    }
    sColorPicker_ = context->rColorPicker;

    auto native = FFIData::Create<CJColorPicker>(context->rColorPicker);
    return native->GetID();
}

Color CJColorPicker::GetMainColor(int32_t* code)
{
    ColorManager::Color color;
    CJColorPicker *thisColorPicker = FFIData::Create<CJColorPicker>();
    if (thisColorPicker != nullptr) {
        thisColorPicker->nativeColorPicker_ = sColorPicker_;
        if (thisColorPicker->nativeColorPicker_ == nullptr) {
            EFFECT_LOG_E("GetMainColor, empty native ColorPicker");
            *code = -1;
            return color;
        }
        thisColorPicker->nativeColorPicker_->GetMainColor(color);
    }
    return color;
}

Color CJColorPicker::GetLargestProportionColor(int32_t* code)
{
    ColorManager::Color color;
    CJColorPicker *thisColorPicker = FFIData::Create<CJColorPicker>();
    if (thisColorPicker != nullptr) {
        thisColorPicker->nativeColorPicker_ = sColorPicker_;
        if (thisColorPicker->nativeColorPicker_ == nullptr) {
            EFFECT_LOG_E("GetLargestProportionColor, empty native ColorPicker");
            *code = -1;
            return color;
        }
        thisColorPicker->nativeColorPicker_->GetLargestProportionColor(color);
    }

    return color;
}

Color CJColorPicker::GetHighestSaturationColor(int32_t* code)
{
    ColorManager::Color color;
    CJColorPicker *thisColorPicker = FFIData::Create<CJColorPicker>();
    if (thisColorPicker != nullptr) {
        thisColorPicker->nativeColorPicker_ = sColorPicker_;
        if (thisColorPicker->nativeColorPicker_ == nullptr) {
            EFFECT_LOG_E("GetHighestSaturationColor, empty native ColorPicker");
            *code = -1;
            return color;
        }
        thisColorPicker->nativeColorPicker_->GetHighestSaturationColor(color);
    }

    return color;
}

Color CJColorPicker::GetAverageColor(int32_t* code)
{
    ColorManager::Color color;
    CJColorPicker *thisColorPicker = FFIData::Create<CJColorPicker>();
    if (thisColorPicker != nullptr) {
        thisColorPicker->nativeColorPicker_ = sColorPicker_;
        if (thisColorPicker->nativeColorPicker_ == nullptr) {
            EFFECT_LOG_E("GetAverageColor, empty native ColorPicker");
            *code = -1;
            return color;
        }
        thisColorPicker->nativeColorPicker_->GetAverageColor(color);
    }

    return color;
}

bool CJColorPicker::IsBlackOrWhiteOrGrayColor(uint32_t color)
{
    bool rst = false;
    CJColorPicker *thisColorPicker = FFIData::Create<CJColorPicker>();
    if (thisColorPicker != nullptr) {
        thisColorPicker->nativeColorPicker_ = sColorPicker_;
        if (thisColorPicker->nativeColorPicker_ == nullptr) {
            EFFECT_LOG_E("IsBlackOrWhiteOrGrayColor, empty native ColorPicker");
            return rst;
        }
        rst = thisColorPicker->nativeColorPicker_->IsBlackOrWhiteOrGrayColor(color);
    }
    
    return rst;
}

std::vector<ColorManager::Color> CJColorPicker::GetTopProportionColors(double colorCount)
{
    unsigned int colorsNum = 0;
    std::vector<ColorManager::Color> colors;
    CJColorPicker *thisColorPicker = FFIData::Create<CJColorPicker>();
    if (thisColorPicker != nullptr) {
        thisColorPicker->nativeColorPicker_ = sColorPicker_;
        if (thisColorPicker->nativeColorPicker_ == nullptr) {
            EFFECT_LOG_E("GetTopProportionColors, empty native ColorPicker");
            return colors;
        }
    }
    colorsNum = static_cast<unsigned int>(std::clamp(colorCount, 0.0, PROPORTION_COLORS_NUM_LIMIT));
    colors = thisColorPicker->nativeColorPicker_->GetTopProportionColors(colorsNum);
    
    return colors;
}

} // namespace CJEffectKit
} // namespace OHOS