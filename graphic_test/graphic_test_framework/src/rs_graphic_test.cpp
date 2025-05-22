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

#include <charconv>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <thread>

using namespace std;
namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t SURFACE_COLOR = 0xffffffff;
constexpr int64_t LOAD_TREE_WAIT_TIME = 3;
constexpr int PLAYBACK_PREPARE_WAIT_TIME = 5000;
constexpr uint32_t CROP_X = 0;
constexpr uint32_t CROP_Y = 0;
constexpr uint32_t ALIGNMENT = 256;

bool ShouldRunCurrentTest()
{
    const ::testing::TestInfo* const testInfo =
        ::testing::UnitTest::GetInstance()->current_test_info();
    const auto& extInfo = ::OHOS::Rosen::TestDefManager::Instance().GetTestInfo(
        testInfo->test_case_name(), testInfo->name());
    const auto& params = RSParameterParse::Instance();
    if (!extInfo) {
        LOGE("RSGraphicTest no testinfo %{public}s-%{public}s",
            testInfo->test_case_name(), testInfo->name());
        return false;
    }
    if (!params.filterTestTypes.empty() && params.filterTestTypes.count(extInfo->testType) == 0) {
        return false;
    }

    if (params.runTestMode != RSGraphicTestMode::ALL && extInfo->testMode != params.runTestMode) {
        return false;
    }

    return true;
}

bool SafeSystemCmd(const std::string& cmd, const std::string& errorMsg)
{
    int result = std::system(cmd.c_str());
    if (result != 0 ) {
        LOGE("RSGraphicTest SafeSystemCmd failed cmd: %{public}s, errorMsg: %{public}s",
            cmd.c_str(), errorMsg.c_str());
        return false;
    }
    return true;
}
}

uint32_t RSGraphicTest::imageWriteId_ = 0;

void RSGraphicTest::SetUpTestCase()
{
    imageWriteId_ = 0;
}

void RSGraphicTest::TearDownTestCase()
{
    return;
}

UIPoint RSGraphicTest::GetScreenCapacity(const string testCase)
{
    int testCnt = ::OHOS::Rosen::TestDefManager::Instance().GetTestCaseCnt(testCase);
    int cl = 1;
    int num = 1;
    while (num < testCnt) {
        cl++;
        num = cl * cl;
    }
    int rl = ceil(static_cast<double>(testCnt) / cl);
    return {cl, rl};
}
      
UIPoint RSGraphicTest::GetPos(int id, int cl)
{
    if (cl > 0) {
        int x = id % cl;
        int y = id / cl;
        return {x, y};
    }

    return {0, 0};
}

void RSGraphicTest::SetUp()
{
    shouldRunTest_ = ShouldRunCurrentTest();
    if (!shouldRunTest_) {
        GTEST_SKIP();
        return;
    }

    RSSurfaceNodeConfig config;
    string surfaceNodeName = "TestSurface";
    config.SurfaceNodeName = surfaceNodeName.append(to_string(imageWriteId_));
    auto testSurface = RSSurfaceNode::Create(config, false);

    testSurface->SetBounds({0, 0, GetScreenSize()[0], GetScreenSize()[1]});
    testSurface->SetFrame({0, 0, GetScreenSize()[0], GetScreenSize()[1]});
    testSurface->SetBackgroundColor(SURFACE_COLOR);
    GetRootNode()->SetTestSurface(testSurface);

    BeforeEach();

    const ::testing::TestInfo* const testInfo =
        ::testing::UnitTest::GetInstance()->current_test_info();
    const auto& extInfo = ::OHOS::Rosen::TestDefManager::Instance().GetTestInfo(
        testInfo->test_case_name(), testInfo->name());
    if (extInfo == nullptr) {
        return;
    }

    const std::string initCommands =
        "setenforce 0; "
        "param set debug.dumpstaticframe.enabled 1;"
        "param set rosen.afbc.enabled 0;"
        "param set rosen.hebc.enabled 0;"
        "touch /data/bq_dump";
    if (!SafeSystemCmd(initCommands, "Initialization commands failed")) {
        cout << "SetUp::SafeSystemCmd failed." << endl;
        return;
    }

    auto size = GetScreenSize();
    cout << "SetUp:size:" << size.x_ << "*" << size.y_ << endl;
    if (!extInfo->isMultiple) {
        cout << "SetUp:isMultiple is false" << endl;
        SetScreenSurfaceBounds({0, 0, size.x_, size.y_});
        return;
    }

    cout << "SetUp:isMultiple is true" << endl;
    auto capacity = GetScreenCapacity(string(testInfo->test_case_name()));
    cout << "SetUp:capacity:" << capacity.x_ << "*" << capacity.y_ << endl;
    if (imageWriteId_ == 0) {
        SetScreenSurfaceBounds({0, 0, capacity.x_*size.x_, capacity.y_*size.y_});
        cout << "ScreenSurfaceBounds:[" << capacity.x_*size.x_ << "*" << capacity.y_*size.y_ << "]" << endl;
    }
    auto pos = GetPos(extInfo->testId, capacity.x_);
    cout << "pos:id:" << imageWriteId_ << "[" << pos.x_ << "." << pos.y_ << "]" << endl;

    testSurface->SetBounds({pos.x_*size.x_, pos.y_*size.y_, size.x_, size.y_});
    testSurface->SetFrame({pos.x_*size.x_, pos.y_*size.y_, size.x_, size.y_});
}

bool RSGraphicTest::WaitOtherTest()
{
    if (IsSingleTest()) {
        return false;
    }
    const ::testing::TestInfo* const testInfo =
        ::testing::UnitTest::GetInstance()->current_test_info();
    const auto& extInfo = ::OHOS::Rosen::TestDefManager::Instance().GetTestInfo(
        testInfo->test_case_name(), testInfo->name());
    int testCaseCnt = ::OHOS::Rosen::TestDefManager::Instance().GetTestCaseCnt(
        string(testInfo->test_case_name()));
    if (extInfo == nullptr) {
        return true;
    }
    if (!extInfo->isMultiple) {
        return false;
    }
    if (++imageWriteId_ < testCaseCnt) {
        return true;
    }
    return false;
}

void RSGraphicTest::TestCaseCapture(bool isScreenshot)
{
    const ::testing::TestInfo* const testInfo =
        ::testing::UnitTest::GetInstance()->current_test_info();
    const auto& extInfo = ::OHOS::Rosen::TestDefManager::Instance().GetTestInfo(
        testInfo->test_case_name(), testInfo->name());

    auto pixelMap = RSGraphicTestDirector::Instance().TakeScreenCaptureAndWait(
        RSParameterParse::Instance().surfaceCaptureWaitTime, isScreenshot);
    if (pixelMap) {
        std::string filename = GetImageSavePath(extInfo->filePath);
        filename += testInfo->test_case_name();
        if (!extInfo->isMultiple) {
            filename += std::string("_") + testInfo->name();
        }
        filename += std::string(".png");
        if (std::filesystem::exists(filename)) {
            LOGW("RSGraphicTest file exists %{public}s", filename.c_str());
        }
        if (!WriteToPngWithPixelMap(filename, *pixelMap)) {
            LOGE("RSGraphicTest::TearDown write image failed %{public}s-%{public}s",
                testInfo->test_case_name(), testInfo->name());
        }
        std::cout << "png write to " << filename << std::endl;
    }
}

size_t FindDigitStart(const std::string& str, size_t pos)
{
    while (pos > 0 && std::isdigit(str[pos] - 1)) {
        --pos;
    }
    return pos;
}

size_t FindDigitEnd(const std::string& str, size_t pos)
{
    while (pos < str.size() && std::isdigit(str[pos])) {
        ++pos;
    }
    return pos;
}

constexpr size_t AlignValue(size_t value)
{
    return (value + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
}

bool GetDumpBufferSizeFromPath(const std::string& srcFileName, Size& dumpBufferSize)
{
    size_t x_pos = srcFileName.find_last_of('x');
    if (x_pos == std::string::npos || x_pos == 0) {
        LOGE("RSGraphicTest::GetDumpBufferSizeFromPath failed because of missing 'x'");
        return false;
    }
    size_t width_start = FindDigitStart(srcFileName, x_pos);
    size_t height_end = FindDigitEnd(srcFileName, x_pos + 1);

    std::string_view widthStr(&srcFileName[width_start], x_pos - width_start);
    std::string_view heightStr(&srcFileName[x_pos + 1], height_end - (x_pos + 1));

    if (auto [ptr, ec] = std::from_chars(widthStr.begin(), widthStr.end(), dumpBufferSize.width);
        ec != std::errc()) {
            LOGE("RSGraphicTest::GetDumpBufferSizeFromPath get dumpBufferSize width failed.");
        return false;
    }
    
    if (auto [ptr, ec] = std::from_chars(heightStr.begin(), heightStr.end(), dumpBufferSize.height);
        ec != std::errc()) {
        LOGE("RSGraphicTest::GetDumpBufferSizeFromPath get dumpBufferSize height failed.");
        return false;
    }
    return true;
}

bool CheckCropIsValid(Size dumpBufferSize, Vector2f screenSize)
{
    if (CROP_X < 0 || CROP_Y < 0 ||
        CROP_X + screenSize[0] > dumpBufferSize.width ||
        CROP_Y + screenSize[1] > dumpBufferSize.height) {
        std::cout << "Invalid crop size, turn to get the screen buffer." << std::endl;
        return false;
    }
    return true;
}

bool RSGraphicTest::CropRawFile(const std::string& srcFileName, const std::string& dstFileName, Size dumpBufferSize)
{
    std::ifstream input(srcFileName, std::ios::binary);
    if (!input) {
        LOGE("RSGraphicTestDirector CropRawFile failed because of input is null");
        return false;
    }
    std::ofstream output(dstFileName, std::ios::binary);

    const int bytesPerPixel = 4; // RGBA
    size_t stride = AlignValue(dumpBufferSize.width * bytesPerPixel);
    size_t cropRowSize = GetScreenSize()[0] * bytesPerPixel;
    size_t startOffset = CROP_Y * stride + CROP_X * bytesPerPixel;

    input.seekg(startOffset, std::ios::beg);
    for (int row = 0; row < GetScreenSize()[1]; ++row) {
        std::vector<char> buffer(cropRowSize);
        input.read(buffer.data(), cropRowSize);
        output.write(buffer.data(), cropRowSize);
        // Skip the reset of the line in the original image.
        input.seekg(stride - (CROP_X + GetScreenSize()[0]) * bytesPerPixel, std::ios::cur);
    }
    std::cout << "dump buffer write to " << dstFileName << std::endl;
    return true;
}

void RSGraphicTest::TestCaseBufferDump(bool isScreenShot)
{
    const ::testing::TestInfo* const testInfo =
        ::testing::UnitTest::GetInstance()->current_test_info();
    if (testInfo == nullptr) {
        LOGE("RSGraphicTestDirector TestCaseBufferDump testInfo is nullptr");
        return;
    }
    const auto& extInfo = ::OHOS::Rosen::TestDefManager::Instance().GetTestInfo(
        testInfo->test_case_name(), testInfo->name());
    if (extInfo == nullptr) {
        LOGE("RSGraphicTestDirector TestCaseBufferDump extInfo is nullptr");
        return;
    }

    SafeSystemCmd("hidumper -s 10 -a buffer > null", "Hidumper command failed");\
    std::filesystem::path dstFileName = GetImageSavePath(extInfo->filePath);
    dstFileName /= std::string(testInfo->test_case_name()) +
                (extInfo->isMultiple ? "" : "_" + std::string(testInfo->name()));
    std::filesystem::remove("/data/bq_dump");
    for (const auto& entry : std::filesystem::directory_iterator("/data")) {
        if (entry.path().filename().string().find("bq_") == 0 &&
            entry.path().filename().string().find("_RCD") != std::string::npos) {
            std::filesystem::remove(entry.path());
        }
    }

    std::filesystem::create_directories(dstFileName.parent_path());
    for (const auto& entry : std::filesystem::directory_iterator("/data")) {
        if(entry.path().filename().string().find("bq_") == 0) {
            Size dumpBufferSize;
            GetDumpBufferSizeFromPath(entry.path(), dumpBufferSize);
            if (!isScreenShot && CheckCropIsValid(dumpBufferSize, GetScreenSize())) {
                dstFileName += "_" + std::to_string(static_cast<int>(GetScreenSize()[0])) + "x" +
                            std::to_string(static_cast<int>(GetScreenSize()[1])) + ".raw";
                if (!CropRawFile(entry.path().filename().string(), dstFileName, dumpBufferSize)) {
                    LOGE("RSGraphicTestDirector CropRawFile faield");
                    break;
                }
                std::filesystem::remove(entry.path());
            } else {
                dstFileName += "_" + std::to_string(dumpBufferSize.width) + "x" +
                            std::to_string(dumpBufferSize.height) + ".raw";
                std::cout << "dump buffer write to " << dstFileName << std::endl;
                std::filesystem::rename(entry.path(), dstFileName);
            }
            break;
        }
    }
}

void RSGraphicTest::TearDown()
{
    if (!shouldRunTest_ || RSParameterParse::Instance().skipCapture_) {
        GetRootNode()->ResetTestSurface();
        return;
    }

    const ::testing::TestInfo* const testInfo =
        ::testing::UnitTest::GetInstance()->current_test_info();
    const auto& extInfo = ::OHOS::Rosen::TestDefManager::Instance().GetTestInfo(
        testInfo->test_case_name(), testInfo->name());

    if (WaitOtherTest()) {
        return;
    }

    StartUIAnimation();
    RSGraphicTestDirector::Instance().FlushMessage();
    WaitTimeout(RSParameterParse::Instance().testCaseWaitTime);

    bool isManualTest = false;
    if (extInfo) {
        isManualTest = (extInfo->testMode == RSGraphicTestMode::MANUAL);
    } else {
        LOGE("RSGraphicTest no testinfo %{public}s-%{public}s", testInfo->test_case_name(), testInfo->name());
        return;
    }

    bool isDynamicTest = extInfo->testMode == RSGraphicTestMode::DYNAMIC;
    if (isManualTest) {
        WaitTimeout(RSParameterParse::Instance().manualTestWaitTime);
    } else {
        TestCaseCapture(isDynamicTest);
        TestCaseBufferDump(isDynamicTest);
    }

    AfterEach();
    WaitTimeout(RSParameterParse::Instance().testCaseWaitTime);

    if (isDynamicTest) {
        PlaybackStop();
    }

    GetRootNode()->ResetTestSurface();
    RSGraphicTestDirector::Instance().SendProfilerCommand("rssubtree_clear");
    RSGraphicTestDirector::Instance().FlushMessage();
    WaitTimeout(RSParameterParse::Instance().testCaseWaitTime);
    const std::string cleanupCommands =
        "setenforce 1;"
        "param set debug.dumpstaticframe.enabled 0;"
        "param set rosen.afbc.enabled 1;"
        "param set rosen.hebc.enabled 1;";
    SafeSystemCmd(cleanupCommands, "System restoration failed");
}

void RSGraphicTest::RegisterNode(std::shared_ptr<RSNode> node)
{
    nodes_.push_back(node);
    GetRootNode()->RegisterNode(node);
}

void RSGraphicTest::AddFileRenderNodeTreeToNode(std::shared_ptr<RSNode> node, const std::string& filePath)
{
    if (!shouldRunTest_ || RSParameterParse::Instance().skipCapture_) {
        return;
    }
    //need flush client node to rs firstly
    RSGraphicTestDirector::Instance().FlushMessage();
    WaitTimeout(RSParameterParse::Instance().testCaseWaitTime);

    std::cout << "load subbtree to node file path is " << filePath << std::endl;
    std::string command = "rssubtree_load " + std::to_string(node->GetId()) + " " + filePath;
    RSGraphicTestDirector::Instance().SendProfilerCommand(command);
    RSGraphicTestDirector::Instance().FlushMessage();
    WaitTimeout(LOAD_TREE_WAIT_TIME * RSParameterParse::Instance().testCaseWaitTime);
}

void RSGraphicTest::PlaybackRecover(const std::string& filePath, float pauseTimeStamp)
{
    if (!shouldRunTest_ || RSParameterParse::Instance().skipCapture_) {
        return;
    }
    // playback prepare
    int64_t pid = 0;
    std::string command =
        "rsrecord_replay_prepare " + std::to_string(pid) + " " + std::to_string(pauseTimeStamp) + " " + filePath;
    std::cout << "Playback Prepare: " << command << std::endl;
    RSGraphicTestDirector::Instance().SendProfilerCommand(command);
    WaitTimeout(PLAYBACK_PREPARE_WAIT_TIME);

    // playback start
    command = "rsrecord_replay";
    std::cout << "Playback Start: " << command << std::endl;
    RSGraphicTestDirector::Instance().SendProfilerCommand(command);
    WaitTimeout(static_cast<int>(pauseTimeStamp * UNIT_SEC_TO_MS) + RSParameterParse::Instance().testCaseWaitTime);
}

void RSGraphicTest::PlaybackStop()
{
    // playback stop
    std::string command = "rsrecord_replay_stop";
    std::cout << "Playback Stop: " << command << std::endl;
    RSGraphicTestDirector::Instance().SendProfilerCommand(command);
}

std::shared_ptr<RSGraphicRootNode> RSGraphicTest::GetRootNode() const
{
    return RSGraphicTestDirector::Instance().GetRootNode();
}

Vector2f RSGraphicTest::GetScreenSize() const
{
    return RSGraphicTestDirector::Instance().GetScreenSize();
}

void RSGraphicTest::SetSurfaceBounds(const Vector4f& bounds)
{
    RSGraphicTestDirector::Instance().SetSurfaceBounds(bounds);
}

void RSGraphicTest::SetScreenSurfaceBounds(const Vector4f& bounds)
{
    RSGraphicTestDirector::Instance().SetScreenSurfaceBounds(bounds);
}

void RSGraphicTest::SetSurfaceColor(const RSColor& color)
{
    RSGraphicTestDirector::Instance().SetSurfaceColor(color);
}

void RSGraphicTest::SetScreenSize(float width, float height)
{
    RSGraphicTestDirector::Instance().SetScreenSize(width, height);
}

bool RSGraphicTest::IsSingleTest()
{
    return RSGraphicTestDirector::Instance().IsSingleTest();
}

std::string RSGraphicTest::GetImageSavePath(const std::string path)
{
    std::string imagePath = "/data/local/";
    size_t posCnt = path.rfind("/") + 1;
    std::string subPath = path.substr(0, posCnt);
    imagePath.append(subPath);

    namespace fs = std::filesystem;
    if (!fs::exists(imagePath)) {
        if (!fs::create_directories(imagePath)) {
            LOGE("RSGraphicTestDirector create dir failed");
        }
    } else {
        if (!fs::is_directory(imagePath)) {
            LOGE("RSGraphicTestDirector path is not dir");
        }
    }

    return imagePath;
}

void RSGraphicTest::StartUIAnimation()
{
    RSGraphicTestDirector::Instance().StartRunUIAnimation();
}
} // namespace Rosen
} // namespace OHOS