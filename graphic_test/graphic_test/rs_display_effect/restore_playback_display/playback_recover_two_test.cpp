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

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {

class PlaybackRecoverTwoTest : public RSGraphicTest {
private:
    const int screenWidth = 1260;
    const int screenHeight = 2720;

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSize(screenWidth, screenHeight);
        system("setenforce 0");
    }
};

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, bosszhipinTest01)
{
    PlaybackRecover("/data/local/tmp/Playback/bosszhipin.ohr", 0.36f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, bosszhipinTest02)
{
    PlaybackRecover("/data/local/tmp/Playback/bosszhipin.ohr", 1.023f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, bosszhipinTest03)
{
    PlaybackRecover("/data/local/tmp/Playback/bosszhipin.ohr", 1.205f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, bosszhipinTest04)
{
    PlaybackRecover("/data/local/tmp/Playback/bosszhipin.ohr", 2.86f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, bosszhipinTest05)
{
    PlaybackRecover("/data/local/tmp/Playback/bosszhipin.ohr", 2.935f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, bosszhipinTest06)
{
    PlaybackRecover("/data/local/tmp/Playback/bosszhipin.ohr", 3.134f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiyingTest01)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaiying.ohr", 0.872f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiyingTest02)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaiying.ohr", 0.954f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiyingTest03)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaiying.ohr", 1.02f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiyingTest04)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaiying.ohr", 2.309f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiyingTest05)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaiying.ohr", 2.576f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiyingTest06)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaiying.ohr", 2.655f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiduiTest01)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaidui.ohr", 0.32f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiduiTest02)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaidui.ohr", 0.42f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiduiTest03)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaidui.ohr", 0.724f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiduiTest04)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaidui.ohr", 0.855f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiduiTest05)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaidui.ohr", 1.03f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, kuaiduiTest06)
{
    PlaybackRecover("/data/local/tmp/Playback/kuaidui.ohr", 1.22f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, tianyanchaTest01)
{
    PlaybackRecover("/data/local/tmp/Playback/tianyancha.ohr", 0.539f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, tianyanchaTest02)
{
    PlaybackRecover("/data/local/tmp/Playback/tianyancha.ohr", 0.605f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, tianyanchaTest03)
{
    PlaybackRecover("/data/local/tmp/Playback/tianyancha.ohr", 0.842f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, tianyanchaTest04)
{
    PlaybackRecover("/data/local/tmp/Playback/tianyancha.ohr", 1.556f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, tianyanchaTest05)
{
    PlaybackRecover("/data/local/tmp/Playback/tianyancha.ohr", 2.674f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, tianyanchaTest06)
{
    PlaybackRecover("/data/local/tmp/Playback/tianyancha.ohr", 2.762f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, xingtuTest01)
{
    PlaybackRecover("/data/local/tmp/Playback/xingtu.ohr", 0.56f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, xingtuTest02)
{
    PlaybackRecover("/data/local/tmp/Playback/xingtu.ohr", 0.635f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, xingtuTest03)
{
    PlaybackRecover("/data/local/tmp/Playback/xingtu.ohr", 0.774f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, xingtuTest04)
{
    PlaybackRecover("/data/local/tmp/Playback/xingtu.ohr", 2.01f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, xingtuTest05)
{
    PlaybackRecover("/data/local/tmp/Playback/xingtu.ohr", 2.084f);
}

GRAPHIC_D_TEST(PlaybackRecoverTwoTest, CONTENT_DISPLAY_TEST, xingtuTest06)
{
    PlaybackRecover("/data/local/tmp/Playback/xingtu.ohr", 2.184f);
}
} // namespace OHOS::Rosen