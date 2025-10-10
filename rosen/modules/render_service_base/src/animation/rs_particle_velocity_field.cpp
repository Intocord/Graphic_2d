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

#include "animation/rs_particle_velocity_field.h"

#include <cmath>
#include <sstream>

#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {

Vector2f ParticleVelocityField::ApplyVelocityField(const Vector2f& particlePos, float deltaTime)
{
    // Check if particle is within the region
    if (!IsPointInRegion(particlePos)) {
        return Vector2f(0.0f, 0.0f);
    }

    // Return the velocity vector directly
    return velocity_;
}

bool ParticleVelocityField::IsPointInRegion(const Vector2f& point) const
{
    switch (regionShape_) {
        case ShapeType::RECT: {
            // For rectangle: regionPosition_ is center, regionSize_ is [width, height] (diameters, consistent with NoiseField)
            float halfWidth = regionSize_.x_ / 2.0f;
            float halfHeight = regionSize_.y_ / 2.0f;
            Vector2f delta = point - regionPosition_;
            return (std::abs(delta.x_) <= halfWidth && std::abs(delta.y_) <= halfHeight);
        }
        case ShapeType::CIRCLE: {
            // For circle: regionPosition_ is center, regionSize_.x_ is diameter (consistent with NoiseField)
            Vector2f delta = point - regionPosition_;
            float radius = regionSize_.x_ / 2.0f;
            float distanceSquared = delta.x_ * delta.x_ + delta.y_ * delta.y_;
            return distanceSquared <= (radius * radius);
        }
        case ShapeType::ELLIPSE: {
            // For ellipse: regionPosition_ is center, regionSize_ is [width, height] (diameters, consistent with NoiseField)
            Vector2f delta = point - regionPosition_;
            float radiusX = regionSize_.x_ / 2.0f;
            float radiusY = regionSize_.y_ / 2.0f;

            if (radiusX < 1e-6f || radiusY < 1e-6f) {
                return false;
            }

            // Ellipse equation: (x/rx)^2 + (y/ry)^2 <= 1
            float normalizedDist = (delta.x_ * delta.x_) / (radiusX * radiusX) +
                                   (delta.y_ * delta.y_) / (radiusY * radiusY);
            return normalizedDist <= 1.0f;
        }
        default:
            return false;
    }
}

void ParticleVelocityField::Dump(std::string& out) const
{
    std::ostringstream oss;
    oss << "ParticleVelocityField: "
        << "velocity=[" << velocity_.x_ << ", " << velocity_.y_ << "], "
        << "regionShape=";

    switch (regionShape_) {
        case ShapeType::RECT:
            oss << "RECT";
            break;
        case ShapeType::CIRCLE:
            oss << "CIRCLE";
            break;
        case ShapeType::ELLIPSE:
            oss << "ELLIPSE";
            break;
        default:
            oss << "UNKNOWN";
            break;
    }
    oss << ", regionPosition=[" << regionPosition_.x_ << ", " << regionPosition_.y_ << "]"
        << ", regionSize=[" << regionSize_.x_ << ", " << regionSize_.y_ << "]";

    out += oss.str();
}

void ParticleVelocityFields::Dump(std::string& out) const
{
    std::ostringstream oss;
    oss << "ParticleVelocityFields count: " << velocityFields_.size() << "\n";

    for (size_t i = 0; i < velocityFields_.size(); ++i) {
        if (velocityFields_[i]) {
            oss << "  [" << i << "] ";
            std::string fieldDump;
            velocityFields_[i]->Dump(fieldDump);
            oss << fieldDump << "\n";
        } else {
            oss << "  [" << i << "] nullptr\n";
        }
    }

    out += oss.str();
}

} // namespace Rosen
} // namespace OHOS
