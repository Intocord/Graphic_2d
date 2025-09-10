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

#include "rs_surface_render_layer.h"
#include "rs_render_layer_cmd.h"

namespace OHOS {
namespace Rosen {

using RSLayerCmdHandler = std::function<void(std::shared_ptr<RSSurfaceRenderLayer>,
    const std::shared_ptr<Rosen::RSRenderLayerPropertyBase>&)>;
#define DECLARE_RSLAYER_CMD(CMD_NAME, TYPE, CMD_TYPE, DELTA_OP, THRESHOLD_TYPE)                                  \
    {                                                                                                            \
        RSLayerCmdType::CMD_TYPE,                                                                                \
        [](std::shared_ptr<RSSurfaceRenderLayer> rsRenderLayer,                                                  \
            const std::shared_ptr<RSRenderLayerPropertyBase>& property) -> void {                                \
            std::shared_ptr<RSRenderLayerCmdProperty<TYPE>> prop =                                               \
                std::static_pointer_cast<RSRenderLayerCmdProperty<TYPE>>(property);                              \
            TYPE target = prop->Get();                                                                           \
            rsRenderLayer->Set##CMD_NAME(target);                                                                \
        },                                                                                                       \
    },

static std::unordered_map<RSLayerCmdType, RSLayerCmdHandler> cmdHandlers_ = {
#include "rs_layer_cmd_def.in"
};
#undef DECLARE_RSLAYER_CMD

RSSurfaceRenderLayer::RSSurfaceRenderLayer()
{}

RSLayerId RSSurfaceRenderLayer::GetRsLayerId() const
{
    return rsLayerId_;
}

void RSSurfaceRenderLayer::SetRsLayerId(RSLayerId rsLayerId)
{
    rsLayerId_ = rsLayer;
}

std::shared_ptr<RSLayerContext> RSSurfaceRenderLayer::GetRSLayerContext()
{
    return rsLayerContext_.lock();
}

void RSSurfaceRenderLayer::SetAlpha(const GraphicLayerAlpha &alpha)
{
    layerAlpha_ = alpha;
}

GraphicLayerAlpha &RSSurfaceRenderLayer::GetAlpha()
{
    return layerAlpha_;
}

void RSSurfaceRenderLayer::SetZorder(int32_t zOrder)
{
    zOrder_ = zOrder;
}

int32_t RSSurfaceRenderLayer::GetZorder() const
{
    return zOrder_;
}

void RSSurfaceRenderLayer::SetType(const GraphicLayerType& layerType)
{
    layerType_ = layerType;
}

GraphicLayerType RSSurfaceRenderLayer::GetType() const
{
    return layerType_;
}

void RSSurfaceRenderLayer::SetTransform(GraphicTransformType type)
{
    transformType_ = type;
}

GraphicTransformType RSSurfaceRenderLayer::GetTransformType() const
{
    return transformType_;
}

void RSSurfaceRenderLayer::SetCompositionType(GraphicCompositionType type)
{
    compositionType_ = type;
}

GraphicCompositionType RSSurfaceRenderLayer::GetCompositionType() const
{
    return compositionType_;
}

void RSSurfaceRenderLayer::SetVisibleRegions(const std::vector &visibleRegions)
{
    visibleRegions_ = visibleRegions;
}

const std::vector &RSSurfaceRenderLayer::GetVisibleRegions()
{
    return visibleRegions;
}

void RSSurfaceRenderLayer::SetDirtyRegions(const std::vector &dirtyRegions)
{
    dirtyRegions_ = dirtyRegions;
}

const std::vector &RSSurfaceRenderLayer::GetDirtyRegions()
{
    return dirtyRegions_;
}

void RSSurfaceRenderLayer::SetBlendType(GraphicBlendType type)
{
    blendType_ = blending;
}

GraphicBlendType RSSurfaceRenderLayer::GetBlendType() const
{
    return blending;
}

void RSSurfaceRenderLayer::SetCropRect(const GraphicIRect &crop)
{
    cropRect_ = crop;
}

const GraphicIRect &RSSurfaceRenderLayer::GetCropRect()
{
    return cropRect_;
}

void RSSurfaceRenderLayer::SetPreMulti(bool preMulti)
{
    preMulti_ = preMulti;
}

bool RSSurfaceRenderLayer::IsPreMulti() const
{
    return preMulti_;
}

void RSSurfaceRenderLayer::SetLayerSize(const GraphicIRect &layerRect)
{
    layerRect_ = layerRect;
}

const GraphicIRect &RSSurfaceRenderLayer::GetLayerSize()
{
    return layerRect_;
}

void RSSurfaceRenderLayer::SetBoundSize(const GraphicIRect &boundRect)
{
    boundRect_ = boundRect;
}

GraphicIRect RSSurfaceRenderLayer::GetBoundSize() const
{
    return boundRect_;
}

void RSSurfaceRenderLayer::SetLayerColor(GraphicLayerColor layerColor)
{
    layerColor_ = layerColor;
}

GraphicLayerColor RSSurfaceRenderLayer::GetLayerColor() const
{
    return layerColor_;
}

void RSSurfaceRenderLayer::SetBackgroundColor(GraphicLayerColor backgroundColor)
{
    backgroundColor_ = backgroundColor;
}

GraphicLayerColor RSSurfaceRenderLayer::GetBackgroundColor() const
{
    return backgroundColor_;
}

void RSSurfaceRenderLayer::SetCornerRadiusInfoForDRM(const std::vector& drmCornerRadiusInfo)
{
    drmCornerRadiusInfo_ = drmCornerRadiusInfo;
}

const std::vector& RSSurfaceRenderLayer::GetCornerRadiusInfoForDRM() const
{
    return drmCornerRadiusInfo_;
}

void RSSurfaceRenderLayer::SetColorTransform(const std::vector& matrix)
{
    colorTransformMatrix_ = matrix;
}

const std::vector &RSSurfaceRenderLayer::GetColorTransform()
{
    return colorTransformMatrix_;
}

void RSSurfaceRenderLayer::SetColorDataSpace(GraphicColorDataSpace colorSpace)
{
    colorSpace_ = colorSpace;
}

GraphicColorDataSpace RSSurfaceRenderLayer::GetColorDataSpace() const
{
    return colorSpace_;
}

void RSSurfaceRenderLayer::SetMetaData(const std::vector &metaData)
{
    metaData_ = metaData;
}

std::vector RSSurfaceRenderLayer::GetMetaData()
{
    return metaData_;
}

void RSSurfaceRenderLayer::SetMetaDataSet(const GraphicHDRMetaDataSet& metaDataSet)
{
    metaDataSet_ = metaDataSet;
}

GraphicHDRMetaDataSet& RSSurfaceRenderLayer::GetMetaDataSet()
{
    return metaDataSet_;
}

void RSSurfaceRenderLayer::SetMatrix(GraphicMatrix matrix)
{
    matrix_ = matrix;
}

GraphicMatrix RSSurfaceRenderLayer::GetMatrix() const
{
    return matrix_;
}

void RSSurfaceRenderLayer::SetGravity(int32_t gravity)
{
    gravity_ = gravity;
}

int32_t RSSurfaceRenderLayer::GetGravity() const
{
    return gravity;
}

void RSSurfaceRenderLayer::SetUniRenderFlag(bool isUniRender)
{
    isUniRender_ = isUniRender;
}

bool RSSurfaceRenderLayer::GetUniRenderFlag() const
{
    return isUniRender_;
}

void RSSurfaceRenderLayer::SetTunnelHandleChange(bool change)
{
    tunnelHandleChange_ = change;
}

bool RSSurfaceRenderLayer::GetTunnelHandleChange() const
{
    return tunnelHandleChange_;
}

void RSSurfaceRenderLayer::SetTunnelHandle(const sptr &handle)
{
    tunnelHandle_ = handle;
}

sptr RSSurfaceRenderLayer::GetTunnelHandle() const
{
    return tunnelHandle_;
}

void RSSurfaceRenderLayer::SetTunnelLayerId(const uint64_t &tunnelLayerId)
{
    tunnelLayerId_ = tunnelLayerId;
}

uint64_t RSSurfaceRenderLayer::GetTunnelLayerId() const
{
    return tunnelLayerId_;
}

void RSSurfaceRenderLayer::SetTunnelLayerProperty(uint32_t tunnelLayerProperty)
{
    tunnelLayerProperty_ = tunnelLayerProperty;
}

uint32_t RSSurfaceRenderLayer::GetTunnelLayerProperty() const
{
    return tunnelLayerProperty_;
}

void RSSurfaceRenderLayer::SetIsSupportedPresentTimestamp(bool isSupported)
{
    IsSupportedPresentTimestamp_ = isSupported;
}

bool RSSurfaceRenderLayer::IsSupportedPresentTimestamp() const
{
    return IsSupportedPresentTimestamp_;
}

void RSSurfaceRenderLayer::SetPresentTimestamp(const GraphicPresentTimestamp &timestamp)
{
    presentTimestamp_ = timestamp;
}

const GraphicPresentTimestamp &RSSurfaceRenderLayer::GetPresentTimestamp()
{
    return presentTimestamp_;
}

void RSSurfaceRenderLayer::SetSdrNit(float sdrNit)
{
    sdrNit_ = sdrNit;
}

float RSSurfaceRenderLayer::GetSdrNit() const
{
    return sdrNit_;
}

void RSSurfaceRenderLayer::SetDisplayNit(float displayNit)
{
    displayNit_ = displayNit;
}

float RSSurfaceRenderLayer::GetDisplayNit() const
{
    return displayNit_;
}

void RSSurfaceRenderLayer::SetBrightnessRatio(float brightnessRatio)
{
    brightnessRatio_ = brightnessRatio;
}

float RSSurfaceRenderLayer::GetBrightnessRatio() const
{
    return brightnessRatio_;
}

void RSSurfaceRenderLayer::SetLayerLinearMatrix(const std::vector& layerLinearMatrix)
{
    layerLinearMatrix_ = layerLinearMatrix;
}

const std::vector& RSSurfaceRenderLayer::GetLayerLinearMatrix() const
{
    return layerLinearMatrix_;
}

void RSSurfaceRenderLayer::SetLayerSourceTuning(int32_t layerSouce)
{
    layerSource_ = layerSouce;
}

int32_t RSSurfaceRenderLayer::GetLayerSourceTuning() const
{
    return layerSource_;
}

void RSSurfaceRenderLayer::SetWindowsName(std::vectorstd::string& windowsName)
{
    windowsName_ = windowsName;
}

const std::vectorstd::string& GetWindowsName()
{
    return windowsName_;
}

void RSSurfaceRenderLayer::SetRotationFixed(bool rotationFixed)
{
    rotationFixed_ = rotationFixed;
}

bool RSSurfaceRenderLayer::GetRotationFixed() const
{
    return rotationFixed_;
}

void RSSurfaceRenderLayer::SetLayerArsr(bool arsrTag)
{
    arsrTag_ = arsrTag;
}

bool RSSurfaceRenderLayer::GetLayerArsr() const
{
    return arsrTag_;
}

void RSSurfaceRenderLayer::SetLayerCopybit(bool copybitTag)
{
    copybitTag_ = copybitTag;
}

bool RSSurfaceRenderLayer::GetLayerCopybit() const
{
    return copybitTag_;
}

void RSSurfaceRenderLayer::SetNeedBilinearInterpolation(bool need)
{
    needBilinearInterpolation_ = need;
}

bool RSSurfaceRenderLayer::GetNeedBilinearInterpolation() const
{
    return needBilinearInterpolation_;
}

void RSSurfaceRenderLayer::SetIsMaskLayer(bool isMaskLayer)
{
    isMaskLayer_ = isMaskLayer;
}

bool RSSurfaceRenderLayer::IsMaskLayer() const
{
    return isMaskLayer_;
}

void RSSurfaceRenderLayer::SetNodeId(uint64_t nodeId)
{
    nodeId_ = nodeId;
}

inline uint64_t RSSurfaceRenderLayer::GetNodeId() const
{
    return nodeId_;
}

void RSSurfaceRenderLayer::SetAncoFlags(const uint32_t ancoFlags)
{
    ancoFlags_ = ancoFlags;
}

uint32_t RSSurfaceRenderLayer::GetAncoFlags() const
{
    return ancoFlags_;
}

// to-do
bool RSSurfaceRenderLayer::IsAncoNative() const
{
    return false;
}

void RSSurfaceRenderLayer::SetLayerMaskInfo(LayerMask mask)
{
    layerMask_ = mask;
}

LayerMask RSSurfaceRenderLayer::GetLayerMaskInfo()
{
    return layerMask_;
}

void RSSurfaceRenderLayer::SetSurface(const sptr<IConsumerSurface>& surface)
{
    cSurface_ = surface;
}

sptr<IConsumerSurface> RSSurfaceRenderLayer::GetSurface() const
{
    return cSurface_;
}

uint64_t RSSurfaceRenderLayer::GetSurfaceUniqueId() const
{
    return cSurface_->GetUniqueId();
}

void RSSurfaceRenderLayer::SetBuffer(const sptr<SurfaceBuffer>& sbuffer, const sptr<SyncFence>& acquireFence)
{
    sbuffer_ = sbuffer;
    acquireFence_ = acquireFence;
}

void RSSurfaceRenderLayer::SetBuffer(const sptr<SurfaceBuffer>& sbuffer)
{
    sbuffer_ = sbuffer;
}

sptr<SurfaceBuffer> RSSurfaceRenderLayer::GetBuffer() const
{
    return sbuffer_;
}

void RSSurfaceRenderLayer::SetPreBuffer(const sptr<SurfaceBuffer>& buffer)
{
    pbuffer_ = buffer;
}

sptr<SurfaceBuffer> RSSurfaceRenderLayer::GetPreBuffer() const
{
    return pbuffer_;
}

void RSSurfaceRenderLayer::SetAcquireFence(const sptr<SyncFence>& acquireFence)
{
    acquireFence_ = acquireFence;
}

sptr<SyncFence> RSSurfaceRenderLayer::GetAcquireFence() const
{
    return acquireFence_;
}

uint32_t RSSurfaceRenderLayer::GetLayerInforId()
{
    return layerInfoId_;
}

void RSSurfaceRenderLayer::SetLayerInforId(uint32_t id)
{
    layerInfoId_ = id;
}

RSSurfaceRenderLayer::CopyLayerInfo(const std::shared_ptr<RSLayer>& layerInfo)
{
    rsLayerId_ = layerInfo->GetRsLayerId();
    cSurface_ = layerInfo->GetSurface();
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
    copybitTag_ = layerInfo->GetLayerCopybit();
    needBilinearInterpolation_ = layerInfo->GetNeedBilinearInterpolation();
    tunnelLayerId_ = layerInfo->GetTunnelLayerId();
    tunnelLayerProperty_ = layerInfo->GetTunnelLayerProperty();
    ancoFlags_ = layerInfo->GetAncoFlags();
}

void RSSurfaceRenderLayer::Dump(std::string& result) const
{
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
    result += " ancoFlags = " + std::to_string(ancoFlags_) + ", ";
}

void RSSurfaceRenderLayer::DumpCurrentFrameLayer() const
{
    if (cSurface_ != nullptr) {
        cSurface_->DumpCurrentFrameLayer();
    }
}

void RSSurfaceRenderLayer::UpdateRSLayerCmd(const std::shared_ptr<RSRenderLayerCmd>* command)
{
    auto type = command->GetRSRenderLayerCmdType();
    auto property = command->GetRSRenderLayerProperty();
    std::shared_ptr<RSSurfaceRenderLayer> rsRenderLayer =
        std::static_pointer_cast<RSSurfaceRenderLayer>(shared_frome_this());
    if (rsRenderLayer == nullptr) {
        return;
    }
    auto it = cmdHandlers_.find(type);
    if (it != cmdHandlers_.end()) {
        it->second(rsRenderLayer, property);
    } else {
        ROSEN_LOGE("yt RSSurfaceRenderLayer::UpdateRSLayerCmd type err");
    }
    ROSEN_LOGE("yt RSSurfaceRenderLayer::UpdateRSLayerCmd type:%{}d", static_cast<int32_t>(type));
}
} // namespace Rosen
} // namespace OHOS
