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

#ifndef RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_RS_RENDER_CONNECT_PARCEL_INFO_H
#define RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_RS_RENDER_CONNECT_PARCEL_INFO_H

#include "iremote_object.h"
#include "message_parcel.h"

#include "screen_manager/rs_screen_property.h"

namespace OHOS {
namespace Rosen {
struct RSB_EXPORT ReplyToRenderInfo : public Parcelable {
    ReplyToRenderInfo() = default;
    ReplyToRenderInfo(const sptr<IRemoteObject>& renderToServiceConnection,
        sptr<IRemoteObject>& composerConnection, sptr<RSScreenProperty>& rsScreenProperty,
        sptr<IRemoteObject>& vsyncConn)
        : serviceConnection_(renderToServiceConnection), composerConnection_(composerConnection),
          rsScreenProperty_(rsScreenProperty), vsyncConn_(vsyncConn)
    {}
    ~ReplyToRenderInfo() = default;

    bool Marshalling(Parcel& data) const override;
    static ReplyToRenderInfo* Unmarshalling(Parcel& data);

    sptr<IRemoteObject> serviceConnection_ = nullptr;
    sptr<IRemoteObject> composerConnection_ = nullptr;
    sptr<IRemoteObject> rsScreenProperty_ = nullptr;
    sptr<IRemoteObject> vsyncConn_ = nullptr;
};

struct RSB_EXPORT ConnectToServiceInfo : public Parcelable {
    ConnectToServiceInfo() = default;
    ConnectToServiceInfo(const sptr<IRemoteObject>& serviceToRenderConnection,
        const sptr<IRemoteObject>& clientToRenderConnection, const sptr<IRemoteObject>& vsyncToken) :
        serviceToRenderConnection_(serviceToRenderConnection), 	clientToRenderConnection_(clientToRenderConnection),
        vsyncToken_(vsyncToken)
	{}
    ~ConnectToServiceInfo() = default;

    bool Marshalling(Parcel& data) const override;
    static ConnectToServiceInfo* Unmarshalling(Parcel& data);

    sptr<IRemoteObject> serviceToRenderConnection_ = nullptr;
    sptr<IRemoteObject> clientToRenderConnection_ = nullptr;
    sptr<IRemoteObject> rsScreenProperty_ = nullptr;
    sptr<IRemoteObject> vsyncToken_ = nullptr;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_BASE_PLATFORM_OHOS_TRANSACTION_RS_RENDER_CONNECT_PARCEL_INFO_H
