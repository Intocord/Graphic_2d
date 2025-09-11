/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_BASE_SCREEN_MANAGER_RS_SCREEN_PROPERTY_H
#define RENDER_SERVICE_BASE_SCREEN_MANAGER_RS_SCREEN_PROPERTY_H

#include <unordered_set>

#include "common/rs_rect.h"
#include "rs_screen_info.h"

namespace OHOS::Rosen {
class RSScreenManager;
class RSB_EXPORT RSScreenProperty : public Parcelable {
public:
    RSScreenProperty();
    ~RSScreenProperty();

    bool Marshalling(Parcel &data) const override;
    static RSScreenProperty* Unmarshalling(Parcel &data);

    bool UnmarshallingData(Parcel &data);

    void SetId(ScreenId id);
    void SetWidth(uint32_t width);
    void SetHeight(uint32_t height);
    void SetPhyWidth(uint32_t phyWidth);
    void SetPhyHeight(uint32_t phyHeight);
    void SetOffsetX(int32_t offsetX);
    void SetOffsetY(int32_t offsetY);
    void SetIsSamplingOn(bool isSamplingOn);
    void SetSamplingTranslateX(float samplingTranslateX);
    void SetSamplingTranslateY(float samplingTranslateY);
    void SetSamplingScale(float samplingScale);
    void SetScreenColorGamut(ScreenColorGamut colorGamut);
    void SetState(ScreenState state);
    void SetScreenSkipFrameInterval(uint32_t skipFrameInterval);
    void SetScreenExpectedRefreshRate(uint32_t expectedRefreshRate);
    void SetScreenSkipFrameStrategy(SkipFrameStrategy skipFrameStrategy);
    void SetIsEqualVsyncPeriod(bool isEqualVsyncPeriod);
    void SetPixelFormat(GraphicPixelFormat pixelFormat);
    void SetScreenHDRFormat(ScreenHDRFormat hdrFormat);
    void SetWhiteList(std::unordered_set<uint64_t> whiteList);
    void SetEnableVisibleRect(bool enableVisibleRect);
    void SetActiveRect(RectI activeRect);
    void SetMaskRect(RectI maskRect);
    void SetReviseRect(RectI reviseRect);

    ScreenId GetScreenId() const;
    uint32_t GetWidth() const;
    uint32_t GetHeight() const;
    uint32_t GetPhyWidth() const;
    uint32_t GetPhyHeight() const;
    int32_t GetOffsetX() const;
    int32_t GetOffsetY() const;
    bool GetIsSamplingOn() const;
    float GetSamplingTranslateX() const;
    float GetSamplingTranslateY() const;
    float GetSamplingScale() const;
    ScreenColorGamut GetScreenColorGamut() const;
    ScreenState GetState() const;
    uint32_t GetScreenSkipFrameInterval() const;
    uint32_t GetScreenExpectedRefreshRate() const;
    SkipFrameStrategy GetScreenSkipFrameStrategy() const;
    bool GetEqualVsyncPeriod() const;
    GraphicPixelFormat GetPixelFormat() const;
    ScreenHDRFormat GetScreenHDRFormat() const;
    std::unordered_set<uint64_t> GetWhiteList() const;
    bool GetEnableVisibleRect() const;
    RectI GetActiveRect() const;
    RectI GetMaskRect() const;
    RectI GetReviseRect() const;
    ScreenInfo GetScreenInfo() const;

private:
    ScreenId id_ = INVALID_SCREEN_ID;
    uint32_t width_ = 0; // render resolution
    uint32_t height_ = 0;
    uint32_t phyWidth_ = 0; // physical screen resolution
    uint32_t phyHeight_ = 0;
    int32_t offsetX_ = 0;
    int32_t offsetY_ = 0;
    bool isSamplingOn_ = false;
    int samplingDistance_ = 1;
    float samplingTranslateX_ = 0.f;
    float samplingTranslateY_ = 0.f;
    float samplingScale_ = 1.f;
    ScreenColorGamut colorGamut_ = ScreenColorGamut::COLOR_GAMUT_SRGB;
    ScreenState state_ = ScreenState::UNKNOWN;
    ScreenRotation correction_ = ScreenRotation::ROTATION_0;
    bool canvasRotation_ = false;
    bool autoBufferRotation_ = false;
    std::unordered_set<uint64_t> whiteList_ = {};
    RectI activeRect_;
    RectI maskRect_;
    RectI reviseRect_;

    uint32_t skipFrameInterval_ = DEFAULT_SKIP_FRAME_INTERVAL; // skip frame interval for change screen refresh rate
    uint32_t expectedRefreshRate_ = INVALID_EXPECTED_REFRESH_RATE;
    SkipFrameStrategy skipFrameStrategy_ = SKIP_FRAME_BY_INTERVAL;
    bool isEqualVsyncPeriod_ = true;

    GraphicPixelFormat pixelFormat_ = GraphicPixelFormat::GRAPHIC_PIXEL_FMT_RGBA_8888;
    ScreenHDRFormat hdrFormat_ = ScreenHDRFormat::NOT_SUPPORT_HDR;

    bool enableVisibleRect_ = false;
    Rect mainScreenVisibleRect_ = {};
    bool isSupportRotation_ = false;

    std::unordered_set<NodeId> blackList_;
    std::unordered_set<NodeType> typeBlackList_;
    std::vector<NodeId> securityExemptionList_;
    std::shared_ptr<Media::PixelMap> securityMask_;
    bool skipWindow_ = false;

    ScreenPowerStatus powerStatus_;
    ScreenScaleMode scaleMode_ = ScreenScaleMode::UNISCALE_MODE; // just for virtual screen to use

    friend class RSScreenManager;
};
}  // namespace OHOS::Rosen
#endif  // RENDER_SERVICE_BASE_SCREEN_MANAGER_RS_SCREEN_PROPERTY_H