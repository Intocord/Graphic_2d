#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "transaction/transaction.h"
#include "mock_transaction.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSTransactionManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    sptr<Mock::MockCallback> callback;
    sptr<Mock::MockListener> listener;
    sptr<RSTransactionManager> manager;
};
void RSTransactionManagerTest::SetUpTestCase() {}
void RSTransactionManagerTest::TearDownTestCase() {}
void RSTransactionManagerTest::SetUp()
{
    callback = sptr<Mock::MockCallback>();
    listener = sptr<Mock::MockListener>();
    manager = RSTransactionManager::Create(42, "test", 4, callback, listener);
    ASSERT_NE(manager, nullptr);
}
void RSTransactionManagerTest::TearDown() {}

/**
 * @tc.name: Create
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, CreateTest001, TestSize.Level1)
{
    EXPECT_EQ(nullptr, RSTransactionManager::Create(1, "n", 1, nullptr, listener));
    EXPECT_EQ(nullptr, RSTransactionManager::Create(1, "n", 1, callback, nullptr));
}

/**
 * @tc.name: GoBackground
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GoBackgroundTest001, TestSize.Level1)
{
    EXPECT_CALL(*callback, GoBackground(42)).Times(1);
    EXPECT_EQ(GSERROR_OK, manager->GoBackground());
}

/**
 * @tc.name: GoBackground
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, QueueTransactionTest001, TestSize.Level1)
{
    RSTransactionConfig config;
    config.hasBuffer = true;
    config.transaction = nullptr;
    EXPECT_EQ(GSERROR_INVALID_ARGUMENTS, manager->QueueTransaction(config));
}
/**
 * @tc.name: QueueThenAcquireAndReleaseTest001
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, QueueThenAcquireAndReleaseTest001, TestSize.Level1)
{
    // prepare a transaction with buffer+fence
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();;
    sptr<SyncFence> fence = new SyncFence(1);  // assume valid
    std::vector<Rect> damages{{1,2,3,4}};
    sptr<Transaction> tx = sptr<Transaction>(new Transaction(buffer));
    RSTransactionConfig config;
    config.hasBuffer = true;
    config.transaction = tx;
    EXPECT_CALL(*listener, OnBufferAvailable()).Times(1);
    ASSERT_EQ(GSERROR_OK, manager->QueueTransaction(config));
    ASSERT_TRUE(manager->QueryIfBufferAvailable());
    sptr<SurfaceBuffer> outBuf;
    sptr<SyncFence> outFence;
    int64_t ts;
    std::vector<Rect> outDamages;
    EXPECT_EQ(GSERROR_OK, manager->AcquireBuffer(outBuf, outFence, ts, outDamages));
    EXPECT_EQ(7u, outBuf->GetSeqNum());
    EXPECT_EQ(1000, ts);
    EXPECT_EQ(damages, outDamages);

    // cache should contain sequence=7
    EXPECT_CALL(*callback, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    ASSERT_EQ(GSERROR_OK, manager->ReleaseBuffer(buffer, fence));
}
/**
 * @tc.name: LogAndTraceAllBufferInPendingTransactionQueueLocked001
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, LogAndTraceAllBufferInPendingTransactionQueueLocked001, TestSize.Level1)
{
    manager->LogAndTraceAllBufferInPendingTransactionQueueLocked();
    ASSERT_EQ(manager->pendingTransactionQueue_.size(), 0);
}
/**
 * @tc.name: AcquireBuffer001
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, AcquireBuffer001, TestSize.Level1)
{
    IConsumerSurface::AcquireBufferReturnValue returnValue;
    EXPECT_EQ(GSERROR_NO_BUFFER, manager->AcquireBuffer(returnValue, 123, false));
}
/**
 * @tc.name: AcquireBuffer002
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, AcquireBuffer002, TestSize.Level1)
{
    IConsumerSurface::AcquireBufferReturnValue returnValue;
    EXPECT_EQ(GSERROR_NO_BUFFER, manager->AcquireBuffer(returnValue, 0, false));
}
/**
 * @tc.name: AcquireBuffer003
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, AcquireBuffer003, TestSize.Level1)
{
    IConsumerSurface::AcquireBufferReturnValue returnValue;
    sptr<Transaction> transaction = new Transaction();
    transaction->SetAutoTimestamp(true);
    manager->pendingTransactionQueue_.push_back(transaction);
    EXPECT_EQ(GSERROR_NO_BUFFER_READY, manager->AcquireBuffer(returnValue, 0, false));
}
/**
 * @tc.name: AcquireBuffer004
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, AcquireBuffer004, TestSize.Level1)
{
    IConsumerSurface::AcquireBufferReturnValue returnValue;
    sptr<Transaction> transaction = new Transaction();
    transaction->SetAutoTimestamp(false);
    transaction->SetDesiredPresentTimestamp(10);
    manager->pendingTransactionQueue_.push_back(transaction);
    EXPECT_EQ(GSERROR_NO_BUFFER_READY, manager->AcquireBuffer(returnValue, 0, false));
}
/**
 * @tc.name: ReleaseDropBuffers001
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReleaseDropBuffers001, TestSize.Level1)
{
    std::vector<uint32_t> dropTest;
    manager->ReleaseDropBuffers(dropTest);
    EXPECT_EQ(dropTest.size(), 0);
    dropTest.push_back(1);
    EXPECT_EQ(dropTest.size(), 1);
    manager->ReleaseDropBuffers(dropTest);
}
/**
 * @tc.name: SetDefaultWidthAndHeight001
 * @tc.desc: SetDefaultWidthAndHeight
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, SetDefaultWidthAndHeight001, TestSize.Level1)
{
    EXPECT_CALL(*callback, SetDefaultWidthAndHeight(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    manager->SetDefaultWidthAndHeight(8, 10);
    EXPECT_CALL(*callback, SetDefaultWidthAndHeight(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    manager->SetDefaultWidthAndHeight(8, 10);
}
/**
 * @tc.name: Dump001
 * @tc.desc: Dump
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, Dump001, TestSize.Level1)
{
    std::string result;
    EXPECT_CALL(*callback, OnSurfaceDump(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    manager->Dump(result);
    EXPECT_NE(result.size(), 0);
    EXPECT_CALL(*callback, OnSurfaceDump(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    manager->Dump(result);
}
/**
 * @tc.name: AcquireBufferLocked001
 * @tc.desc: AcquireBufferLocked
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, AcquireBufferLocked001, TestSize.Level1)
{
    auto ret = manager->AcquireBufferLocked();
    EXPECT_EQ(ret, nullptr);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager->pendingTransactionQueue_.push_back(trans);
    ret = manager->AcquireBufferLocked();
    EXPECT_EQ(ret, trans);
}
/**
 * @tc.name: ReleaseBufferLocked001
 * @tc.desc: ReleaseBufferLocked
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReleaseBufferLocked001, TestSize.Level1)
{
    sptr<SyncFence> fence = new SyncFence(1);
    EXPECT_CALL(*callback, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    auto ret = manager->ReleaseBufferLocked(1, fence);
    EXPECT_EQ(ret, GSERROR_INTERNAL);
    EXPECT_CALL(*callback, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    ret = manager->ReleaseBufferLocked(1, fence);
    EXPECT_EQ(ret, GSERROR_OK);
}
/**
 * @tc.name: ReleaseBuffer001
 * @tc.desc: ReleaseBuffer
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReleaseBuffer001, TestSize.Level1)
{
    sptr<SyncFence> fence = new SyncFence(1);
    EXPECT_EQ(manager->ReleaseBuffer(nullptr, fence), GSERROR_INVALID_ARGUMENTS);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    EXPECT_EQ(manager->ReleaseBuffer(buffer, fence), GSERROR_OK);
}
/**
 * @tc.name: QueryIfBufferAvailable001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, QueryIfBufferAvailable001, TestSize.Level1)
{
    auto ret = manager->QueryIfBufferAvailable();
    EXPECT_EQ(ret, false);
}