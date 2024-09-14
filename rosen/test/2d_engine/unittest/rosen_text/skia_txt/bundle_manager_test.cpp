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

#include "bundle_manager.h"
#include "gtest/gtest.h"

#ifdef OHOS_TEXT_ENABLE
#include "application_info.h"
#include "bundle_info.h"
#include "hap_module_info.h"
#endif

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace SPText {
class BundleManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

#ifdef OHOS_TEXT_ENABLE
    static inline std::string metaData;
    static inline AppExecFwk::BundleInfo bundleInfo;
    static inline std::vector<AppExecFwk::Metadata> metaDataList1 = {
        AppExecFwk::Metadata("list1_metadata1", "value_1_1", ""),
        AppExecFwk::Metadata("list1_metadata2", "value_1_2", ""),
    };
    static inline std::vector<AppExecFwk::Metadata> metaDataList2 = {
        AppExecFwk::Metadata("list2_metadata1", "value_2_1", ""),
    };
    static inline std::vector<AppExecFwk::Metadata> metaDataList3 = {};
    static inline std::vector<AppExecFwk::Metadata> metaDataList4 = {
        AppExecFwk::Metadata("list4_metadata1", "value_4_1", ""),
        AppExecFwk::Metadata("list4_metadata2", "value_4_2", ""),
    };
#endif
};

void BundleManagerTest::SetUpTestCase()
{
#ifdef OHOS_TEXT_ENABLE
    metaData = "bundle_manager_test";
    AppExecFwk::HapModuleInfo& info1 = bundleInfo.hapModuleInfos.emplace_back();
    info1.metadata = metaDataList1;
    AppExecFwk::HapModuleInfo& info2 = bundleInfo.hapModuleInfos.emplace_back();
    info2.metadata = metaDataList2;
    AppExecFwk::HapModuleInfo& info3 = bundleInfo.hapModuleInfos.emplace_back();
    info3.metadata = metaDataList3;
    AppExecFwk::HapModuleInfo& info4 = bundleInfo.hapModuleInfos.emplace_back();
    info4.metadata = metaDataList4;
#endif
}

void BundleManagerTest::TearDownTestCase()
{
}

/*
 * @tc.name: BundleManagerTest001
 * @tc.desc: test for GetAdapterTextHeight
 * @tc.type: FUNC
 */
HWTEST_F(BundleManagerTest, BundleManagerTest001, TestSize.Level1)
{
    EXPECT_FALSE(BundleManager::GetAdapterTextHeight());
}

/*
 * @tc.name: BundleManagerTest002
 * @tc.desc: test for GetSystemAbilityManager
 * @tc.type: FUNC
 */
HWTEST_F(BundleManagerTest, BundleManagerTest002, TestSize.Level1)
{
#ifdef OHOS_TEXT_ENABLE
    EXPECT_NE(BundleManager::GetSystemAbilityManager(), nullptr);
#endif
}

/*
 * @tc.name: BundleManagerTest003
 * @tc.desc: test for GetMetaDataValue
 * @tc.type: FUNC
 */
HWTEST_F(BundleManagerTest, BundleManagerTest003, TestSize.Level1)
{
#ifdef OHOS_TEXT_ENABLE
    EXPECT_EQ(BundleManager::GetMetaDataValue(metaData), "");
    EXPECT_EQ(BundleManager::GetMetaDataValue(""), "");
#endif
}

/*
 * @tc.name: BundleManagerTest004
 * @tc.desc: test for ExtractValueFromMetaData
 * @tc.type: FUNC
 */
HWTEST_F(BundleManagerTest, BundleManagerTest004, TestSize.Level1)
{
#ifdef OHOS_TEXT_ENABLE
    for (auto info : bundleInfo.hapModuleInfos) {
        for (auto metadata : info.metadata) {
            EXPECT_EQ(BundleManager::ExtractValueFromMetaData(bundleInfo, metadata.name), metadata.value);
        }
    }
#endif
}
} // namespace SPText
} // namespace Rosen
} // namespace OHOS