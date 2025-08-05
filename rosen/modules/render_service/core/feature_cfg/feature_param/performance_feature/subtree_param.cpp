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

#include "subtree_param.h"

#include "platform/common/rs_log.h"

namespace OHOS::Rosen {

void SubtreeParam::SetSubtreeEnable(bool isSubtreeEnable)
{
    isSubtreeEnable_ = isSubtreeEnable;
}

bool SubtreeParam::GetSubtreeEnable()
{
    return isSubtreeEnable_;
}

void SubtreeParam::SetRBPolicyEnabled(bool isRBPolicyEnable)
{
    isRBPolicyEnable_ = isRBPolicyEnable;
}

bool SubtreeParam::GetRBPolicyEnabled()
{
    return isRBPolicyEnable_;
}

void SubtreeParam::SetMultiWinPolicyEnabled(bool isMultiWinPolicyEnable)
{
    isMultiWinPolicyEnable_ = isMultiWinPolicyEnable;
}

bool SubtreeParam::GetMultiWinPolicyEnabled()
{
    return isMultiWinPolicyEnable_;
}

void SubtreeParam::SetMutliWinSurfaceNum(int surfaceNumber)
{
    multiWinSurfaceNum_ = surfaceNumber;
}

int SubtreeParam::GetMutliWinSurfaceNum()
{
    return multiWinSurfaceNum_;
}

void SubtreeParam::SetRBChildrenWeight(int weight)
{
    rbChildrenWeight_ = weight;
}

int SubtreeParam::GetRBChildrenWeight()
{
    return rbChildrenWeight_;
}

void SubtreeParam::SetRBSubtreeWeight(int weight)
{
    rbSubTreeWeight_ = weight;
}

int SubtreeParam::GetRBSubtreeWeight()
{
    return rbSubTreeWeight_;
}

void SubtreeParam::SetSubtreeScene(std::string appName, std::string val)
{
    subtreeScene_[std::move(appName)] = std::move(val);
}

std::unordered_map<std::string, std::string> SubtreeParam::GetSubtreeScene()
{
    return subtreeScene_;
}


} // namespace OHOS::Rosen