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

#include "text_global_config.h"
#include "utils/text_log.h"
#include "text/text_blob.h"

namespace OHOS::Rosen {

using namespace OHOS::Rosen::Drawing;
TextGlobalConfig& TextGlobalConfig::GetInstance()
{
    static TextGlobalConfig instance;
    return instance;
}

uint32_t TextGlobalConfig::SetTextHighContrast(uint32_t textHighContrast)
{
    if (textHighContrast >= TEXT_HIGH_CONTRAST_BUTT) {
        return TEXT_ERR_PARA_INVALID;
    }
    auto& instance = ProcessTextConstrast::Instance();
    instance.SetTextContrast(static_cast<TextContrast>(textHighContrast));
    TEXT_LOGE("SetTextContrast SUCCESS, value is %{public}d", textHighContrast);
    return TEXT_SUCCESS;
}

uint32_t TextGlobalConfig::GetTextHighContrast()
{
    auto& instance = ProcessTextConstrast::Instance();
    return static_cast<uint32_t>(instance.GetTextContrast());
}

} // namespace OHOS::Rosen