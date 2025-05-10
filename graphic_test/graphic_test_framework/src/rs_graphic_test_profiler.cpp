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

#include "rs_graphic_test.h"
#include "rs_graphic_test_director.h"
#include "rs_graphic_test_utils.h"
#include "rs_parameter_parse.h"
#include "rs_trace.h"
#include "transaction/rs_interfaces.h"
#include "ui/rs_root_node.h"
#include "ui/rs_surface_node.h"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <thread>

using namespace std;
namespace OHOS {
namespace Rosen {
constexpr uint32_t SURFACE_COLOR = 0xffffffff;
constexpr int FLUSH_RS_WAIT_TIME = 500;
constexpr int LOAD_STATIC_WAIT_TIME = 3000;
constexpr int NORMAL_WAIT_TIME = 1000;
constexpr int SCREEN_WIDTH = 1316;
constexpr int SCREEN_HEIGHT = 2832;

int RSGraphicTestProfiler::RunStaticProfilerTest(const std::string& path)
{
    namespace fs = std::filesystem;
    if (!fs::exists(path)) {
        std::cout << "root path is not exist :" << path << std::endl;
        return 0;
    }

    rootPath_ = path;
    StaticTestSetUp();
    for (const auto& file : fs::directory_iterator(rootPath_)) {
        if (file.is_directory()) {
            std::cout << "is_directory :" << file.path() << std::endl;
            continue;
        }
        std::cout << "show static testcase :" << file.path() << std::endl;
        LoadStaticProfilerFile(file.path());
    }
    return 1;
}

std::shared_ptr<RSGraphicRootNode> RSGraphicTestProfiler::GetRootNode() const
{
    return RSGraphicTestDirector::Instance().GetRootNode();
}

void RSGraphicTestProfiler::StaticTestSetUp()
{
    system("setenforce 0");
    RSSurfaceNodeConfig config;
    config.SurfaceNodeName = "TestSurface";
    auto testSurface = RSSurfaceNode::Create(config, false);

    testSurface->SetBounds({0, 0, SCREEN_WIDTH, SCREEN_HEIGHT});
    testSurface->SetFrame({0, 0, SCREEN_WIDTH, SCREEN_HEIGHT});
    testSurface->SetBackgroundColor(SURFACE_COLOR);
    GetRootNode()->SetTestSurface(testSurface);

    RSGraphicTestDirector::Instance().SetScreenSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    RSGraphicTestDirector::Instance().SetScreenSurfaceBounds({0, 0, SCREEN_WIDTH, SCREEN_HEIGHT});
}

void RSGraphicTestProfiler::LoadStaticProfilerFile(const std::string& filePath)
{
    // 1.add load client node to add file 
    auto loadNode = RSCanvasNode::Create();
    loadNode->SetBounds({ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT });
    GetRootNode()->AddChild(loadNode);
    // need flush client node to rs firstly
    RSGraphicTestDirector::Instance().FlushMessage();
    WaitTimeout(FLUSH_RS_WAIT_TIME);

    // 2.send load command
    std::cout << "load subbtree to node file path is " << filePath << std::endl;
    std::string command = "rssubtree_load " + std::to_string(loadNode->GetId()) + " " + filePath;
    RSGraphicTestDirector::Instance().SendProfilerCommand(command);
    WaitTimeout(LOAD_STATIC_WAIT_TIME);

    // 3.testcase capture
    WaitTimeout(NORMAL_WAIT_TIME);
    TestCaseCapture(filePath, false);
    
    // 4.clear
    GetRootNode()->RemoveChild(loadNode);
    RSGraphicTestDirector::Instance().SendProfilerCommand("rssubtree_clear");
    RSGraphicTestDirector::Instance().FlushMessage();
    WaitTimeout(NORMAL_WAIT_TIME);
}

void RSGraphicTestProfiler::TestCaseCapture(const std::string& filePath, bool isScreenshot)
{
    auto pixelMap = RSGraphicTestDirector::Instance().TakeScreenCaptureAndWait(
        RSParameterParse::Instance().surfaceCaptureWaitTime, isScreenshot);
    if (pixelMap) {
        std::string savePath = GetImageSavePath();
        size_t posCnt = filePath.rfind("/") + 1;
        std::string filename = filePath.substr(posCnt);
        savePath += filename;
        savePath += std::string(".png");
        if (std::filesystem::exists(savePath)) {
            LOGW("RSGraphicTest file exists %{public}s", savePath.c_str());
        }
        if (!WriteToPngWithPixelMap(savePath, *pixelMap)) {
            LOGE("RSGraphicTest::TearDown write image failed %{public}s-%{public}s",
                testInfo->test_case_name(), testInfo->name());
        }
        std::cout << "png write to " << savePath << std::endl;
    }
}

std::string RSGraphicTestProfiler::GetImageSavePath()
{
    namespace fs = std::filesystem;
    fs::path rootPath(rootPath_);
    fs::path savePath = rootPath / "ScreenShot/";
    if (!fs::exists(savePath)) {
        if (!fs::create_directories(savePath)) {
            LOGE("RSGraphicTestDirector create dir failed");
        }
    } else {
        if (!fs::is_directory(savePath)) {
            LOGE("RSGraphicTestDirector path is not dir");
        }
    }

    return savePath.string();
}
} // namespace Rosen
} // namespace OHOS