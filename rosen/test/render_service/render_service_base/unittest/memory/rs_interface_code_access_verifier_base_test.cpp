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

#include <gtest/gtest.h>
#include "ipc_security/rs_ipc_interface_code_access_verifier_base.h"
#include "platform/ohos/rs_irender_service_connection_ipc_interface_code_access_verifier.h"
#include "ipc_callbacks/buffer_available_callback_ipc_interface_code_access_verifier.h"

namespace OHOS::Rosen {
class RSInterfaceCodeAccessVerifierBaseTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSInterfaceCodeAccessVerifierBaseTest::SetUpTestCase() {}
void RSInterfaceCodeAccessVerifierBaseTest::TearDownTestCase() {}
void RSInterfaceCodeAccessVerifierBaseTest::SetUp() {}
void RSInterfaceCodeAccessVerifierBaseTest::TearDown() {}

/**
 * @tc.name: IsCommonVerificationPassedTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsCommonVerificationPassedTest, testing::ext::TestSize.Level1)
{
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    CodeUnderlyingType code = 0;
    ASSERT_EQ(verifier->IsCommonVerificationPassed(code), true);
}

/**
 * @tc.name: IsAccessTimesVerificationPassed
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsAccessTimesVerificationPassedTest, testing::ext::TestSize.Level1)
{
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    CodeUnderlyingType code = 0;
    uint32_t times = 0;
    ASSERT_EQ(verifier->IsAccessTimesVerificationPassed(code, times), true);
}

/**
 * @tc.name: CheckPermissionTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, CheckPermissionTest, testing::ext::TestSize.Level1)
{
    CodeUnderlyingType code = 0;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    ASSERT_EQ(verifier->CheckPermission(code), true);
}

/**
 * @tc.name: IsInterfaceCodeAccessibleTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsInterfaceCodeAccessibleTest, testing::ext::TestSize.Level1)
{
    CodeUnderlyingType code = 0;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    ASSERT_EQ(verifier->IsInterfaceCodeAccessible(code), true);
}

#ifdef ENABLE_IPC_SECURITY
/**
 * @tc.name: CheckNativePermissionTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, CheckNativePermissionTest, testing::ext::TestSize.Level1)
{
    CodeUnderlyingType interfaceName = 1.0;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    verifier->AddPermission(interfaceName, verifier->PermissionEnumToString(PermissionType::GET_RUNNING_INFO));
    auto permissions = verifier->GetPermissions(interfaceName);
    auto tokenID = verifier->GetTokenID();
    for (auto& permission : permissions) {
        ASSERT_EQ(verifier->CheckNativePermission(tokenID, permission), true);
        // empty permission name
        ASSERT_EQ(verifier->CheckNativePermission(tokenID, ""), false);
    }
}

/**
 * @tc.name: CheckHapPermissionTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, CheckHapPermissionTest, testing::ext::TestSize.Level1)
{
    CodeUnderlyingType interfaceName = 1.0;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    verifier->AddPermission(interfaceName, verifier->PermissionEnumToString(PermissionType::GET_RUNNING_INFO));
    auto permissions = verifier->GetPermissions(interfaceName);
    auto tokenID = verifier->GetTokenID();
    for (auto& permission : permissions) {
        ASSERT_EQ(verifier->CheckHapPermission(tokenID, permission), true);
        // empty permission name
        ASSERT_EQ(verifier->CheckHapPermission(tokenID, ""), false);
    }
}

/**
 * @tc.name: PermissionEnumToStringTest001
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, PermissionEnumToStringTest001, testing::ext::TestSize.Level1)
{
    static const std::string UNKNOWN = "unknown";
    PermissionType permission = PermissionType::CAPTURE_SCREEN;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    ASSERT_NE(UNKNOWN, verifier->PermissionEnumToString(permission));
    // negative scenario
    uint32_t tmp = static_cast<uint32_t>(PermissionType::GET_RUNNING_INFO);
    PermissionType unknownPermission = static_cast<PermissionType>(++tmp);
    ASSERT_EQ(UNKNOWN, verifier->PermissionEnumToString(unknownPermission));
}

/**
 * @tc.name: AddPermissionTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, AddPermissionTest, testing::ext::TestSize.Level1)
{
    CodeUnderlyingType interfaceName = 1.0;
    const std::string newPermission = "CAPTURE_SCREEN";
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    ASSERT_EQ(verifier->AddPermission(interfaceName, newPermission), true);
    // add twice
    ASSERT_EQ(verifier->AddPermission(interfaceName, newPermission), false);
    // add new permission to the same interface
    const std::string newSecondPermission = "UPDATE_CONFIGURATION";
    ASSERT_EQ(verifier->AddPermission(interfaceName, newSecondPermission), true);
}

/**
 * @tc.name: GetPermissionsTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, GetPermissionsTest, testing::ext::TestSize.Level1)
{
    CodeUnderlyingType interfaceName = 1.0;
    const std::string newPermission = "CAPTURE_SCREEN";
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    auto ret = verifier->GetPermissions(interfaceName);
    ASSERT_EQ(ret.empty(), true);
    verifier->AddPermission(interfaceName, newPermission);
    ret = verifier->GetPermissions(interfaceName);
    ASSERT_EQ(ret.empty(), false);
}

/**
 * @tc.name: GetInterfacePermissionSizeTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, GetInterfacePermissionSizeTest, testing::ext::TestSize.Level1)
{
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    ASSERT_EQ(verifier->GetInterfacePermissionSize(), 0);
    // add at least one permission
    CodeUnderlyingType interfaceName = 1.0;
    const std::string newPermission = "CAPTURE_SCREEN";
    verifier->AddPermission(interfaceName, newPermission);
    ASSERT_EQ(verifier->GetInterfacePermissionSize(), 1);
}

/**
 * @tc.name: IsSystemAppTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsSystemAppTest, testing::ext::TestSize.Level1)
{
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    ASSERT_EQ(verifier->IsSystemApp(), false);
}

/**
 * @tc.name: IsSystemCallingTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsSystemCallingTest, testing::ext::TestSize.Level1)
{
    const std::string callingCode = "RSIOcclusionChangeCallbackInterfaceCode::ON_OCCLUSION_VISIBLE_CHANGED";
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    bool res = verifier->IsSystemCalling(callingCode);
    ASSERT_EQ(res, true);
}

/**
 * @tc.name: IsAncoCallingTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsAncoCallingTest, testing::ext::TestSize.Level1)
{
    const std::string callingCode = "Test";
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    bool res = verifier->IsAncoCalling(callingCode);
    // check a negative scenario, just to increase coverage
    ASSERT_EQ(res, false);
}

/**
 * @tc.name: GetAccessType
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, GetAccessTypeTest, testing::ext::TestSize.Level1)
{
    bool isTokenTypeValid, isNonSystemAppCalling;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    verifier->GetAccessType(isTokenTypeValid, isNonSystemAppCalling);
    ASSERT_EQ(isTokenTypeValid, true);
    ASSERT_EQ(isNonSystemAppCalling, false);
}
#else
/**
 * @tc.name: IsSystemCallingTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsSystemCallingTest, testing::ext::TestSize.Level1)
{
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    const std::string callingCode = "Test";
    ASSERT_EQ(verifier->IsSystemCalling(callingCode), true);
}

/**
 * @tc.name: IsAncoCallingTest
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, IsAncoCallingTest, testing::ext::TestSize.Level1)
{
    const std::string callingCode = "Test";
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    bool res = verifier->IsAncoCalling(callingCode);
    ASSERT_EQ(res, true);
}

/**
 * @tc.name: GetAccessType
 * @tc.desc: test
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSInterfaceCodeAccessVerifierBaseTest, GetAccessTypeTest, testing::ext::TestSize.Level1)
{
    bool isTokenTypeValid, isNonSystemAppCalling;
    auto verifier = std::make_unique<RSIBufferAvailableCallbackInterfaceCodeAccessVerifier>();
    verifier->GetAccessType(isTokenTypeValid, isNonSystemAppCalling);
    ASSERT_EQ(isTokenTypeValid, true);
    ASSERT_EQ(isNonSystemAppCalling, false);
}
#endif
} // namespace OHOS::Rosen