/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef HYPER_GRAPHIC_MANAGER_CORE_HGM_SCREEN_INFO_H
#define HYPER_GRAPHIC_MANAGER_CORE_HGM_SCREEN_INFO_H

#include <string>

#include "screen_manager/screen_types.h"

namespace OHOS {
namespace Rosen {

enum HgmScreenType {
    LTPS = 0,
    LTPS1,
    LTPS2,
    LTPO = 10,
    LTPO1,
    LTPO2,
    LTPO3,
};

struct HgmPanelInfo {
    int32_t panelId;
    int32_t panelType;
    std::vector<int32_t> supportFps;
};

class HgmScreenInfo {
public:
    static HgmScreenInfo& GetInstance();

    int32_t GetScreenType(ScreenId screenId);
    bool IsLtpoType(int32_t screenType);
private:
    HgmScreenInfo() = default;
    virtual ~HgmScreenInfo();

    int32_t GetPanelInfo(std::string& panelInfo);
    int32_t InitPanelTypeMap(std::string& panelInfo);

    std::unordered_map<int32_t, HgmPanelInfo> mPanelInfo_;
};

} // namespace Rosen
} // namespace OHOS
#endif // HYPER_GRAPHIC_MANAGER_CORE_HGM_SCREEN_INFO_H
