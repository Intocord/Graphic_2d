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
#include "rs_thread_release_notifier.h"

namespace OHOS {
namespace Rosen {
RSThreadReleaseNotifier::~RSThreadReleaseNotifier() noexcept
{
    for (auto token : rsUIContextTokens_) {
        if (auto rsUIContext = RSUIContextManager::Instance.GetRSUIContext(token)) {
            rsUIContext->ReleaseRSImplicitAnimator();
        }
    }
}

RSThreadReleaseNotifier& RSThreadReleaseNotifier::Instance()
{
    static thread_local RSThreadReleaseNotifier threadReleaseNotifier;
    return threadReleaseNotifier;
}

void RSThreadReleaseNotifier::RegisterRSUIContext(const int64_t token)
{
    auto iter = std::find(rsUIContextTokens_.begin(), rsUIContextTokens_.end(), token);
    if (iter != rsUIContextTokens_.end()) {
        return;
    }
    rsUIContextTokens_.emplace_back(token);
}
} // namespace Rosen
} // namespace OHOS