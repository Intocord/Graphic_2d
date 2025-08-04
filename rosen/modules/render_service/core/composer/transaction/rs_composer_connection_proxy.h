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

#ifndef COMPOSER_CONNECTION_COMPOSITOR_CONNECTION_PROXY_H

#define COMPOSER_CONNECTION_COMPOSITOR_CONNECTION_PROXY_H

#include <iremote_proxy.h>
#include "irs_composer_connection.h"


namespace OHOS {
namespace Rosen {
class RSComposerConnectionProxy : public IRemoteProxy<IRSComposerConnection> {
public:
    explicit RSComposerConnectionProxy(const sptr<IRemoteObject>& impl);
    virtual ~RSComposerConnectionProxy() = default;


    virtual CompositorError RSLayerCreate() override;
    virtual CompositorError RSLayerDestroy() override;
    virtual CompositorError RSLayerUpdate() override;


private:
    static inline BrokerDelegator<RSComposerConnectionProxy> delegator_;
};
} // namespace Vsync
} // namespace OHOS

#endif // COMPOSER_CONNECTION_COMPOSITOR_CONNECTION_PROXY_H
