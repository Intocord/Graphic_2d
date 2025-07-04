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
#include "rs_graphic_test.h"
#include "rs_graphic_test_img.h"
#include "ui/rs_surface_node.h"
#include "transaction/rs_interfaces.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
namespace {
constexpr uint32_t COLOR_YELLOW = 0xFFFFFF00;
constexpr uint32_t COLOR_BLUE = 0xFF0000FF;
constexpr uint32_t COLOR_RED = 0xFFFF0000;
Vector4f DEFAULT_RECT1 = {100, 100, 500, 400};
Vector4f DEFAULT_RECT2 = {150, 150, 500, 400};


class BlacklistTest : public RSGraphicTest  {
private:
    const int screenWidth = 1200;
    const int screenHeight = 2000;

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSize(screenWidth, screenHeight);
        SetSurfaceColor(RSColor(COLOR_YELLOW));
    }
};
} //namespace

/*
 * @tc.name: Set_Virtual_Screen_Blacklist_Test01
 * @tc.desc: test set virtual screen global blacklist
 * @tc.type: FUNC
 * @tc.require: issueICH4G2
 */
GRAPHIC_TEST(BlacklistTest, CONTENT_DISPLAY_TEST, Set_Virtual_Screen_Blacklist_Test01)
{
    RSSurfaceNodeConfig config;
    config.SurfaceNodeName = "TestSurface01";
    auto surfaceNode1 = RSSurfaceNode::Create(config);
    surfaceNode1->SetBounds(DEFAULT_RECT1);
    surfaceNode1->SetBackgroundColor(COLOR_BLUE);
    GetRootNode()->AddChild(surfaceNode1);
    RegisterNode(surfaceNode1);

    config.SurfaceNodeName = "TestSurface02";
    auto surfaceNode2 = RSSurfaceNode::Create(config);
    surfaceNode2->SetBounds(DEFAULT_RECT2);
    surfaceNode2->SetBackgroundColor(COLOR_RED);
    GetRootNode()->AddChild(surfaceNode2);
    RegisterNode(surfaceNode2);

    std::vector<uint64_t> screenBlackList = {surfaceNode1->GetId(), surfaceNode2->GetId()};
    RSInterfaces::GetInstance().SetVirtualScreenBlackList(INVALID_SCREEN_ID, screenBlackList);
}

/*
 * @tc.name: Add_Virtual_Screen_Blacklist_Test01
 * @tc.desc: test add virtual screen global blacklist
 * @tc.type: FUNC
 * @tc.require: issueICH4G2
 */
GRAPHIC_TEST(BlacklistTest, CONTENT_DISPLAY_TEST, Add_Virtual_Screen_Blacklist_Test01)
{
    RSSurfaceNodeConfig config;
    config.SurfaceNodeName = "TestSurface01";
    auto surfaceNode1 = RSSurfaceNode::Create(config);
    surfaceNode1->SetBounds(DEFAULT_RECT1);
    surfaceNode1->SetBackgroundColor(COLOR_BLUE);
    GetRootNode()->AddChild(surfaceNode1);
    RegisterNode(surfaceNode1);

    config.SurfaceNodeName = "TestSurface02";
    auto surfaceNode2 = RSSurfaceNode::Create(config);
    surfaceNode2->SetBounds(DEFAULT_RECT2);
    surfaceNode2->SetBackgroundColor(COLOR_RED);
    GetRootNode()->AddChild(surfaceNode2);
    RegisterNode(surfaceNode2);

    std::vector<uint64_t> screenBlackList = {surfaceNode1->GetId(), surfaceNode2->GetId()};
    RSInterfaces::GetInstance().AddVirtualScreenBlackList(INVALID_SCREEN_ID, screenBlackList);
}

/*
 * @tc.name: Remove_Virtual_Screen_Blacklist_Test01
 * @tc.desc: test remove virtual screen global blacklist
 * @tc.type: FUNC
 * @tc.require: issueICH4G2
 */
GRAPHIC_TEST(BlacklistTest, CONTENT_DISPLAY_TEST, Remove_Virtual_Screen_Blacklist_Test01)
{
    RSSurfaceNodeConfig config;
    config.SurfaceNodeName = "TestSurface01";
    auto surfaceNode1 = RSSurfaceNode::Create(config);
    surfaceNode1->SetBounds(DEFAULT_RECT1);
    surfaceNode1->SetBackgroundColor(COLOR_BLUE);
    GetRootNode()->AddChild(surfaceNode1);
    RegisterNode(surfaceNode1);

    config.SurfaceNodeName = "TestSurface02";
    auto surfaceNode2 = RSSurfaceNode::Create(config);
    surfaceNode2->SetBounds(DEFAULT_RECT2);
    surfaceNode2->SetBackgroundColor(COLOR_RED);
    GetRootNode()->AddChild(surfaceNode2);
    RegisterNode(surfaceNode2);

    std::vector<uint64_t> screenBlackList = {surfaceNode1->GetId(), surfaceNode2->GetId()};
    RSInterfaces::GetInstance().RemoveVirtualScreenBlackList(INVALID_SCREEN_ID, screenBlackList);
}
}