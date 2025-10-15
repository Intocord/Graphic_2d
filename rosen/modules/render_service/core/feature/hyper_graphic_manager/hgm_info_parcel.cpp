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

#include "hgm_info_parcel.h"
#include "platform/common/rs_log.h"

#undef LOG_TAG
#define LOG_TAG "HgmInfoParcel"

namespace OHOS {
namespace Rosen {
bool HgmServiceToProcessInfo::Marshalling(Parcel& data) const
{
    MessageParcel* message = static_cast<MessageParcel*>(&data);
    if (!message->WriteUint32(pendingScreenRefreshRate_)) {
        return false;
    }
    if (!message->WriteUint64(pendingConstraintRelativeTime_)) {
        return false;
    }

    if (!message->WriteBool(adaptiveVsyncChange_)) {
        return false;
    }
    if (adaptiveVsyncChange_) {
        if (!message->WriteBool(isAdaptive_)) {
            return false;
        }
        if (!message->WriteString(gameNodeName_)) {
            return false;
        }
    }

    if (!message->WriteBool(rpHgmConfigDataChange_)) {
        return false;
    }
    if (rpHgmConfigDataChange_) {
        if (!message->WriteBool(ltpoEnabled_)) {
            return false;
        }
        if (!message->WriteBool(isDelayMode_)) {
            return false;
        }
        if (!message->WriteInt32(pipelineOffsetPulseNum_)) {
            return false;
        }
        if (rpHgmConfigData_) {
            if (!message->WriteParcelable(rpHgmConfigData_.get())){
                return false;
            }
        }
    }
    if (!message->WriteBool(isPowerIdle_)) {
        return false;
    }
    return true;
}

HgmServiceToProcessInfo* HgmServiceToProcessInfo::Unmarshalling(Parcel& data)
{
    auto result = new HgmServiceToProcessInfo();
    MessageParcel* message = static_cast<MessageParcel*>(&data);

    result->pendingScreenRefreshRate_ = message->ReadUint32();
    result->pendingConstraintRelativeTime_ = message->ReadUint64();

    result->adaptiveVsyncChange_ = message->ReadBool();
    if (result->adaptiveVsyncChange_) {
        result->isAdaptive_ = message->ReadBool();
        result->gameNodeName_ = message->ReadString();
    }

    result->rpHgmConfigDataChange_ = message->ReadBool();
    if (result->rpHgmConfigDataChange_) {
        result->ltpoEnabled_ = message->ReadBool();
        result->isDelayMode_ = message->ReadBool();
        result->pipelineOffsetPulseNum_ = message->ReadInt32();
        std::shared_ptr<RPHgmConfigData> configData(message->ReadParcelable<RPHgmConfigData>());
        result->rpHgmConfigData_ = std::move(configData);
    }
    result->isPowerIdle_ = message->ReadBool();
    return result;
}

void HgmServiceToProcessInfo::SetHgmRefreshRateInfo(uint32_t pendingScreenRefreshRate,
    uint64_t pendingConstraintRelativeTime)
{
    pendingScreenRefreshRate_ = pendingScreenRefreshRate;
    pendingConstraintRelativeTime_ = pendingConstraintRelativeTime;
}

void HgmServiceToProcessInfo::SetAdaptiveVsyncInfo(
    bool adaptiveVsyncChange, bool isAdaptive, const std::string& gameNodeName)
{
    adaptiveVsyncChange_ = adaptiveVsyncChange;
    if (adaptiveVsyncChange_) {
        isAdaptive_ = isAdaptive;
        gameNodeName_ = gameNodeName;
    }
}

void HgmServiceToProcessInfo::SetRPHgmConfigData(bool rpHgmConfigDataChange, bool ltpoEnabled, bool isDelayMode,
        int32_t pipelineOffsetPulseNum, std::shared_ptr<RPHgmConfigData> rpHgmConfigData)
{
    rpHgmConfigDataChange_ = rpHgmConfigDataChange;
    if (rpHgmConfigDataChange_) {
        rpHgmConfigData_ = std::move(rpHgmConfigData);
        ltpoEnabled_ = ltpoEnabled;
        isDelayMode_ = isDelayMode;
        pipelineOffsetPulseNum_ = pipelineOffsetPulseNum;
    }
}

void HgmServiceToProcessInfo::SetPowerIdle(bool isPowerIdle)
{
    isPowerIdle_ = isPowerIdle;
}

bool HgmServiceToProcessInfo::GetPowerIdle()
{
    return isPowerIdle_;
}

bool HgmProcessToServiceInfo::Marshalling(Parcel& data) const
{
    MessageParcel* message = static_cast<MessageParcel*>(&data);
    if (!message->WriteBool(isGameNodeOnTree_)) {
        return false;
    }
    if (!MarshallingFrameRateLinker(message)) {
        return false;
    }
    if (!MarshallingSurfaceData(message)) {
        return false;
    }
    if (!MarshallingEnergyData(message)) {
        return false;
    }
    return true;
}

HgmProcessToServiceInfo* HgmProcessToServiceInfo::Unmarshalling(Parcel& data)
{
    auto result = new HgmProcessToServiceInfo();
    MessageParcel* message = static_cast<MessageParcel*>(&data);
    result->isGameNodeOnTree_ = message->ReadBool();
    if (!result->UnmarshallingFrameRateLinker(message)) {
        return nullptr;
    }
    if (!result->UnmarshallingSurfaceData(message)) {
        return nullptr;
    }
    if (!result->UnmarshallingEnergyData(message)) {
        return nullptr;
    }
    return result;
}

bool HgmProcessToServiceInfo::MarshallingFrameRateLinker(MessageParcel* message) const
{
    if (!message->WriteInt32(frameRateLinkerDestoryIds_.size())) {
        return false;
    }
    for (const auto& destoryId : frameRateLinkerDestoryIds_) {
        if (!message->WriteUint64(destoryId)) {
            return false;
        }
    }
    if (!message->WriteInt32(frameRateLinkerUpdateInfoMap_.size())) {
        return false;
    }
    for (const auto& [linkerId, updateInfo] : frameRateLinkerUpdateInfoMap_) {
        if (!message->WriteUint64(linkerId) || !message->WriteInt32(updateInfo.range.min_) ||
            !message->WriteInt32(updateInfo.range.max_) || !message->WriteInt32(updateInfo.range.preferred_) ||
            !message->WriteUint64(updateInfo.range.type_) || !message->WriteInt32(updateInfo.range.componentScene_) ||
            !message->WriteInt32(updateInfo.animatorExpectedFrameRate)) {
            return false;
        }
    }
    if (!message->WriteInt32(rsCurrRange_.min_) || !message->WriteInt32(rsCurrRange_.max_) ||
        !message->WriteInt32(rsCurrRange_.preferred_) || !message->WriteUint64(rsCurrRange_.type_) ||
        !message->WriteInt32(rsCurrRange_.componentScene_)) {
        return false;
    }
    if (!message->WriteInt32(surfaceData_.size())) {
        return false;
    }
    return true;
}

bool HgmProcessToServiceInfo::MarshallingSurfaceData(MessageParcel* message) const
{
    for (const auto& [surfaceName, nodePid, uiFwkType] : surfaceData_) {
        if (!message->WriteString(surfaceName) || !message->WriteInt32(nodePid) ||
            !message->WriteInt32(static_cast<int>(uiFwkType))) {
            return false;
        }
    }
    if (!message->WriteInt32(uiFrameworkDirtyNodeNameMap_.size())) {
        return false;
    }

    for (const auto& [nodeName, nodePid] : uiFrameworkDirtyNodeNameMap_) {
        if (!message->WriteString(nodeName) || !message->WriteInt32(nodePid)) {
            return false;
        }
    }
    return true;
}

bool HgmProcessToServiceInfo::MarshallingEnergyData(MessageParcel* message) const
{
    uint32_t eventSize = static_cast<uint32_t>(energyCommonData_.size());
    if (!message->WriteUint32(eventSize)) {
        return false;
    }
    for (const auto& eventData : energyCommonData_) {
        int32_t eventCode = static_cast<int32_t>(eventData.first);
        if (!message->WriteInt32(eventCode)) {
            return false;
        }
        uint32_t dataSize = static_cast<uint32_t>(eventData.second.size());
        if (!message->WriteUint32(dataSize)) {
            return false;
        }
        for (const auto& commonData : eventData.second) {
            if (!message->WriteString(commonData.first)) {
                return false;
            }
            if (!message->WriteString(commonData.second)) {
                return false;
            }
        }
    }
    return true;
}

bool HgmProcessToServiceInfo::UnmarshallingFrameRateLinker(MessageParcel* message)
{
    int32_t destorySize;
    if (!message->ReadInt32(destorySize)) {
        return false;
    }
    auto& frameRateLinkerDestoryIds = GetMutableFrameRateLinkerDestoryIds();
    for (int i = 0; i < destorySize; i++) {
        FrameRateLinkerId destoryLinkerId;
        if (!message->ReadUint64(destoryLinkerId)) {
            return false;
        }
        frameRateLinkerDestoryIds.insert(destoryLinkerId);
    }

    int32_t UpdateInfoSize;
    if (!message->ReadInt32(UpdateInfoSize)) {
        return false;
    }
    auto& frameRateLinkerUpdateInfoMap = GetMutableFrameRateLinkerUpdateInfoMap();
    for (int i = 0; i < UpdateInfoSize; i++) {
        FrameRateLinkerId linkerId;
        int32_t minFps;
        int32_t maxFps;
        int32_t preferred;
        uint64_t rangeType;
        int32_t componentScene;
        int32_t animatorExpectedFrameRate;
        if (!message->ReadUint64(linkerId) || !message->ReadInt32(minFps) ||
            !message->ReadInt32(maxFps) || !message->ReadInt32(preferred) ||
            !message->ReadUint64(rangeType) || !message->ReadInt32(componentScene) ||
            !message->ReadInt32(animatorExpectedFrameRate)) {
            return false;
        }
        FrameRateRange range{minFps, maxFps, preferred, rangeType, ComponentScene(componentScene)};
        FrameRateLinkerUpdateInfo updateInfo{range, animatorExpectedFrameRate};
        frameRateLinkerUpdateInfoMap.insert_or_assign(linkerId, updateInfo);
    }

    auto& rsCurrRange = GetMutableRSCurrRange();
    int32_t minFps;
    int32_t maxFps;
    int32_t preferred;
    uint64_t rangeType;
    int32_t componentScene;
    if (!message->ReadInt32(minFps) || !message->ReadInt32(maxFps) ||
        !message->ReadInt32(preferred) || !message->ReadUint64(rangeType) ||
        !message->ReadInt32(componentScene)) {
        return false;
    }
    rsCurrRange.Set(minFps, maxFps, preferred, rangeType, ComponentScene(componentScene));
    return true;
}

bool HgmProcessToServiceInfo::UnmarshallingSurfaceData(MessageParcel* message)
{
    int32_t surfaceDataSize;
    if (!message->ReadInt32(surfaceDataSize)) {
        return false;
    }
    auto& surfaceData = GetMutableSurfaceData();
    for (int i = 0; i < surfaceDataSize; i++) {
        std::string surfaceName;
        pid_t nodePid;
        int32_t uiFwkType;
        if (!message->ReadString(surfaceName) || !message->ReadInt32(nodePid) ||
            !message->ReadInt32(uiFwkType)) {
            return false;
        }
        surfaceData.emplace_back(
            std::tuple<std::string, pid_t, int32_t>({surfaceName, nodePid, uiFwkType}));
    }

    int32_t uIFrameworkDirtyNodeNameMapSize;
    if (!message->ReadInt32(uIFrameworkDirtyNodeNameMapSize)) {
        return false;
    }
    auto& uIFrameworkDirtyNodeNameMap = GetMutableUIFrameworkDirtyNodeNameMap();
    for (int i = 0; i < uIFrameworkDirtyNodeNameMapSize; i++) {
        std::string nodeName;
        pid_t nodePid;
        if (!message->ReadString(nodeName) || !message->ReadInt32(nodePid)) {
            return false;
        }
        uIFrameworkDirtyNodeNameMap.insert_or_assign(nodeName, nodePid);
    }
    return true;
}

bool HgmProcessToServiceInfo::UnmarshallingEnergyData(MessageParcel* message)
{
    uint32_t eventSize;
    if (!message->ReadUint32(eventSize)) {
        return false;
    }
    for (uint32_t i = 0; i < eventSize; i++) {
        int32_t eventCode;
        uint32_t dataSize;
        if (!message->ReadInt32(eventCode) || !message->ReadUint32(dataSize)) {
            return false;
        }
        std::unordered_map<std::string, std::string> energyData;
        for (uint32_t j = 0; j < dataSize; j++) {
            std::string key;
            std::string value;
            if (!message->ReadString(key) || !message->ReadString(value)) {
                return false;
            }
            energyData.emplace(key, value);
        }
        EnergyEvent event = static_cast<EnergyEvent>(eventCode);
        energyCommonData_.emplace(event, energyData);
    }
    return true;
}

std::set<FrameRateLinkerId>& HgmProcessToServiceInfo::GetMutableFrameRateLinkerDestoryIds()
{
    return frameRateLinkerDestoryIds_;
}

const std::set<FrameRateLinkerId>& HgmProcessToServiceInfo::GetFrameRateLinkerDestoryIds() const
{
    return frameRateLinkerDestoryIds_;
}

FrameRateLinkerUpdateInfoMap& HgmProcessToServiceInfo::GetMutableFrameRateLinkerUpdateInfoMap()
{
    return frameRateLinkerUpdateInfoMap_;
}

const FrameRateLinkerUpdateInfoMap& HgmProcessToServiceInfo::GetFrameRateLinkerUpdateInfoMap() const
{
    return frameRateLinkerUpdateInfoMap_;
}

FrameRateRange& HgmProcessToServiceInfo::GetMutableRSCurrRange()
{
    return rsCurrRange_;
}

const FrameRateRange& HgmProcessToServiceInfo::GetRSCurrRange() const
{
    return rsCurrRange_;
}
} // namespace Rosen
} // namespace OHOS