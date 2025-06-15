#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "transaction/transaction.h"
#include "mock_transaction.h"
#include "buffer_utils.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSTransactionManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    sptr<Mock::MockCallback> callback_;
    sptr<Mock::MockListener> listener_;
    sptr<RSTransactionManager> manager_;
    static void OnDeleteBufferFunc(uint32_t value);
};
class OnBufferAvailableTest : public IBufferConsumerListener {
public:
    void OnBufferAvailable() override {};
};
void RSTransactionManagerTest::SetUpTestCase() {}
void RSTransactionManagerTest::TearDownTestCase() {}
void RSTransactionManagerTest::SetUp()
{
    callback_ = new Mock::MockCallback();
    listener_ = new Mock::MockListener();
    manager_ = RSTransactionManager::Create(42, "test", 4, callback_, listener_);
    ASSERT_NE(manager_, nullptr);
}
void RSTransactionManagerTest::TearDown()
{
    manager_ = nullptr;
    listener_ = nullptr;
    callback_ = nullptr;
}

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
    EXPECT_EQ(nullptr, RSTransactionManager::Create(1, "n", 1, nullptr, listener_));
    EXPECT_EQ(nullptr, RSTransactionManager::Create(1, "n", 1, callback_, nullptr));
}

/**
 * @tc.name: GoBackground
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, GoBackgroundTest001, TestSize.Level1)
{
    EXPECT_CALL(*callback_, GoBackground(42)).Times(1);
    EXPECT_EQ(GSERROR_OK, manager_->GoBackground());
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
    EXPECT_EQ(GSERROR_INVALID_ARGUMENTS, manager_->QueueTransaction(config));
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
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<SyncFence> fence = new SyncFence(1000);  // assume valid
    std::vector<Rect> damages{{1,2,3,4}};
    sptr<Transaction> tx = sptr<Transaction>(new Transaction(buffer));
    RSTransactionConfig config;
    config.hasBuffer = true;
    config.transaction = tx;
    EXPECT_CALL(*listener_, OnBufferAvailable()).Times(1);
    ASSERT_EQ(GSERROR_INVALID_ARGUMENTS, manager_->QueueTransaction(config));
    config.hasBuffer = false;
    config.transaction = tx;
    ASSERT_EQ(GSERROR_INVALID_ARGUMENTS, manager_->QueueTransaction(config));
    config.hasBuffer = true;
    config.transaction = tx;
    tx->SetFence(fence);
    ASSERT_EQ(GSERROR_OK, manager_->QueueTransaction(config));

    ASSERT_TRUE(manager_->QueryIfBufferAvailable());
    sptr<SurfaceBuffer> outBuf;
    sptr<SyncFence> outFence;
    int64_t ts;
    std::vector<Rect> outDamages;
    EXPECT_EQ(GSERROR_OK, manager_->AcquireBuffer(outBuf, outFence, ts, outDamages));
    EXPECT_EQ(buffer->GetSeqNum(), outBuf->GetSeqNum());
    EXPECT_EQ(tx->GetUiTimestamp(), ts);

    // cache should contain sequence=7
    EXPECT_CALL(*callback_, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    ASSERT_EQ(GSERROR_OK, manager_->ReleaseBuffer(buffer, fence));
}
/**
 * @tc.name: LogAndTraceAllBufferInPendingTransactionQueueLocked001
 * @tc.desc: test
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, LogAndTraceAllBufferInPendingTransactionQueueLocked001, TestSize.Level1)
{
    manager_->LogAndTraceAllBufferInPendingTransactionQueueLocked();
    ASSERT_EQ(manager_->pendingTransactionQueue_.size(), 0);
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
    manager_->pendingTransactionQueue_.push_back(transaction);
    manager_->LogAndTraceAllBufferInPendingTransactionQueueLocked();
    ASSERT_EQ(manager_->pendingTransactionQueue_.size(), 1);
    manager_->pendingTransactionQueue_.erase(manager_->pendingTransactionQueue_.begin());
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
    EXPECT_EQ(GSERROR_NO_BUFFER, manager_->AcquireBuffer(returnValue, 123, false));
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
    EXPECT_EQ(GSERROR_NO_BUFFER, manager_->AcquireBuffer(returnValue, 0, false));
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
    transaction->SetAutoTimestamp(false);
    transaction->SetDesiredPresentTimestamp(10);
    manager_->pendingTransactionQueue_.push_back(transaction);
    EXPECT_EQ(GSERROR_NO_BUFFER_READY, manager_->AcquireBuffer(returnValue, 9, false));
    EXPECT_EQ(GSERROR_OK, manager_->AcquireBuffer(returnValue, 11, false));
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
    manager_->pendingTransactionQueue_.push_back(transaction);
    EXPECT_EQ(GSERROR_OK, manager_->AcquireBuffer(returnValue, 0, false));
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
    manager_->ReleaseDropBuffers(dropTest);
    EXPECT_EQ(dropTest.size(), 0);
    dropTest.push_back(1);
    EXPECT_EQ(dropTest.size(), 1);
    manager_->ReleaseDropBuffers(dropTest);
    EXPECT_CALL(*callback_, OnDropBuffers(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    manager_->ReleaseDropBuffers(dropTest);
    EXPECT_CALL(*callback_, OnDropBuffers(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    manager_->ReleaseDropBuffers(dropTest);
}
/**
 * @tc.name: SetDefaultWidthAndHeight001
 * @tc.desc: SetDefaultWidthAndHeight
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, SetDefaultWidthAndHeight001, TestSize.Level1)
{
    EXPECT_CALL(*callback_, SetDefaultWidthAndHeight(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    EXPECT_EQ(manager_->SetDefaultWidthAndHeight(8, 10), GSERROR_OK);
    EXPECT_CALL(*callback_, SetDefaultWidthAndHeight(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    EXPECT_EQ(manager_->SetDefaultWidthAndHeight(8, 10), GSERROR_INTERNAL);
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
    EXPECT_CALL(*callback_, OnSurfaceDump(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    manager_->Dump(result);
    EXPECT_NE(result.size(), 0);
    EXPECT_CALL(*callback_, OnSurfaceDump(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    manager_->Dump(result);
}
/**
 * @tc.name: AcquireBufferLocked001
 * @tc.desc: AcquireBufferLocked
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, AcquireBufferLocked001, TestSize.Level1)
{
    auto ret = manager_->AcquireBufferLocked();
    EXPECT_EQ(ret, nullptr);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager_->pendingTransactionQueue_.push_back(trans);
    ret = manager_->AcquireBufferLocked();
    EXPECT_EQ(ret, trans);
}
/**
 * @tc.name: QueryIfBufferAvailable001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, QueryIfBufferAvailable001, TestSize.Level1)
{
    auto ret = manager_->QueryIfBufferAvailable();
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
    manager_->OnTunnelHandleChange(nullptr);
    EXPECT_EQ(manager_->tunnelHandle_, nullptr);
    manager_->tunnelHandle_ = new SurfaceTunnelHandle();
    manager_->OnTunnelHandleChange(nullptr);
    sptr<SurfaceTunnelHandle> handle = new SurfaceTunnelHandle();
    manager_->OnTunnelHandleChange(handle);
    manager_->transactionListener_ = listener_;
    manager_->OnTunnelHandleChange(handle);
    manager_->tunnelHandle_ = nullptr;
    manager_->transactionListener_ = nullptr;
}
/**
 * @tc.name: OnGoBackground001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnGoBackground001, TestSize.Level1)
{
    manager_->transactionListener_ = listener_;
    manager_->OnGoBackground();
    EXPECT_NE(manager_->transactionListener_, nullptr);
    manager_->transactionListener_ = nullptr;
    manager_->OnGoBackground();
}
/**
 * @tc.name: OnTransformChange001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnTransformChange001, TestSize.Level1)
{
    manager_->transactionListener_ = listener_;
    manager_->OnTransformChange();
    EXPECT_NE(manager_->transactionListener_, nullptr);
    manager_->transactionListener_ = nullptr;
    manager_->OnTransformChange();
}

/**
 * @tc.name: OnCleanCache001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnCleanCache001, TestSize.Level1)
{
    manager_->transactionListener_ = listener_;
    manager_->OnCleanCache();
    EXPECT_NE(manager_->transactionListener_, nullptr);
    manager_->transactionListener_ = nullptr;
    manager_->OnCleanCache();
}
/**
 * @tc.name: OnDeleteBuffer001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, OnDeleteBuffer001, TestSize.Level1)
{
    EXPECT_EQ(manager_->onBufferDeleteForRSHardwareThread_, nullptr);
    manager_->OnDeleteBuffer(0, true);
    manager_->OnDeleteBuffer(0, false);
    manager_->onBufferDeleteForRSHardwareThread_ = OnDeleteBufferFunc;
    manager_->OnDeleteBuffer(0, true);
    manager_->onBufferDeleteForRSHardwareThread_ = nullptr;
}
/**
 * @tc.name: RegisterConsumerListener001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, RegisterConsumerListener001, TestSize.Level1)
{
    sptr<IBufferConsumerListener> listenerTmp = nullptr;
    EXPECT_EQ(manager_->RegisterConsumerListener(listenerTmp), GSERROR_INTERNAL);
    listenerTmp = new OnBufferAvailableTest();
    EXPECT_EQ(manager_->RegisterConsumerListener(listenerTmp), GSERROR_OK);
    manager_->transactionListener_ = nullptr;
}
/**
 * @tc.name: RegisterDeleteBufferListener001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, RegisterDeleteBufferListener001, TestSize.Level1)
{
    EXPECT_EQ(manager_->RegisterDeleteBufferListener(OnDeleteBufferFunc, true), GSERROR_OK);
    EXPECT_EQ(manager_->RegisterDeleteBufferListener(OnDeleteBufferFunc, false), GSERROR_OK);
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
    EXPECT_EQ(manager_->QueryMetaDataType(0, type), GSERROR_NO_ENTRY);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager_->transactionQueueCache_[100] = trans; // 100 : seq
    EXPECT_EQ(manager_->QueryMetaDataType(100, type), GSERROR_OK); // 100 : seq
    manager_->transactionQueueCache_.clear();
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
    EXPECT_EQ(manager_->GetMetaData(0, metaData), GSERROR_NO_ENTRY);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager_->transactionQueueCache_[100] = trans; // 100 : seq
    EXPECT_EQ(manager_->GetMetaData(100, metaData), GSERROR_OK); // 100 : seq
    manager_->transactionQueueCache_.clear();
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
    EXPECT_EQ(manager_->GetMetaDataSet(0, key, metaDataSet), GSERROR_NO_ENTRY);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    manager_->transactionQueueCache_[100] = trans; // 100 : seq
    EXPECT_EQ(manager_->GetMetaDataSet(100, key, metaDataSet), GSERROR_OK); // 100 : seq
    manager_->transactionQueueCache_.clear();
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
    EXPECT_EQ(manager_->UpdateTransactionConfig(config), GSERROR_OK);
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
    EXPECT_EQ(manager_->GetLastFlushedDesiredPresentTimeStamp(lastFlushedDesiredPresentTimeStamp), GSERROR_OK);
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
    EXPECT_EQ(manager_->GetBufferSupportFastCompose(bufferSupportFastCompose), GSERROR_OK);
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
    manager_->rotatingBufferNumber_ = 0;
    EXPECT_EQ(manager_->GetCycleBuffersNumber(cycleBuffersNumber), GSERROR_OK);
    manager_->rotatingBufferNumber_ = 1;
    EXPECT_EQ(manager_->GetCycleBuffersNumber(cycleBuffersNumber), GSERROR_OK);
}
/**
 * @tc.name: ReleaseBufferLocked001
 * @tc.desc: ReleaseBufferLocked
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReleaseBufferLocked001, TestSize.Level1)
{
    sptr<SyncFence> fence = new SyncFence(1000);
    EXPECT_CALL(*callback_, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    auto ret = manager_->ReleaseBufferLocked(1, fence);
    EXPECT_EQ(ret, GSERROR_INTERNAL);
    EXPECT_CALL(*callback_, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_OK));
    ret = manager_->ReleaseBufferLocked(1, fence);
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
    sptr<SyncFence> fence = new SyncFence(1000);
    sptr<SurfaceBuffer> buffer = nullptr;
    EXPECT_EQ(manager_->ReleaseBuffer(buffer, fence), GSERROR_INVALID_ARGUMENTS);
    buffer = OHOS::SurfaceBuffer::Create();
    EXPECT_EQ(manager_->ReleaseBuffer(buffer, fence), GSERROR_OK);
    EXPECT_CALL(*callback_, OnCompleted(testing::_)).WillOnce(testing::Return(GSERROR_INTERNAL));
    EXPECT_EQ(manager_->ReleaseBuffer(buffer, fence), GSERROR_INTERNAL);
}

/**
 * @tc.name: WriteToMessageParcel001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, WriteToMessageParcel001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    MessageParcel parcel;
    trans->buffer_ = nullptr;
    trans->fence_ = nullptr;
    EXPECT_EQ(trans->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    trans->fence_ = new SyncFence(1000);
    EXPECT_EQ(trans->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    trans->buffer_ = OHOS::SurfaceBuffer::Create();
    trans->fence_ = nullptr;
    EXPECT_EQ(trans->WriteToMessageParcel(parcel), GSERROR_INTERNAL);
    trans->buffer_ = OHOS::SurfaceBuffer::Create();
    trans->fence_ = new SyncFence(1000);
    EXPECT_EQ(trans->WriteToMessageParcel(parcel), GSERROR_NOT_INIT);
    for (uint32_t i = 0; i < SURFACE_PARCEL_SIZE_LIMIT + 1; i++) {
        Rect rect = { 0, 0, 0, 0 };
        trans->damages_.emplace_back(rect);
    }
    EXPECT_EQ(trans->WriteToMessageParcel(parcel), GSERROR_INVALID_ARGUMENTS);
    trans->damages_.clear();
    Rect rect = { 0, 0, 0, 0 };
    trans->damages_.emplace_back(rect);
    EXPECT_EQ(trans->WriteToMessageParcel(parcel), GSERROR_NOT_INIT);
    TransactionInfo info;
    EXPECT_EQ(trans->ReadTransactionInfoFromMessageParcel(parcel, info), GSERROR_INVALID_ARGUMENTS);
}
/**
 * @tc.name: ReadFromTransactionInfo001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReadFromTransactionInfo001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    const TransactionInfo info;
    EXPECT_EQ(trans->ReadFromTransactionInfo(info), GSERROR_OK);
}
/**
 * @tc.name: ReadTransactionInfoFromMessageParcel001
 * @tc.desc: QueryIfBufferAvailable
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReadTransactionInfoFromMessageParcel001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    MessageParcel parcel;
    TransactionInfo info;
    parcel.WriteUint32(SURFACE_PARCEL_SIZE_LIMIT + 1);
    EXPECT_EQ(trans->ReadTransactionInfoFromMessageParcel(parcel, info), GSERROR_INVALID_ARGUMENTS);
    parcel.WriteUint32(1);
    parcel.WriteInt32(0);
    parcel.WriteInt32(0);
    parcel.WriteInt32(0);
    parcel.WriteInt32(0);
    WriteSurfaceBufferImpl(parcel, buffer->GetSeqNum(), buffer);
    auto ret = trans->ReadTransactionInfoFromMessageParcel(parcel, info);
    EXPECT_EQ(ret, GSERROR_INVALID_ARGUMENTS);
}
/**
 * @tc.name: ReadFromMessageParcel001
 * @tc.desc: ReadFromMessageParcel
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReadFromMessageParcel001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    MessageParcel parcel;
    TransactionInfo info;
    parcel.WriteUint32(1);
    parcel.WriteInt32(1);
    parcel.WriteInt32(1);
    parcel.WriteInt32(1);
    parcel.WriteInt32(1);
    WriteSurfaceBufferImpl(parcel, buffer->GetSeqNum(), buffer);
    EXPECT_EQ(trans->ReadFromMessageParcel(parcel), nullptr);
    buffer->WriteBufferProperty(parcel);
    trans->ReadFromMessageParcel(parcel);
}
/**
 * @tc.name: ReadMetaDataFromMessageParcel001
 * @tc.desc: ReadMetaDataFromMessageParcel
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, ReadMetaDataFromMessageParcel001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    MessageParcel parcel;
    TransactionInfo info;
    parcel.WriteUint32(0);
    auto ret = trans->ReadMetaDataFromMessageParcel(parcel, info.hdrMetaDataType, info.metaData, info.metaDataKey,
        info.metaDataSet);
    EXPECT_EQ(ret, GSERROR_OK);
    parcel.WriteUint32(1);
    std::vector<GraphicHDRMetaData> metaData = {{GRAPHIC_MATAKEY_RED_PRIMARY_X, 1}};
    WriteHDRMetaData(parcel, metaData);
    parcel.WriteUint32(0);
    auto metaDataSet = std::vector<uint8_t>(5);
    WriteHDRMetaDataSet(parcel, metaDataSet);
    ret = trans->ReadMetaDataFromMessageParcel(parcel, info.hdrMetaDataType, info.metaData, info.metaDataKey,
        info.metaDataSet);
    EXPECT_EQ(ret, GSERROR_OK);
}
/**
 * @tc.name: WriteMetaDataToMessageParcel001
 * @tc.desc: WriteMetaDataToMessageParcel
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSTransactionManagerTest, WriteMetaDataToMessageParcel001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    sptr<Transaction> trans = sptr<Transaction>(new Transaction(buffer));
    MessageParcel parcel;
    TransactionInfo info;
    auto ret = trans->WriteMetaDataToMessageParcel(parcel, info.hdrMetaDataType, info.metaData, info.metaDataKey,
        info.metaDataSet);
    EXPECT_EQ(ret, GSERROR_OK);
}
}