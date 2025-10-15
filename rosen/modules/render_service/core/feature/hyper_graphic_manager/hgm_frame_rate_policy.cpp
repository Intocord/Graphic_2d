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
#include "feature/hyper_graphic_manager/hgm_frame_rate_policy.h"

#include "common/rs_optional_trace.h"
#include "modifier/rs_render_property.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr float INCH_2_MM = 25.4f;
}

HgmFrameRatePolicy::~HgmFrameRatePolicy()
{
}

void HgmFrameRatePolicy::HgmConfigChangeCallback(std::shared_ptr<RPHgmConfigData> configData)
{
    reset();
    if (configData == nullptr) {
        ROSEN_LOGE("HgmFrameRatePolicy configData is null");
        return;
    }

    auto data = configData->GetConfigData();
    auto smallSizeData = configData->GetSmallSizeConfigData();
    if (data.empty() && smallSizeData.empty()) {
        return;
    }

    smallSizeArea_ = configData->GetSmallSizeArea();
    smallSizeLength_ = configData->GetSmallSizeLength();
    ppi_ = configData->GetPpi();
    xDpi_ = configData->GetXDpi();
    yDpi_ = configData->GetYDpi();
    ROSEN_LOGI("HgmFrameRatePolicy ppi_ %{public}f xDpi_ %{public}f yDpi_ %{public}f", ppi_, xDpi_, yDpi_);
    for (auto& item : data) {
        if (item.animType.empty() || item.animName.empty()) {
            return;
        }
        animAttributes_[item.animType][item.animName] = {item.minSpeed, item.maxSpeed, item.preferredFps};
        ROSEN_LOGI("HgmFrameRatePolicy: config item type = %{public}s, name = %{public}s, "\
            "minSpeed = %{public}d, maxSpeed = %{public}d, preferredFps = %{public}d",
            item.animType.c_str(), item.animName.c_str(), static_cast<int>(item.minSpeed),
            static_cast<int>(item.maxSpeed), static_cast<int>(item.preferredFps));
    }
    for (auto& item : smallSizeData) {
        if (item.animType.empty() || item.animName.empty()) {
            return;
        }
        smallSizeAnimAttributes_[item.animType][item.animName] = {item.minSpeed, item.maxSpeed, item.preferredFps};
        ROSEN_LOGI("HgmFrameRatePolicy: small config item type = %{public}s, name= %{public}s, "\
            "minSpeed = %{public}d, maxSpeed = %{public}d, preferredFps = %{public}d",
            item.animType.c_str(), item.animName.c_str(), static_cast<int>(item.minSpeed),
            static_cast<int>(item.maxSpeed), static_cast<int>(item.preferredFps));
    }
}

int32_t HgmFrameRatePolicy::GetExpectedFrameRate(const RSPropertyUnit unit, float velocityPx,
    int32_t areaPx, int32_t lengthPx) const
{
    static const std::map<RSPropertyUnit, std::string> typeMap = {
        {RSPropertyUnit::PIXEL_POSITION, "translate"},
        {RSPropertyUnit::PIXEL_SIZE, "scale"},
        {RSPropertyUnit::RATIO_SCALE, "scale"},
        {RSPropertyUnit::ANGLE_ROTATION, "rotation"}
    };
    if (auto it = typeMap.find(unit); it != typeMap.end()) {
        return GetPreferredFps(it->second, PixelToMM(velocityPx), SqrPixelToSqrMM(areaPx), PixelToMM(lengthPx));
    }
    return 0;
}

int32_t HgmFrameRatePolicy::GetPreferredFps(const std::string& type, float velocityMM,
    float areaSqrMM, float lengthMM) const
{
    if ((animAttributes_.count(type) == 0 && smallSizeAnimAttributes_.count(type) == 0) || ROSEN_EQ(velocityMM, 0.f)) {
        return 0;
    }
    auto matchFunc = [velocityMM](const auto& pair) {
        return velocityMM >= pair.second.minSpeed && (velocityMM < pair.second.maxSpeed || pair.second.maxSpeed == -1);
    };

    // find result if it's small size animation
    bool needCheck = smallSizeArea_ > 0 && smallSizeLength_ > 0;
    bool matchArea = areaSqrMM > 0 && areaSqrMM < smallSizeArea_;
    bool matchLength = lengthMM > 0 && lengthMM < smallSizeLength_;
    if (needCheck && matchArea && matchLength &&
        smallSizeAnimAttributes_.find(type) !=
        smallSizeAnimAttributes_.end()) {
        const auto& config = smallSizeAnimAttributes_.at(type);
        auto iter = std::find_if(config.begin(), config.end(), matchFunc);
        if (iter != config.end()) {
            RS_TRACE_NAME_FMT("GetPreferredFps (small size): type: %s, speed: %f, area: %f, length: %f,"
                "rate: %d", type.c_str(), velocityMM, areaSqrMM, lengthMM, iter->second.preferredFps);
            return iter->second.preferredFps;
        }
    }

    // it's not a small size animation or current small size config don't cover it, find result in normal config
    if (animAttributes_.find(type) != animAttributes_.end()) {
        const auto& config = animAttributes_.at(type);
        auto iter = std::find_if(config.begin(), config.end(), matchFunc);
        if (iter != config.end()) {
            RS_TRACE_NAME_FMT("GetPreferredFps: type: %s, speed: %f, area: %f, length: %f, rate: %d",
                type.c_str(), velocityMM, areaSqrMM, lengthMM, iter->second.preferredFps);
            return iter->second.preferredFps;
        }
    }
    return 0;
}

template<typename T>
float HgmFrameRatePolicy::PixelToMM(T pixel) const
{
    if (ppi_ > 0.f) {
        return pixel / ppi_ * INCH_2_MM;
    }
    return 0.f;
}

template<typename T>
float HgmFrameRatePolicy::SqrPixelToSqrMM(T sqrPixel) const
{
    return PixelToMM(PixelToMM(sqrPixel));
}
} // namespace Rosen
} // namespace OHOS