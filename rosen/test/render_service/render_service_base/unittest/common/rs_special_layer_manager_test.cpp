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

#include "gtest/gtest.h"

#include "common/rs_special_layer_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSSpecialLayerManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSSpecialLayerManagerTest::SetUpTestCase() {}
void RSSpecialLayerManagerTest::TearDownTestCase() {}
void RSSpecialLayerManagerTest::SetUp() {}
void RSSpecialLayerManagerTest::TearDown() {}

/**
 * @tc.name: 
 * @tc.desc: test results of MemObject::operator new
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSpecialLayerManagerTest, IsSecurityLayer, TestSize.Level1)
{
    RSSpecialLayerManager slManager;
    slManager.specialLayerType_ = 1;
    ASSERT_TRUE(slManager.IsSecurityLayer());
}

} // namespace OHOS::Rosen