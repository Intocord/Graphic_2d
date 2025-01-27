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

#ifndef ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_LISTENER_CALLBACK_H
#define ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_LISTENER_CALLBACK_H

#include <vector>
#include <iremote_broker.h>

#ifdef ROSEN_OHOS
#include "sync_fence.h"
#endif
#include "common/rs_common_def.h"

namespace OHOS {
namespace Rosen {

class RSITransactionListenerCallback : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"ohos.rosen.TransactionListener");

    RSISurfaceBufferCallback() = default;
    virtual ~RSISurfaceBufferCallback() noexcept = default;

    virtual void OnBufferAvailable() = 0;
    virtual void OnTunnelHandleChange() {};
    virtual void OnGoBackground() {};
    virtual void OnCleanCache() {};
    virtual void OnTransformChange() {};
};

using OnBufferAvailabledCallbackFunc = std::function<void()>;
using OnTunnelHandleChangeCallbackFunc = std::function<void()>;
using OnGoBackgroundCallbackFunc = std::function<void()>;
using OnCleanCacheCallbackFunc = std::function<void()>;
using OnTransformChangeCallbackFunc = std::function<void()>;

struct TransactionListenerCallbackFuncs {
    OnBufferAvailabledCallbackFunc;
    OnTunnelHandleChangeCallbackFunc;
    OnGoBackgroundCallbackFunc;
    OnCleanCacheCallbackFunc;
    OnTransformChangeCallbackFunc;
}

class RSB_EXPORT RSDefaultTransactionListenerCallback : public RSITransactionListenerCallback {
public:
    RSDefaultTransactionCallback(sptr<IBufferConsumerListener> transactionListener_);
    // 方案二： RSDefaultTransactionCallback(TransactionListenerCallbackFuncs funcs);
    ~RSDefaultTransactionCallback() noexcept override = default;

    virtual void OnBufferAvailable() override;
    virtual void OnTunnelHandleChange() override;
    virtual void OnGoBackground() override;
    virtual void OnCleanCache() override;
    virtual void OnTransformChange() override;
private:
    sptr<IBufferConsumerListener> transactionListener_;
    // 方案二
    // OnBufferAvailabledCallbackFunc onBufferAvailabledCallbackFunc_;
    // OnTunnelHandleChangeCallbackFunc onTunnelHandleChangeCallbackFunc_;
    // OnGoBackgroundCallbackFunc onGoBackgroundCallbackFunc_;
    // OnCleanCacheCallbackFunc onCleanCacheCallbackFunc_;
    // OnTransformChangeCallbackFunc onTransformChangeCallbackFunc_;
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_LISTENER_CALLBACK_H
