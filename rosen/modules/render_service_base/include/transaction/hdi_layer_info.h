/*
* Copyright (c) 2021 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_BASE_TRANSACTION_HDI_LAYER_INFO_H
#define RENDER_SERVICE_BASE_TRANSACTION_HDI_LAYER_INFO_H

#include <string>
#include "iconsumer_surface.h"
#include "ibuffer_release_listener.h"
#include <surface.h>
#include <sync_fence.h>
#include "graphic_error.h"
#include "hdi_display_type.h"
#include "buffer_utils.h"
#include "message_parcel.h"
#include "refbase.h"

namespace OHOS {
namespace Rosen {
static const std::map<GraphicTransformType, std::string> TransformTypeStrs = {
    {GRAPHIC_ROTATE_NONE,                    "0 <no rotation>"},
    {GRAPHIC_ROTATE_90,                      "1 <rotation by 90 degrees>"},
    {GRAPHIC_ROTATE_180,                     "2 <rotation by 180 degrees>"},
    {GRAPHIC_ROTATE_270,                     "3 <rotation by 270 degrees>"},
    {GRAPHIC_FLIP_H,                         "4 <flip horizontally>"},
    {GRAPHIC_FLIP_V,                         "5 <flip vertically>"},
    {GRAPHIC_FLIP_H_ROT90,                   "6 <flip horizontally and rotate 90 degrees>"},
    {GRAPHIC_FLIP_V_ROT90,                   "7 <flip vertically and rotate 90 degrees>"},
    {GRAPHIC_FLIP_H_ROT180,                  "8 <flip horizontally and rotate 180 degrees>"},
    {GRAPHIC_FLIP_V_ROT180,                  "9 <flip vertically and rotate 180 degrees>"},
    {GRAPHIC_FLIP_H_ROT270,                  "10 <flip horizontally and rotate 270 degrees>"},
    {GRAPHIC_FLIP_V_ROT270,                  "11 <flip vertically and rotate 270 degrees>"},
    {GRAPHIC_ROTATE_BUTT,                    "12 <uninitialized>"},
};

static const std::map<GraphicCompositionType, std::string> CompositionTypeStrs = {
    {GRAPHIC_COMPOSITION_CLIENT,             "0 <client composistion>"},
    {GRAPHIC_COMPOSITION_DEVICE,             "1 <device composistion>"},
    {GRAPHIC_COMPOSITION_CURSOR,             "2 <cursor composistion>"},
    {GRAPHIC_COMPOSITION_VIDEO,              "3 <video composistion>"},
    {GRAPHIC_COMPOSITION_DEVICE_CLEAR,       "4 <device clear composistion>"},
    {GRAPHIC_COMPOSITION_CLIENT_CLEAR,       "5 <client clear composistion>"},
    {GRAPHIC_COMPOSITION_TUNNEL,             "6 <tunnel composistion>"},
    {GRAPHIC_COMPOSITION_SOLID_COLOR,        "7 <layercolor composition>"},
    {GRAPHIC_COMPOSITION_BUTT,               "8 <uninitialized>"},
};

static const std::map<GraphicBlendType, std::string> BlendTypeStrs = {
    {GRAPHIC_BLEND_NONE,                     "0 <No blending>"},
    {GRAPHIC_BLEND_CLEAR,                    "1 <CLEAR blending>"},
    {GRAPHIC_BLEND_SRC,                      "2 <SRC blending>"},
    {GRAPHIC_BLEND_SRCOVER,                  "3 <SRC_OVER blending>"},
    {GRAPHIC_BLEND_DSTOVER,                  "4 <DST_OVER blending>"},
    {GRAPHIC_BLEND_SRCIN,                    "5 <SRC_IN blending>"},
    {GRAPHIC_BLEND_DSTIN,                    "6 <DST_IN blending>"},
    {GRAPHIC_BLEND_SRCOUT,                   "7 <SRC_OUT blending>"},
    {GRAPHIC_BLEND_DSTOUT,                   "8 <DST_OUT blending>"},
    {GRAPHIC_BLEND_SRCATOP,                  "9 <SRC_ATOP blending>"},
    {GRAPHIC_BLEND_DSTATOP,                  "10 <DST_ATOP blending>"},
    {GRAPHIC_BLEND_ADD,                      "11 <ADD blending>"},
    {GRAPHIC_BLEND_XOR,                      "12 <XOR blending>"},
    {GRAPHIC_BLEND_DST,                      "13 <DST blending>"},
    {GRAPHIC_BLEND_AKS,                      "14 <AKS blending>"},
    {GRAPHIC_BLEND_AKD,                      "15 <AKD blending>"},
    {GRAPHIC_BLEND_BUTT,                     "16 <Uninitialized>"},
};

class HdiLayerInfo : public RefBase {
public:
    HdiLayerInfo() = default;
    virtual ~HdiLayerInfo() = default;

    enum class LayerMask {
        LAYER_MASK_NORMAL = 0,
        LAYER_MASK_HBM_SYNC = 1,   // enable fingerprint
    };

    /* rs create and set/get layer info begin */
    static sptr<HdiLayerInfo> CreateHdiLayerInfo()
    {
        sptr<HdiLayerInfo> layerInfo = new HdiLayerInfo();
        return layerInfo;
    }

    void SetSurface(const sptr<IConsumerSurface> &surface)
    {
        cSurface_ = surface;
    }

    void SetBuffer(const sptr<SurfaceBuffer> &sbuffer, const sptr<SyncFence> &acquireFence)
    {
        sbuffer_ = sbuffer;
        acquireFence_ = acquireFence;
    }

    void SetPreBuffer(const sptr<SurfaceBuffer> &buffer)
    {
        pbuffer_ = buffer;
    }

    void SetZorder(int32_t zOrder)
    {
        zOrder_ = static_cast<uint32_t>(zOrder);
    }

    void SetType(const GraphicLayerType& layerType)
    {
        layerType_ = layerType;
    }

    GraphicLayerType GetType() const
    {
        return layerType_;
    }

    void SetAlpha(const GraphicLayerAlpha &alpha)
    {
        layerAlpha_ = alpha;
    }

    void SetTransform(GraphicTransformType type)
    {
        transformType_ = type;
    }

    void SetCompositionType(GraphicCompositionType type)
    {
        compositionType_ = type;
    }

    void SetVisibleRegions(const std::vector<GraphicIRect> &visibleRegions)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        visibleRegions_ = visibleRegions;
    }

    void SetDirtyRegions(const std::vector<GraphicIRect> &dirtyRegions)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        dirtyRegions_ = dirtyRegions;
    }

    void SetBlendType(GraphicBlendType type)
    {
        blendType_ = type;
    }

    void SetCropRect(const GraphicIRect &crop)
    {
        cropRect_ = crop;
    }

    void SetPreMulti(bool preMulti)
    {
        preMulti_ = preMulti;
    }

    void SetLayerSize(const GraphicIRect &layerRect)
    {
        layerRect_ = layerRect;
    }

    void SetBoundSize(const GraphicIRect &boundRect)
    {
        boundRect_ = boundRect;
    }

    void SetLayerColor(GraphicLayerColor layerColor)
    {
        layerColor_ = layerColor;
    }

    void SetBackgroundColor(GraphicLayerColor backgroundColor)
    {
        backgroundColor_ = backgroundColor;
    }

    void SetCornerRadiusInfoForDRM(const std::vector<float>& drmCornerRadiusInfo)
    {
        drmCornerRadiusInfo_ = drmCornerRadiusInfo;
    }

    void SetColorTransform(const std::vector<float> &matrix)
    {
        colorTransformMatrix_ = matrix;
    }

    void SetColorDataSpace(GraphicColorDataSpace colorSpace)
    {
        colorSpace_ = colorSpace;
    }

    void SetMetaData(const std::vector<GraphicHDRMetaData> &metaData)
    {
        metaData_ = metaData;
    }

    void SetMetaDataSet(const GraphicHDRMetaDataSet &metaDataSet)
    {
        metaDataSet_ = metaDataSet;
    }

    void SetMatrix(GraphicMatrix matrix)
    {
        matrix_ = matrix;
    }

    void SetGravity(int32_t gravity)
    {
        gravity_ = gravity;
    }

    void SetUniRenderFlag(bool isUniRender)
    {
        isUniRender_ = isUniRender;
    }

    void SetTunnelHandleChange(bool change)
    {
        tunnelHandleChange_ = change;
    }

    void SetTunnelHandle(const sptr<SurfaceTunnelHandle> &handle)
    {
        tunnelHandle_ = handle;
    }

    bool IsSupportedPresentTimestamp() const
    {
        return IsSupportedPresentTimestamp_;
    }

    const GraphicPresentTimestamp &GetPresentTimestamp()
    {
        return presentTimestamp_;
    }

    /* rs create and set/get layer info end */

    /* hdiLayer get layer info begin */
    sptr<IConsumerSurface> GetSurface() const
    {
        return cSurface_;
    }

    sptr<SurfaceBuffer> GetBuffer() const
    {
        return sbuffer_;
    }

    sptr<SurfaceBuffer> GetPreBuffer() const
    {
        return pbuffer_;
    }

    uint32_t GetZorder() const
    {
        return zOrder_;
    }

    sptr<SyncFence> GetAcquireFence() const
    {
        return acquireFence_;
    }

    const GraphicLayerAlpha &GetAlpha()
    {
        return layerAlpha_;
    }

    GraphicTransformType GetTransformType() const
    {
        return transformType_;
    }

    GraphicCompositionType GetCompositionType() const
    {
        return compositionType_;
    }

    const std::vector<GraphicIRect> &GetVisibleRegions()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return visibleRegions_;
    }

    const std::vector<GraphicIRect> &GetDirtyRegions()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return dirtyRegions_;
    }

    GraphicBlendType GetBlendType() const
    {
        return blendType_;
    }

    const GraphicIRect &GetCropRect()
    {
        return cropRect_;
    }

    const GraphicIRect &GetLayerSize()
    {
        return layerRect_;
    }

    GraphicIRect GetBoundSize() const
    {
        return boundRect_;
    }

    GraphicMatrix GetMatrix() const
    {
        return matrix_;
    }

    int32_t GetGravity() const
    {
        return gravity_;
    }

    bool GetUniRenderFlag() const
    {
        return isUniRender_;
    }

    bool IsPreMulti() const
    {
        return preMulti_;
    }

    void SetWindowsName(std::vector<std::string>& windowsName)
    {
        windowsName_ = windowsName;
    }

    const std::vector<std::string>& GetWindowsName()
    {
        return windowsName_;
    }

    const std::vector<float> &GetColorTransform()
    {
        return colorTransformMatrix_;
    }

    GraphicColorDataSpace GetColorDataSpace() const
    {
        return colorSpace_;
    }

    GraphicLayerColor GetLayerColor() const
    {
        return layerColor_;
    }

    GraphicLayerColor GetBackgroundColor() const
    {
        return backgroundColor_;
    }

    const std::vector<float>& GetCornerRadiusInfoForDRM() const
    {
        return drmCornerRadiusInfo_;
    }

    std::vector<GraphicHDRMetaData> &GetMetaData()
    {
        return metaData_;
    }

    GraphicHDRMetaDataSet &GetMetaDataSet()
    {
        return metaDataSet_;
    }

    bool GetTunnelHandleChange() const
    {
        return tunnelHandleChange_;
    }

    sptr<SurfaceTunnelHandle> GetTunnelHandle() const
    {
        return tunnelHandle_;
    }

    void SetIsSupportedPresentTimestamp(bool isSupported)
    {
        IsSupportedPresentTimestamp_ = isSupported;
    }

    void SetPresentTimestamp(const GraphicPresentTimestamp &timestamp)
    {
        presentTimestamp_ = timestamp;
    }

    float GetSdrNit() const
    {
        return sdrNit_;
    }

    float GetDisplayNit() const
    {
        return displayNit_;
    }

    float GetBrightnessRatio() const
    {
        return brightnessRatio_;
    }

    void SetSdrNit(float sdrNit)
    {
        sdrNit_ = sdrNit;
    }

    void SetDisplayNit(float displayNit)
    {
        displayNit_ = displayNit;
    }

    void SetBrightnessRatio(float brightnessRatio)
    {
        brightnessRatio_ = brightnessRatio;
    }

    const std::vector<float>& GetLayerLinearMatrix() const
    {
        return layerLinearMatrix_;
    }

    void SetLayerLinearMatrix(const std::vector<float>& layerLinearMatrix)
    {
        layerLinearMatrix_ = layerLinearMatrix;
    }

    // source crop tuning
    int32_t GetLayerSourceTuning() const
    {
        return layerSource_;
    }

    void SetLayerSourceTuning(int32_t layerSouce)
    {
        layerSource_ = layerSouce;
    }

    void SetRotationFixed(bool rotationFixed)
    {
        rotationFixed_ = rotationFixed;
    }

    bool GetRotationFixed() const
    {
        return rotationFixed_;
    }

    void SetLayerArsr(bool arsrTag)
    {
        arsrTag_ = arsrTag;
    }

    bool GetLayerArsr() const
    {
        return arsrTag_;
    }

    void SetNeedBilinearInterpolation(bool need)
    {
        needBilinearInterpolation_ = need;
    }

    bool GetNeedBilinearInterpolation() const
    {
        return needBilinearInterpolation_;
    }

    void CopyLayerInfo(const sptr<HdiLayerInfo> &layerInfo)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        zOrder_ = layerInfo->GetZorder();
        layerRect_ = layerInfo->GetLayerSize();
        boundRect_ = layerInfo->GetBoundSize();
        visibleRegions_ = layerInfo->GetVisibleRegions();
        dirtyRegions_ = layerInfo->GetDirtyRegions();
        cropRect_ = layerInfo->GetCropRect();
        matrix_ = layerInfo->GetMatrix();
        gravity_ = layerInfo->GetGravity();
        layerAlpha_ = layerInfo->GetAlpha();
        transformType_ = layerInfo->GetTransformType();
        compositionType_ = layerInfo->GetCompositionType();
        blendType_ = layerInfo->GetBlendType();
        colorTransformMatrix_ = layerInfo->GetColorTransform();
        colorSpace_ = layerInfo->GetColorDataSpace();
        layerColor_ = layerInfo->GetLayerColor();
        metaData_ = layerInfo->GetMetaData();
        metaDataSet_ = layerInfo->GetMetaDataSet();
        tunnelHandle_ = layerInfo->GetTunnelHandle();
        tunnelHandleChange_ = layerInfo->GetTunnelHandleChange();
        sbuffer_ = layerInfo->GetBuffer();
        pbuffer_= layerInfo->GetPreBuffer();
        acquireFence_ = layerInfo->GetAcquireFence();
        preMulti_ = layerInfo->IsPreMulti();
        sdrNit_ = layerInfo->GetSdrNit();
        displayNit_ = layerInfo->GetDisplayNit();
        brightnessRatio_ = layerInfo->GetBrightnessRatio();
        layerLinearMatrix_ = layerInfo->GetLayerLinearMatrix();
        layerSource_ = layerInfo->GetLayerSourceTuning();
        rotationFixed_ = layerInfo->GetRotationFixed();
        arsrTag_ = layerInfo->GetLayerArsr();
        needBilinearInterpolation_ = layerInfo->GetNeedBilinearInterpolation();
    }

    void Dump(std::string &result) const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (TransformTypeStrs.find(transformType_) != TransformTypeStrs.end() &&
            CompositionTypeStrs.find(compositionType_) != CompositionTypeStrs.end() &&
            BlendTypeStrs.find(blendType_) != BlendTypeStrs.end()) {
            result += " zOrder = " + std::to_string(zOrder_) +
                ", visibleNum = " + std::to_string(visibleRegions_.size()) +
                ", transformType = " + TransformTypeStrs.at(transformType_) +
                ", compositionType = " + CompositionTypeStrs.at(compositionType_) +
                ", blendType = " + BlendTypeStrs.at(blendType_) +
                ", layerAlpha = [enGlobalAlpha(" + std::to_string(layerAlpha_.enGlobalAlpha) + "), enPixelAlpha(" +
                std::to_string(layerAlpha_.enPixelAlpha) + "), alpha0(" +
                std::to_string(layerAlpha_.alpha0) + "), alpha1(" +
                std::to_string(layerAlpha_.alpha1) + "), gAlpha(" +
                std::to_string(layerAlpha_.gAlpha) + ")].\n";
        }
        result += " layerRect = [" + std::to_string(layerRect_.x) + ", " +
            std::to_string(layerRect_.y) + ", " +
            std::to_string(layerRect_.w) + ", " +
            std::to_string(layerRect_.h) + "], ";
        result += "cropRect = [" + std::to_string(cropRect_.x) + ", " +
            std::to_string(cropRect_.y) + ", " +
            std::to_string(cropRect_.w) + ", " +
            std::to_string(cropRect_.h) + "],";
        for (decltype(visibleRegions_.size()) i = 0; i < visibleRegions_.size(); i++) {
            result += "visibleRegions[" + std::to_string(i) + "] = [" +
                std::to_string(visibleRegions_[i].x) + ", " +
                std::to_string(visibleRegions_[i].y) + ", " +
                std::to_string(visibleRegions_[i].w) + ", " +
                std::to_string(visibleRegions_[i].h) + "], ";
        }
        for (decltype(dirtyRegions_.size()) i = 0; i < dirtyRegions_.size(); i++) {
            result += "dirtyRegions[" + std::to_string(i) + "] = [" +
                std::to_string(dirtyRegions_[i].x) + ", " +
                std::to_string(dirtyRegions_[i].y) + ", " +
                std::to_string(dirtyRegions_[i].w) + ", " +
                std::to_string(dirtyRegions_[i].h) + "], ";
        }
        result += "layerColor = [R:" + std::to_string(layerColor_.r) + ", G:" +
            std::to_string(layerColor_.g) + ", B:" +
            std::to_string(layerColor_.b) + ", A:" +
            std::to_string(layerColor_.a) + "],";
        if (cSurface_ != nullptr) {
            cSurface_->Dump(result);
        }
        result += " displayNit = " + std::to_string(displayNit_) +
            ", brightnessRatio = " + std::to_string(brightnessRatio_) + ", ";
    }

    RosenError SetLayerMaskInfo(LayerMask mask)
    {
        switch (mask) {
            case LayerMask::LAYER_MASK_NORMAL:
            case LayerMask::LAYER_MASK_HBM_SYNC:
                break;
            default:
                return ROSEN_ERROR_INVALID_ARGUMENTS;
        }

        layerMask_ = mask;
        return ROSEN_ERROR_OK;
    }

    LayerMask GetLayerMaskInfo()
    {
        return layerMask_;
    }

    inline uint64_t GetNodeId()
    {
        return nodeId_;
    }

    void SetNodeId(uint64_t nodeId)
    {
        nodeId_ = nodeId;
    }
    /* hdiLayer get layer info end */

    bool Marshalling(MessageParcel &parcel) const
    {
        if (!parcel.WriteUint32(zOrder_)) {
            return false;
        }
        if (!parcel.WriteUint32(static_cast<uint32_t>(layerType_))) {
            return false;
        }
        if (!parcel.WriteInt32(layerRect_.x) || !parcel.WriteInt32(layerRect_.y) ||
            !parcel.WriteInt32(layerRect_.w) || !parcel.WriteInt32(layerRect_.h)) {
            return false;
        }
        if (!parcel.WriteInt32(boundRect_.x) || !parcel.WriteInt32(boundRect_.y) ||
            !parcel.WriteInt32(boundRect_.w) || !parcel.WriteInt32(boundRect_.h)) {
            return false;
        }

        if (!parcel.WriteUint32(visibleRegions_.size())) {
            return false;
        }
        for (const auto& region : visibleRegions_) {
            if (!parcel.WriteInt32(region.x) || !parcel.WriteInt32(region.y) ||
                !parcel.WriteInt32(region.w) || !parcel.WriteInt32(region.h)) {
                return false;
            }
        }

        if (!parcel.WriteUint32(dirtyRegions_.size())) {
            return false;
        }
        for (const auto& region : dirtyRegions_) {
            if (!parcel.WriteInt32(region.x) || !parcel.WriteInt32(region.y) ||
                !parcel.WriteInt32(region.w) || !parcel.WriteInt32(region.h)) {
                return false;
            }
        }

        if (!parcel.WriteInt32(cropRect_.x) || !parcel.WriteInt32(cropRect_.y) ||
            !parcel.WriteInt32(cropRect_.w) || !parcel.WriteInt32(cropRect_.h)) {
            return false;
        }

        if (!parcel.WriteInt32(gravity_) ||
            !parcel.WriteBool(isUniRender_) ||
            !parcel.WriteUint32(static_cast<uint32_t>(transformType_)) ||
            !parcel.WriteUint32(static_cast<uint32_t>(compositionType_)) ||
            !parcel.WriteUint32(static_cast<uint32_t>(blendType_)) ||
            !parcel.WriteBool(preMulti_) ||
            !parcel.WriteBool(needBilinearInterpolation_) ||
            !parcel.WriteInt32(static_cast<int32_t>(layerMask_)) ||
            !parcel.WriteInt32(sdrNit_) ||
            !parcel.WriteInt32(displayNit_) ||
            !parcel.WriteFloat(brightnessRatio_) ||
            !parcel.WriteUint64(nodeId_) ||
            !parcel.WriteInt32(layerSource_) ||
            !parcel.WriteBool(rotationFixed_) ||
            !parcel.WriteBool(arsrTag_)) {
            return false;
        }

        if (!parcel.WriteBool(layerAlpha_.enGlobalAlpha) ||
            !parcel.WriteBool(layerAlpha_.enPixelAlpha) ||
            !parcel.WriteUint8(layerAlpha_.alpha0) ||
            !parcel.WriteUint8(layerAlpha_.alpha1) ||
            !parcel.WriteUint8(layerAlpha_.gAlpha)) {
            return false;
        }

        if (!parcel.WriteUint8(layerColor_.r) || !parcel.WriteUint8(layerColor_.g) ||
            !parcel.WriteUint8(layerColor_.b) || !parcel.WriteUint8(layerColor_.a)) {
            return false;
        }

        if (!parcel.WriteUint8(backgroundColor_.r) || !parcel.WriteUint8(backgroundColor_.g) ||
            !parcel.WriteUint8(backgroundColor_.b) || !parcel.WriteUint8(backgroundColor_.a)) {
            return false;
        }

        if (!parcel.WriteUint32(static_cast<uint32_t>(colorSpace_))) {
            return false;
        }

        if (!parcel.WriteUint32(metaData_.size())) {
            return false;
        }
        for (const auto& meta : metaData_) {
            if (!parcel.WriteUint32(static_cast<uint32_t>(meta.key)) || !parcel.WriteFloat(meta.value)) {
                return false;
            }
        }

        if (!parcel.WriteUint32(static_cast<uint32_t>(metaDataSet_.key))) {
            return false;
        }
        if (!parcel.WriteUint32(metaDataSet_.metaData.size())) {
            return false;
        }
        for (const auto& data : metaDataSet_.metaData) {
            if (!parcel.WriteUint8(data)) {
                return false;
            }
        }

        if (!parcel.WriteUint32(windowsName_.size())) {
            return false;
        }
        for (const auto& name : windowsName_) {
            if (!parcel.WriteString(name)) {
                return false;
            }
        }

        if (!parcel.WriteBool(tunnelHandleChange_)) {
            return false;
        }

        if (!parcel.WriteBool(IsSupportedPresentTimestamp_)) {
            return false;
        }

        if (!parcel.WriteUint32(static_cast<uint32_t>(presentTimestamp_.type)) || 
            !parcel.WriteInt64(presentTimestamp_.time)) {
            return false;
        }

        if (!parcel.WriteFloatVector(colorTransformMatrix_)) {
            return false;
        }

        if (pbuffer_ != nullptr && WriteSurfaceBufferImpl(parcel, pbuffer_->GetSeqNum(), pbuffer_) != GSERROR_OK) {
            return false;
        }

        if (sbuffer_ != nullptr && WriteSurfaceBufferImpl(parcel, sbuffer_->GetSeqNum(), sbuffer_) != GSERROR_OK) {
            return false;
        }

        if (acquireFence_ != nullptr) {
            if (!acquireFence_->WriteToMessageParcel(parcel)) {
                return false;
            }
        } else {
            if (!SyncFence::InvalidFence()->WriteToMessageParcel(parcel)) {
                return false;
            }
        }

        if (!parcel.WriteFloatVector(drmCornerRadiusInfo_)) {
            return false;
        }

        if (!parcel.WriteFloat(matrix_.scaleX) || !parcel.WriteFloat(matrix_.skewX) ||
            !parcel.WriteFloat(matrix_.transX) || !parcel.WriteFloat(matrix_.skewY) ||
            !parcel.WriteFloat(matrix_.scaleY) || !parcel.WriteFloat(matrix_.transY) ||
            !parcel.WriteFloat(matrix_.pers0) || !parcel.WriteFloat(matrix_.pers1) ||
            !parcel.WriteFloat(matrix_.pers2)) {
            return false;
        }

        if (!parcel.WriteRemoteObject(releaseListener_ ? releaseListener_->AsObject() : nullptr)) {
            return false;
        }

        return true;
    }

    void SetBufferReleaseListener(const sptr<IBufferReleaseListener>& listener)
    {
        releaseListener_ = listener;
    }

    bool Unmarshalling(MessageParcel &parcel)
    {
        uint32_t zOrder;
        if (!parcel.ReadUint32(zOrder)) {
            return false;
        }
        zOrder_ = zOrder;

        uint32_t layerType;
        if (!parcel.ReadUint32(layerType)) {
            return false;
        }
        layerType_ = static_cast<GraphicLayerType>(layerType);

        if (!parcel.ReadInt32(layerRect_.x) || !parcel.ReadInt32(layerRect_.y) ||
            !parcel.ReadInt32(layerRect_.w) || !parcel.ReadInt32(layerRect_.h)) {
            return false;
        }

        if (!parcel.ReadInt32(boundRect_.x) || !parcel.ReadInt32(boundRect_.y) ||
            !parcel.ReadInt32(boundRect_.w) || !parcel.ReadInt32(boundRect_.h)) {
            return false;
        }

        uint32_t visibleSize;
        if (!parcel.ReadUint32(visibleSize)) {
            return false;
        }
        visibleRegions_.clear();
        for (uint32_t i = 0; i < visibleSize; i++) {
            GraphicIRect region;
            if (!parcel.ReadInt32(region.x) || !parcel.ReadInt32(region.y) ||
                !parcel.ReadInt32(region.w) || !parcel.ReadInt32(region.h)) {
                return false;
            }
            visibleRegions_.push_back(region);
        }

        uint32_t dirtySize;
        if (!parcel.ReadUint32(dirtySize)) {
            return false;
        }
        dirtyRegions_.clear();
        for (uint32_t i = 0; i < dirtySize; i++) {
            GraphicIRect region;
            if (!parcel.ReadInt32(region.x) || !parcel.ReadInt32(region.y) ||
                !parcel.ReadInt32(region.w) || !parcel.ReadInt32(region.h)) {
                return false;
            }
            dirtyRegions_.push_back(region);
        }

        if (!parcel.ReadInt32(cropRect_.x) || !parcel.ReadInt32(cropRect_.y) ||
            !parcel.ReadInt32(cropRect_.w) || !parcel.ReadInt32(cropRect_.h)) {
            return false;
        }

        uint32_t transformType, compositionType, blendType;
        int32_t layerMaskInt;
        if (!parcel.ReadInt32(gravity_) ||
            !parcel.ReadBool(isUniRender_) ||
            !parcel.ReadUint32(transformType) ||
            !parcel.ReadUint32(compositionType) ||
            !parcel.ReadUint32(blendType) ||
            !parcel.ReadBool(preMulti_) ||
            !parcel.ReadBool(needBilinearInterpolation_) ||
            !parcel.ReadInt32(layerMaskInt) ||
            !parcel.ReadInt32(sdrNit_) ||
            !parcel.ReadInt32(displayNit_) ||
            !parcel.ReadFloat(brightnessRatio_) ||
            !parcel.ReadUint64(nodeId_) ||
            !parcel.ReadInt32(layerSource_) ||
            !parcel.ReadBool(rotationFixed_) ||
            !parcel.ReadBool(arsrTag_)) {
            return false;
        }

        transformType_ = static_cast<GraphicTransformType>(transformType);
        compositionType_ = static_cast<GraphicCompositionType>(compositionType);
        blendType_ = static_cast<GraphicBlendType>(blendType);
        layerMask_ = static_cast<LayerMask>(layerMaskInt);

        if (!parcel.ReadBool(layerAlpha_.enGlobalAlpha) ||
            !parcel.ReadBool(layerAlpha_.enPixelAlpha) ||
            !parcel.ReadUint8(layerAlpha_.alpha0) ||
            !parcel.ReadUint8(layerAlpha_.alpha1) ||
            !parcel.ReadUint8(layerAlpha_.gAlpha)) {
            return false;
        }

        if (!parcel.ReadUint8(layerColor_.r) || !parcel.ReadUint8(layerColor_.g) ||
            !parcel.ReadUint8(layerColor_.b) || !parcel.ReadUint8(layerColor_.a)) {
            return false;
        }

        if (!parcel.ReadUint8(backgroundColor_.r) || !parcel.ReadUint8(backgroundColor_.g) ||
            !parcel.ReadUint8(backgroundColor_.b) || !parcel.ReadUint8(backgroundColor_.a)) {
            return false;
        }

        uint32_t colorSpaceValue;
        if (!parcel.ReadUint32(colorSpaceValue)) {
            return false;
        }
        colorSpace_ = static_cast<GraphicColorDataSpace>(colorSpaceValue);

        uint32_t metaDataSize;
        if (!parcel.ReadUint32(metaDataSize)) {
            return false;
        }
        metaData_.clear();
        for (uint32_t i = 0; i < metaDataSize; i++) {
            GraphicHDRMetaData meta;
            uint32_t keyValue;
            if (!parcel.ReadUint32(keyValue) || !parcel.ReadFloat(meta.value)) {
                return false;
            }
            meta.key = static_cast<GraphicHDRMetadataKey>(keyValue);
            metaData_.push_back(meta);
        }

        uint32_t metaDataSetKey;
        if (!parcel.ReadUint32(metaDataSetKey)) {
            return false;
        }
        metaDataSet_.key = static_cast<GraphicHDRMetadataKey>(metaDataSetKey);

        uint32_t metaDataSetSize;
        if (!parcel.ReadUint32(metaDataSetSize)) {
            return false;
        }
        metaDataSet_.metaData.clear();
        for (uint32_t i = 0; i < metaDataSetSize; i++) {
            uint8_t data;
            if (!parcel.ReadUint8(data)) {
                return false;
            }
            metaDataSet_.metaData.push_back(data);
        }

        uint32_t windowsNameSize;
        if (!parcel.ReadUint32(windowsNameSize)) {
            return false;
        }
        windowsName_.clear();
        for (uint32_t i = 0; i < windowsNameSize; i++) {
            std::string name;
            if (!parcel.ReadString(name)) {
                return false;
            }
            windowsName_.push_back(name);
        }

        if (!parcel.ReadBool(IsSupportedPresentTimestamp_)) {
            return false;
        }

        uint32_t timestampType;
        if (!parcel.ReadUint32(timestampType) || !parcel.ReadInt64(presentTimestamp_.time)) {
            return false;
        }
        presentTimestamp_.type = static_cast<GraphicPresentTimestampType>(timestampType);

        if (!parcel.ReadFloatVector(&colorTransformMatrix_)) {
            return false;
        }

        uint32_t sequence = 0;
        if (ReadSurfaceBufferImpl(parcel, sequence, pbuffer_) != GSERROR_OK) {
            return false;
        }

        if (ReadSurfaceBufferImpl(parcel, sequence, sbuffer_) != GSERROR_OK) {
            return false;
        } 

        acquireFence_ = SyncFence::ReadFromMessageParcel(parcel);
        if (acquireFence_ == nullptr) {
            return false;
        }

        if (!parcel.ReadFloatVector(&drmCornerRadiusInfo_)) {
            return false;
        }

        if (!parcel.ReadFloat(matrix_.scaleX) || !parcel.ReadFloat(matrix_.skewX) ||
            !parcel.ReadFloat(matrix_.transX) || !parcel.ReadFloat(matrix_.skewY) ||
            !parcel.ReadFloat(matrix_.scaleY) || !parcel.ReadFloat(matrix_.transY) ||
            !parcel.ReadFloat(matrix_.pers0) || !parcel.ReadFloat(matrix_.pers1) ||
            !parcel.ReadFloat(matrix_.pers2)) {
            return false;
        }

        auto remoteObject = parcel.ReadRemoteObject();
        if (remoteObject != nullptr) {
            releaseListener_ = iface_cast<IBufferReleaseListener>(remoteObject);
        }

        return true;
    }

    void ReleasePreBuffer(const sptr<SyncFence>& fence)
    {
        if (pbuffer_ == nullptr) {
            return;
        }
        if (releaseListener_ != nullptr) {
            releaseListener_->OnBufferReleased(pbuffer_, fence);
        } else {
            cSurface_->ReleaseBuffer(pbuffer_, fence);
        }
    }

private:
    sptr<IBufferReleaseListener> releaseListener_;
    uint32_t zOrder_ = 0;
    GraphicLayerType layerType_ = GraphicLayerType::GRAPHIC_LAYER_TYPE_GRAPHIC;
    GraphicIRect layerRect_;
    GraphicIRect boundRect_; // node's bound width and height related to this layer, used for uni render redraw
    std::vector<GraphicIRect> visibleRegions_;
    std::vector<GraphicIRect> dirtyRegions_;
    GraphicIRect cropRect_;
    GraphicMatrix matrix_; // matrix used for uni render redraw
    int32_t gravity_; // used for uni render redraw
    bool isUniRender_ = false; // true for uni render layer (DisplayNode)
    GraphicLayerAlpha layerAlpha_;
    GraphicTransformType transformType_ = GraphicTransformType::GRAPHIC_ROTATE_BUTT;
    GraphicCompositionType compositionType_;
    GraphicBlendType blendType_;
    std::vector<float> colorTransformMatrix_;
    GraphicLayerColor layerColor_;
    GraphicLayerColor backgroundColor_;
    GraphicColorDataSpace colorSpace_ = GraphicColorDataSpace::GRAPHIC_COLOR_DATA_SPACE_UNKNOWN;
    std::vector<GraphicHDRMetaData> metaData_;
    GraphicHDRMetaDataSet metaDataSet_;
    sptr<SurfaceTunnelHandle> tunnelHandle_ = nullptr;
    std::vector<std::string> windowsName_;
    bool tunnelHandleChange_ = false;
    bool IsSupportedPresentTimestamp_ = false;
    GraphicPresentTimestamp presentTimestamp_ = {GRAPHIC_DISPLAY_PTS_UNSUPPORTED, 0};

    sptr<IConsumerSurface> cSurface_ = nullptr;
    sptr<SyncFence> acquireFence_ = SyncFence::InvalidFence();
    sptr<SurfaceBuffer> sbuffer_ = nullptr;
    sptr<SurfaceBuffer> pbuffer_ = nullptr;
    bool preMulti_ = false;
    bool needBilinearInterpolation_ = false;
    LayerMask layerMask_ = LayerMask::LAYER_MASK_NORMAL;
    mutable std::mutex mutex_;
    int32_t sdrNit_ = 500; // default sdr nit
    int32_t displayNit_ = 500; // default luminance for sdr
    float brightnessRatio_ = 1.0f; // default ratio for sdr
    std::vector<float> layerLinearMatrix_
        = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f}; // matrix for linear colorspace
    uint64_t nodeId_ = 0;
    int32_t layerSource_ = 0; // default layer source tag
    bool rotationFixed_ = false;
    bool arsrTag_ = true;
    std::vector<float> drmCornerRadiusInfo_;
};
using LayerInfoPtr = sptr<HdiLayerInfo>;
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_TRANSACTION_HDI_LAYER_INFO_H