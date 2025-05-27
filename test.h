/**
 * @tc.name: HandleTunnelLayerId001
 * @tc.desc: HandleTunnelLayerId001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSMainThreadTest, HandleTunnelLayerId001, TestSize.Level1)
{
    auto mainThread = RSMainThread::Instance();
    ASSERT_NE(mainThread, nullptr);
 
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(0, mainThread->context_);
    auto surfaceHandler = surfaceNode->surfaceHandler_;
    surfaceHandler = nullptr;
 
    mainThread->HandleTunnelLayerId(surfaceHandler, surfaceNode);
    EXPECT_EQ(surfaceNode->GetTunnelLayerId(), 0);
}
 
/**
 * @tc.name: HandleTunnelLayerId002
 * @tc.desc: HandleTunnelLayerId002
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSMainThreadTest, HandleTunnelLayerId002, TestSize.Level1)
{
    auto mainThread = RSMainThread::Instance();
    ASSERT_NE(mainThread, nullptr);
 
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(0, mainThread->context_);
    auto surfaceHandler = surfaceNode->surfaceHandler_;
    ASSERT_NE(surfaceHandler, nullptr);
    surfaceHandler->consumer_ = nullptr;
 
    EXPECT_EQ(surfaceHandler->sourceType_, 0);
 
    mainThread->HandleTunnelLayerId(surfaceHandler, surfaceNode);
    EXPECT_EQ(surfaceNode->GetTunnelLayerId(), 0);
}
 
/**
 * @tc.name: HandleTunnelLayerId003
 * @tc.desc: HandleTunnelLayerId003
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSMainThreadTest, HandleTunnelLayerId003, TestSize.Level1)
{
    auto mainThread = RSMainThread::Instance();
    ASSERT_NE(mainThread, nullptr);
 
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(0, mainThread->context_);
    auto surfaceHandler = surfaceNode->surfaceHandler_;
    ASSERT_NE(surfaceHandler, nullptr);
    auto consumer = surfaceHandler->GetConsumer();
    ASSERT_NE(consumer, nullptr);
 
    EXPECT_EQ(surfaceHandler->sourceType_, 0);
 
    mainThread->HandleTunnelLayerId(surfaceHandler, surfaceNode);
    EXPECT_EQ(surfaceNode->GetTunnelLayerId(), 0);
}
 
/**
 * @tc.name: HandleTunnelLayerId004
 * @tc.desc: HandleTunnelLayerId004
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSMainThreadTest, HandleTunnelLayerId004, TestSize.Level1)
{
    auto mainThread = RSMainThread::Instance();
    ASSERT_NE(mainThread, nullptr);
 
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(0, mainThread->context_);
    auto surfaceHandler = surfaceNode->surfaceHandler_;
    ASSERT_NE(surfaceHandler, nullptr);
    auto consumer = surfaceHandler->GetConsumer();
    ASSERT_NE(consumer, nullptr);
 
    EXPECT_EQ(surfaceHandler->sourceType_, 0);
 
    surfaceHandler->sourceType_ = 5;
    EXPECT_EQ(surfaceHandler->GetSourceType(), 5);
    mainThread->HandleTunnelLayerId(surfaceHandler, surfaceNode);
}

*************************

HandleTunnelLayerId(node);

void RSUniRenderVisitor::HandleTunnelLayerId(RSSurfaceRenderNode& node)
{
    if (!node.GetTunnelLayerId()) {
        return;
    }
    const auto nodeParams = static_cast<RSSurfaceRenderParams*>(node.GetStagingRenderParams().get());
    if (nodeParams == nullptr) {
        return;
    }
    nodeParams->SetTunnelLayerId(node.GetTunnelLayerId());
    RS_TRACE_NAME_FMT("%s lpp surfaceid:%llu, nodeid:%llu", __func__, node.GetTunnelLayerId(), node.GetId());
}

*****************************

HandleTunnelLayerId(surfaceHandler, surfaceNode);

HandleTunnelLayerId(surfaceHandler, surfaceNode);

void RSMainThread::HandleTunnelLayerId(const std::shared_ptr<RSSurfaceHandler>& surfaceHandler,
    const std::shared_ptr<RSSurfaceRenderNode>& surfaceNode)
{
    if (surfaceHandler == nullptr || surfaceNode == nullptr) {
        return;
    }
    auto consumer = surfaceHandler->GetConsumer();
    if (consumer == nullptr) {
        return;
    }
    if (surfaceHandler->GetSourceType() ==
        static_cast<uint32_t>(OHSurfaceSource::OH_SURFACE_SOURCE_LOWPOWERVIDEO)) {
        surfaceNode->SetTunnelLayerId(consumer->GetUniqueId());
        RS_TRACE_NAME_FMT("%s lpp surfaceid=%" PRIu64 "", __func__, surfaceNode->GetTunnelLayerId());
    }
}