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

#ifndef ROSEN_ENGINE_CORE_ANIMATION_RS_PARTICLE_VELOCITY_FIELD_H
#define ROSEN_ENGINE_CORE_ANIMATION_RS_PARTICLE_VELOCITY_FIELD_H

#include <cmath>
#include <memory>
#include <vector>

#include "animation/rs_particle_noise_field.h"
#include "common/rs_vector2.h"
#include "common/rs_macros.h"

namespace OHOS {
namespace Rosen {

class RSB_EXPORT ParticleVelocityField {
public:
    Vector2f direction_;                // Velocity direction (normalized unit vector)
    float speed_ { 0.0f };              // Incremental velocity magnitude

    // Region support
    bool hasRegion_ { false };
    ShapeType regionShape_ { ShapeType::RECT };
    Vector2f regionPosition_ { 0.0f, 0.0f };
    Vector2f regionSize_ { 0.0f, 0.0f };

    ParticleVelocityField() = default;

    explicit ParticleVelocityField(const Vector2f& direction, float speed)
        : direction_(direction), speed_(speed) {}

    ParticleVelocityField(const ParticleVelocityField& field) = default;
    ParticleVelocityField& operator=(const ParticleVelocityField& field) = default;
    ~ParticleVelocityField() = default;

    Vector2f ApplyVelocityField(const Vector2f& particlePos);

    bool operator==(const ParticleVelocityField& rhs) const
    {
        return (this->direction_ == rhs.direction_) &&
               ROSEN_EQ(this->speed_, rhs.speed_) &&
               (this->hasRegion_ == rhs.hasRegion_) &&
               (this->regionShape_ == rhs.regionShape_) &&
               (this->regionPosition_ == rhs.regionPosition_) &&
               (this->regionSize_ == rhs.regionSize_);
    }

    void Dump(std::string& out) const;

private:
    bool IsPointInRegion(const Vector2f& point) const;
};

class RSB_EXPORT ParticleVelocityFields {
public:
    std::vector<std::shared_ptr<ParticleVelocityField>> velocityFields_;

    ParticleVelocityFields() = default;

    void AddVelocityField(const std::shared_ptr<ParticleVelocityField>& field)
    {
        if (field) {
            velocityFields_.push_back(field);
        }
    }

    void RemoveVelocityField(size_t index)
    {
        if (index < velocityFields_.size()) {
            velocityFields_.erase(velocityFields_.begin() + index);
        }
    }

    std::shared_ptr<ParticleVelocityField> GetVelocityField(size_t index)
    {
        if (index < velocityFields_.size()) {
            return velocityFields_[index];
        }
        return nullptr;
    }

    size_t GetVelocityFieldCount() const
    {
        return velocityFields_.size();
    }

    Vector2f ApplyAllVelocityFields(const Vector2f& position)
    {
        Vector2f totalVelocity = {0.0f, 0.0f};
        for (auto& field : velocityFields_) {
            if (field) {
                totalVelocity += field->ApplyVelocityField(position);
            }
        }
        return totalVelocity;
    }

    void ClearVelocityFields()
    {
        velocityFields_.clear();
    }

    bool operator==(const ParticleVelocityFields& rhs) const
    {
        if (velocityFields_.size() != rhs.velocityFields_.size()) {
            return false;
        }
        for (size_t i = 0; i < velocityFields_.size(); ++i) {
            if (!velocityFields_[i] || !rhs.velocityFields_[i]) {
                if (velocityFields_[i] != rhs.velocityFields_[i]) {
                    return false;
                }
            } else if (!(*velocityFields_[i] == *rhs.velocityFields_[i])) {
                return false;
            }
        }
        return true;
    }

    void Dump(std::string& out) const;
};

} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_ENGINE_CORE_ANIMATION_RS_PARTICLE_VELOCITY_FIELD_H
