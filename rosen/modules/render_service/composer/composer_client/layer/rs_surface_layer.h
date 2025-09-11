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

 #ifndef COMPOSER_CLIENT_LAYER_RS_SURFACE_LAYER_H
 #define COMPOSER_CLIENT_LAYER_RS_SURFACE_LAYER_H
 
#include <string>
#include <surface.h>
#include <sync_fence.h>
#include "hdi_display_type.h"
#include "common/rs_anco_type.h"
#include "iconsumer_surface.h"
#include "rs_layer.h"
#include "rs_layer_cmd.h"
#include "rs_render_layer_cmd_property.h"

namespace OHOS {
namespace Rosen { 
class RSLayerTransactionHandler;
class RSLayerParcel;
class RSLayerContext;
class RSRenderLayerCmd;

class RSSurfaceLayer : public RSLayer {
public:
    RSSurfaceLayer(RSLayerId rsLayerId = 0, std::shared_ptr<RSLayerContext> rsLayerContext = nullptr);
    virtual ~RSSurfaceLayer() = default;

    std::shared_ptr<RSLayerContext> GetRSLayerContext() const override;
    void UpdateRSLayerCmd(const std::shared_ptr<RSRenderLayerCmd> command) override;
    void SetRsLayerId(RSLayerId rsLayerId) override;
    RSLayerId GetRsLayerId() const override;
    uint32_t GetLayerInfoId() const override;
    void SetLayerInfoId(uint32_t layerInfoId) override;
    void SetSurface(const sptr<IConsumerSurface> &surface) override;
    void SetBuffer(const sptr<SurfaceBuffer> &sbuffer, const sptr<SyncFence> &acquireFence) override;
    void SetPreBuffer(const sptr<SurfaceBuffer> &buffer) override;
    void SetZorder(int32_t zOrder) override;
    void SetType(const GraphicLayerType& layerType) override;
    void SetAlpha(const GraphicLayerAlpha &alpha) override;

    GraphicLayerType GetType() const override;

    void SetTransform(GraphicTransformType type) override;

    void SetCompositionType(GraphicCompositionType type) override;

    void SetVisibleRegions(const std::vector<GraphicIRect> &visibleRegions) override;

    void SetDirtyRegions(const std::vector<GraphicIRect> &dirtyRegions) override;

    void SetBlendType(GraphicBlendType type) override;

    void SetCropRect(const GraphicIRect &crop) override;

    void SetPreMulti(bool preMulti) override;

    void SetLayerSize(const GraphicIRect &layerRect) override;

    void SetBoundSize(const GraphicIRect &boundRect) override;

    void SetLayerColor(GraphicLayerColor layerColor) override;

    void SetBackgroundColor(GraphicLayerColor backgroundColor) override;

    void SetCornerRadiusInfoForDRM(const std::vector<float>& drmCornerRadiusInfo) override;

    void SetColorTransform(const std::vector<float> &matrix) override;

    void SetColorDataSpace(GraphicColorDataSpace colorSpace) override;

    void SetMetaData(const std::vector<GraphicHDRMetaData> &metaData) override;

    void SetMetaDataSet(const GraphicHDRMetaDataSet &metaDataSet) override;

    void SetMatrix(GraphicMatrix matrix) override;

    void SetGravity(int32_t gravity) override;

    void SetUniRenderFlag(bool isUniRender) override;

    void SetTunnelHandleChange(bool change) override;

    void SetTunnelHandle(const sptr<SurfaceTunnelHandle> &handle) override;

    void SetTunnelLayerId(const uint64_t &tunnelLayerId) override;

    uint64_t GetTunnelLayerId() const override;

    void SetTunnelLayerProperty(uint32_t tunnelLayerProperty) override;

    uint32_t GetTunnelLayerProperty() const override;

    bool IsSupportedPresentTimestamp() const override;

    const GraphicPresentTimestamp &GetPresentTimestamp() override;

    /* rs create and set/get layer info end */

    /* hdiLayer get layer info begin */
    sptr<IConsumerSurface> GetSurface() const override;

    sptr<SurfaceBuffer> GetBuffer() const override;

    sptr<SurfaceBuffer> GetPreBuffer() const override;

    uint32_t GetZorder() const override;

    sptr<SyncFence> GetAcquireFence() const override;

    const GraphicLayerAlpha &GetAlpha() override;

    GraphicTransformType GetTransformType() const override;

    GraphicCompositionType GetCompositionType() const override;

    const std::vector<GraphicIRect> &GetVisibleRegions() override;

    const std::vector<GraphicIRect> &GetDirtyRegions() override;

    GraphicBlendType GetBlendType() const override;

    const GraphicIRect &GetCropRect() override;

    const GraphicIRect &GetLayerSize() override;

    GraphicIRect GetBoundSize() const override;

    GraphicMatrix GetMatrix() const override;

    int32_t GetGravity() const override;

    bool GetUniRenderFlag() const override;

    bool IsPreMulti() const override;

    void SetWindowsName(std::vector<std::string>& windowsName) override;

    const std::vector<std::string>& GetWindowsName() override;

    const std::vector<float> &GetColorTransform() override;

    GraphicColorDataSpace GetColorDataSpace() const override;

    GraphicLayerColor GetLayerColor() const override;

    GraphicLayerColor GetBackgroundColor() const override;

    const std::vector<float>& GetCornerRadiusInfoForDRM() const override;

    std::vector<GraphicHDRMetaData> &GetMetaData() override;

    GraphicHDRMetaDataSet &GetMetaDataSet() override;

    bool GetTunnelHandleChange() const override;

    sptr<SurfaceTunnelHandle> GetTunnelHandle() const override;

    void SetIsSupportedPresentTimestamp(bool isSupported) override;

    void SetPresentTimestamp(const GraphicPresentTimestamp &timestamp) override;

    float GetSdrNit() const override;

    float GetDisplayNit() const override;

    float GetBrightnessRatio() const override;

    void SetSdrNit(float sdrNit) override;

    void SetDisplayNit(float displayNit) override;

    void SetBrightnessRatio(float brightnessRatio) override;

    const std::vector<float>& GetLayerLinearMatrix() const override;

    void SetLayerLinearMatrix(const std::vector<float>& layerLinearMatrix) override;

    // source crop tuning
    int32_t GetLayerSourceTuning() const override;

    void SetLayerSourceTuning(int32_t layerSouce) override;

    void SetRotationFixed(bool rotationFixed) override;

    bool GetRotationFixed() const override;

    void SetLayerArsr(bool arsrTag) override;

    bool GetLayerArsr() const override;

    void SetLayerCopybit(bool copybitTag) override;

    bool GetLayerCopybit() const override;

    void SetNeedBilinearInterpolation(bool need) override;

    bool GetNeedBilinearInterpolation() const override;

    void SetIsMaskLayer(bool isMaskLayer) override;

    bool IsMaskLayer() const override;

    void CopyLayerInfo(const std::shared_ptr<RSSurfaceLayer> &layerInfo) override;

    void Dump(std::string &result) const override;

    void DumpCurrentFrameLayer() const override;

    RosenError SetLayerMaskInfo(LayerMask mask) override;

    LayerMask GetLayerMaskInfo() override;

    uint64_t GetNodeId() override;

    void SetNodeId(uint64_t nodeId) override;

    void SetAncoFlags(const uint32_t ancoFlags) override;
    uint32_t GetAncoFlags() const override;
    bool IsAncoNative() const override;

    void SetRSLayerContext(std::shared_ptr<RSLayerContext> rsLayerContext) override;

private:
    template<typename RSLayerCmdName, typename RSLayerPropertyName, typename T>
    void SetRSLayerCmd(RSLayerCmdType rsLayerCmdType, T value);

    void AddRSLayerCmd(const std::shared_ptr<RSLayerCmd> layerCmd);
    void AddRsLayerParcel(const std::shared_ptr<RSLayerParcel>& layerParcel, RSLayerId rsLayerId);
    std::shared_ptr<RSLayerTransactionHandler> GetRSLayerTransaction() const;

    // rs layer pipeline info
    std::weak_ptr<RSLayerContext> rsLayerContext_;
    std::map<RSLayerPropertyId, std::shared_ptr<RSLayerCmd>> commands_;
    std::map<RSLayerCmdType, std::shared_ptr<RSLayerCmd>> rsLayerCmds_;
    RSLayerId rsLayerId_;

    // rs layer property info
    uint32_t layerInfoId_ = UINT32_MAX;
    int32_t zOrder_ = 0;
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
    float sdrNit_ = 500.0f; // default sdr nit
    float displayNit_ = 500.0f; // default luminance for sdr
    float brightnessRatio_ = 1.0f; // default ratio for sdr
    std::vector<float> layerLinearMatrix_
        = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f}; // matrix for linear colorspace
    uint64_t nodeId_ = 0;
    uint64_t tunnelLayerId_ = 0;
    uint32_t tunnelLayerProperty_ = 0;
    int32_t layerSource_ = 0; // default layer source tag
    bool rotationFixed_ = false;
    bool arsrTag_ = true;
    bool copybitTag_ = false;
    std::vector<float> drmCornerRadiusInfo_;
    uint32_t ancoFlags_ = 0;
    bool isMaskLayer_ = false;
};
} // namespace Rosen
} // namespace OHOS

#endif // COMPOSER_CLIENT_LAYER_RS_SURFACE_LAYER_H