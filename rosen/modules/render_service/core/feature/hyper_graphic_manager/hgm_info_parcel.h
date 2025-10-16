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

#ifndef RENDER_PROCESS_HYPER_GRAPHIC_MANAGER_HGM_INFO_PARCEL_H
#define RENDER_PROCESS_HYPER_GRAPHIC_MANAGER_HGM_INFO_PARCEL_H

#include <set>
#include <unordered_map>
#include "animation/rs_frame_rate_range.h"
#include "common/rs_common_def.h"
#include "iremote_object.h"
#include "message_parcel.h"
#include "pipeline/rs_context.h"
#include "transaction/rp_hgm_config_data.h"

namespace OHOS {
namespace Rosen {
struct HgmServiceToProcessInfo : public Parcelable {
    HgmServiceToProcessInfo() = default;
    HgmServiceToProcessInfo(bool ltpoEnabled, bool adaptiveVsyncChange,
        bool isAdaptive, std::string gameNodeName) :
        ltpoEnabled_(ltpoEnabled), adaptiveVsyncChange_(adaptiveVsyncChange),
        isAdaptive_(isAdaptive), gameNodeName_(gameNodeName) {}
    ~HgmServiceToProcessInfo() = default;

    bool Marshalling(Parcel& data) const override;
    static HgmServiceToProcessInfo* Unmarshalling(Parcel& data);

    void SetAdaptiveVsyncInfo(bool adaptiveVsyncChange, bool isAdaptive, const std::string& gameNodeName);
    void SetRPHgmConfigData(bool rpHgmConfigDataChange, bool ltpoEnabled, bool isDelayMode,
        int32_t pipelineOffsetPulseNum, std::shared_ptr<RPHgmConfigData> rpHgmConfigData);
    void SetPowerIdle(bool isPowerIdle);
    bool GetPowerIdle();

    bool rpHgmConfigDataChange_ = false;
    bool ltpoEnabled_ = false;
    bool isDelayMode_ = false;
    int32_t pipelineOffsetPulseNum_ = 0;
    std::shared_ptr<RPHgmConfigData> rpHgmConfigData_ = nullptr;

    bool adaptiveVsyncChange_ = false;
    bool isAdaptive_ = false;
    std::string gameNodeName_ = "";
    bool isPowerIdle_ = false;

};

struct HgmProcessToServiceInfo : public Parcelable {
    HgmProcessToServiceInfo() = default;
    ~HgmProcessToServiceInfo() = default;

    bool Marshalling(Parcel& data) const override;
    static HgmProcessToServiceInfo* Unmarshalling(Parcel& data);
    bool MarshallingFrameRateLinker(MessageParcel* message) const;
    bool MarshallingSurfaceData(MessageParcel* message) const;
    bool MarshallingEnergyData(MessageParcel* message) const;
    bool UnmarshallingFrameRateLinker(MessageParcel* message);
    bool UnmarshallingSurfaceData(MessageParcel* message);
    bool UnmarshallingEnergyData(MessageParcel* message);

    void SetIsGameNodeOnTree(bool isGameNodeOnTree)
    {
        isGameNodeOnTree_ = isGameNodeOnTree;
    }

    bool IsGameNodeOnTree()
    {
        return isGameNodeOnTree_;
    }

    std::set<FrameRateLinkerId>& GetMutableFrameRateLinkerDestoryIds();
    const std::set<FrameRateLinkerId>& GetFrameRateLinkerDestoryIds() const;
    FrameRateLinkerUpdateInfoMap& GetMutableFrameRateLinkerUpdateInfoMap();
    const FrameRateLinkerUpdateInfoMap& GetFrameRateLinkerUpdateInfoMap() const;
    FrameRateRange& GetMutableRSCurrRange();
    const FrameRateRange& GetRSCurrRange() const;
    void SetRSCurrRange(FrameRateRange& rsCurrRange)
    {
        rsCurrRange_ = rsCurrRange;
    }

    void SetSurfaceData(std::vector<std::tuple<std::string, pid_t, int32_t>>& surfaceData)
    {
        surfaceData_ = surfaceData;
    }

    std::vector<std::tuple<std::string, pid_t, int32_t>>& GetMutableSurfaceData()
    {
        return surfaceData_;
    }

    const std::vector<std::tuple<std::string, pid_t, int32_t>>& GetSurfaceData() const
    {
        return surfaceData_;
    }

    std::unordered_map<std::string, pid_t>& GetMutableUIFrameworkDirtyNodeNameMap()
    {
        return uiFrameworkDirtyNodeNameMap_;
    }

    const std::unordered_map<std::string, pid_t>& GetUIFrameworkDirtyNodeNameMap() const
    {
        return uiFrameworkDirtyNodeNameMap_;
    }

    void SetFrameRateLinkerDestoryIds(std::set<FrameRateLinkerId>& frameRateLinkerDestoryIds)
    {
        frameRateLinkerDestoryIds_ = frameRateLinkerDestoryIds;
    }

    void SetFrameRateLinkerUpdateInfoMap(
        std::unordered_map<FrameRateLinkerId, FrameRateLinkerUpdateInfo>& frameRateLinkerUpdateInfoMap)
    {
        frameRateLinkerUpdateInfoMap_ = frameRateLinkerUpdateInfoMap;
    }

    void SetUIFrameworkDirtyNodeNameMap(std::unordered_map<std::string, pid_t> uiFrameworkDirtyNodeNameMap)
    {
        uiFrameworkDirtyNodeNameMap_ = uiFrameworkDirtyNodeNameMap;
    }

    void SetEnergyCommonData(const EnergyCommonDataMap& energyCommonData)
    {
        energyCommonData_ = energyCommonData;
    }

    const EnergyCommonDataMap& GetEnergyCommonData() const
    {
        return energyCommonData_;
    }

    bool isGameNodeOnTree_ = false;
    std::set<FrameRateLinkerId> frameRateLinkerDestoryIds_;
    std::unordered_map<FrameRateLinkerId, FrameRateLinkerUpdateInfo> frameRateLinkerUpdateInfoMap_;
    FrameRateRange rsCurrRange_;
    std::vector<std::tuple<std::string, pid_t, int32_t>> surfaceData_;
    std::unordered_map<std::string, pid_t> uiFrameworkDirtyNodeNameMap_;
    EnergyCommonDataMap energyCommonData_;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_PROCESS_HYPER_GRAPHIC_MANAGER_HGM_INFO_PARCEL_H