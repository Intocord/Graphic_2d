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

#include "multiscreen_param.h"

namespace OHOS::Rosen {
 
bool MultiScreenParam::IsExternalScreenSecure() const
{
    return isExternalScreenSecure_;
}

void MultiScreenParam::SetExternalScreenSecure(bool isSecure)
{
    isExternalScreenSecure_ = isSecure;
}

bool MultiScreenParam::IsSlrScaleEnabled() const
{
    return isSlrScaleEnabled_;
}

void MultiScreenParam::SetSlrScaleEnabled(bool isEnabled)
{
    isSlrScaleEnabled_ = isEnabled;
}
} // namespace OHOS::Rosen