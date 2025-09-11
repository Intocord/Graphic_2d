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
 #include <memory>
 #include <vector>
 #include <mutex>
 #include "iconsumer_surface.h"
 #include <surface.h>
 #include <sync_fence.h>
 #include "graphic_error.h"
 #include "hdi_display_type.h"
 #include "common/rs_anco_type.h"
 
namespace OHOS {
namespace Rosen { 
class RSLayerTransactionHandler;
class RSLayerParcel;
class RSLayerContext;
class RSRenderLayerCmd;

class RSSurfaceLayer {
public:
    RSSurfaceLayer(RSLayerId rsLayerId, std::shared_ptr<RSLayerContext> rsLayerContext = nullptr);
    virtual ~RSSurfaceLayer() = default;

    std::shared_ptr<RSLayerContext> GetRSLayerContext() const;
    void UpdateRSLayerCmd(const std::shared_ptr<RSRenderLayerCmd> command);
    void AddRSLayerCmd(const std::shared_ptr<RSLayerCmd> layerCmd);
    template<typename RSLayerCmdName, typename RSLayerPropertyName, typename T>
    void SetRSLayerCmd(RSLayerCmdType rsLayerCmdType, T value);
    void SetRsLayerId(RSLayerId rsLayerId);
    RSLayerId GetRsLayerId() const;
    std::shared_ptr<RSLayerTransactionHandler> GetRSLayerTransaction() const;
    uint32_t GetLayerInfoId() const;
    void SetLayerInfoId(uint32_t layerInfoId);
    void SetSurface(const sptr<IConsumerSurface> &surface);
    void SetBuffer(const sptr<SurfaceBuffer> &sbuffer, const sptr<SyncFence> &acquireFence);
    void SetPreBuffer(const sptr<SurfaceBuffer> &buffer);
    void SetZorder(int32_t zOrder);
    void SetType(const GraphicLayerType& layerType);
    void SetAlpha(const GraphicLayerAlpha &alpha);

    GraphicLayerType GetType() const;

    void SetTransform(GraphicTransformType type);

    void SetCompositionType(GraphicCompositionType type);

    void SetVisibleRegions(const std::vector<GraphicIRect> &visibleRegions);

    void SetDirtyRegions(const std::vector<GraphicIRect> &dirtyRegions);

    void SetBlendType(GraphicBlendType type);

    void SetCropRect(const GraphicIRect &crop);

    void SetPreMulti(bool preMulti);

    void SetLayerSize(const GraphicIRect &layerRect);

    void SetBoundSize(const GraphicIRect &boundRect);

    void SetLayerColor(GraphicLayerColor layerColor);

    void SetBackgroundColor(GraphicLayerColor backgroundColor);

    void SetCornerRadiusInfoForDRM(const std::vector<float>& drmCornerRadiusInfo);

    void SetColorTransform(const std::vector<float> &matrix);

    void SetColorDataSpace(GraphicColorDataSpace colorSpace);

    void SetMetaData(const std::vector<GraphicHDRMetaData> &metaData);

    void SetMetaDataSet(const GraphicHDRMetaDataSet &metaDataSet);

    void SetMatrix(GraphicMatrix matrix);

    void SetGravity(int32_t gravity);

    void SetUniRenderFlag(bool isUniRender);

    void SetTunnelHandleChange(bool change);

    void SetTunnelHandle(const sptr<SurfaceTunnelHandle> &handle);

    void SetTunnelLayerId(const uint64_t &tunnelLayerId);

    uint64_t GetTunnelLayerId() const;

    void SetTunnelLayerProperty(uint32_t tunnelLayerProperty);

    uint32_t GetTunnelLayerProperty() const;

    bool IsSupportedPresentTimestamp() const;

    const GraphicPresentTimestamp &GetPresentTimestamp();

    /* rs create and set/get layer info end */

    /* hdiLayer get layer info begin */
    sptr<IConsumerSurface> GetSurface() const;

    sptr<SurfaceBuffer> GetBuffer() const;

    sptr<SurfaceBuffer> GetPreBuffer() const;

    uint32_t GetZorder() const;

    sptr<SyncFence> GetAcquireFence() const;

    const GraphicLayerAlpha &GetAlpha();

    GraphicTransformType GetTransformType() const;

    GraphicCompositionType GetCompositionType() const;

    const std::vector<GraphicIRect> &GetVisibleRegions();

    const std::vector<GraphicIRect> &GetDirtyRegions();

    GraphicBlendType GetBlendType() const;

    const GraphicIRect &GetCropRect();

    const GraphicIRect &GetLayerSize();

    GraphicIRect GetBoundSize() const;

    GraphicMatrix GetMatrix() const;

    int32_t GetGravity() const;

    bool GetUniRenderFlag() const;

    bool IsPreMulti() const;

    void SetWindowsName(std::vector<std::string>& windowsName);

    const std::vector<std::string>& GetWindowsName();

    const std::vector<float> &GetColorTransform();

    GraphicColorDataSpace GetColorDataSpace() const;

    GraphicLayerColor GetLayerColor() const;

    GraphicLayerColor GetBackgroundColor() const;

    const std::vector<float>& GetCornerRadiusInfoForDRM() const;

    std::vector<GraphicHDRMetaData> &GetMetaData();

    GraphicHDRMetaDataSet &GetMetaDataSet();

    bool GetTunnelHandleChange() const;

    sptr<SurfaceTunnelHandle> GetTunnelHandle() const;

    void SetIsSupportedPresentTimestamp(bool isSupported);

    void SetPresentTimestamp(const GraphicPresentTimestamp &timestamp);

    float GetSdrNit() const;

    float GetDisplayNit() const;

    float GetBrightnessRatio() const;

    void SetSdrNit(float sdrNit);

    void SetDisplayNit(float displayNit);

    void SetBrightnessRatio(float brightnessRatio);

    const std::vector<float>& GetLayerLinearMatrix() const;

    void SetLayerLinearMatrix(const std::vector<float>& layerLinearMatrix);

    // source crop tuning
    int32_t GetLayerSourceTuning() const;

    void SetLayerSourceTuning(int32_t layerSouce);

    void SetRotationFixed(bool rotationFixed);

    bool GetRotationFixed() const;

    void SetLayerArsr(bool arsrTag);

    bool GetLayerArsr() const;

    void SetLayerCopybit(bool copybitTag);

    bool GetLayerCopybit() const;

    void SetNeedBilinearInterpolation(bool need);

    bool GetNeedBilinearInterpolation() const;

    void SetIsMaskLayer(bool isMaskLayer);

    bool IsMaskLayer() const;

    void CopyLayerInfo(const std::shared_ptr<RSSurfaceLayer> &layerInfo);

    void Dump(std::string &result) const;

    void DumpCurrentFrameLayer() const;

    RosenError SetLayerMaskInfo(LayerMask mask);

    LayerMask GetLayerMaskInfo();

    uint64_t GetNodeId();

    void SetNodeId(uint64_t nodeId);

    void SetAncoFlags(const uint32_t ancoFlags);
    uint32_t GetAncoFlags() const;
    bool IsAncoNative() const;
    /* hdiLayer get layer info end */

private:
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