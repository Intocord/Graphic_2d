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
#ifndef RENDER_SERVICE_CLIENT_CORE_PIPELINE_RS_THREAD_RELEASE_NOTIFIER_H
#define RENDER_SERVICE_CLIENT_CORE_PIPELINE_RS_THREAD_RELEASE_NOTIFIER_H

#include "ui/rs_ui_context.h"

namespace OHOS {
namespace Rosen {
class RSC_EXPORT RS final {
public:
    static RSThreadReleaseNotifier Instance();
    void RegisterRSUIContext(const int64_t token);

private:
    RSThreadReleaseNotifier() = default;
    ~RSThreadReleaseNotifier() noexcept;
    RSThreadReleaseNotifier(const RSThreadReleaseNotifier&) = delete;
    RSThreadReleaseNotifier(const RSThreadReleaseNotifier&&) = delete;
    RSThreadReleaseNotifier& operator=(const RSThreadReleaseNotifier&) = delete;
    RSThreadReleaseNotifier& operator=(const RSThreadReleaseNotifier&&) = delete;

    std::vector<int64_t> rsUIContextTokens_;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_CLIENT_CORE_PIPELINE_RS_RELEASE_NOTIFIER_H
