/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <sys/time.h>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <stdio.h>
#include "rs_trace.h"

#include "pipeline/rs_node_occluder.h"

namespace OHOS::Rosen {

RSNodeOccluder* RSNodeOccluder::Instance()
{
    static RSNodeOccluder instance;
    return &instance;
}

bool RSNodeOccluder::isHDOpened = false;
bool RSNodeOccluder::isFocusOnInstanceRoot = false;
bool RSNodeOccluder::isCullingBackground = false;


void RSNodeOccluder::HiddenDetectSweep(std::vector<NodeOCInfo>& uiNodes, std::unordered_map<uint64_t, NodeOCInfo>& hiddenNodes)
{

}


}