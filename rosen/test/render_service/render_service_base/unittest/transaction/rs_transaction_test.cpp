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
    void OnDeleteBufferFunc(uint32_t value);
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

void RSTransactionManagerTest::OnDeleteBufferFunc(uint32_t value)
{
    (void)value;
}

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
 * @tc.name: LogAndTraceAllBufferInPendingTransactionQueueLocked002
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, LogAndTraceAllBufferInPendingTransactionQueueLocked002, TestSize.Level1)
{
    sptr<Transaction> transaction = new Transaction();
    manager->pendingTransactionQueue_.push_back(transaction);
    manager->LogAndTraceAllBufferInPendingTransactionQueueLocked();
    ASSERT_EQ(manager->pendingTransactionQueue_.size(), 1);
    manager->pendingTransactionQueue_.pop_front();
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
    manager->pendingTransactionQueue_.pop_front();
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
    manager->pendingTransactionQueue_.pop_front();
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
    EXPECT_CALL(*callback, OnDropBuffers(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    manager->ReleaseDropBuffers(dropTest);
    EXPECT_CALL(*callback, OnDropBuffers(testing::_)).WillOnce(testing::Return(GSERROR_OK));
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
    EXPECT_EQ(manager->SetDefaultWidthAndHeight(8, 10), GSERROR_OK);
    EXPECT_CALL(*callback, SetDefaultWidthAndHeight(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    EXPECT_EQ(manager->SetDefaultWidthAndHeight(8, 10), GSERROR_INTERNAL);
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
    manager->pendingTransactionQueue_.pop_front();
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
    EXPECT_CALL(*callback, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    EXPECT_EQ(manager->ReleaseBuffer(buffer, fence), GSERROR_INTERNAL);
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
/**
 * @tc.name: OnTunnelHandleChange001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnTunnelHandleChange001, TestSize.Level1)
{
    manager->OnTunnelHandleChange(nullptr);
    EXPECT_EQ(manager->tunnelHandle_, nullptr);
    manager->tunnelHandle_ = new SurfaceTunnelHandle();
    manager->OnTunnelHandleChange(nullptr);
    sptr<SurfaceTunnelHandle> handle = new SurfaceTunnelHandle();
    manager->OnTunnelHandleChange(handle);
    manager->transactionListener_ = listener;
    manager->OnTunnelHandleChange(handle);
    manager->tunnelHandle_ = nullptr;
    manager->transactionListener_ = nullptr;
}
/**
 * @tc.name: OnGoBackground001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnGoBackground001, TestSize.Level1)
{
    manager->transactionListener_ = listener;
    manager->OnGoBackground();
    EXPECT_NE(manager->transactionListener_, nullptr);
    manager->transactionListener_ = nullptr;
    manager->OnGoBackground();
}
/**
 * @tc.name: OnTransformChange001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnTransformChange001, TestSize.Level1)
{
    manager->transactionListener_ = listener;
    manager->OnTransformChange();
    EXPECT_NE(manager->transactionListener_, nullptr);
    manager->transactionListener_ = nullptr;
    manager->OnTransformChange();
}
/**
 * @tc.name: OnDeleteBuffer001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnDeleteBuffer001, TestSize.Level1)
{
    EXPECT_EQ(manager->onBufferDeleteForRSHardwareThread_, nullptr);
    manager->OnDeleteBuffer(0, true);
    manager->OnDeleteBuffer(0, false);
    manager->onBufferDeleteForRSHardwareThread_ = OnDeleteBufferFunc;
    manager->OnDeleteBuffer(0, true);
    manager->onBufferDeleteForRSHardwareThread_ = nullptr;
}
/**
 * @tc.name: RegisterConsumerListener001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, RegisterConsumerListener001, TestSize.Level1)
{
    EXPECT_EQ(manager->RegisterConsumerListener(nullptr), GSERROR_INTERNAL);
    EXPECT_EQ(manager->RegisterConsumerListener(listener), GSERROR_OK);
}
/**
 * @tc.name: RegisterDeleteBufferListener001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, RegisterDeleteBufferListener001, TestSize.Level1)
{
    EXPECT_EQ(manager->RegisterDeleteBufferListener(OnDeleteBufferFunc, true), GSERROR_OK);
    EXPECT_EQ(manager->RegisterDeleteBufferListener(OnDeleteBufferFunc, false), GSERROR_OK);
}
/**
 * @tc.name: QueryMetaDataType001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, QueryMetaDataType001, TestSize.Level1)
{
    HDRMetaDataType type;
    EXPECT_EQ(manager->QueryMetaDataType(0, type), GSERROR_NO_ENTRY);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager->transactionQueueCache_[100] = trans; // 100 : seq
    EXPECT_EQ(manager->QueryMetaDataType(100, type), GSERROR_OK); // 100 : seq
    manager->transactionQueueCache_.clear();
}
/**
 * @tc.name: GetMetaData001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GetMetaData001, TestSize.Level1)
{
    std::vector<GraphicHDRMetaData> metaData;
    EXPECT_EQ(manager->GetMetaData(0, metaData), GSERROR_NO_ENTRY);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager->transactionQueueCache_[100] = trans; // 100 : seq
    EXPECT_EQ(manager->GetMetaData(100, metaData), GSERROR_OK); // 100 : seq
    manager->transactionQueueCache_.clear();
}
/**
 * @tc.name: GetMetaDataSet001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GetMetaDataSet001, TestSize.Level1)
{
    GraphicHDRMetadataKey key;
    std::vector<uint8_t> metaDataSet;
    EXPECT_EQ(manager->GetMetaDataSet(0, key, metaDataSet), GSERROR_NO_ENTRY);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager->transactionQueueCache_[100] = trans; // 100 : seq
    EXPECT_EQ(manager->GetMetaDataSet(100, key, metaDataSet), GSERROR_OK); // 100 : seq
    manager->transactionQueueCache_.clear();
}
/**
 * @tc.name: UpdateTransactionConfig
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, UpdateTransactionConfig001, TestSize.Level1)
{
    const RSTransactionManagerConfig config;
    EXPECT_EQ(manager->UpdateTransactionConfig(config), GSERROR_OK);
}
/**
 * @tc.name: GetLastFlushedDesiredPresentTimeStamp001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GetLastFlushedDesiredPresentTimeStamp001, TestSize.Level1)
{
    int64_t lastFlushedDesiredPresentTimeStamp;
    EXPECT_EQ(manager->GetLastFlushedDesiredPresentTimeStamp(lastFlushedDesiredPresentTimeStamp), GSERROR_OK);
}
/**
 * @tc.name: GetBufferSupportFastCompose001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GetBufferSupportFastCompose001, TestSize.Level1)
{
    bool bufferSupportFastCompose;
    EXPECT_EQ(manager->GetBufferSupportFastCompose(bufferSupportFastCompose), GSERROR_OK);
}
/**
 * @tc.name: GetCycleBuffersNumber001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GetCycleBuffersNumber001, TestSize.Level1)
{
    uint32_t cycleBuffersNumber;
    manager->rotatingBufferNumber_ = 0;
    EXPECT_EQ(manager->GetCycleBuffersNumber(cycleBuffersNumber), GSERROR_OK);
    manager->rotatingBufferNumber_ = 1;
    EXPECT_EQ(manager->GetCycleBuffersNumber(cycleBuffersNumber), GSERROR_OK);
}
/**
 * @tc.name: WriteToMessageParcel001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, WriteToMessageParcel001, TestSize.Level1)
{
    MessageParcel parcel;
    manager->buffer_ = nullptr;
    manager->fence_ = nullptr;
    EXPECT_EQ(manager->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    manager->fence_ = new SyncFence(1);
    EXPECT_EQ(manager->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    manager->buffer_ = OHOS::SurfaceBuffer::Create();
    manager->fence_ = nullptr;
    EXPECT_EQ(manager->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    manager->buffer_ = OHOS::SurfaceBuffer::Create();
    manager->fence_ = new SyncFence(1);
    EXPECT_EQ(manager->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    for (uint32_t i = 0; i < SURFACE_PARCEL_SIZE_LIMIT + 1; i++) {
        Rect rect = { 0, 0, 0, 0 };
        manager->damages_.emplace_back(rect);
    }
    EXPECT_EQ(manager->WriteToMessageParcel(parcel), GSERROR_INVALID_ARGUMENTS);
    manager->damages_.clear();
    Rect rect = { 0, 0, 0, 0 };
    manager->damages_.emplace_back(rect);
    EXPECT_EQ(manager->WriteToMessageParcel(parcel), GSERROR_OK);
    TransactionInfo info;
    EXPECT_EQ(manager->ReadTransactionInfoFromMessageParcel(parcel, info), GSERROR_OK);
}