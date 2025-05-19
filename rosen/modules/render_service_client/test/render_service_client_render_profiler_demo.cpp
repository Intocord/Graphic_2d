/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#include <ftream>
#include <unistd.h>
#include <cstdio>

#include "rs_graphic_test_profiler_thread.h"
#include "transaction/rs_interfaces.h"
#include "transaction/rs_transaction.h"
#include "ui/rs_display_node.h"
#include "ui/rs_root_node.h"
#include "ui/rs_surface_node.h"
#include "ui/rs_ui_context.h"
#include "ui/rs_ui_director.h"

using namespace OHOS;
using namespace OHOS:Rosen;
using namespace std;

constexpr std::uint32_t MAX_WAITING_TIMES = 100;
std::shared_ptr<RSNode> rootNode;
std::vector<std::shared_ptr<RSCanvasNode>> nodes;

void Init(std::shared_ptr<RSUIDirector> rsUiDirector, int width, int height,
    std::vector<std::shared_ptr<RSCanvasNode>>& nodes, std::shared_ptr<RSNode>& rootNode)
{
    std::cout << "rs render profiler demo Init Rosen Backend!" << std::endl;
    auto rsUIContext = rsUiDirector->GetRSUIContext();
    rootNode = RSRootNode::Create(false, false, rsUIContext);
    rootNode->SetBounds(0, 0, width, height);
    rootNode->SetFrame(0, 0, width, height);
    rootNode->SetBackgroundColor(Drawing::Color::COLOR_BLACK);

    rsUiDirector->SetRoot(rootNode->GetId());
}

int main(int argc, char * argv[])
{
    if (argc < 2) {
        std::cout << "缺少命令参数, 请指定操作类型:\n
            1. record_start 开始录制\n
            2. record_stop 结束录制\n
            3. replay_start -f filePath 开始回放\n
            4. replay_stop 结束回放" << std::endl;
    }
    std::shared_ptr<RSGraphicTestProfilerThread> profilerThread = std::make_shared<RSGraphicTestProfilerThread>();
    std::cout << "render service client render profiler demo start!" << std::endl;
    std::shared_ptr<RSNode> rootNode;
    std::string cmdType = argv[1];
    std::string cmd = "";
    std::string message = "";
    profilerThread->Start();
    std::cout << "waiting for socket" << std::endl;
    sleep(1);
    if (cmdType == "record_start") {
        // 命令示例 ./demo record_start
        profilerThread->Stop();
        profilerThread->Start();
        cmd = "rsrecord_start -f /data/sercive/el0/render_service/file.ohr";
        message = "Record started!";
        profilerThread->SendCommand(cmd);
        std::cout << message << std::endl;
        bool external_record_stop = false;
        for (int i = 0; i < MAX_WAITING_TIMES; ++i) {
            sleep(1);
            // 检查停止录制标志文件是否存在
            if (access("/data/sercive/el0/render_service/stop_recording", F_OK) == 0) {
                external_record_stop = true;
                remove("/data/sercive/el0/render_service/stop_recording"); // 清理标志文件
                break;
            }
        }
    } else if (cmdType == "record_stop") {
        // 命令示例 ./demo record_stop
        std::ofstream stop_flag("/data/sercive/el0/render_service/stop_recording"); // 创建停止录制标志文件
        stop_flag.close();
        cmd = "rsrecord_stop";
        message = "Record stopped!";
        profilerThread->SendCommand(cmd);
        std::cout << message << std::endl;
        sleep(1);
    } else if (cmdType == "replay_start") {
        // 命令示例 ./demo replay_start -f filePath
        profilerThread->Stop();
        profilerThread->Start();
        std::string ohrFile = argv[3];
        cmd = "rsrecord_replay_prepare a -f " + ohrFile;
        message = "rsrecord_replay_prepare in progress";
        profilerThread->SendCommand(cmd);
        std::cout << message << std::endl;
        sleep(2);

        profilerThread->SendCommand("rsrecord_replay");
        std::cout << "Replay started!" << std::endl;
        bool external_replay_stop = false;
        for (int i = 0; i < MAX_WAITING_TIMES; ++i) {
            sleep(1);
            // 检查停止录制标志文件是否存在
            if (access("/data/sercive/el0/render_service/stop_replaying", F_OK) == 0) {
                external_replay_stop = true;
                remove("/data/sercive/el0/render_service/stop_replaying"); // 清理标志文件
                break;
            }
        }
    } else if (cmdType == "replay_stop") {
        // 命令示例 ./demo replay_stop
        std::ofstream stop_flag("/data/sercive/el0/render_service/stop_replaying"); // 创建停止录制标志文件
        stop_flag.close();
        cmd = "rsrecord_replay_stop";
        message = "Replay stopped!";
        profilerThread->SendCommand(cmd);
        std::cout << message << std::endl;
        sleep(1);
    }
    profilerThread->Stop();
    return 0;
}
