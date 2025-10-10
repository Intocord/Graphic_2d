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
constexpr float PI = 3.14159265358979323846f;

Vector2f ParticleRippleField::ApplyRippleField(const Vector2f& particlePos, float deltaTime)
{
    if (!isActive_ || ROSEN_EQ(deltaTime, 0.0f)) {
        return {0.0f, 0.0f};
    }

    // Check if particle is in the region (if region is defined)
    if (hasRegion_ && !IsPointInRegion(particlePos)) {
        return {0.0f, 0.0f};
    }

    UpdateRipple(deltaTime);

    Vector2f toParticle = particlePos - center_;
    float distance = toParticle.GetLength();

    if (ROSEN_EQ(distance, 0.0f)) {
        return {0.0f, 0.0f};
    }

    Vector2f direction = toParticle.Normalized();
    float force = CalculateForceStrength(distance);

    // Apply region effect if region is defined
    if (hasRegion_) {
        force *= CalculateRegionEffect(particlePos);
    }

    return direction * force;
}

void ParticleRippleField::UpdateRipple(float deltaTime)
{
    if (!isActive_) {
        return;
    }

    lifeTime_ += deltaTime;

    // Calculate k = 2π/λ and ω = c*k
    float waveNumber = (2.0f * PI) / wavelength_;
    float angularFreq = waveSpeed_ * waveNumber;

    // Update phase: φ = ωt
    currentPhase_ = angularFreq * lifeTime_;
}

float ParticleRippleField::CalculateForceStrength(float distance)
{
    if (!isActive_ || ROSEN_EQ(amplitude_, 0.0f)) {
        return 0.0f;
    }

    // Calculate k = 2π/λ
    float waveNumber = (2.0f * PI) / wavelength_;

    // Wave equation: A * e^(-at) * sin(kx - ωt)
    // where φ = ωt (current phase), so: A * e^(-at) * sin(kx - φ)
    float phase = waveNumber * distance - currentPhase_;
    float waveValue = std::sin(phase);

    // Apply time-based attenuation: e^(-at)
    float attenuationFactor = 1.0f;
    if (attenuation_ > 0.0f) {
        attenuationFactor = std::exp(-attenuation_ * lifeTime_);
    }

    return amplitude_ * attenuationFactor * waveValue;
}

void ParticleRippleField::Reset()
{
    currentPhase_ = 0.0f;
    lifeTime_ = 0.0f;
    isActive_ = true;
}

void ParticleRippleField::Trigger(const Vector2f& center)
{
    center_ = center;
    Reset();
}

bool ParticleRippleField::IsPointInRegion(const Vector2f& point) const
{
    if (!hasRegion_) {
        return true;
    }

    Vector2f relativePos = point - regionPosition_;

    switch (regionShape_) {
        case ShapeType::RECT: {
            float halfWidth = regionSize_.x_ / 2.0f;
            float halfHeight = regionSize_.y_ / 2.0f;
            return std::abs(relativePos.x_) <= halfWidth && std::abs(relativePos.y_) <= halfHeight;
        }
        case ShapeType::CIRCLE: {
            float radius = regionSize_.x_ / 2.0f;  // Use width as diameter
            return relativePos.GetLength() <= radius;
        }
        case ShapeType::ELLIPSE: {
            float a = regionSize_.x_ / 2.0f;  // Semi-major axis
            float b = regionSize_.y_ / 2.0f;  // Semi-minor axis
            if (ROSEN_EQ(a, 0.0f) || ROSEN_EQ(b, 0.0f)) {
                return false;
            }
            float normalizedDist = (relativePos.x_ * relativePos.x_) / (a * a) +
                                   (relativePos.y_ * relativePos.y_) / (b * b);
            return normalizedDist <= 1.0f;
        }
        default:
            return true;
    }
}

float ParticleRippleField::CalculateRegionEffect(const Vector2f& point) const
{
    if (!hasRegion_) {
        return 1.0f;
    }

    // Simple implementation: full effect inside region, no effect outside
    // Can be enhanced with smooth falloff at edges if needed
    return IsPointInRegion(point) ? 1.0f : 0.0f;
}

void ParticleRippleField::Dump(std::string& out) const
{
    out += "ParticleRippleField[";
    out += "center:(" + std::to_string(center_.x_) + "," + std::to_string(center_.y_) + ")";
    out += " amplitude:" + std::to_string(amplitude_);
    out += " wavelength:" + std::to_string(wavelength_);
    out += " waveSpeed:" + std::to_string(waveSpeed_);
    out += " attenuation:" + std::to_string(attenuation_);
    out += " phase:" + std::to_string(currentPhase_);
    out += " lifeTime:" + std::to_string(lifeTime_);
    out += " active:" + std::to_string(isActive_);
    if (hasRegion_) {
        out += " region:{shape:" + std::to_string(static_cast<uint32_t>(regionShape_));
        out += " pos:(" + std::to_string(regionPosition_.x_) + "," + std::to_string(regionPosition_.y_) + ")";
        out += " size:(" + std::to_string(regionSize_.x_) + "," + std::to_string(regionSize_.y_) + ")}";
    }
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
