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

#include <iostream>

#include "hmfs_command.h"
#include "resize_operator.h"

int main(int argc, char *argv[])
{
    if (argv == nullptr) {
        std::cerr << "Error: argv null" << std::endl;
        return -1;
    }
    OHOS::Hmfs::CmdConfig resizeConfig;
    OHOS::Hmfs::ResizeCmdParser resizeParser(resizeConfig);
    if (resizeParser.Parse(argc, argv) != 0) {
        resizeParser.ShowCmdUsage();
        return -1;
    }
    OHOS::Hmfs::ResizeOperator resizeOperator(resizeConfig);
    return resizeOperator.HmfsResize();
}
