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

#ifndef RENDER_SERVICE_CORE_PIPELINE_RS_HWC_CONTEXT_H
#define RENDER_SERVICE_CORE_PIPELINE_RS_HWC_CONTEXT_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "hgm_command.h"

namespace OHOS::Rosen {
class RSHwcContext : public std::enable_shared_from_this<RSHwcContext> {
public:
    RSHwcContext();
    ~RSHwcContext() = default;

    RSHwcContext(const RSHwcContext&) = delete;
    RSHwcContext(const RSHwcContext&&) = delete;
    RSHwcContext& operator=(const RSHwcContext&) = delete;
    RSHwcContext& operator=(const RSHwcContext&&) = delete;

    int32_t InitHwcConfig();
    const std::shared_ptr<PolicyConfigData>& GetPolicyConfigData();
    void CheckPackageInConfigList(const std::vector<std::string>& pkgs);

private:
    std::shared_ptr<PolicyConfigData> configData_;
};
} // namespace OHOS::Rosen

#endif // RENDER_SERVICE_CORE_PIPELINE_RS_HWC_CONTEXT_H