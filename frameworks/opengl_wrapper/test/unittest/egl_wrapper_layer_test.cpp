/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <gtest/gtest.h>

#include "EGL/egl_wrapper_layer.h"

#include "egl_defs.h"

#include <iostream>

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class EglWrapperLayerTest : public testing::Test {
public:
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}
    void SetUp() {}
    void TearDown() {}
};

/**
 * @tc.name: Init001
 * @tc.desc:
 * @tc.type: FUNC
 */
HWTEST_F(EglWrapperLayerTest, Init001, Level1)
{
    EglWrapperDispatchTable dispatchTable;
    auto result = EglWrapperLayer::GetInstance().Init(&dispatchTable);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: Init002
 * @tc.desc:
 * @tc.type: FUNC
 */
HWTEST_F(EglWrapperLayerTest, Init002, Level2)
{
    EglWrapperDispatchTable dispatchTable;
    auto& layer = EglWrapperLayer::GetInstance();
    layer.initialized_ = true;
    EXPECT_TRUE(layer.Init(&dispatchTable));
    layer.initialized_ = false;
    EXPECT_FALSE(layer.Init(nullptr));
}

/**
 * @tc.name: InitLayers001
 * @tc.desc:
 * @tc.type: FUNC
 */
HWTEST_F(EglWrapperLayerTest, InitLayers001, Level1)
{
    EglWrapperDispatchTable dispatchTable;
    auto& wrap = EglWrapperLayer::GetInstance();
    wrap.layers_.clear();
    wrap.InitLayers(&dispatchTable);

    EglWrapperLayer::LayerFuncs layer = {};
    layer.initFunc_ = [](const void* data, GetNextLayerAddr getAddr) -> EglWrapperFuncPointer {
        return [](){};
    };
    layer.setupFunc_ = [](const char* data, EglWrapperFuncPointer getAddr) -> EglWrapperFuncPointer {
        return [](){};
    };
    wrap.layers_.push_back(layer);
    wrap.InitLayers(&dispatchTable);

    wrap.layers_.clear();
}

/**
 * @tc.name: LoadLayers001
 * @tc.desc:
 * @tc.type: FUNC
 */
HWTEST_F(EglWrapperLayerTest, LoadLayers001, Level1)
{
    EglWrapperDispatchTable dispatchTable;

    bool result = EglWrapperLayer::GetInstance().LoadLayers();
    ASSERT_FALSE(result);
}

/**
 * @tc.name: InitBundleInfo001
 * @tc.desc:
 * @tc.type: FUNC
 */
HWTEST_F(EglWrapperLayerTest, InitBundleInfo001, Level1)
{
    EglWrapperDispatchTable dispatchTable;
    bool result = EglWrapperLayer::GetInstance().InitBundleInfo();
    ASSERT_FALSE(result);
}

/**
 * @tc.name: SetupLayerFuncTbl001
 * @tc.desc:
 * @tc.type: FUNC
 */
HWTEST_F(EglWrapperLayerTest, SetupLayerFuncTbl001, Level1)
{
    EglWrapperDispatchTable dispatchTable;
    auto& layer = EglWrapperLayer::GetInstance();
    layer.SetupLayerFuncTbl(&dispatchTable);
}
} // OHOS::Rosen