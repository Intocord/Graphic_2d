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

Vector2f ParticleVelocityField::ApplyVelocityField(const Vector2f& particlePos)
{
    // If region is defined, check if particle is within the region
    if (hasRegion_ && !IsPointInRegion(particlePos)) {
        return Vector2f(0.0f, 0.0f);
    }

    // Normalize direction vector to unit vector
    float dirLength = std::sqrt(direction_.x_ * direction_.x_ + direction_.y_ * direction_.y_);
    if (dirLength < 1e-6f) {
        return Vector2f(0.0f, 0.0f);
    }

    Vector2f normalizedDirection(direction_.x_ / dirLength, direction_.y_ / dirLength);

    // Return velocity: direction (unit vector) * speed
    return normalizedDirection * speed_;
}

bool ParticleVelocityField::IsPointInRegion(const Vector2f& point) const
{
    switch (regionShape_) {
        case ShapeType::RECT: {
            // For rectangle: check if point is within [position, position + size]
            Vector2f topLeft = regionPosition_;
            Vector2f bottomRight = regionPosition_ + regionSize_;

            return (point.x_ >= topLeft.x_ && point.x_ <= bottomRight.x_ &&
                    point.y_ >= topLeft.y_ && point.y_ <= bottomRight.y_);
        }
        case ShapeType::CIRCLE: {
            // For circle: regionPosition_ is center, regionSize_.x_ is radius
            float radius = regionSize_.x_;
            Vector2f delta = point - regionPosition_;
            float distanceSquared = delta.x_ * delta.x_ + delta.y_ * delta.y_;
            return distanceSquared <= (radius * radius);
        }
        case ShapeType::ELLIPSE: {
            // For ellipse: regionPosition_ is center, regionSize_ is [radiusX, radiusY]
            Vector2f delta = point - regionPosition_;
            float radiusX = regionSize_.x_;
            float radiusY = regionSize_.y_;

            if (radiusX < 1e-6f || radiusY < 1e-6f) {
                return false;
            }

            // Ellipse equation: (x/rx)^2 + (y/ry)^2 <= 1
            float normalizedX = delta.x_ / radiusX;
            float normalizedY = delta.y_ / radiusY;
            return (normalizedX * normalizedX + normalizedY * normalizedY) <= 1.0f;
        }
        default:
            return false;
    }
}

void ParticleVelocityField::Dump(std::string& out) const
{
    std::ostringstream oss;
    oss << "ParticleVelocityField: "
        << "direction=[" << direction_.x_ << ", " << direction_.y_ << "], "
        << "speed=" << speed_ << ", "
        << "hasRegion=" << hasRegion_;

    if (hasRegion_) {
        oss << ", regionShape=";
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
    }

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
