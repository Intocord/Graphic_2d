/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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

#include "rsrenderserviceconnection_fuzzer.h"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <unordered_map>

#include "ipc_object_proxy.h"
#include "ipc_object_stub.h"
#include "iremote_object.h"
#include "message_parcel.h"
#include "securec.h"

#ifdef OHOS_BUILD_ENABLE_MAGICCURSOR
#include "ipc_callbacks/pointer_render/pointer_luminance_callback_stub.h"
#endif
#include "ipc_callbacks/rs_occlusion_change_callback_stub.h"
#include "pipeline/rs_render_service.h"
#include "pipeline/rs_render_service_connection.h"
#include "platform/ohos/rs_render_service_connect_hub.cpp"
#include "screen_manager/rs_screen_manager.h"
#include "transaction/rs_render_service_client.h"
#include "transaction/rs_render_service_connection_stub.h"
#include "transaction/rs_transaction_proxy.h"

namespace OHOS {
namespace Rosen {
constexpr size_t SCREEN_WIDTH = 100;
constexpr size_t SCREEN_HEIGHT = 100;
sptr<RSIConnectionToken> token_ = nullptr;
sptr<RSRenderServiceConnectionStub> rsConnStub_ = nullptr;
namespace {
const uint8_t* g_data = nullptr;
size_t g_size = 0;
size_t g_pos;
} // namespace

template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (g_data == nullptr || objectSize > g_size - g_pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, g_data + g_pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    g_pos += objectSize;
    return object;
}

bool Init(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    g_data = data;
    g_size = size;
    g_pos = 0;
    
    auto newPid = getpid();
    token_ = new IRemoteStub<RSIConnectionToken>();
    if (token_ == nullptr) {
        return false;
    }
    rsConnStub_ = new RSRenderServiceConnection(newPid, nullptr, nullptr, nullptr, token_->AsObject(), nullptr);
    if (rsConnStub_ == nullptr) {
        return false;
    }
    return true;
}

bool DORegisterApplicationAgent()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t pid = GetData<uint32_t>();
    if (!data.WriteUint32(pid)) {
        return false;
    }
    sptr<IApplicationAgent> app = nullptr; // 为空走不进去
    if (!data.WriteRemoteObject(app->AsObject())) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REGISTER_APPLICATION_AGENT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOCommitTransaction()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    auto transactionData = std::make_unique<RSTransactionData>();
    rsConnStub_->CommitTransaction(transactionData);
    return true;
}

class DerivedSyncTask : public RSSyncTask {
public:
    using RSSyncTask::RSSyncTask;
    bool CheckHeader(Parcel& parcel) const override
    {
        return true;
    }
    bool ReadFromParcel(Parcel& parcel) override
    {
        return true;
    }
    bool Marshalling(Parcel& parcel) const override
    {
        return true;
    }
    void Process(RSContext& context) override {}
};

bool DOExecuteSynchronousTask()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSRenderServiceConnectionProxy::GetDescriptor())) {
        return;
    }
    if (!task->Marshalling(data)) {
        return;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::EXECUTE_SYNCHRONOUS_TASK);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetMemoryGraphic()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    MemoryGraphic memoryGraphic;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return memoryGraphic;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    int pid = GetData<int>();
    if (!data.WriteInt32(pid)) {
        return memoryGraphic;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_MEMORY_GRAPHIC);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetMemoryGraphics()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::vector<MemoryGraphic> memoryGraphics;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return memoryGraphics;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_MEMORY_GRAPHICS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOCreateNodeAndSurface()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    
    RSSurfaceRenderNodeConfig config;
    config.id = GatData<uint64_t>();
    config.name = GatData<std::string>();
    if (!data.WriteUint64(config.id)) {
        return nullptr;
    }
    if (!data.WriteString(config.name)) {
        return nullptr;
    }
    if (!data.WriteUint8(static_cast<uint8_t>(config.nodeType))) {
        return nullptr;
    }
    if (!data.WriteBool(config.isTextureExportNode)) {
        return nullptr;
    }
    if (!data.WriteBool(config.isSync)) {
        return nullptr;
    }
    if (!data.WriteUint8(static_cast<uint8_t>(config.surfaceWindowType))) {
        return nullptr;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::CREATE_NODE_AND_SURFACE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenBacklight()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return;
    }
    uint32_t level = GetData<uint32_t>();
    if (!data.WriteUint32(level)) {
        return;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_BACK_LIGHT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenBacklight()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return INVALID_BACKLIGHT_VALUE;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return INVALID_BACKLIGHT_VALUE;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_BACK_LIGHT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenType()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_TYPE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DORegisterBufferAvailableListener()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    bool isFromRenderThread = GetData<bool>();
    sptr<RSIBufferAvailableCallback> cb = nullptr;
    rsConnStub_->RegisterBufferAvailableListener(id, cb, isFromRenderThread);
    return true;
}

bool DOSetScreenSkipFrameInterval()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t skipFrameInterval = GetData<uint32_t>();
    if (!data.WriteUint32(skipFrameInterval)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_SKIP_FRAME_INTERVAL);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualScreenResolution()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t width = GetData<uint32_t>();
    if (!data.WriteUint32(width)) {
        return false;
    }
    uint32_t height = GetData<uint32_t>();
    if (!data.WriteUint32(height)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_RESOLUTION);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetVirtualScreenResolution()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    RSVirtualScreenResolution virtualScreenResolution;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return virtualScreenResolution;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return virtualScreenResolution;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_VIRTUAL_SCREEN_RESOLUTION);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenSupportedColorGamuts()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_SUPPORTED_GAMUTS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenSupportedModes()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::vector<RSScreenModeInfo> screenSupportedModes;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return screenSupportedModes;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return screenSupportedModes;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_SUPPORTED_MODES);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenColorGamut()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t modeIdx = GetData<uint32_t>();
    if (!data.WriteInt32(modeIdx)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_GAMUT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenColorGamut()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_GAMUT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenPowerStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return;
    }
    uint32_t status = GetData<uint32_t>();
    if (!data.WriteUint32(status)) {
        return;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_POWER_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenPowerStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return INVALID_POWER_STATUS;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return INVALID_POWER_STATUS;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_POWER_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenGamutMap()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t mode = GetData<uint32_t>();
    if (!data.WriteUint32(mode)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_GAMUT_MAP);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenGamutMap()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_GAMUT_MAP);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetAppWindowNum()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t num = GetData<uint32_t>();
    if (!data.WriteUint32(num)) {
        return;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_APP_WINDOW_NUM);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOCreateVirtualScreen()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return INVALID_SCREEN_ID;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    std::string name = GetData<std::string>();
    if (!data.WriteString(name)) {
        return INVALID_SCREEN_ID;
    }
    uint32_t width = GetData<uint32_t>();
    if (!data.WriteUint32(width)) {
        return INVALID_SCREEN_ID;
    }
    uint32_t height = GetData<uint32_t>();
    if (!data.WriteUint32(height)) {
        return INVALID_SCREEN_ID;
    }
    sptr<IConsumerSurface> cSurface = IConsumerSurface::Create("DisplayNode");
    sptr<IBufferProducer> bp = cSurface->GetProducer();
    sptr<Surface> pSurface = Surface::CreateSurfaceAsProducer(bp);
    if (pSurface != nullptr) {
        auto producer = pSurface->GetProducer();
        if (producer != nullptr) {
            if (!data.WriteBool(true)) {
                return INVALID_SCREEN_ID;
            }
            if (!data.WriteRemoteObject(producer->AsObject())) {
                return INVALID_SCREEN_ID;
            }
        } else {
            if (!data.WriteBool(false)) {
                return INVALID_SCREEN_ID;
            }
        }
    } else {
        if (!data.WriteBool(false)) {
            return INVALID_SCREEN_ID;
        }
    }
    uint64_t mirrorId = GetData<uint64_t>();
    if (!data.WriteUint64(mirrorId)) {
        return INVALID_SCREEN_ID;
    }
    uint32_t flags = GetData<uint32_t>();
    if (!data.WriteInt32(flags)) {
        return INVALID_SCREEN_ID;
    }
    vector<uint64_t> whiteList;
    whiteList.push_back(GetData<uint64_t>());
    if (!data.WriteUInt64Vector(whiteList)) {
        return INVALID_SCREEN_ID;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::CREATE_VIRTUAL_SCREEN);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualScreenSurface()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    sptr<IConsumerSurface> cSurface = IConsumerSurface::Create("DisplayNode");
    sptr<IBufferProducer> bp = cSurface->GetProducer();
    sptr<Surface> pSurface = Surface::CreateSurfaceAsProducer(bp);
    auto producer = pSurface->GetProducer();
    if (!data.WriteRemoteObject(producer->AsObject())) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_SURFACE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
}

bool DORemoveVirtualScreen()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REMOVE_VIRTUAL_SCREEN);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
}

#ifdef OHOS_BUILD_ENABLE_MAGICCURSOR
bool DOSetPointerColorInversionConfig()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    float darkBuffer = GetData<float>();
    if (!data.WriteFloat(darkBuffer)) {
        return false;
    }
    float brightBuffer = GetData<float>();
    if (!data.WriteFloat(brightBuffer)) {
        return false;
    }
    int64_t interval = GetData<int64_t>();
    if (!data.WriteInt64(interval)) {
        return false;
    }
    int32_t rangeSize = GetData<int32_t>();
    if (!data.WriteInt32(rangeSize)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_POINTER_COLOR_INVERSION_CONFIG);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetPointerColorInversionEnabled()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    bool enable = GetData<bool>();
    if (!data.WriteBool(enable)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_POINTER_COLOR_INVERSION_ENABLED);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

class CustomPointerLuminanceChangeCallback : public RSPointerLuminanceChangeCallbackStub {
public:
    explicit CustomPointerLuminanceChangeCallback(const PointerLuminanceChangeCallback &callback) : cb_(callback) {}
    ~CustomPointerLuminanceChangeCallback() override {};
 
    void OnPointerLuminanceChanged(int32_t brightness) override
    {
        if (cb_ != nullptr) {
            cb_(brightness);
        }
    }

private:
    PointerLuminanceChangeCallback cb_;
};

bool DORegisterPointerLuminanceChangeCallback()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    PointerLuminanceChangeCallback callback = [](int32_t brightness) {};
    sptr<CustomPointerLuminanceChangeCallback> cb = new CustomPointerLuminanceChangeCallback(callback);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
 
    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteRemoteObject(cb->AsObject())) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REGISTER_POINTER_LUMINANCE_CALLBACK);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOUnRegisterPointerLuminanceChangeCallback()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(
        RSIRenderServiceConnectionInterfaceCode::UNREGISTER_POINTER_LUMINANCE_CALLBACK);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}
#endif

bool DOSetScreenActiveMode()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return;
    }
    uint32_t modeId = GetData<uint32_t>();
    if (!data.WriteUint32(modeId)) {
        return;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_ACTIVE_MODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenActiveMode()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    RSScreenModeInfo screenModeInfo;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return screenModeInfo;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return screenModeInfo;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_ACTIVE_MODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
}

bool DOSetScreenActiveRect()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    int32_t x = GetData<int32_t>();
    int32_t y = GetData<int32_t>();
    int32_t w = GetData<int32_t>();
    int32_t h = GetData<int32_t>();
    Rect activeRect {
        .x = x,
        .y = y,
        .w = w,
        .h = h
    };
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteInt32(activeRect.x) || !data.WriteInt32(activeRect.y) ||
        !data.WriteInt32(activeRect.w) || !data.WriteInt32(activeRect.h)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_ACTIVE_RECT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetRefreshRateMode()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    int32_t refreshRateMode = GetData<int32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        ROSEN_LOGE("RSRenderServiceProxy failed to get descriptor");
        return;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInt32(refreshRateMode)) {
        return;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_REFRESH_RATE_MODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOCreateVSyncConnection()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    sptr<VSyncIConnectionToken> token = new IRemoteStub<VSyncIConnectionToken>();
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenRefreshRate()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t sceneId = GetData<uint32_t>();
    if (!data.WriteInt32(sceneId)) {
        return false;
    }
    uint32_t rate = GetData<uint32_t>();
    if (!data.WriteInt32(rate)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_REFRESH_RATE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenCurrentRefreshRate()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        ROSEN_LOGE("RSRenderServiceProxy failed to get descriptor");
        return SUCCESS;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return SUCCESS;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_CURRENT_REFRESH_RATE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenSupportedRefreshRates()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::vector<int32_t> screenSupportedRates;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        ROSEN_LOGE("RSRenderServiceProxy failed to get descriptor");
        return screenSupportedRates;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return screenSupportedRates;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_SUPPORTED_REFRESH_RATES);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetCurrentRefreshRateMode()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_CURRENT_REFRESH_RATE_MODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetShowRefreshRateEnabled()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SHOW_REFRESH_RATE_ENABLED);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetShowRefreshRateEnabled()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    bool enable = GetData<bool>();
    if (!data.WriteBool(enable)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SHOW_REFRESH_RATE_ENABLED);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetBitmap()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_BITMAP);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenCapability()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_CAPABILITY);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenData()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_DATA);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenHDRCapability()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_HDR_CAPABILITY);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

class CustomOcclusionChangeCallback : public RSOcclusionChangeCallbackStub {
public:
    explicit CustomOcclusionChangeCallback(const OcclusionChangeCallback& callback) : cb_(callback) {}
    ~CustomOcclusionChangeCallback() override {};

    void OnOcclusionVisibleChanged(std::shared_ptr<RSOcclusionData> occlusionData) override
    {
        if (cb_ != nullptr) {
            cb_(occlusionData);
        }
    }

private:
    OcclusionChangeCallback cb_;
};

bool DORegisterOcclusionChangeCallback()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    OcclusionChangeCallback callback = [](std::shared_ptr<RSOcclusionData> data) {};
    sptr<CustomOcclusionChangeCallback> cb = new CustomOcclusionChangeCallback(callback);
    rsConnStub_->RegisterOcclusionChangeCallback(cb);
    return true;
}

bool DOShowWatermark()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool isShow = GetData<bool>();
    std::shared_ptr<Media::PixelMap> pixelMap1;
    rsConnStub_->ShowWatermark(pixelMap1, isShow);
    return true;
}

bool DOTakeSurfaceCapture()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t nodeId = GetData<uint64_t>();
    sptr<RSISurfaceCaptureCallback> callback = nullptr;
    RSSurfaceCaptureConfig captureConfig;
    captureConfig.scaleX = GetData<float>();
    captureConfig.scaleY = GetData<float>();
    captureConfig.useDma = GetData<bool>();
    captureConfig.useCurWindow = GetData<bool>();
    uint8_t type = GetData<uint8_t>();
    captureConfig.captureType = (SurfaceCaptureType)type;
    captureConfig.isSync = GetData<bool>();
    rsConnStub_->TakeSurfaceCapture(nodeId, callback, captureConfig);
    return true;
}

bool DOSetScreenChangeCallback()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    sptr<RSIScreenChangeCallback> callback = nullptr;
    rsConnStub_->SetScreenChangeCallback(callback);
    return true;
}

bool DOSetFocusAppInfo()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    int32_t pid = GetData<int32_t>();
    int32_t uid = GetData<int32_t>();
    std::string bundleName = GetData<std::string>();
    std::string abilityName = GetData<std::string>();
    uint64_t focusNodeId = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteInt32(pid)) {
        return false;
    }
    if (!data.WriteInt32(uid)) {
        return false;
    }
    if (!data.WriteString(bundleName)) {
        return false;
    }
    if (!data.WriteString(abilityName)) {
        return false;
    }
    if (!data.WriteUint64(focusNodeId)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_FOCUS_APP_INFO);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetAncoForceDODirect()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    bool direct = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteBool(direct)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_ANCO_FORCE_DO_DIRECT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetActiveDirtyRegionInfo()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_ACTIVE_DIRTY_REGION_INFO);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetGlobalDirtyRegionInfo()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_GLOBAL_DIRTY_REGION_INFO);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetLayerComposeInfo()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_LAYER_COMPOSE_INFO);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetHwcDisabledReasonInfo()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    HwcDisabledReasonInfos hwcDisabledReasonInfos;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::
        GET_HARDWARE_COMPOSE_DISABLED_REASON_INFO);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetUniRenderEnabled()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_UNI_RENDER_ENABLED);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOCreateNode1()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    RSDisplayNodeConfig displayNodeConfig;
    displayNodeConfig.screenId = GetData<uint64_t>();
    displayNodeConfig.isMirrored = GetData<bool>();
    displayNodeConfig.mirrorNodeId = GetData<uint64_t>();
    displayNodeConfig.isSync = GetData<bool>();
    uint64_t nodeId = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    uint64_t nodeId = GetData<uint64_t>();
    if (!data.WriteUint64(nodeId)) {
        return false;
    }
    if (!data.WriteUint64(displayNodeConfig.mirrorNodeId)) {
        return false;
    }
    if (!data.WriteUint64(displayNodeConfig.screenId)) {
        return false;
    }
    if (!data.WriteBool(displayNodeConfig.isMirrored)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::CREATE_DISPLAY_NODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOCreateNode2()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    RSSurfaceRenderNodeConfig config;
    config.id = GetData<uint64_t>();
    config.name = GetData<std::string>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteUint64(config.id)) {
        return false;
    }
    if (!data.WriteString(config.name)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::CREATE_NODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetDefaultScreenId()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_DEFAULT_SCREEN_ID);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetActiveScreenId()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_ACTIVE_SCREEN_ID);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetAllScreenIds()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_ALL_SCREEN_IDS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetTotalAppMemSize()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_TOTAL_APP_MEM_SIZE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualScreenBlackList()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint64_t nodeId = GetData<uint64_t>();
    std::vector<uint64_t> blackListVector;
    blackListVector.push_back(nodeId);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUInt64Vector(blackListVector)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_BLACKLIST);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualScreenSecurityExemptionList()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint64_t nodeId = GetData<uint64_t>();
    std::vector<uint64_t> securityExemptionList;
    securityExemptionList.push_back(nodeId);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUInt64Vector(securityExemptionList)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(
        RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_SECURITY_EXEMPTION_LIST);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetCastScreenEnableSkipWindow()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    bool enable = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteBool(enable)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_CAST_SCREEN_ENABLE_SKIP_WINDOW);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSyncFrameRateRange()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    FrameRateRange range;
    int32_t animatorExpectedFrameRate = GetData<int32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        ROSEN_LOGE("RSRenderServiceProxy failed to get descriptor");
        return false;
    }

    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint32(range.min_) || !data.WriteUint32(range.max_) ||
        !data.WriteUint32(range.preferred_) || !data.WriteUint32(range.type_)) {
        return false;
    }
    if (!data.WriteInt32(animatorExpectedFrameRate)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SYNC_FRAME_RATE_RANGE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOUnregisterFrameRateLinker()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::UNREGISTER_FRAME_RATE_LINKER);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOMarkPowerOffNeedProcessOneFrame()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code =
        static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::MARK_POWER_OFF_NEED_PROCESS_ONE_FRAME);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DODisablePowerOffRenderControl()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::DISABLE_RENDER_CONTROL_SCREEN);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenCorrection()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint32_t screenRotation = GetData<uint32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint32(screenRotation)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_CORRECTION);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualMirrorScreenCanvasRotation()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    bool canvasRotation = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteBool(canvasRotation)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(
        RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_MIRROR_SCREEN_CANVAS_ROTATION);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualMirrorScreenScaleMode()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint32_t scaleMode = GetData<uint32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint32(scaleMode)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(
        RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_MIRROR_SCREEN_SCALE_MODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetGlobalDarkColorMode()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool isDark = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteBool(isDark)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(
        RSIRenderServiceConnectionInterfaceCode::SET_GLOBAL_DARK_COLOR_MODE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetPixelFormat()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint32_t pixelFormat = GetData<uint32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint32(static_cast<uint32_t>(pixelFormat))) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_PIXEL_FORMAT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetPixelFormat()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_PIXEL_FORMAT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenSupportedHDRFormats()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return WRITE_PARCEL_ERR;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_SUPPORTED_HDR_FORMATS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenHDRFormat()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t modeIdx = GetData<uint32_t>();
    if (!data.WriteInt32(modeIdx)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_HDR_FORMAT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenHDRFormat()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_HDR_FORMAT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetScreenColorSpace()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint64_t id = GetData<uint64_t>();
    if (!data.WriteUint64(id)) {
        return false;
    }
    int32_t colorSpace = GetData<int32_t>();
    if (!data.WriteInt32(colorSpace)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_SCREEN_COLORSPACE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOGetScreenSupportedColorSpaces()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::GET_SCREEN_SUPPORTED_COLORSPACES);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualScreenRefreshRate()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint32_t maxRefreshRate = GetData<uint32_t>();
    essageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint32(maxRefreshRate)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_REFRESH_RATE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetSystemAnimatedScenes()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint32_t systemAnimatedScenes = GetData<uint32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint32(systemAnimatedScenes)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(
        RSIRenderServiceConnectionInterfaceCode::SET_SYSTEM_ANIMATED_SCENES);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOResizeVirtualScreen()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint32_t width = GetData<uint32_t>();
    uint32_t height = GetData<uint32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint32(width)) {
        return false;
    }
    if (!data.WriteUint32(height)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::RESIZE_VIRTUAL_SCREEN);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOReportJankStats()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REPORT_JANK_STATS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}
void ReportDataBaseRs(MessageParcel& data, MessageParcel& reply, MessageOption& option, DataBaseRs& info)
{
    info.appPid = GetData<int32_t>();
    info.eventType = GetData<int32_t>();
    info.versionCode = GetData<int32_t>();
    info.uniqueId = GetData<int64_t>();
    info.inputTime = GetData<int64_t>();
    info.beginVsyncTime = GetData<int64_t>();
    info.endVsyncTime = GetData<int64_t>();
    info.isDisplayAnimator = GetData<bool>();
    info.sceneId = GetData<std::string>();
    info.versionName = GetData<std::string>();
    info.bundleName = GetData<std::string>();
    info.processName = GetData<std::string>();
    info.abilityName = GetData<std::string>();
    info.pageUrl = GetData<std::string>();
    info.sourceType = GetData<std::string>();
    info.note = GetData<std::string>();
    rsConnStub_->ReportEventJankFrame(info);
    rsConnStub_->ReportEventResponse(info);
    if (!data.WriteInt32(info.appPid)) {
        return;
    }
    if (!data.WriteInt32(info.eventType)) {
        return;
    }
    if (!data.WriteInt32(info.versionCode)) {
        return;
    }
    if (!data.WriteInt64(info.uniqueId)) {
        return;
    }
    if (!data.WriteInt64(info.inputTime)) {
        return;
    }
    if (!data.WriteInt64(info.beginVsyncTime) || !data.WriteInt64(info.endVsyncTime)) {
        return;
    }
    if (!data.WriteBool(info.isDisplayAnimator)) {
        return;
    }
    if (!data.WriteString(info.sceneId)) {
        return;
    }
    if (!data.WriteString(info.versionName)) {
        return;
    }
    if (!data.WriteString(info.bundleName)) {
        return;
    }
    if (!data.WriteString(info.processName)) {
        return;
    }
    if (!data.WriteString(info.abilityName)) {
        return;
    }
    if (!data.WriteString(info.pageUrl)) {
        return;
    }
    if (!data.WriteString(info.sourceType)) {
        return;
    }
    if (!data.WriteString(info.note)) {
        return;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
}

bool DOReportEventResponse()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    DataBaseRs info;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    ReportDataBaseRs(data, reply, option, info);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REPORT_EVENT_RESPONSE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOReportEventJankFrame()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    DataBaseRs info;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    ReportDataBaseRs(data, reply, option, info);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REPORT_EVENT_JANK_FRAME);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOReportEventComplete()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    DataBaseRs info;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }
    ReportDataBaseRs(data, reply, option, info);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REPORT_EVENT_COMPLETE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOReportGameStateData()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    GameStateData info;
    info.pid = GetData<int32_t>();
    info.uid = GetData<int32_t>();
    info.state = GetData<int32_t>();
    info.renderTid = GetData<int32_t>();
    info.bundleName = GetData<std::string>();
    if (!data.WriteInt32(info.pid)) {
        return false;
    }
    if (!data.WriteInt32(info.uid)) {
        return false;
    }
    if (!data.WriteInt32(info.state)) {
        return false;
    }
    if (!data.WriteInt32(info.renderTid)) {
        return false;
    }
    if (!data.WriteString(info.bundleName)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::REPORT_EVENT_GAMESTATE);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetHidePrivacyContent()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint32_t id = GetData<uint32_t>();
    bool needHidePrivacyContent = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return static_cast<uint32_t>(RSInterfaceErrorCode::WRITE_PARCEL_ERROR);
    }
    if (!data.WriteUint64(id)) {
        return static_cast<uint32_t>(RSInterfaceErrorCode::WRITE_PARCEL_ERROR);
    }
    if (!data.WriteBool(needHidePrivacyContent)) {
        return static_cast<uint32_t>(RSInterfaceErrorCode::WRITE_PARCEL_ERROR);
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_HIDE_PRIVACY_CONTENT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DONotifyLightFactorStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool isSafe = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteBool(isSafe)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::NOTIFY_LIGHT_FACTOR_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DONotifyPackageEvent()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint32_t listSize = GetData<uint32_t>();
    std::string package = GetData<std::string>();
    std::vector<std::string> packageList;
    packageList.push_back(package);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return;
    }
    if (listSize != packageList.size()) {
        return false;
    }
    if (!data.WriteUint32(listSize)) {
        return false;
    }
    for (auto pkg : packageList) {
        if (!data.WriteString(pkg)) {
            return false;
        }
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::NOTIFY_PACKAGE_EVENT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DONotifyRefreshRateEvent()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    EventInfo eventInfo;
    eventInfo.eventName = GetData<std::string>();
    eventInfo.eventStatus = GetData<bool>();
    eventInfo.minRefreshRate = GetData<uint32_t>();
    eventInfo.maxRefreshRate = GetData<uint32_t>();
    eventInfo.description = GetData<std::string>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteString(eventInfo.eventName)) {
        return false;
    }
    if (!data.WriteBool(eventInfo.eventStatus)) {
        return false;
    }
    if (!data.WriteUint32(eventInfo.minRefreshRate)) {
        return false;
    }
    if (!data.WriteUint32(eventInfo.maxRefreshRate)) {
        return false;
    }
    if (!data.WriteString(eventInfo.description)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::NOTIFY_REFRESH_RATE_EVENT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DONotifyTouchEvent()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    int32_t touchStatus = GetData<int32_t>();
    int32_t touchCnt = GetData<int32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteInt32(touchStatus)) {
        return false;
    }
    if (!data.WriteInt32(touchCnt)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::NOTIFY_TOUCH_EVENT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DONotifyDynamicModeEvent()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool enableDynamicMode = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteBool(enableDynamicMode)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::NOTIFY_DYNAMIC_MODE_EVENT);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetCacheEnabledForRotation()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool isEnabled = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteBool(isEnabled)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_ROTATION_CACHE_ENABLED);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetDefaultDeviceRotationOffset()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint32_t offset = GetData<uint32_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteUint32(offset)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_DEFAULT_DEVICE_ROTATION_OFFSET);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetOnRemoteDiedCallback()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    OnRemoteDiedCallback callback;
    rsConnStub_->SetOnRemoteDiedCallback(callback);
    return true;
}

bool DOSetVmaCacheStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool flag = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteBool(flag)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VMA_CACHE_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

#ifdef TP_FEATURE_ENABLE
bool DOSetTpFeatureConfig()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    int32_t feature = GetData<int32_t>();
    char config = GetData<char>();
    uint8_t tpFeatureConfigType = GetData<uint8_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteInt32(feature)) {
        return false;
    }
    if (!data.WriteCString(config)) {
        return false;
    }
    if (!data.WriteUint8(static_cast<uint8_t>(tpFeatureConfigType))) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_TP_FEATURE_CONFIG);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}
#endif

bool DOSetVirtualScreenUsingStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool isVirtualScreenUsingStatus = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteBool(isVirtualScreenUsingStatus)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_USING_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetCurtainScreenUsingStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    bool isCurtainScreenOn = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    if (!data.WriteBool(isCurtainScreenOn)) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_CURTAIN_SCREEN_USING_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetVirtualScreenStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    uint64_t id = GetData<uint64_t>();
    uint64_t screenStatus = GetData<uint64_t>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteUint64(id)) {
        return false;
    }
    if (!data.WriteUint8(screenStatus)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_VIRTUAL_SCREEN_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetLayerTop()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }
    std::string nodeIdStr = GetData<std::string>();
    bool isTop = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    if (data.WriteString(nodeIdStr)) {
        return false;
    }
    if (data.WriteBool(isTop)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_LAYER_TOP);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

bool DOSetFreeMultiWindowStatus()
{
    if (rsConnStub_ == nullptr) {
        return false;
    }

    bool enable = GetData<bool>();
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSIRenderServiceConnection::GetDescriptor())) {
        return false;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteBool(enable)) {
        return false;
    }
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceConnectionInterfaceCode::SET_FREE_MULTI_WINDOW_STATUS);
    rsConnStub_->OnRemoteRequest(code, data, reply, option);
    return true;
}

void DOFuzzerTest1()
{
    DORegisterApplicationAgent();
    DOCommitTransaction();
    DOExecuteSynchronousTask();
    DOGetMemoryGraphic();
    DOCreateNodeAndSurface();
    DOSetScreenBacklight();
    DOGetScreenBacklight();
    DOGetScreenType();
    DORegisterBufferAvailableListener();
    DOSetScreenSkipFrameInterval();
    DOSetVirtualScreenResolution();
    DOGetVirtualScreenResolution();
    DOGetScreenSupportedColorGamuts();
    DOGetScreenSupportedModes();
    DOSetScreenColorGamut();
    DOGetScreenColorGamut();
    DOSetScreenPowerStatus();
    DOGetScreenPowerStatus();
    DOSetScreenGamutMap();
    DOGetScreenGamutMap();
    DOSetAppWindowNum();
    DOCreateVirtualScreen();
    DOSetVirtualScreenSurface();
    DORemoveVirtualScreen();
#ifdef OHOS_BUILD_ENABLE_MAGICCURSOR
    DOSetPointerColorInversionConfig();
    DOSetPointerColorInversionEnabled();
    DORegisterPointerLuminanceChangeCallback();
    DOUnRegisterPointerLuminanceChangeCallback();
#endif
    DOSetScreenActiveMode();
    DOGetScreenActiveMode();
    DOSetScreenActiveRect();
    DOSetRefreshRateMode();
    DOCreateVSyncConnection();
    DOSetScreenRefreshRate();
    DOGetScreenCurrentRefreshRate();
    DOGetScreenSupportedRefreshRates();
    DOGetCurrentRefreshRateMode();
    DOGetShowRefreshRateEnabled();
    DOSetShowRefreshRateEnabled();
    DOGetBitmap();
    DOGetScreenCapability();
    DOGetScreenData();
    DOGetScreenHDRCapability();
    DORegisterOcclusionChangeCallback();
    DOShowWatermark();
    DOTakeSurfaceCapture();
    DOSetScreenChangeCallback();
    DOSetFocusAppInfo();
    DOSetAncoForceDODirect();
    DOGetActiveDirtyRegionInfo();
    DOGetGlobalDirtyRegionInfo();
    DOGetLayerComposeInfo();
    DOGetHwcDisabledReasonInfo();
}

void DOFuzzerTest2()
{
    DOGetUniRenderEnabled();
    DOCreateNode1();
    DOCreateNode2();
    DOGetDefaultScreenId();
    DOGetActiveScreenId();
    DOGetAllScreenIds();
    DOGetMemoryGraphics();
    DOGetTotalAppMemSize();
    DOSetVirtualScreenBlackList();
    DOSetVirtualScreenSecurityExemptionList();
    DOSetCastScreenEnableSkipWindow();
    DOSyncFrameRateRange();
    DOUnregisterFrameRateLinker();
    DOMarkPowerOffNeedProcessOneFrame();
    DODisablePowerOffRenderControl();
    DOSetScreenCorrection();
    DOSetVirtualMirrorScreenCanvasRotation();
    DOSetVirtualMirrorScreenScaleMode();
    DOSetGlobalDarkColorMode();
    DOSetPixelFormat();
    DOGetPixelFormat();
    DOSetScreenHDRFormat();
    DOGetScreenHDRFormat()
    DOGetScreenSupportedHDRFormats();
    DOSetScreenColorSpace();
    DOGetScreenSupportedColorSpaces();
    DOSetVirtualScreenRefreshRate();
    DOSetSystemAnimatedScenes();
    DOResizeVirtualScreen();
    DOReportJankStats();
    DOReportEventResponse();
    DOReportEventJankFrame();
    DOReportEventComplete();
    DOReportGameStateData();
    DOSetHidePrivacyContent();
    DONotifyLightFactorStatus();
    DONotifyPackageEvent();
    DONotifyRefreshRateEvent();
    DONotifyTouchEvent();
    DONotifyDynamicModeEvent();
    DOSetCacheEnabledForRotation();
    DOSetDefaultDeviceRotationOffset();
    DOSetOnRemoteDiedCallback();
    DOSetVmaCacheStatus();
#ifdef TP_FEATURE_ENABLE
    DOSetTpFeatureConfig();
#endif
    DOSetVirtualScreenUsingStatus();
    DOSetCurtainScreenUsingStatus();
    DOSetVirtualScreenStatus();
    DOSetLayerTop();
    DOSetFreeMultiWindowStatus();
}
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (!OHOS::Rosen::Init(data, size)) {
        return 0;
    }
    /* Run your code on data */
    OHOS::Rosen::DOFuzzerTest1();
    OHOS::Rosen::DOFuzzerTest2();
    return 0;
}