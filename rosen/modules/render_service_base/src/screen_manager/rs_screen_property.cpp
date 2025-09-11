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
#include <string>
#include "screen_manager/rs_screen_property.h"
#include "platform/common/rs_log.h"
#include "pixel_map.h"

namespace OHOS {
namespace Rosen {
RSScreenProperty::RSScreenProperty() {}
RSScreenProperty::~RSScreenProperty() {}

void RSScreenProperty::SetId(ScreenId id)
{
    id_ = id;
}

void RSScreenProperty::SetWidth(uint32_t width)
{
    width_ = width;
}

void RSScreenProperty::SetHeight(uint32_t height)
{
    height_ = height;
}

void RSScreenProperty::SetPhyWidth(uint32_t phyWidth)
{
    phyWidth_ = phyWidth;
}

void RSScreenProperty::SetPhyHeight(uint32_t phyHeight)
{
    phyHeight_ = phyHeight;
}

void RSScreenProperty::SetOffsetX(int32_t offsetX)
{
    offsetX_ = offsetX;
}

void RSScreenProperty::SetOffsetY(int32_t offsetY)
{
    offsetY_ = offsetY;
}

void RSScreenProperty::SetIsSamplingOn(bool isSamplingOn)
{
    isSamplingOn_ = isSamplingOn;
}

void RSScreenProperty::SetSamplingTranslateX(float samplingTranslateX)
{
    samplingTranslateX_ = samplingTranslateX;
}

void RSScreenProperty::SetSamplingTranslateY(float samplingTranslateY)
{
    samplingTranslateY_ = samplingTranslateY;
}

void RSScreenProperty::SetSamplingScale(float samplingScale)
{
    samplingScale_ = samplingScale;
}

void RSScreenProperty::SetScreenColorGamut(ScreenColorGamut colorGamut)
{
    colorGamut_ = colorGamut;
}

void RSScreenProperty::SetState(ScreenState state)
{
    state_ = state;
}

void RSScreenProperty::SetScreenSkipFrameInterval(uint32_t skipFrameInterval)
{
    skipFrameInterval_ = skipFrameInterval;
}

void RSScreenProperty::SetScreenExpectedRefreshRate(uint32_t expectedRefreshRate)
{
    expectedRefreshRate_ = expectedRefreshRate;
}

void RSScreenProperty::SetScreenSkipFrameStrategy(SkipFrameStrategy skipFrameStrategy)
{
    skipFrameStrategy_ = skipFrameStrategy;
}

void RSScreenProperty::SetIsEqualVsyncPeriod(bool isEqualVsyncPeriod)
{
    isEqualVsyncPeriod_ = isEqualVsyncPeriod;
}

void RSScreenProperty::SetPixelFormat(GraphicPixelFormat pixelFormat)
{
    pixelFormat_ = pixelFormat;
}

void RSScreenProperty::SetScreenHDRFormat(ScreenHDRFormat hdrFormat)
{
    hdrFormat_ = hdrFormat;
}

void RSScreenProperty::SetWhiteList(std::unordered_set<uint64_t> whiteList)
{
    whiteList_.swap(whiteList);
}

void RSScreenProperty::SetEnableVisibleRect(bool enableVisibleRect)
{
    enableVisibleRect_ = enableVisibleRect;
}

void RSScreenProperty::SetActiveRect(RectI activeRect)
{
    activeRect_ = activeRect;
}

void RSScreenProperty::SetMaskRect(RectI maskRect)
{
    maskRect_ = maskRect;
}

void RSScreenProperty::SetReviseRect(RectI reviseRect)
{
    reviseRect_ = reviseRect;
}

ScreenId RSScreenProperty::GetScreenId() const
{
    return id_;
}

uint32_t RSScreenProperty::GetWidth() const
{
    return width_;
}

uint32_t RSScreenProperty::GetHeight() const
{
    return height_;
}

uint32_t RSScreenProperty::GetPhyWidth() const
{
    return phyWidth_;
}

uint32_t RSScreenProperty::GetPhyHeight() const
{
    return phyHeight_;
}

int32_t RSScreenProperty::GetOffsetX() const
{
    return offsetX_;
}

int32_t RSScreenProperty::GetOffsetY() const
{
    return offsetY_;
}

bool RSScreenProperty::GetIsSamplingOn() const
{
    return isSamplingOn_;
}

float RSScreenProperty::GetSamplingTranslateX() const
{
    return samplingTranslateX_;
}

float RSScreenProperty::GetSamplingTranslateY() const
{
    return samplingTranslateY_;
}

float RSScreenProperty::GetSamplingScale() const
{
    return samplingScale_;
}

ScreenColorGamut RSScreenProperty::GetScreenColorGamut() const
{
    return colorGamut_;
}

ScreenState RSScreenProperty::GetState() const
{
    return state_;
}

uint32_t RSScreenProperty::GetScreenSkipFrameInterval() const
{
    return skipFrameInterval_;
}

uint32_t RSScreenProperty::GetScreenExpectedRefreshRate() const
{
    return expectedRefreshRate_;
}

SkipFrameStrategy RSScreenProperty::GetScreenSkipFrameStrategy() const
{
    return skipFrameStrategy_;
}

bool RSScreenProperty::GetEqualVsyncPeriod() const
{
    return isEqualVsyncPeriod_;
}

GraphicPixelFormat RSScreenProperty::GetPixelFormat() const
{
    return pixelFormat_;
}

ScreenHDRFormat RSScreenProperty::GetScreenHDRFormat() const
{
    return hdrFormat_;
}

std::unordered_set<uint64_t> RSScreenProperty::GetWhiteList() const
{
    return whiteList_;
}

bool RSScreenProperty::GetEnableVisibleRect() const
{
    return enableVisibleRect_;
}

RectI RSScreenProperty::GetActiveRect() const
{
    return activeRect_;
}

RectI RSScreenProperty::GetMaskRect() const
{
    return maskRect_;
}

RectI RSScreenProperty::GetReviseRect() const
{
    return reviseRect_;
}

ScreenInfo RSScreenProperty::GetScreenInfo() const
{
    ScreenInfo info;
    info.id = id_;
    info.width = width_;
    info.height = height_;
    info.phyWidth = phyWidth_;
    info.phyHeight = phyHeight_;
    info.offsetX = offsetX_;
    info.offsetY = offsetY_;
    info.isSamplingOn = isSamplingOn_;
    info.samplingTranslateX = samplingTranslateX_;
    info.samplingTranslateY = samplingTranslateY_;
    info.samplingScale = samplingScale_;
    info.colorGamut = colorGamut_;
    info.state = state_;
    info.skipFrameInterval = skipFrameInterval_;
    info.expectedRefreshRate = expectedRefreshRate_;
    info.skipFrameStrategy = skipFrameStrategy_;
    info.isEqualVsyncPeriod = isEqualVsyncPeriod_;
    info.pixelFormat = pixelFormat_;
    info.hdrFormat = hdrFormat_;
    info.whiteList = whiteList_;
    info.enableVisibleRect = enableVisibleRect_;
    info.activeRect = activeRect_;
    info.maskRect = maskRect_;
    info.reviseRect = reviseRect_;
    return info;
}

bool RSScreenProperty::Marshalling(Parcel &data) const
{
    if (!data.WriteUint64(id_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint64 id err.");
        return false;
    }
    if (!data.WriteUint32(width_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 width err.");
        return false;
    }
    if (!data.WriteUint32(height_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 height err.");
        return false;
    }
    if (!data.WriteUint32(phyWidth_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 phyWidth err.");
        return false;
    }
    if (!data.WriteUint32(phyHeight_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 phyHeight err.");
        return false;
    }
    if (!data.WriteInt32(offsetX_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteInt32 offsetX err.");
        return false;
    }
    if (!data.WriteInt32(offsetY_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteInt32 offsetY err.");
        return false;
    }
    if (!data.WriteBool(isSamplingOn_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteBool isSamplingOn err.");
        return false;
    }
    if (!data.WriteInt32(static_cast<int32_t>(samplingDistance_))) {
        ROSEN_LOGE("WriteScreenProperty: Write samplingDistance err.");
        return false;
    }
    if (!data.WriteFloat(samplingTranslateX_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteFloat samplingTranslateX err.");
        return false;
    }
    if (!data.WriteFloat(samplingTranslateY_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteFloat samplingTranslateY err.");
        return false;
    }
    if (!data.WriteFloat(samplingScale_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteFloat samplingScale err.");
        return false;
    }
    if (!data.WriteUint32(static_cast<uint32_t>(colorGamut_))) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 colorGamut err.");
        return false;
    }
    if (!data.WriteUint8(static_cast<uint8_t>(state_))) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint8 state err.");
        return false;
    }
    if (!data.WriteUint32(static_cast<uint32_t>(correction_))) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 correction err.");
        return false;
    }
    if (!data.WriteBool(canvasRotation_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteBool canvasRotation err.");
        return false;
    }
    if (!data.WriteBool(autoBufferRotation_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteBool autoBufferRotation err.");
        return false;
    }
    uint32_t whiteListSize = whiteList_.size();
    if (!data.WriteUint32(whiteListSize)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 whiteListSize err.");
        return false;
    }
    for (auto screenId : whiteList_) {
        if (!data.WriteUint64(screenId)) {
            ROSEN_LOGE("WriteScreenProperty: WriteUint64 whiteList err.");
            return false;
        }
    }
#ifdef ROSEN_OHOS
    if (!activeRect_.Marshalling(data)) {
        ROSEN_LOGE("WriteScreenProperty: Marshalling activeRect err.");
        return false;
    }
    if (!maskRect_.Marshalling(data)) {
        ROSEN_LOGE("WriteScreenProperty: Marshalling maskRect err.");
        return false;
    }
    if (!reviseRect_.Marshalling(data)) {
        ROSEN_LOGE("WriteScreenProperty: Marshalling reviseRect err.");
        return false;
    }
#endif
    if (!data.WriteUint32(skipFrameInterval_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 skipFrameInterval err.");
        return false;
    }
    if (!data.WriteUint32(expectedRefreshRate_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 expectedRefreshRate err.");
        return false;
    }
    if (!data.WriteInt32(static_cast<int32_t>(skipFrameStrategy_))) {
        ROSEN_LOGE("WriteScreenProperty: Write skipFrameStrategy err.");
        return false;
    }
    if (!data.WriteBool(isEqualVsyncPeriod_)) {
        ROSEN_LOGE("WriteScreenProperty: Write isEqualVsyncPeriod err.");
        return false;
    }
    if (!data.WriteInt32(static_cast<int32_t>(pixelFormat_))) {
        ROSEN_LOGE("WriteScreenProperty: Write pixelFormat err.");
        return false;
    }
    if (!data.WriteUint32(static_cast<uint32_t>(hdrFormat_))) {
        ROSEN_LOGE("WriteScreenProperty: WriteUint32 hdrFormat err.");
        return false;
    }
    if (!data.WriteBool(enableVisibleRect_)) {
        ROSEN_LOGE("WriteScreenProperty: Write enableVisibleRect err.");
        return false;
    }
    if (!data.WriteInt32(mainScreenVisibleRect_.x) || !data.WriteInt32(mainScreenVisibleRect_.y) ||
        !data.WriteInt32(mainScreenVisibleRect_.w) || !data.WriteInt32(mainScreenVisibleRect_.h)) {
        ROSEN_LOGE("WriteScreenProperty: Write mainScreenVisibleRect err.");
        return false;
    }
    if (!data.WriteBool(isSupportRotation_)) {
        ROSEN_LOGE("WriteScreenProperty: Write isSupportRotation err.");
        return false;
    }

    uint32_t blackListSize = blackList_.size();
    if (!data.WriteUint32(blackListSize)) {
        ROSEN_LOGE("WriteScreenProperty: WriteInt32 blackListSize err.");
        return false;
    }
    for (auto nodeId : blackList_) {
        if (!data.WriteUint64(nodeId)) {
            ROSEN_LOGE("WriteScreenProperty: WriteUint64 blackList err.");
            return false;
        }
    }

    uint32_t typeBlackListSize = typeBlackList_.size();
    if (!data.WriteUint32(typeBlackListSize)) {
        ROSEN_LOGE("WriteScreenProperty: WriteInt32 typeBlackListSize err.");
        return false;
    }
    for (auto nodeType : typeBlackList_) {
        if (!data.WriteUint8(nodeType)) {
            ROSEN_LOGE("WriteScreenProperty: WriteUint64 typeBlackList err.");
            return false;
        }
    }

    uint32_t securityExemptionListSize = securityExemptionList_.size();
    if (!data.WriteUint32(securityExemptionListSize)) {
        ROSEN_LOGE("WriteScreenProperty: WriteInt32 securityExemptionListSize err.");
        return false;
    }
    for (auto id : securityExemptionList_) {
        if (!data.WriteUint64(id)) {
            ROSEN_LOGE("WriteScreenProperty: WriteUint64 securityExemptionList err.");
            return false;
        }
    }

    if (securityMask_) {
        if (!data.WriteBool(true) || !data.WriteParcelable(securityMask_.get())) {
            ROSEN_LOGE("WriteScreenProperty: WriteBool[true] OR WriteParcelable[securityMask.get()] err.");
            return false;
        }
    } else {
        if (!data.WriteBool(false)) {
            ROSEN_LOGE("WriteScreenProperty: WriteBool [false] err.");
            return false;
        }
    }

    if (!data.WriteBool(skipWindow_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteBool skipWindow err.");
        return false;
    }
    if (!data.WriteUint32(powerStatus_)) {
        ROSEN_LOGE("WriteScreenProperty: WriteBool powerStatus err.");
        return false;
    }
    if (!data.WriteUint32(static_cast<uint32_t>(scaleMode_))) {
        ROSEN_LOGE("WriteScreenProperty: WriteBool scaleMode err.");
        return false;
    }

    return true;
}

RSScreenProperty* RSScreenProperty::Unmarshalling(Parcel &data)
{
    auto screenProperty = new RSScreenProperty();
    if (screenProperty->UnmarshallingData(data)) {
        return screenProperty;
    }
    return nullptr;
}

bool RSScreenProperty::UnmarshallingData(Parcel &data)
{
    if (!data.ReadUint64(id_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint64 id err.");
        return false;
    }
    if (!data.ReadUint32(width_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 width err.");
        return false;
    }
    if (!data.ReadUint32(height_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 height err.");
        return false;
    }
    if (!data.ReadUint32(phyWidth_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 phyWidth err.");
        return false;
    }
    if (!data.ReadUint32(phyHeight_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 phyHeight err.");
        return false;
    }
    if (!data.ReadInt32(offsetX_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadInt32 offsetX err.");
        return false;
    }
    if (!data.ReadInt32(offsetY_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadInt32 offsetY err.");
        return false;
    }
    if (!data.ReadBool(isSamplingOn_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool isSamplingOn err.");
        return false;
    }
    int32_t samplingDistance = 0;
    if (!data.ReadInt32(samplingDistance)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadInt32 samplingDistance err.");
        return false;
    }
    samplingDistance_ = static_cast<int>(samplingDistance);
    if (!data.ReadFloat(samplingTranslateX_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadFloat samplingTranslateX err.");
        return false;
    }
    if (!data.ReadFloat(samplingTranslateY_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadFloat samplingTranslateY err.");
        return false;
    }
    if (!data.ReadFloat(samplingScale_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadFloat samplingScale err.");
        return false;
    }
    uint32_t colorGamut = 0;
    if (!data.ReadUint32(colorGamut)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 colorGamut err.");
        return false;
    }
    colorGamut_ = static_cast<ScreenColorGamut>(colorGamut);
    uint8_t state = 0;
    if (!data.ReadUint8(state)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint8 state err.");
        return false;
    }
    state_ = static_cast<ScreenState>(state);
    uint32_t correction = 0;
    if (!data.ReadUint32(correction)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 rotation err.");
        return false;
    }
    correction_ = static_cast<ScreenRotation>(correction);

    if (!data.ReadBool(canvasRotation_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool canvasRotation err.");
        return false;
    }
    if (!data.ReadBool(autoBufferRotation_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool autoBufferRotation err.");
        return false;
    }
    // whiteList
    uint32_t whiteListSize = 0;
    ScreenId screenId = 0;
    if (!data.ReadUint32(whiteListSize)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 whiteListSize err.");
        return false;
    }
    for (auto i = 0; i < whiteListSize; i++) {
        if (!data.ReadUint64(screenId)) {
            ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 whiteList err.");
            return false;
        }
        whiteList_.emplace(screenId);
    }

// Rects
#ifdef ROSEN_OHOS
    if (!RSMarshallingHelper::Unmarshalling(data, activeRect_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: Marshalling activeRect err.");
        return false;
    }
    if (!RSMarshallingHelper::Unmarshalling(data, maskRect_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: Marshalling maskRect err.");
        return false;
    }
    if (!RSMarshallingHelper::Unmarshalling(data, reviseRect_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: Marshalling reviseRect err.");
        return false;
    }
#endif

    if (!data.ReadUint32(skipFrameInterval_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 skipFrameInterval err.");
        return false;
    }
    if (!data.ReadUint32(expectedRefreshRate_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 expectedRefreshRate err.");
        return false;
    }
    int32_t skipFrameStrategy = 0;
    if (!data.ReadInt32(skipFrameStrategy)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadInt32 skipFrameStrategy err.");
        return false;
    }
    skipFrameStrategy_ = static_cast<SkipFrameStrategy>(skipFrameStrategy);
    if (!data.ReadBool(isEqualVsyncPeriod_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool isEqualVsyncPeriod err.");
        return false;
    }
    int32_t pixelFormat = 0;
    if (!data.ReadInt32(pixelFormat)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadInt32 pixelFormat err.");
        return false;
    }
    pixelFormat_ = static_cast<GraphicPixelFormat>(pixelFormat);
    uint32_t hdrFormat = 0;
    if (!data.ReadUint32(hdrFormat)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 hdrFormat err.");
        return false;
    }
    hdrFormat_ = static_cast<ScreenHDRFormat>(hdrFormat);
    if (!data.ReadBool(enableVisibleRect_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool enableVisibleRect err.");
        return false;
    }

    int32_t x = -1;
    int32_t y = -1;
    int32_t w = -1;
    int32_t h = -1;
    if (!data.ReadInt32(x) || !data.ReadInt32(y) ||
        !data.ReadInt32(w) || !data.ReadInt32(h)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool visibleRect err.");
        return false;
    }
    mainScreenVisibleRect_ = {x, y, w, h};
    if (!data.ReadBool(isSupportRotation_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool isSupportRotation err.");
        return false;
    }

    uint32_t blackListSize = 0;
    NodeId nodeId = 0;
    blackList_.clear();
    if (!data.ReadUint32(blackListSize)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 blackListSize err.");
        return false;
    }
    for (auto i = 0; i < blackListSize; i++) {
        if (!data.ReadUint64(nodeId)) {
            ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint64 blackList err.");
            return false;
        }
        blackList_.emplace(nodeId);
    }

    uint32_t typeBlackListSize = 0;
    NodeType type = 0;
    typeBlackList_.clear();
    if (!data.ReadUint32(typeBlackListSize)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 typeBlackListSize err.");
        return false;
    }
    for (auto i = 0; i < typeBlackListSize; i++) {
        if (!data.ReadUint8(type)) {
            ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint8 typeBlackList err.");
            return false;
        }
        typeBlackList_.emplace(type);
    }

    uint32_t securityExemptionListSize = 0;
    NodeId securityExemptionId = 0;
    securityExemptionList_.clear();
    if (!data.ReadUint32(securityExemptionListSize)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 securityExemptionListSize err.");
        return false;
    }
    for (auto i = 0; i < securityExemptionListSize; i++) {
        if (!data.ReadUint64(securityExemptionId)) {
            ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint64 securityExemptionList err.");
            return false;
        }
        securityExemptionList_.emplace_back(securityExemptionId);
    }

    bool enable{false};
    if (!data.ReadBool(enable)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool securityMask err.");
        return false;
    }
    if (enable) {
        securityMask_ = std::shared_ptr<Media::PixelMap>(data.ReadParcelable<Media::PixelMap>());
    }

    if (!data.ReadBool(skipWindow_)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadBool skipWindow err.");
        return false;
    }

    uint32_t powerStatus = 0;
    if (!data.ReadUint32(powerStatus)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 powerStatus err.");
        return false;
    }
    powerStatus_ = static_cast<ScreenPowerStatus>(powerStatus);

    uint32_t scaleMode = 0;
    if (!data.ReadUint32(scaleMode)) {
        ROSEN_LOGE("RSScreenProperty::Unmarshalling: ReadUint32 scaleMode err.");
        return false;
    }
    scaleMode_ = static_cast<ScreenScaleMode>(scaleMode);
    return true;
}

} // namespace Rosen
} // namespace OHOS