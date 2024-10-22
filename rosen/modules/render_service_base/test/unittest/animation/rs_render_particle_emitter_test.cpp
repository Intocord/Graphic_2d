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

#include <vector>

#include "gtest/gtest.h"

#include "animation/rs_render_particle_animation.h"
#include "animation/rs_render_particle_emitter.h"
#include "common/rs_vector2.h"
#include "modifier/rs_render_property.h"
#include "pipeline/rs_canvas_render_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSRenderParticleEmitterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetEmitConfig();
    void SetColor();
    void SetOpacity();
    void SetUp() override;
    void TearDown() override;
    static constexpr uint64_t ANIMATION_ID = 12345;
    static constexpr uint64_t PROPERTY_ID = 54321;
    EmitterConfig emitterConfig_;
    ParticleVelocity velocity_;
    RenderParticleAcceleration acceleration_;
    RenderParticleColorParaType color_;
    RenderParticleParaType<float> opacity_;
    RenderParticleParaType<float> scale_;
    RenderParticleParaType<float> spin_;
    std::shared_ptr<ParticleRenderParams> params;
    std::shared_ptr<RSRenderParticleEmitter> particleEmitter;
};

void RSRenderParticleEmitterTest::SetUpTestCase() {}
void RSRenderParticleEmitterTest::TearDownTestCase() {}
void RSRenderParticleEmitterTest::SetEmitConfig()
{
    int emitRate = 20;
    ShapeType emitShape = ShapeType::RECT;
    Vector2f position = Vector2f(0.f, 0.f);
    Vector2f emitSize = Vector2f(10.f, 10.f);
    int particleCount = 20;
    Range<int64_t> lifeTime = Range<int64_t>(3000, 3000); // 3000 is lifeTime.
    ParticleType type = ParticleType::POINTS;
    float radius = 1;
    std::shared_ptr<RSImage> image;
    Vector2f imageSize = Vector2f(1.f, 1.f);
    emitterConfig_ =
        EmitterConfig(emitRate, emitShape, position, emitSize, particleCount, lifeTime, type, radius, image, imageSize);
}

void RSRenderParticleEmitterTest::SetColor()
{
    Color start = RSColor(200, 0, 0, 100);
    Color end = RSColor(255, 255, 255, 255);
    Range<Color> colorVal = Range<Color>(start, end);
    DistributionType distribution = DistributionType::UNIFORM;
    ParticleUpdator colorUpdator = ParticleUpdator::RANDOM;
    Range<float> redRandom = Range<float>(0.1f, 1.f);
    Range<float> greenRandom = Range<float>(0.1f, 1.f);
    Range<float> blueRandom = Range<float>(0.1f, 1.f);
    Range<float> alphaRandom = Range<float>(0.1f, 1.f);
    std::vector<std::shared_ptr<ChangeInOverLife<Color>>> colorChangeOverLife = {};
    color_ = RenderParticleColorParaType(
        colorVal, distribution, colorUpdator, redRandom, greenRandom, blueRandom, alphaRandom, colorChangeOverLife);
}

void RSRenderParticleEmitterTest::SetOpacity()
{
    Range<float> opacityVal = Range<float>(0.5, 1);
    ParticleUpdator opacityUpdator = ParticleUpdator::CURVE;
    Range<float> opacityRandom;
    float fromValue = 0.1f;
    float toValue = 1.f;
    int startMillis = 0;
    int endMillis = 3000;
    std::shared_ptr<RSInterpolator> interpolator = nullptr;
    auto change1 = std::make_shared<ChangeInOverLife<float>>(fromValue, toValue, startMillis, endMillis, interpolator);
    auto change2 =
        std::make_shared<ChangeInOverLife<float>>(toValue, fromValue, endMillis + 4000, endMillis + 7000, interpolator);
    std::vector<std::shared_ptr<ChangeInOverLife<float>>> opacityChangeOverLife;
    opacityChangeOverLife.push_back(change1);
    opacityChangeOverLife.push_back(change2);
    opacity_ = RenderParticleParaType(opacityVal, opacityUpdator, opacityRandom, opacityChangeOverLife);
}

void RSRenderParticleEmitterTest::SetUp()
{
    SetEmitConfig();
    SetColor();
    SetOpacity();
    Range<float> scaleVal = Range<float>(0.5, 1);
    ParticleUpdator randomUpdator = ParticleUpdator::RANDOM;
    Range<float> scaleRandom = Range<float>(0.1f, 1.f);
    std::vector<std::shared_ptr<ChangeInOverLife<float>>> scaleChangeOverLife;
    scale_ = RenderParticleParaType(scaleVal, randomUpdator, scaleRandom, scaleChangeOverLife);
    Range<float> spinRandom = Range<float>(1.f, 0.f);
    spin_ = RenderParticleParaType(scaleVal, randomUpdator, spinRandom, scaleChangeOverLife);
    params = std::make_shared<ParticleRenderParams>(
        emitterConfig_, velocity_, acceleration_, color_, opacity_, scale_, spin_);
    particleEmitter = std::make_shared<RSRenderParticleEmitter>(params);
}
void RSRenderParticleEmitterTest::TearDown() {}

/**
 * @tc.name: PreEmit001
 * @tc.desc: Verify the PreEmit
 * @tc.type:FUNC
*/
HWTEST_F(RSRenderParticleEmitterTest, PreEmit001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit001 start";
    particleEmitter->PreEmit();
    ASSERT_TRUE(particleEmitter != nullptr);
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == false);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit001 end";
}

/**
 * @tc.name: PreEmit002
 * @tc.desc: Verify the PreEmit when particleEmitter->particleParams_ == nullptr
 * @tc.type:FUNC
*/
HWTEST_F(RSRenderParticleEmitterTest, PreEmit002, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit002 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_ = nullptr;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit002 end";
}

/**
 * @tc.name: PreEmit003
 * @tc.desc: Verify the PreEmit
 * @tc.type:FUNC
*/
HWTEST_F(RSRenderParticleEmitterTest, PreEmit003, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit003 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->opacity_.updator_ = ParticleUpdator::NONE;
    particleEmitter->particleParams_->opacity_.val_.end_ = 0.f;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit003 end";
}

/**
 * @tc.name: PreEmit004
 * @tc.desc: Verify the PreEmit
 * @tc.type:FUNC
*/
HWTEST_F(RSRenderParticleEmitterTest, PreEmit004, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit004 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->opacity_.updator_ = ParticleUpdator::RANDOM;
    particleEmitter->particleParams_->opacity_.val_.end_ = 0.f;
    particleEmitter->particleParams_->opacity_.random_.end_ = 0.f;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit004 end";
}

/**
 * @tc.name: PreEmit005
 * @tc.desc: Verify the PreEmit when scaleUpdater == ParticleUpdator::NONE && particleParams_->GetScaleEndValue() <= 0.f
 * @tc.type:FUNC
*/
HWTEST_F(RSRenderParticleEmitterTest, PreEmit005, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit005 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->scale_.updator_ = ParticleUpdator::NONE;
    particleEmitter->particleParams_->scale_.val_.end_ = 0.f;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit005 end";
}

/**
 * @tc.name: PreEmit006
 * @tc.desc: Verify the PreEmit
 * @tc.type:FUNC
*/
HWTEST_F(RSRenderParticleEmitterTest, PreEmit006, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit006 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->scale_.updator_ = ParticleUpdator::RANDOM;
    particleEmitter->particleParams_->scale_.val_.end_ = 0.f;
    particleEmitter->particleParams_->scale_.random_.end_ = 0.f;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit006 end";
}

/**
 * @tc.name: PreEmit007
 * @tc.desc: Verify the PreEmit when particleType == ParticleType::IMAGES && particleImage == nullptr
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderParticleEmitterTest, PreEmit007, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit007 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->emitterConfig_.type_ = ParticleType::IMAGES;
    particleEmitter->particleParams_->emitterConfig_.image_ = nullptr;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit007 end";
}

/**
 * @tc.name: PreEmit008
 * @tc.desc: Verify the PreEmit when particleType == ParticleType::POINTS && radius <= 0.f
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderParticleEmitterTest, PreEmit008, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit008 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->emitterConfig_.type_ = ParticleType::POINTS;
    particleEmitter->particleParams_->emitterConfig_.radius_ = 0.f;
    particleEmitter->PreEmit();
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest PreEmit008 end";
}

/**
 * @tc.name: EmitParticle001
 * @tc.desc: Verify the EmitParticle
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderParticleEmitterTest, EmitParticle001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle001 start";
    particleEmitter->EmitParticle(NS_TO_S);
    ASSERT_TRUE(particleEmitter != nullptr);
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == false);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle001 end";
}

/**
 * @tc.name: EmitParticle002
 * @tc.desc: Verify the EmitParticle when particleEmitter->particleParams_->opacity_.updator_ == NONE
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderParticleEmitterTest, EmitParticle002, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle002 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    ASSERT_TRUE(particleEmitter->particleParams_ != nullptr);
    particleEmitter->particleParams_->opacity_.updator_ = ParticleUpdator::NONE;
    particleEmitter->EmitParticle(NS_TO_S);
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == false);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle002 end";
}

/**
 * @tc.name: EmitParticle003
 * @tc.desc: Verify the EmitParticle when particleEmitter->particleParams_ == nullptr
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderParticleEmitterTest, EmitParticle003, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle003 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    particleEmitter->particleParams_ = nullptr;
    particleEmitter->EmitParticle(NS_TO_S);
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle003 end";
}

/**
 * @tc.name: EmitParticle004
 * @tc.desc: Verify the EmitParticle when maxParticle <= 0
 * @tc.type:FUNC
 */
HWTEST_F(RSRenderParticleEmitterTest, EmitParticle004, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle004 start";
    ASSERT_TRUE(particleEmitter != nullptr);
    particleEmitter->particleParams_->emitterConfig_.particleCount_ = 0.f;
    particleEmitter->EmitParticle(NS_TO_S);
    bool isFinish = particleEmitter->IsEmitterFinish();
    EXPECT_TRUE(isFinish == true);
    GTEST_LOG_(INFO) << "RSRenderParticleEmitterTest EmitParticle004 end";
}

} // namespace Rosen
} // namespace OHOS
