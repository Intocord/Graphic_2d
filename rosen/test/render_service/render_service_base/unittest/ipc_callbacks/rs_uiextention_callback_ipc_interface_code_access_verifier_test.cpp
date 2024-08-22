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

#include "ipc_callbacks/rs_iuiextension_callback_ipc_interface_code_access_verifier.h"
#include "ipc_security/rs_ipc_interface_code_underlying_type.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest::SetUpTestCase() {}
void RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest::TearDownTestCase() {}
void RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest::SetUp() {}
void RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest::TearDown() {}

/**
 * @tc.name: IsExclusiveVerificationPassed001
 * @tc.desc: Verify function IsExclusiveVerificationPassed
 * @tc.type:FUNC
 */
HWTEST_F(RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest, IsExclusiveVerificationPassed001, TestSize.Level1)
{
    auto codeAccessVerifier = std::make_shared<RSIUIExtensionCallbackInterfaceCodeAccessVerifier>();
    auto code = RSIUIExtensionCallbackInterfaceCodeAccessVerifier::CodeEnumType::ON_UIEXTENSION;
    int res = codeAccessVerifier->IsExclusiveVerificationPassed(static_cast<CodeUnderlyingType>(code));
    EXPECT_TRUE(res);
}

/**
 * @tc.name: IsExclusiveVerificationPassed002
 * @tc.desc: Verify function IsExclusiveVerificationPassed
 * @tc.type:FUNC
 */
HWTEST_F(RSIUIExtensionCallbackInterfaceCodeAccessVerifierTest, IsExclusiveVerificationPassed002, TestSize.Level1)
{
    auto codeAccessVerifier = std::make_shared<RSIUIExtensionCallbackInterfaceCodeAccessVerifier>();
    CodeUnderlyingType code = -1;
    int res = codeAccessVerifier->IsExclusiveVerificationPassed(code);
    EXPECT_FALSE(res);
}
} // namespace OHOS::Rosen