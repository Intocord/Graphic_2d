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

#ifndef GRAPHIC_RS_LUMINANCE_CONTROL_MOCK_H
#define GRAPHIC_RS_LUMINANCE_CONTROL_MOCK_H

#include "display_engine/rs_luminance_control.h"

#include <gmock/gmock.h>

namespace OHOS {
namespace Rosen {
namespace Mock {
class RSLuminanceControlInterfaceMock : public RSLuminanceControlInterface {
public:
    RSLuminanceControlInterfaceMock() = default;
    ~RSLuminanceControlInterfaceMock() override = default;

    bool Init() override;
    bool SetHdrStatus(ScreenId screenId, HdrStatus hdrStatus) override;
    bool IsHdrOn(ScreenId screenId) const override;
    bool IsDimmingOn(ScreenId screenId) override;
    void DimmingIncrease(ScreenId screenId) override;
    void SetSdrLuminance(ScreenId screenId, uint32_t level) override;
    uint32_t GetNewHdrLuminance(ScreenId screenId) override;
    void SetNowHdrLuminance(ScreenId screenId, uint32_t level) override;
    bool IsNeedUpdateLuminance(ScreenId screenId) override;
    float GetSdrDisplayNits(ScreenId screenId) override;
    float GetDisplayNits(ScreenId screenId) override;
    double GetNonlinearRatio(ScreenId screenId, uint32_t mode) override;
    float CalScaler(const float& maxContentLightLevel,
        const std::vector<uint8_t>& dynamicMetadata, const float& ratio) override;
    bool IsHdrPictureOn() override;
    bool IsForceCloseHdr() const override;
    void ForceCloseHdr(uint32_t closeHdrSceneId, bool forceCloseHdr) override;
    bool IsHardwareHdrDisable(bool checkBrightnessRatio, ScreenId screenId) override;
    bool IsScreenNoHeadroom(ScreenId screenId) const override;
    bool IsEnableImageDetailEnhance() override;

    bool isHardwareHdrDisabled_{false};
    bool isHdrOn_{false};
    HdrStatus hdrStatus_{HdrStatus::NO_HDR};
};
} //Mock
} //Rosen
} // OHOS

#endif // GRAPHIC_RS_LUMINANCE_CONTROL_MOCK_H
