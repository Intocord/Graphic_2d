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

#include "rs_surface_layer.h"
#include <memory>
#include <vector>
#include <mutex>

namespace OHOS {
namespace Rosen {
std::shared_ptr<RSLayerContext> RSSurfaceLayer::GetRSLayerContext() const
{
    return rsLayerContext_.lock();
}

void RSSurfaceLayer::UpdateRSLayerCmd(const std::shared_ptr<RSRenderLayerCmd> command)
{}

uint32_t RSSurfaceLayer::GetLayerInfoId() const
{
    return layerInfoId_;
}

void RSSurfaceLayer::SetLayerInfoId(uint32_t layerInfoId)
{
    layerInfoId_ = layerInfoId;
}

RSSurfaceLayer::RSSurfaceLayer(RSLayerId rsLayerId, std::shared_ptr<RSLayerContext> rsLayerContext)
{
    rsLayerId_ = rsLayerId;
    rsLayerContext_ = rsLayerContext;

    SetRSLayerCmd<RSLayerRsLayerIdCmd, RSLayerCmdProperty<uint64_t, RSLayerPropertyType::UINT64_T>>(
        RSLayerCmdType::ID, rsLayerId);
}

void RSSurfaceLayer::SetRsLayerId(RSLayerId rsLayerId)
{
    rsLayerId_ = rsLayerId;
    SetRSLayerCmd<RSLayerRsLayerIdCmd, RSLayerCmdProperty<uint64_t, RSLayerPropertyType::UINT64_T>>(
        RSLayerCmdType::ID, rsLayerId);
}

RSLayerId RSSurfaceLayer::GetRsLayerId() const
{
    return rsLayerId_;
}

std::shared_ptr<RSLayerTransactionHandler> RSSurfaceLayer::GetRSLayerTransaction() const
{
    auto rsLayerContext = rsLayerContext_.lock();
    if (!rsLayerContext) {
        return nullptr;
    }
    return rsLayerContext->GetRSLayerTransaction();
}

bool RSSurfaceLayer::AddRsLayerParcel(const std::shared_ptr<RSLayerParcel>& layerParcel, RSLayerId rsLayerId)
{
    auto rsLayerTransaction = GetRSLayerTransaction();
    if (rsLayerTransaction != nullptr) {
        rsLayerTransaction->AddRsLayerParcel(layerParcel, rsLayerId)
        return true;
    }
    return false;
}

void RSSurfaceLayer::AddRSLayerCmd(const std::shared_ptr<RSLayerCmd> layerCmd)
{
    if (layerCmd->GetRSLayerCmdType() == RSLayerCmdType::LAYER_CMD) {
        return;
    }
    std::shared_ptr<RSLayerParcel> layerParcel =
        std::make_shared<RSUpdateRSLayerCmd>(GetRsLayerId(), layerCmd->CreateRenderLayerCmd());
    AddRsLayerParcel(layerParcel, GetRsLayerId());
}

template<typename RSLayerCmdName, typename RSLayerPropertyName, typename T>
void RSSurfaceLayer::SetRSLayerCmd(RSLayerCmdType rsLayerCmdType, T value)
{
    auto rsLayerProperty = std::make_shared<RSLayerPropertyName>(value);
    auto rsLayerCmd = std::make_shared<RSLayerCmdName>(RSLayerPropertyName);
    AddRSLayerCmd(rsLayerCmd);
}

GraphicCompositionType RSSurfaceLayer::GetCompositionType() const
{
    return compositionType_;
}

void RSSurfaceLayer::SetSurface(const sptr<IConsumerSurface> &surface)
{
    cSurface_ = surface;
}

void RSSurfaceLayer::SetBuffer(const sptr<SurfaceBuffer> &sbuffer, const sptr<SyncFence> &acquireFence)
{
    sbuffer_ = sbuffer;
    acquireFence_ = acquireFence;
    SetRSLayerCmd<RSLayerBufferCmd, RSLayerCmdProperty<sptr<SurfaceBuffer>, RSLayerPropertyType::BUFFER>>(
        RSLayerCmdType::BUFFER, sbuffer);
    SetRSLayerCmd<RSLayerAcquireFenceCmd, RSLayerCmdProperty<sptr<SyncFence>, RSLayerPropertyType::ACQUIRE_FENCE>>(
        RSLayerCmdType::ACQUIRE_FENCE, acquireFence);
}

void RSSurfaceLayer::SetPreBuffer(const sptr<SurfaceBuffer> &buffer)
{
    pbuffer_ = buffer;
    SetRSLayerCmd<RSLayerPreBufferCmd, RSLayerCmdProperty<sptr<SurfaceBuffer>, RSLayerPropertyType::PRE_BUFFER>>(
        RSLayerCmdType::PRE_BUFFER, buffer);
}

void RSSurfaceLayer::SetZorder(int32_t zOrder)
{
    zOrder_ = zOrder;
    SetRSLayerCmd<RSLayerZOrderCmd, RSLayerCmdProperty<int32_t, RSLayerPropertyType::INT>>(
        RSLayerCmdType::Z_ORDER, zOrder);
}

void RSSurfaceLayer::SetType(const GraphicLayerType& layerType)
{
    layerType_ = layerType;
    SetRSLayerCmd<RSLayerTypeCmd, RSLayerCmdProperty<GraphicLayerType, RSLayerPropertyType::LAYER_TYPE>>(
        RSLayerCmdType::TYPE, layerType);
}

GraphicLayerType RSSurfaceLayer::GetType() const
{
    return layerType_;
}

void RSSurfaceLayer::SetAlpha(const GraphicLayerAlpha &alpha)
{
    layerAlpha_ = alpha;
    // SetRSLayerCmd<RSLayerAlphaCmd, RSLayerCmdProperty<GraphicLayerAlpha, RSLayerPropertyType::ALPHA>>(
    //     RSLayerCmdType::ALPHA, alpha);
}

void RSSurfaceLayer::SetTransform(GraphicTransformType type)
{
    transformType_ = type;
    SetRSLayerCmd<RSLayerTransformCmd, RSLayerCmdProperty<GraphicTransformType, RSLayerPropertyType::TRANSFORM>>(
        RSLayerCmdType::TRANSFORM, type);
}

void RSSurfaceLayer::SetCompositionType(GraphicCompositionType type)
{
    compositionType_ = type;
    SetRSLayerCmd<RSLayerCompositionTypeCmd, RSLayerCmdProperty<GraphicCompositionType, RSLayerPropertyType::COMPOSITION_TYPE>>(
        RSLayerCmdType::COMPOSITION_TYPE, type);
}

void RSSurfaceLayer::SetVisibleRegions(const std::vector<GraphicIRect> &visibleRegions)
{
    visibleRegions_ = visibleRegions;
    SetRSLayerCmd<RSLayerVisibleRegionsCmd, RSLayerCmdProperty<std::vector<GraphicIRect>, RSLayerPropertyType::VISIBLE_REGIONS>>(
        RSLayerCmdType::VISIBLE_REGIONS, visibleRegions);
}

void RSSurfaceLayer::SetDirtyRegions(const std::vector<GraphicIRect> &dirtyRegions)
{
    dirtyRegions_ = dirtyRegions;
    SetRSLayerCmd<RSLayerDirtyRegionsCmd, RSLayerCmdProperty<std::vector<GraphicIRect>, RSLayerPropertyType::DIRTY_REGIONS>>(
        RSLayerCmdType::DIRTY_REGIONS, dirtyRegions);
}

void RSSurfaceLayer::SetBlendType(GraphicBlendType type)
{
    blendType_ = type;
    SetRSLayerCmd<RSLayerBlendTypeCmd, RSLayerCmdProperty<GraphicBlendType, RSLayerPropertyType::BLEND_TYPE>>(
        RSLayerCmdType::BLEND_TYPE, type);
}

void RSSurfaceLayer::SetCropRect(const GraphicIRect &crop)
{
    cropRect_ = crop;
    SetRSLayerCmd<RSLayerCropRectCmd, RSLayerCmdProperty<GraphicIRect, RSLayerPropertyType::CROP_RECT>>(
        RSLayerCmdType::CROP_RECT, crop);
}

void RSSurfaceLayer::SetPreMulti(bool preMulti)
{
    preMulti_ = preMulti;
    SetRSLayerCmd<RSLayerPreMultiCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::PRE_MULTI>>(
        RSLayerCmdType::PRE_MULTI, preMulti);
}

void RSSurfaceLayer::SetLayerSize(const GraphicIRect &layerRect)
{
    layerRect_ = layerRect;
    SetRSLayerCmd<RSLayerLayerRectCmd, RSLayerCmdProperty<GraphicIRect, RSLayerPropertyType::LAYER_RECT>>(
        RSLayerCmdType::LAYER_RECT, layerRect);
}

void RSSurfaceLayer::SetBoundSize(const GraphicIRect &boundRect)
{
    boundRect_ = boundRect;
    SetRSLayerCmd<RSLayerBoundRectCmd, RSLayerCmdProperty<GraphicIRect, RSLayerPropertyType::BOUND_RECT>>(
        RSLayerCmdType::BOUND_RECT, boundRect);
}

void RSSurfaceLayer::SetLayerColor(GraphicLayerColor layerColor)
{
    layerColor_ = layerColor;
    SetRSLayerCmd<RSLayerLayerColorCmd, RSLayerCmdProperty<GraphicLayerColor, RSLayerPropertyType::LAYER_COLOR>>(
        RSLayerCmdType::LAYER_COLOR, layerColor);
}

void RSSurfaceLayer::SetBackgroundColor(GraphicLayerColor backgroundColor)
{
    backgroundColor_ = backgroundColor;
    SetRSLayerCmd<RSLayerBackgroundColorCmd, RSLayerCmdProperty<GraphicLayerColor, RSLayerPropertyType::BACKGROUND_COLOR>>(
        RSLayerCmdType::BACKGROUND_COLOR, backgroundColor);
}

void RSSurfaceLayer::SetCornerRadiusInfoForDRM(const std::vector<float>& drmCornerRadiusInfo)
{
    drmCornerRadiusInfo_ = drmCornerRadiusInfo;
    SetRSLayerCmd<RSLayerDrmCornerRadiusInfoCmd, RSLayerCmdProperty<std::vector<float>, RSLayerPropertyType::DRM_CORNER_RADIUS_INFO>>(
        RSLayerCmdType::DRM_CORNER_RADIUS_INFO, drmCornerRadiusInfo);
}

void RSSurfaceLayer::SetColorTransform(const std::vector<float> &matrix)
{
    colorTransformMatrix_ = matrix;
    SetRSLayerCmd<RSLayerColorTransformMatrixCmd, RSLayerCmdProperty<std::vector<float>, RSLayerPropertyType::COLOR_TRANSFORM_MATRIX>>(
        RSLayerCmdType::COLOR_TRANSFORM_MATRIX, matrix);
}

void RSSurfaceLayer::SetColorDataSpace(GraphicColorDataSpace colorSpace)
{
    colorSpace_ = colorSpace;
    SetRSLayerCmd<RSLayerColorSpaceCmd, RSLayerCmdProperty<GraphicColorDataSpace, RSLayerPropertyType::COLOR_SPACE>>(
        RSLayerCmdType::COLOR_SPACE, colorSpace);
}

void RSSurfaceLayer::SetMetaData(const std::vector<GraphicHDRMetaData> &metaData)
{
    metaData_ = metaData;
    SetRSLayerCmd<RSLayerMetaDataCmd, RSLayerCmdProperty<std::vector<GraphicHDRMetaData>, RSLayerPropertyType::HDR_META_DATA>>(
        RSLayerCmdType::HDR_META_DATA, metaData);
}

void RSSurfaceLayer::SetMetaDataSet(const GraphicHDRMetaDataSet &metaDataSet)
{
    metaDataSet_ = metaDataSet;
    SetRSLayerCmd<RSLayerMetaDataSetCmd, RSLayerCmdProperty<GraphicHDRMetaDataSet, RSLayerPropertyType::HDR_META_DATA_SET>>(
        RSLayerCmdType::HDR_META_DATA_SET, metaDataSet);
}

void RSSurfaceLayer::SetMatrix(GraphicMatrix matrix)
{
    matrix_ = matrix;
    SetRSLayerCmd<RSLayerMatrixCmd, RSLayerCmdProperty<GraphicMatrix, RSLayerPropertyType::MATRIX>>(
        RSLayerCmdType::MATRIX, matrix);
}

void RSSurfaceLayer::SetGravity(int32_t gravity)
{
    gravity_ = gravity;
    SetRSLayerCmd<RSLayerGravityCmd, RSLayerCmdProperty<int32_t, RSLayerPropertyType::INT>>(
        RSLayerCmdType::GRAVITY, gravity);
}

void RSSurfaceLayer::SetUniRenderFlag(bool isUniRender)
{
    isUniRender_ = isUniRender;
    SetRSLayerCmd<RSLayerUniRenderFlagCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::UNI_RENDER_FLAG>>(
        RSLayerCmdType::UNI_RENDER_FLAG, isUniRender);
}

void RSSurfaceLayer::SetTunnelHandleChange(bool change)
{
    tunnelHandleChange_ = change;
    SetRSLayerCmd<RSLayerTunnelHandleChangeCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::TUNNEL_HANDLE_CHANGE>>(
        RSLayerCmdType::TUNNEL_HANDLE_CHANGE, change);
}

void RSSurfaceLayer::SetTunnelHandle(const sptr<SurfaceTunnelHandle> &handle)
{
    tunnelHandle_ = handle;
    SetRSLayerCmd<RSLayerTunnelHandleCmd, RSLayerCmdProperty<sptr<SurfaceTunnelHandle>, RSLayerPropertyType::TUNNEL_HANDLE>>(
        RSLayerCmdType::TUNNEL_HANDLE, handle);
}

void RSSurfaceLayer::SetTunnelLayerId(const uint64_t &tunnelLayerId)
{
    tunnelLayerId_ = tunnelLayerId;
    SetRSLayerCmd<RSLayerTunnelLayerIdCmd, RSLayerCmdProperty<uint64_t, RSLayerPropertyType::TUNNEL_LAYER_ID>>(
        RSLayerCmdType::TUNNEL_LAYER_ID, tunnelLayerId);
}

uint64_t RSSurfaceLayer::GetTunnelLayerId() const
{
    return tunnelLayerId_;
}

void RSSurfaceLayer::SetTunnelLayerProperty(uint32_t tunnelLayerProperty)
{
    tunnelLayerProperty_ = tunnelLayerProperty;
    SetRSLayerCmd<RSLayerTunnelLayerPropertyCmd, RSLayerCmdProperty<uint32_t, RSLayerPropertyType::TUNNEL_LAYER_PROPERTY>>(
        RSLayerCmdType::TUNNEL_LAYER_PROPERTY, tunnelLayerProperty);
}

uint32_t RSSurfaceLayer::GetTunnelLayerProperty() const
{
    return tunnelLayerProperty_;
}

bool RSSurfaceLayer::IsSupportedPresentTimestamp() const
{
    return IsSupportedPresentTimestamp_;
    SetRSLayerCmd<RSLayerIsSupportedPresentTimestampCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::IS_SUPPORTED_PRESENT_TIMESTAMP>>(
        RSLayerCmdType::IS_SUPPORTED_PRESENT_TIMESTAMP, isSupported);
}

const GraphicPresentTimestamp &RSSurfaceLayer::GetPresentTimestamp()
{
    return presentTimestamp_;
}

void RSSurfaceLayer::SetWindowsName(std::vector<std::string>& windowsName)
{
    windowsName_ = windowsName;
    SetRSLayerCmd<RSLayerWindowsNameCmd, RSLayerCmdProperty<std::vector<std::string>, RSLayerPropertyType::WINDOWS_NAME>>(
        RSLayerCmdType::WINDOWS_NAME, windowsName);
}

void RSSurfaceLayer::SetIsSupportedPresentTimestamp(bool isSupported)
{
    IsSupportedPresentTimestamp_ = isSupported;
    SetRSLayerCmd<RSLayerIsSupportedPresentTimestampCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::IS_SUPPORTED_PRESENT_TIMESTAMP>>(
        RSLayerCmdType::IS_SUPPORTED_PRESENT_TIMESTAMP, isSupported);
}

void RSSurfaceLayer::SetPresentTimestamp(const GraphicPresentTimestamp &timestamp)
{
    presentTimestamp_ = timestamp;
    SetRSLayerCmd<RSLayerPresentTimestampCmd, RSLayerCmdProperty<GraphicPresentTimestamp, RSLayerPropertyType::PRESENT_TIMESTAMP>>(
        RSLayerCmdType::PRESENT_TIMESTAMP, timestamp);
}

void RSSurfaceLayer::SetSdrNit(float sdrNit)
{
    sdrNit_ = sdrNit;
    SetRSLayerCmd<RSLayerSdrNitCmd, RSLayerCmdProperty<float, RSLayerPropertyType::SDR_NIT>>(
        RSLayerCmdType::SDR_NIT, sdrNit);
}

void RSSurfaceLayer::SetDisplayNit(float displayNit)
{
    displayNit_ = displayNit;
    SetRSLayerCmd<RSLayerDisplayNitCmd, RSLayerCmdProperty<float, RSLayerPropertyType::DISPLAY_NIT>>(
        RSLayerCmdType::DISPLAY_NIT, displayNit);
}

void RSSurfaceLayer::SetBrightnessRatio(float brightnessRatio)
{
    brightnessRatio_ = brightnessRatio;
    SetRSLayerCmd<RSLayerBrightnessRatioCmd, RSLayerCmdProperty<float, RSLayerPropertyType::BRIGHTNESS_RATIO>>(
        RSLayerCmdType::BRIGHTNESS_RATIO, brightnessRatio);
}

void RSSurfaceLayer::SetLayerLinearMatrix(const std::vector<float>& layerLinearMatrix)
{
    layerLinearMatrix_ = layerLinearMatrix;
    SetRSLayerCmd<RSLayerLayerLinearMatrixCmd, RSLayerCmdProperty<std::vector<float>, RSLayerPropertyType::LAYER_LINEAR_MATRIX>>(
        RSLayerCmdType::LAYER_LINEAR_MATRIX, layerLinearMatrix);
}

void RSSurfaceLayer::SetLayerSourceTuning(int32_t layerSouce)
{
    layerSource_ = layerSouce;
    SetRSLayerCmd<RSLayerLayerSourceCmd, RSLayerCmdProperty<int32_t, RSLayerPropertyType::LAYER_SOURCE>>(
        RSLayerCmdType::LAYER_SOURCE, layerSouce);
}

void RSSurfaceLayer::SetRotationFixed(bool rotationFixed)
{
    rotationFixed_ = rotationFixed;
    SetRSLayerCmd<RSLayerRotationFixedCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::ROTATION_FIXED>>(
        RSLayerCmdType::ROTATION_FIXED, rotationFixed);
}

void RSSurfaceLayer::SetLayerArsr(bool arsrTag)
{
    arsrTag_ = arsrTag;
    SetRSLayerCmd<RSLayerArsrTagCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::ARSR_TAG>>(
        RSLayerCmdType::ARSR_TAG, arsrTag);
}

void RSSurfaceLayer::SetLayerCopybit(bool copybitTag)
{
    copybitTag_ = copybitTag;
    SetRSLayerCmd<RSLayerCopybitTagCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::COPYBIT_TAG>>(
        RSLayerCmdType::COPYBIT_TAG, copybitTag);
}

void RSSurfaceLayer::SetNeedBilinearInterpolation(bool need)
{
    needBilinearInterpolation_ = need;
    SetRSLayerCmd<RSLayerNeedBilinearInterpolationCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::NEED_BILINEAR_INTERPOLATION>>(
        RSLayerCmdType::NEED_BILINEAR_INTERPOLATION, need);
}

void RSSurfaceLayer::SetIsMaskLayer(bool isMaskLayer)
{
    isMaskLayer_ = isMaskLayer;
    SetRSLayerCmd<RSLayerIsMaskLayerCmd, RSLayerCmdProperty<bool, RSLayerPropertyType::IS_MASK_LAYER>>(
        RSLayerCmdType::IS_MASK_LAYER, isMaskLayer);
}

void RSSurfaceLayer::SetNodeId(uint64_t nodeId)
{
    nodeId_ = nodeId;
    SetRSLayerCmd<RSLayerNodeIdCmd, RSLayerCmdProperty<uint64_t, RSLayerPropertyType::NODE_ID>>(
        RSLayerCmdType::NODE_ID, nodeId);
}

void RSSurfaceLayer::CopyLayerInfo(const std::shared_ptr<RSSurfaceLayer> &layerInfo)
{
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
    isMaskLayer_ = layerInfo->IsMaskLayer();
}

RosenError RSSurfaceLayer::SetLayerMaskInfo(LayerMask mask)
{
    switch (mask) {
        case LayerMask::LAYER_MASK_NORMAL:
        case LayerMask::LAYER_MASK_HBM_SYNC:
            break;
        default:
            return ROSEN_ERROR_INVALID_ARGUMENTS;
    }

    layerMask_ = mask;
    SetRSLayerCmd<RSLayerLayerMaskInfoCmd, RSLayerCmdProperty<LayerMask, RSLayerPropertyType::LAYER_MASK_INFO>>(
        RSLayerCmdType::LAYER_MASK_INFO, mask);
    return ROSEN_ERROR_OK;
}

RSSurfaceLayer::LayerMask RSSurfaceLayer::GetLayerMaskInfo()
{
    return layerMask_;
}

sptr<IConsumerSurface> RSSurfaceLayer::GetSurface() const
{
    return cSurface_;
}

sptr<SurfaceBuffer> RSSurfaceLayer::GetBuffer() const
{
    return sbuffer_;
}

sptr<SurfaceBuffer> RSSurfaceLayer::GetPreBuffer() const
{
    return pbuffer_;
}

int32_t RSSurfaceLayer::GetZorder() const
{
    return zOrder_;
}

sptr<SyncFence> RSSurfaceLayer::GetAcquireFence() const
{
    return acquireFence_;
}

const GraphicLayerAlpha &RSSurfaceLayer::GetAlpha()
{
    return layerAlpha_;
}

GraphicTransformType RSSurfaceLayer::GetTransformType() const
{
    return transformType_;
}

const std::vector<GraphicIRect> &RSSurfaceLayer::GetVisibleRegions()
{
    return visibleRegions_;
}

const std::vector<GraphicIRect> &RSSurfaceLayer::GetDirtyRegions()
{
    return dirtyRegions_;
}

GraphicBlendType RSSurfaceLayer::GetBlendType() const
{
    return blendType_;
}

const GraphicIRect &RSSurfaceLayer::GetCropRect()
{
    return cropRect_;
}

const GraphicIRect &RSSurfaceLayer::GetLayerSize()
{
    return layerRect_;
}

GraphicIRect RSSurfaceLayer::GetBoundSize() const
{
    return boundRect_;
}

GraphicMatrix RSSurfaceLayer::GetMatrix() const
{
    return matrix_;
}

int32_t RSSurfaceLayer::GetGravity() const
{
    return gravity_;
}

bool RSSurfaceLayer::GetUniRenderFlag() const
{
    return isUniRender_;
}

bool RSSurfaceLayer::IsPreMulti() const
{
    return preMulti_;
}

const std::vector<std::string>& RSSurfaceLayer::GetWindowsName()
{
    return windowsName_;
}

const std::vector<float> &RSSurfaceLayer::GetColorTransform()
{
    return colorTransformMatrix_;
}

GraphicColorDataSpace RSSurfaceLayer::GetColorDataSpace() const
{
    return colorSpace_;
}

GraphicLayerColor RSSurfaceLayer::GetLayerColor() const
{
    return layerColor_;
}

GraphicLayerColor RSSurfaceLayer::GetBackgroundColor() const
{
    return backgroundColor_;
}

const std::vector<float>& RSSurfaceLayer::GetCornerRadiusInfoForDRM() const
{
    return drmCornerRadiusInfo_;
}

std::vector<GraphicHDRMetaData> &RSSurfaceLayer::GetMetaData()
{
    return metaData_;
}

GraphicHDRMetaDataSet &RSSurfaceLayer::GetMetaDataSet()
{
    return metaDataSet_;
}

bool RSSurfaceLayer::GetTunnelHandleChange() const
{
    return tunnelHandleChange_;
}

sptr<SurfaceTunnelHandle> RSSurfaceLayer::GetTunnelHandle() const
{
    return tunnelHandle_;
}

float RSSurfaceLayer::GetSdrNit() const
{
    return sdrNit_;
}

float RSSurfaceLayer::GetDisplayNit() const
{
    return displayNit_;
}

float RSSurfaceLayer::GetBrightnessRatio() const
{
    return brightnessRatio_;
}

const std::vector<float>& RSSurfaceLayer::GetLayerLinearMatrix() const
{
    return layerLinearMatrix_;
}

int32_t RSSurfaceLayer::GetLayerSourceTuning() const
{
    return layerSource_;
}

bool RSSurfaceLayer::GetRotationFixed() const
{
    return rotationFixed_;
}

bool RSSurfaceLayer::GetLayerArsr() const
{
    return arsrTag_;
}

bool RSSurfaceLayer::GetLayerCopybit() const
{
    return copybitTag_;
}

bool RSSurfaceLayer::GetNeedBilinearInterpolation() const
{
    return needBilinearInterpolation_;
}

bool RSSurfaceLayer::IsMaskLayer() const
{
    return isMaskLayer_;
}

uint64_t RSSurfaceLayer::GetNodeId()
{
    return nodeId_;
}

void RSSurfaceLayer::SetAncoFlags(const uint32_t ancoFlags)
{
    ancoFlags_ = ancoFlags;
    SetRSLayerCmd<RSLayerAncoFlagsCmd, RSLayerCmdProperty<uint32_t, RSLayerPropertyType::ANCO_FLAGS>>(
        RSLayerCmdType::ANCO_FLAGS, ancoFlags);
}

uint32_t RSSurfaceLayer::GetAncoFlags() const
{
    return ancoFlags_;
}

bool RSSurfaceLayer::IsAncoNative() const
{
    constexpr uint32_t ANCO_NATIVE_NODE_FLAG = static_cast<uint32_t>(AncoFlags::ANCO_NATIVE_NODE);
    return (ancoFlags_ & ANCO_NATIVE_NODE_FLAG) == ANCO_NATIVE_NODE_FLAG;
}

void RSSurfaceLayer::Dump(std::string &result) const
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

void RSSurfaceLayer::DumpCurrentFrameLayer() const
{
    if (cSurface_ != nullptr) {
        cSurface_->DumpCurrentFrameLayer();
    }
}

} // namespace Rosen
} // namespace OHOS
