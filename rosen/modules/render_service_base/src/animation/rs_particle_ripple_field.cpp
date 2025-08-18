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

#include "animation/rs_particle_ripple_field.h"
#include <algorithm>
#include <cmath>

namespace OHOS {
namespace Rosen {

constexpr float EPSILON = 1e-6f;
constexpr float GAUSSIAN_SIGMA_FACTOR = 4.0f;
constexpr float GAUSSIAN_COEFFICIENT = 2.0f;

Vector2f ParticleRippleField::ApplyRippleField(const Vector2f& particlePos, float deltaTime)
{
    if (!isActive_ || ROSEN_EQ(deltaTime, 0.0f)) {
        return {0.0f, 0.0f};
    }
    
    UpdateRipple(deltaTime);
    
    Vector2f toParticle = particlePos - center_;
    float distance = 0.0f;
    
    if (waveShape_ == RippleWaveShape::ELLIPTICAL) {
        distance = CalculateDistanceForEllipse(particlePos);
    } else {
        distance = toParticle.GetLength();
    }
    
    if (ROSEN_EQ(distance, 0.0f)) {
        return {0.0f, 0.0f};
    }
    
    float innerRadius = currentRadius_ - waveWidth_ / 2.0f;
    float outerRadius = currentRadius_ + waveWidth_ / 2.0f;
    
    if (distance < innerRadius || distance > outerRadius) {
        return {0.0f, 0.0f};
    }
    
    Vector2f direction = toParticle.Normalized();
    
    float force = CalculateForceStrength(distance);
    
    return direction * force;
}

void ParticleRippleField::UpdateRipple(float deltaTime)
{
    if (!isActive_) {
        return;
    }
    
    lifeTime_ += deltaTime;
    currentRadius_ = waveSpeed_ * lifeTime_;
    
    if (currentRadius_ > maxRadius_) {
        isActive_ = false;
        currentRadius_ = maxRadius_;
    }
}

float ParticleRippleField::CalculateForceStrength(float distance)
{
    if (!isActive_ || ROSEN_EQ(strength_, 0.0f)) {
        return 0.0f;
    }
    
    float baseStrength = strength_;
    
    float distanceFactor = 1.0f;
    if (!ROSEN_EQ(maxRadius_, 0.0f) && damping_ > 0.0f) {
        distanceFactor = 1.0f - (currentRadius_ / maxRadius_) * damping_;
        distanceFactor = std::max(0.0f, distanceFactor);
    }
    
    float waveCenter = currentRadius_;
    float deviation = distance - waveCenter;
    float sigma = waveWidth_ / GAUSSIAN_SIGMA_FACTOR;
    float gaussian = 1.0f;
    
    if (!ROSEN_EQ(sigma, 0.0f)) {
        float exponent = -(deviation * deviation) / (GAUSSIAN_COEFFICIENT * sigma * sigma);
        gaussian = std::exp(exponent);
    }
    
    float fadeFactor = 1.0f;
    
    if (fadeInTime_ > 0.0f && lifeTime_ < fadeInTime_) {
        fadeFactor = lifeTime_ / fadeInTime_;
    } else if (fadeOutTime_ > 0.0f && !ROSEN_EQ(waveSpeed_, 0.0f)) {
        float fadeOutRadius = maxRadius_ - fadeOutTime_ * waveSpeed_;
        if (currentRadius_ > fadeOutRadius) {
            float remainingDistance = maxRadius_ - currentRadius_;
            float fadeOutDistance = fadeOutTime_ * waveSpeed_;
            if (!ROSEN_EQ(fadeOutDistance, 0.0f)) {
                fadeFactor = remainingDistance / fadeOutDistance;
                fadeFactor = std::max(0.0f, std::min(1.0f, fadeFactor));
            }
        }
    }
    
    return baseStrength * distanceFactor * gaussian * fadeFactor;
}

void ParticleRippleField::Reset()
{
    currentRadius_ = 0.0f;
    lifeTime_ = 0.0f;
    isActive_ = true;
}

void ParticleRippleField::Trigger(const Vector2f& center)
{
    center_ = center;
    Reset();
}

float ParticleRippleField::CalculateDistanceForEllipse(const Vector2f& particlePos)
{
    if (ROSEN_EQ(ellipseRatio_.x_, 0.0f) || ROSEN_EQ(ellipseRatio_.y_, 0.0f)) {
        return 0.0f;
    }
    
    Vector2f diff = particlePos - center_;
    
    float normalizedX = diff.x_ / ellipseRatio_.x_;
    float normalizedY = diff.y_ / ellipseRatio_.y_;
    
    return std::sqrt(normalizedX * normalizedX + normalizedY * normalizedY);
}

void ParticleRippleField::Dump(std::string& out) const
{
    out += "ParticleRippleField[";
    out += "center:(" + std::to_string(center_.x_) + "," + std::to_string(center_.y_) + ")";
    out += " radius:" + std::to_string(currentRadius_);
    out += " speed:" + std::to_string(waveSpeed_);
    out += " width:" + std::to_string(waveWidth_);
    out += " strength:" + std::to_string(strength_);
    out += " damping:" + std::to_string(damping_);
    out += " maxRadius:" + std::to_string(maxRadius_);
    out += " lifeTime:" + std::to_string(lifeTime_);
    out += " active:" + std::to_string(isActive_);
    out += " fadeIn:" + std::to_string(fadeInTime_);
    out += " fadeOut:" + std::to_string(fadeOutTime_);
    out += " shape:" + std::to_string(static_cast<uint32_t>(waveShape_));
    out += " ellipseRatio:(" + std::to_string(ellipseRatio_.x_) + "," + std::to_string(ellipseRatio_.y_) + ")";
    out += "]";
}

void ParticleRippleFields::Dump(std::string& out) const
{
    out += "ParticleRippleFields[";
    bool first = true;
    for (const auto& field : rippleFields_) {
        if (field) {
            if (!first) {
                out += " ";
            }
            field->Dump(out);
            first = false;
        }
    }
    out += "]";
}

} // namespace Rosen
} // namespace OHOS