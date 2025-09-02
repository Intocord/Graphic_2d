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

#include "mock_rs_luminance_control.h"

namespace OHOS {
namespace Rosen {
namespace Mock {
namespace {
constexpr uint32_t HDR_LUMINANCE = 65535;
constexpr float SDR_DISPLAY_NITS = 500.0f;
constexpr float DISPLAY_NITS = 1000.0f;
constexpr float NON_LINEAR_RATIO = 0.7f;
constexpr float HDR_SCALAR = 5.0f;
}

bool RSLuminanceControlInterfaceMock::Init()
{
    return true;
}

bool RSLuminanceControlInterfaceMock::SetHdrStatus([[maybe_unused]] ScreenId screenId, HdrStatus hdrStatus)
{
    hdrStatus_ = hdrStatus;
    return true;
}

bool RSLuminanceControlInterfaceMock::IsHdrOn([[maybe_unused]] ScreenId screenId) const
{
    return isHdrOn_;
}

bool RSLuminanceControlInterfaceMock::IsDimmingOn([[maybe_unused]] ScreenId screenId)
{
    return true;
}

void RSLuminanceControlInterfaceMock::DimmingIncrease([[maybe_unused]] ScreenId screenId) {}

void RSLuminanceControlInterfaceMock::SetSdrLuminance([[maybe_unused]] ScreenId screenId,
    [[maybe_unused]] uint32_t level) {}

uint32_t RSLuminanceControlInterfaceMock::GetNewHdrLuminance([[maybe_unused]] ScreenId screenId)
{
    return HDR_LUMINANCE;
}

void RSLuminanceControlInterfaceMock::SetNowHdrLuminance([[maybe_unused]] ScreenId screenId,
    [[maybe_unused]] uint32_t level) {}

bool RSLuminanceControlInterfaceMock::IsNeedUpdateLuminance([[maybe_unused]] ScreenId screenId)
{
    return true;
}

float RSLuminanceControlInterfaceMock::GetSdrDisplayNits([[maybe_unused]] ScreenId screenId)
{
    return SDR_DISPLAY_NITS;
}

float RSLuminanceControlInterfaceMock::GetDisplayNits([[maybe_unused]] ScreenId screenId)
{
    return DISPLAY_NITS;
}

double RSLuminanceControlInterfaceMock::GetNonlinearRatio([[maybe_unused]] ScreenId screenId, uint32_t mode)
{
    return NON_LINEAR_RATIO;
}

float RSLuminanceControlInterfaceMock::CalScaler([[maybe_unused]] const float& maxContentLightLevel,
    [[maybe_unused]] const std::vector<uint8_t>& dynamicMetadata, [[maybe_unused]] const float& ratio)
{
    return HDR_SCALAR;
}

bool RSLuminanceControlInterfaceMock::IsHdrPictureOn()
{
    return true;
}

bool RSLuminanceControlInterfaceMock::IsForceCloseHdr() const
{
    return false;
}

void RSLuminanceControlInterfaceMock::ForceCloseHdr([[maybe_unused]] uint32_t closeHdrSceneId,
    [[maybe_unused]] bool forceCloseHdr) {}

bool RSLuminanceControlInterfaceMock::IsHardwareHdrDisable([[maybe_unused]] bool checkBrightnessRatio,
    [[maybe_unused]] ScreenId screenId)
{
    return isHardwareHdrDisabled_;
}

bool RSLuminanceControlInterfaceMock::IsScreenNoHeadroom([[maybe_unused]] ScreenId screenId) const
{
    return true;
}

bool RSLuminanceControlInterfaceMock::IsEnableImageDetailEnhance()
{
    return false;
}
} // Mock
} // Rosen
} // OHOS