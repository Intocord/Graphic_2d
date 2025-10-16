/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "common/rs_obj_abs_geometry.h"
#include "property/rs_point_light_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSPointLightManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSPointLightManagerTest::SetUpTestCase() {}
void RSPointLightManagerTest::TearDownTestCase() {}
void RSPointLightManagerTest::SetUp() {}
void RSPointLightManagerTest::TearDown() {}

/**
 * @tc.name: Instance001
 * @tc.desc: test results of Instance
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, Instance001, TestSize.Level1)
{
    RSPointLightManager::Instance(0);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: RegisterLightSource001
 * @tc.desc: test results of RegisterLightSource
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, RegisterLightSource001, TestSize.Level1)
{
    auto renderNode = std::make_shared<RSRenderNode>(0);
    RSPointLightManager::Instance(0)->RegisterLightSource(renderNode);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: RegisterLightSource002
 * @tc.desc: test results of RegisterLightSource
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, RegisterLightSource002, TestSize.Level1)
{
    auto instance = RSPointLightManager::Instance();
    std::shared_ptr<RSRenderNode> renderNode = nullptr;
    instance->lightSourceNodeMap_.clear();
    instance->RegisterLightSource(renderNode);
    EXPECT_TRUE(instance->lightSourceNodeMap_.empty());
}

/**
 * @tc.name: RegisterIlluminated001
 * @tc.desc: test results of RegisterIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, RegisterIlluminated001, TestSize.Level1)
{
    auto renderNode = std::make_shared<RSRenderNode>(1);
    RSPointLightManager::Instance(0)->RegisterIlluminated(renderNode);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: RegisterIlluminated002
 * @tc.desc: test results of RegisterIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, RegisterIlluminated002, TestSize.Level1)
{
    auto instance = RSPointLightManager::Instance();
    std::shared_ptr<RSRenderNode> renderNode = nullptr;
    instance->illuminatedNodeMap_.clear();
    instance->RegisterIlluminated(renderNode);
    EXPECT_TRUE(instance->illuminatedNodeMap_.empty());
}

/**
 * @tc.name: UnRegisterLightSource001
 * @tc.desc: test results of UnRegisterLightSource
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, UnRegisterLightSource001, TestSize.Level1)
{
    auto renderNode = std::make_shared<RSRenderNode>(1);
    RSPointLightManager::Instance(0)->UnRegisterLightSource(renderNode);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: UnRegisterLightSource002
 * @tc.desc: test results of UnRegisterLightSource
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, UnRegisterLightSource002, TestSize.Level1)
{
    auto instance = RSPointLightManager::Instance();
    std::shared_ptr<RSRenderNode> renderNode = nullptr;
    instance->lightSourceNodeMap_.clear();
    instance->UnRegisterLightSource(renderNode);
    EXPECT_TRUE(instance->lightSourceNodeMap_.empty());
}

/**
 * @tc.name: UnRegisterIlluminated001
 * @tc.desc: test results of UnRegisterIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, UnRegisterIlluminated001, TestSize.Level1)
{
    auto renderNode = std::make_shared<RSRenderNode>(1);
    RSPointLightManager::Instance(0)->UnRegisterIlluminated(renderNode);
    EXPECT_TRUE(true);
}


/**
 * @tc.name: UnRegisterIlluminated002
 * @tc.desc: test results of UnRegisterIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, UnRegisterIlluminated002, TestSize.Level1)
{
    auto instance = RSPointLightManager::Instance();
    std::shared_ptr<RSRenderNode> renderNode = nullptr;
    instance->UnRegisterIlluminated(renderNode);
    EXPECT_TRUE(instance->illuminatedNodeMap_.empty());
}

/**
 * @tc.name: AddDirtyLightSource001
 * @tc.desc: test results of AddDirtyLightSource
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, AddDirtyLightSource001, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> sharedRenderNode = std::make_shared<RSRenderNode>(1);
    std::weak_ptr<RSRenderNode> renderNode = sharedRenderNode;
    RSPointLightManager::Instance(0)->AddDirtyLightSource(renderNode);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AddDirtyIlluminated001
 * @tc.desc: test results of AddDirtyIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, AddDirtyIlluminated001, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> sharedRenderNode = std::make_shared<RSRenderNode>(1);
    std::weak_ptr<RSRenderNode> renderNode = sharedRenderNode;
    RSPointLightManager::Instance(0)->AddDirtyIlluminated(renderNode);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ClearDirtyList001
 * @tc.desc: test results of ClearDirtyList
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, ClearDirtyList001, TestSize.Level1)
{
    RSPointLightManager::Instance(0)->ClearDirtyList();
    EXPECT_TRUE(true);
}

/**
 * @tc.name: PrepareLight001
 * @tc.desc: test results of PrepareLight
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, PrepareLight001, TestSize.Level1)
{
    RSPointLightManager::Instance(0)->PrepareLight();

    std::shared_ptr<RSRenderNode> rsRenderNode = std::make_shared<RSRenderNode>(0);

    RSPointLightManager::Instance(0)->RegisterLightSource(rsRenderNode);
    RSPointLightManager::Instance(0)->PrepareLight();

    RSPointLightManager::Instance(0)->RegisterIlluminated(rsRenderNode);
    RSPointLightManager::Instance(0)->PrepareLight();

    NodeId id = 1;
    RSRenderNode node(id);
    RSPointLightManager::Instance(0)->AddDirtyIlluminated(node.weak_from_this());
    RSPointLightManager::Instance(0)->PrepareLight();

    RSPointLightManager::Instance(0)->AddDirtyLightSource(node.weak_from_this());
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(!RSPointLightManager::Instance(0)->illuminatedNodeMap_.empty());
}

/**
 * @tc.name: PrepareLight002
 * @tc.desc: test results of PrepareLight
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, PrepareLight002, TestSize.Level1)
{
    std::unordered_map<NodeId, std::weak_ptr<RSRenderNode>> map;
    std::vector<std::weak_ptr<RSRenderNode>> dirtyList;
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(true);

    std::shared_ptr<RSRenderNode> sharedRenderNode = std::make_shared<RSRenderNode>(1);
    map[1] = sharedRenderNode;
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(true);

    std::shared_ptr<RSRenderNode> renderNode = std::make_shared<RSRenderNode>(1);
    dirtyList.push_back(renderNode);
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: PrepareLight003
 * @tc.desc: test results of PrepareLight
 * @tc.type: FUNC
 * @tc.require: issueI9RBVH
 */
HWTEST_F(RSPointLightManagerTest, PrepareLight003, TestSize.Level1)
{
    RSPointLightManager::Instance(0)->illuminatedNodeMap_.clear();
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(RSPointLightManager::Instance(0)->illuminatedNodeMap_.empty());

    std::shared_ptr<RSRenderNode> sharedRenderNode = std::make_shared<RSRenderNode>(0);
    RSPointLightManager::Instance(0)->lightSourceNodeMap_[0] = sharedRenderNode;
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(!RSPointLightManager::Instance(0)->lightSourceNodeMap_.empty());

    RSPointLightManager::Instance(0)->illuminatedNodeMap_.clear();
    RSPointLightManager::Instance(0)->lightSourceNodeMap_.clear();
    RSPointLightManager::Instance(0)->lightSourceNodeMap_[0] = sharedRenderNode;
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(!RSPointLightManager::Instance(0)->lightSourceNodeMap_.empty());

    RSPointLightManager::Instance(0)->illuminatedNodeMap_.clear();
    RSPointLightManager::Instance(0)->lightSourceNodeMap_.clear();
    RSPointLightManager::Instance(0)->lightSourceNodeMap_[0] = sharedRenderNode;
    RSPointLightManager::Instance(0)->illuminatedNodeMap_[0] = sharedRenderNode;
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(!RSPointLightManager::Instance(0)->illuminatedNodeMap_.empty());

    RSPointLightManager::Instance(0)->dirtyLightSourceList_.push_back(sharedRenderNode);
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(RSPointLightManager::Instance(0)->dirtyLightSourceList_.empty());

<<<<<<< HEAD
    instance->dirtyIlluminatedList_.push_back(sharedRenderNode);
    sharedRenderNode->GetMutableRenderProperties().GetEffect().illuminatedPtr_ = std::make_shared<RSIlluminated>();
    instance->PrepareLight();
    EXPECT_TRUE(instance->dirtyIlluminatedList_.empty());
=======
    RSPointLightManager::Instance(0)->dirtyIlluminatedList_.push_back(sharedRenderNode);
    sharedRenderNode->GetMutableRenderProperties().illuminatedPtr_ = std::make_shared<RSIlluminated>();
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(RSPointLightManager::Instance(0)->dirtyIlluminatedList_.empty());
>>>>>>> ca25e5ef0f (Multi-screen total)

    sharedRenderNode = nullptr;
    RSPointLightManager::Instance(0)->dirtyIlluminatedList_.clear();
    RSPointLightManager::Instance(0)->dirtyIlluminatedList_.push_back(sharedRenderNode);
    RSPointLightManager::Instance(0)->PrepareLight();
    EXPECT_TRUE(RSPointLightManager::Instance(0)->dirtyIlluminatedList_.empty());
}

/**
 * @tc.name: PrepareLight004
 * @tc.desc: test results of PrepareLight
 * @tc.type: FUNC
 * @tc.require: issueI9RBVH
 */
HWTEST_F(RSPointLightManagerTest, PrepareLight004, TestSize.Level1)
{
    std::unordered_map<NodeId, std::weak_ptr<RSRenderNode>> map;
    std::vector<std::weak_ptr<RSRenderNode>> dirtyList;
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(map.empty());

    std::shared_ptr<RSRenderNode> sharedRenderNode = std::make_shared<RSRenderNode>(0);
    map[0] = sharedRenderNode;
    std::shared_ptr<RSRenderNode> renderNode = std::make_shared<RSRenderNode>(1);
    dirtyList.push_back(renderNode);
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(!map.empty());

    map.clear();
    dirtyList.clear();
    sharedRenderNode->isOnTheTree_ = true;
    map[0] = sharedRenderNode;
    renderNode->isOnTheTree_ = true;
    dirtyList.push_back(renderNode);
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(!map.empty());

    sharedRenderNode = nullptr;
    map.clear();
    dirtyList.clear();
    map[0] = sharedRenderNode;
    dirtyList.push_back(renderNode);
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(map.empty());

    sharedRenderNode = std::make_shared<RSRenderNode>(0);
    renderNode = nullptr;
    map.clear();
    dirtyList.clear();
    map[0] = sharedRenderNode;
    dirtyList.push_back(renderNode);
    RSPointLightManager::Instance(0)->PrepareLight(map, dirtyList, true);
    EXPECT_TRUE(!map.empty());
}

/**
 * @tc.name: CheckIlluminated001
 * @tc.desc: test results of CheckIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, CheckIlluminated001, TestSize.Level1)
{
    auto lightSourceNode = std::make_shared<RSRenderNode>(1);
    auto illuminatedNode = std::make_shared<RSRenderNode>(1);
    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_0);
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(true);

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_90);
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(true);

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_0);
    illuminatedNode->GetMutableRenderProperties().SetBounds({0, 0, 10, 10});
<<<<<<< HEAD
    lightSourceNode->GetMutableRenderProperties().GetEffect().lightSourcePtr_ = std::make_shared<RSLightSource>();
    instance->CheckIlluminated(lightSourceNode, illuminatedNode);
=======
    lightSourceNode->GetMutableRenderProperties().lightSourcePtr_ = std::make_shared<RSLightSource>();
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
>>>>>>> ca25e5ef0f (Multi-screen total)
    EXPECT_TRUE(true);
    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_90);
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(true);
    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_180);
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(true);
    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_270);
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: CheckIlluminated002
 * @tc.desc: test results of CheckIlluminated
 * @tc.type: FUNC
 * @tc.require: issueI9RBVH
 */
HWTEST_F(RSPointLightManagerTest, CheckIlluminated002, TestSize.Level1)
{
    auto lightSourceNode = std::make_shared<RSRenderNode>(0);
    auto illuminatedNode = std::make_shared<RSRenderNode>(0);
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);

    illuminatedNode->GetMutableRenderProperties().boundsGeo_->width_ = 1.f;
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);

    illuminatedNode->GetMutableRenderProperties().boundsGeo_->height_ = 1.f;
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);

<<<<<<< HEAD
    illuminatedNode->GetMutableRenderProperties().GetEffect().lightSourcePtr_ = std::make_shared<RSLightSource>();
    instance->CheckIlluminated(lightSourceNode, illuminatedNode);
=======
    illuminatedNode->GetMutableRenderProperties().lightSourcePtr_ = std::make_shared<RSLightSource>();
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
>>>>>>> ca25e5ef0f (Multi-screen total)
    EXPECT_TRUE(lightSourceNode != nullptr);

    RSPointLightManager::Instance(0)->screenRotation_ = ScreenRotation::ROTATION_0;
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);

    RSPointLightManager::Instance(0)->screenRotation_ = ScreenRotation::ROTATION_180;
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);

    RSPointLightManager::Instance(0)->screenRotation_ = ScreenRotation::ROTATION_90;
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);

    RSPointLightManager::Instance(0)->screenRotation_ = ScreenRotation::ROTATION_270;
    RSPointLightManager::Instance(0)->CheckIlluminated(lightSourceNode, illuminatedNode);
    EXPECT_TRUE(lightSourceNode != nullptr);
}

/**
 * @tc.name: CalculateLightPosForIlluminated001
 * @tc.desc: test results of CalculateLightPosForIlluminated
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSPointLightManagerTest, CalculateLightPosForIlluminated001, TestSize.Level1)
{
    std::shared_ptr<RSLightSource> lightSourcePtr = std::make_shared<RSLightSource>();
    lightSourcePtr->SetAbsLightPosition({ 20, 20, 20, 20 });

    std::shared_ptr<RSObjAbsGeometry> illuminatedGeoPtr = std::make_shared<RSObjAbsGeometry>();

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_0);
    auto pos = RSPointLightManager::Instance(0)->CalculateLightPosForIlluminated(*lightSourcePtr, illuminatedGeoPtr->GetAbsRect());
    EXPECT_EQ(pos.x_, 20);
    EXPECT_EQ(pos.y_, 20);

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_90);
    pos = RSPointLightManager::Instance(0)->CalculateLightPosForIlluminated(*lightSourcePtr, illuminatedGeoPtr->GetAbsRect());
    EXPECT_EQ(pos.x_, -20);
    EXPECT_EQ(pos.y_, 20);

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_180);
    pos = RSPointLightManager::Instance(0)->CalculateLightPosForIlluminated(*lightSourcePtr, illuminatedGeoPtr->GetAbsRect());
    EXPECT_EQ(pos.x_, -20);
    EXPECT_EQ(pos.y_, -20);

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::ROTATION_270);
    pos = RSPointLightManager::Instance(0)->CalculateLightPosForIlluminated(*lightSourcePtr, illuminatedGeoPtr->GetAbsRect());
    EXPECT_EQ(pos.x_, 20);
    EXPECT_EQ(pos.y_, -20);

    RSPointLightManager::Instance(0)->SetScreenRotation(ScreenRotation::INVALID_SCREEN_ROTATION);
    pos = RSPointLightManager::Instance(0)->CalculateLightPosForIlluminated(*lightSourcePtr, illuminatedGeoPtr->GetAbsRect());
    EXPECT_EQ(pos.x_, 0);
    EXPECT_EQ(pos.y_, 0);
}
} // namespace Rosen
} // namespace OHOS