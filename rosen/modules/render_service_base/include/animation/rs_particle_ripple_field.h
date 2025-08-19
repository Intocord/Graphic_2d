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

#ifndef ROSEN_ENGINE_CORE_ANIMATION_RS_PARTICLE_RIPPLE_FIELD_H
#define ROSEN_ENGINE_CORE_ANIMATION_RS_PARTICLE_RIPPLE_FIELD_H

#include <cmath>
#include <memory>
#include <vector>

#include "animation/rs_particle_noise_field.h"
#include "common/rs_vector2.h"
#include "common/rs_macros.h"

namespace OHOS {
namespace Rosen {

enum class RippleWaveShape : uint32_t {
    CIRCULAR = 0,
    ELLIPTICAL = 1
};

class RSB_EXPORT ParticleRippleField {
public:
    Vector2f center_;           
    float currentRadius_ { 0.0f };       
    float waveSpeed_ { 200.0f };         
    float waveWidth_ { 50.0f };          
    float strength_ { 100.0f };          
    float damping_ { 0.5f };             
    float maxRadius_ { 500.0f };         
    
    float lifeTime_ { 0.0f };            
    bool isActive_ { false };             
    
    float fadeInTime_ { 0.1f };          
    float fadeOutTime_ { 0.2f };         
    RippleWaveShape waveShape_ { RippleWaveShape::CIRCULAR };      
    Vector2f ellipseRatio_ { 1.0f, 1.0f };    

    ParticleRippleField() = default;
    
    explicit ParticleRippleField(const Vector2f& center, float waveSpeed, float waveWidth,
                                  float strength, float damping, float maxRadius)
        : center_(center), waveSpeed_(waveSpeed), waveWidth_(waveWidth),
          strength_(strength), damping_(damping), maxRadius_(maxRadius) {}
    
    ParticleRippleField(const ParticleRippleField& field) = default;
    ParticleRippleField& operator=(const ParticleRippleField& field) = default;
    ~ParticleRippleField() = default;
    
    Vector2f ApplyRippleField(const Vector2f& particlePos, float deltaTime);
    void UpdateRipple(float deltaTime);
    float CalculateForceStrength(float distance);
    void Reset();
    void Trigger(const Vector2f& center);
    
    bool operator==(const ParticleRippleField& rhs) const
    {
        return (this->center_ == rhs.center_) && 
               ROSEN_EQ(this->currentRadius_, rhs.currentRadius_) &&
               ROSEN_EQ(this->waveSpeed_, rhs.waveSpeed_) &&
               ROSEN_EQ(this->waveWidth_, rhs.waveWidth_) &&
               ROSEN_EQ(this->strength_, rhs.strength_) &&
               ROSEN_EQ(this->damping_, rhs.damping_) &&
               ROSEN_EQ(this->maxRadius_, rhs.maxRadius_) &&
               ROSEN_EQ(this->lifeTime_, rhs.lifeTime_) &&
               (this->isActive_ == rhs.isActive_) &&
               ROSEN_EQ(this->fadeInTime_, rhs.fadeInTime_) &&
               ROSEN_EQ(this->fadeOutTime_, rhs.fadeOutTime_) &&
               (this->waveShape_ == rhs.waveShape_) &&
               (this->ellipseRatio_ == rhs.ellipseRatio_);
    }
    
    void Dump(std::string& out) const;

private:
    float CalculateDistanceForEllipse(const Vector2f& particlePos);
};

class RSB_EXPORT ParticleRippleFields {
public:
    std::vector<std::shared_ptr<ParticleRippleField>> rippleFields_;
    
    ParticleRippleFields() = default;
    
    void AddRippleField(const std::shared_ptr<ParticleRippleField>& field)
    {
        if (field) {
            rippleFields_.push_back(field);
        }
    }
    
    void RemoveRippleField(size_t index)
    {
        if (index < rippleFields_.size()) {
            rippleFields_.erase(rippleFields_.begin() + index);
        }
    }
    
    std::shared_ptr<ParticleRippleField> GetRippleField(size_t index)
    {
        if (index < rippleFields_.size()) {
            return rippleFields_[index];
        }
        return nullptr;
    }
    
    size_t GetRippleFieldCount() const
    {
        return rippleFields_.size();
    }
    
    Vector2f ApplyAllRippleFields(const Vector2f& position, float deltaTime)
    {
        Vector2f totalEffect = {0.0f, 0.0f};
        for (auto& field : rippleFields_) {
            if (field && field->isActive_) {
                totalEffect += field->ApplyRippleField(position, deltaTime);
            }
        }
        return totalEffect;
    }
    
    void ClearRippleFields()
    {
        rippleFields_.clear();
    }
    
    void UpdateAllRipples(float deltaTime)
    {
        for (auto& field : rippleFields_) {
            if (field && field->isActive_) {
                field->UpdateRipple(deltaTime);
            }
        }
    }
    
    void RemoveInactiveRipples()
    {
        rippleFields_.erase(
            std::remove_if(rippleFields_.begin(), rippleFields_.end(),
                [](const std::shared_ptr<ParticleRippleField>& field) {
                    return !field || !field->isActive_;
                }),
            rippleFields_.end()
        );
    }
    
    bool operator==(const ParticleRippleFields& rhs) const
    {
        if (rippleFields_.size() != rhs.rippleFields_.size()) {
            return false;
        }
        for (size_t i = 0; i < rippleFields_.size(); ++i) {
            if (!rippleFields_[i] || !rhs.rippleFields_[i]) {
                if (rippleFields_[i] != rhs.rippleFields_[i]) {
                    return false;
                }
            } else if (!(*rippleFields_[i] == *rhs.rippleFields_[i])) {
                return false;
            }
        }
        return true;
    }
    
    void Dump(std::string& out) const;
};

} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_ENGINE_CORE_ANIMATION_RS_PARTICLE_RIPPLE_FIELD_H