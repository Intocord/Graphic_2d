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

class RestoreTreeFileTest : public RSGraphicTest {
private:
    const int screenWidth = 1216;
    const int screenHeight = 2688;

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSize(screenWidth, screenHeight);
        system("setenforce 0");
    }

    void LoadRenderNodeTreeFile(const std::string& filePath)
    {
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0, 0, screenWidth, screenHeight });
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
        AddFileRenderNodeTreeToNode(testNode, filePath);
    }
};

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, fanqiexiaoshuoTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/fanqiexiaoshuo_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, youkushipinTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/youkushipin_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, wpsTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/wps_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiguashipinTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiguashipin_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiguashipinTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiguashipin_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiguashipinTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiguashipin_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiguashipinTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiguashipin_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiguashipinTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiguashipin_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiguashipinTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiguashipin_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqmusicTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqmusic_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ucliulanqiTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ucliulanqi_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ucliulanqiTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ucliulanqi_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ucliulanqiTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ucliulanqi_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ucliulanqiTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ucliulanqi_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jianyingTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jianying_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jianyingTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jianying_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jianyingTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jianying_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jianyingTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jianying_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jianyingTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jianying_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jianyingTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jianying_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ximalayaTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ximalaya_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tengxunxinwenTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tengxunxinwen_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tielu12306Test01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tielu12306_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baiduwangpanTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baiduwangpan_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baiduwangpanTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baiduwangpan_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baiduwangpanTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baiduwangpan_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baiduwangpanTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baiduwangpan_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baiduwangpanTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baiduwangpan_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baiduwangpanTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baiduwangpan_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xianyuTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xianyu_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xianyuTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xianyu_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest10)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_10");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest11)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_11");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhihuTest12)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhihu_12");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuakeTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuake_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuakeTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuake_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuakeTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuake_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhongguoyidongTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhongguoyidong_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhongguoyidongTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhongguoyidong_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhongguoyidongTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhongguoyidong_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhongguoyidongTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhongguoyidong_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, zhongguoyidongTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/zhongguoyidong_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest10)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_10");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest11)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_11");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest12)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_12");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest13)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_13");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest14)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_14");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xiechenglvxingTest15)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xiechenglvxing_15");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, elemeTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/eleme_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dazhongdianpinTest10)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dazhongdianpin_10");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqemailTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqemail_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqemailTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqemail_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qqemailTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qqemail_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, beikezhaofangTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/beikezhaofang_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, keepTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/keep_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jinrishuiyinTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jinrishuiyin_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jinrishuiyinTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jinrishuiyin_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jinrishuiyinTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jinrishuiyin_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jinrishuiyinTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jinrishuiyin_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, diantaoTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/diantao_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tonghuashunTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tonghuashun_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tonghuashunTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tonghuashun_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tonghuashunTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tonghuashun_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tonghuashunTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tonghuashun_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tonghuashunTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tonghuashun_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tonghuashunTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tonghuashun_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, pinganjinguajiaTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/pinganjinguajia_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, pinganjinguajiaTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/pinganjinguajia_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, pinganjinguajiaTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/pinganjinguajia_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, maidanbaTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/maidanba_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, maidanbaTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/maidanba_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, maidanbaTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/maidanba_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, maidanbaTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/maidanba_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, maidanbaTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/maidanba_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, maidanbaTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/maidanba_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuwomusicTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuwomusic_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuwomusicTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuwomusic_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuwomusicTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuwomusic_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuwomusicTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuwomusic_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, kuwomusicTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/kuwomusic_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xinlangxinwenTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xinlangxinwen_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xunleiTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xunlei_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xunleiTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xunlei_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xunleiTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xunlei_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, xunleiTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/xunlei_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiakaobaodianTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiakaobaodian_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiakaobaodianTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiakaobaodian_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiakaobaodianTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiakaobaodian_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiakaobaodianTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiakaobaodian_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiakaobaodianTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiakaobaodian_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiakaobaodianTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiakaobaodian_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dongfangcaifuTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dongfangcaifu_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qishuimusicTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qishuimusic_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qishuimusicTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qishuimusic_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qishuimusicTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qishuimusic_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, qishuimusicTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/qishuimusic_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, damaiTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/damai_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, damaiTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/damai_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, damaiTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/damai_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, damaiTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/damai_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, damaiTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/damai_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yyTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yy_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yyTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yy_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yyTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yy_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yyTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yy_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yyTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yy_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yyTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yy_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest10)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_10");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest11)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_11");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest12)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_12");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest14)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_14");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, yicheTest15)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/yiche_15");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tuhuyangcheTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tuhuyangche_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tongchengluxingTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tongchengluxing_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tongchengluxingTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tongchengluxing_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tongchengluxingTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tongchengluxing_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tongchengluxingTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tongchengluxing_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, tongchengluxingTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/tongchengluxing_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest08)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_08");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest09)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_09");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest10)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_10");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest11)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_11");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest12)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_12");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest13)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_13");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest14)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_14");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest15)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_15");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest16)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_16");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, jiaxiaoyidiantongTest17)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/jiaxiaoyidiantong_17");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, guangdayinhangTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/guangdayinhang_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, guangdayinhangTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/guangdayinhang_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, guangdayinhangTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/guangdayinhang_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, guangdayinhangTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/guangdayinhang_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, ergeduoduoTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/ergeduoduo_07");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dingdongmaicaiTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dingdongmaicai_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dingdongmaicaiTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dingdongmaicai_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dingdongmaicaiTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dingdongmaicai_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, dingdongmaicaiTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/dingdongmaicai_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, cadkuaisukantuTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/cadkuaisukantu_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, cadkuaisukantuTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/cadkuaisukantu_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, cadkuaisukantuTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/cadkuaisukantu_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, cadkuaisukantuTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/cadkuaisukantu_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, cadkuaisukantuTest05)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/cadkuaisukantu_05");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baicizhanTest01)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baicizhan_01");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baicizhanTest02)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baicizhan_02");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baicizhanTest03)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baicizhan_03");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baicizhanTest04)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baicizhan_04");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baicizhanTest06)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baicizhan_06");
}

GRAPHIC_TEST(RestoreTreeFileTest, CONTENT_DISPLAY_TEST, baicizhanTest07)
{
    LoadRenderNodeTreeFile("/data/local/tmp/NodeTree/baicizhan_07");
}
} // namespace OHOS::Rosen