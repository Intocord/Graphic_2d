/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Example usage of ParticleRippleField
 */

#include <memory>
#include <iostream>
#include "animation/rs_particle_ripple_field.h"
#include "animation/rs_particle_noise_field.h"

using namespace OHOS::Rosen;

void ExampleBasicRipple() 
{
    // Create a basic ripple field at screen center
    auto rippleField = std::make_shared<ParticleRippleField>();
    
    // Configure ripple parameters
    rippleField->center_ = {400.0f, 600.0f};  // Center of screen
    rippleField->waveSpeed_ = 200.0f;         // 200 pixels per second
    rippleField->waveWidth_ = 50.0f;          // 50 pixel wide wave ring
    rippleField->strength_ = 150.0f;          // Base push force
    rippleField->damping_ = 0.5f;             // 50% damping over distance
    rippleField->maxRadius_ = 500.0f;         // Maximum spread radius
    rippleField->fadeInTime_ = 0.1f;          // 0.1 second fade in
    rippleField->fadeOutTime_ = 0.2f;         // 0.2 second fade out
    
    // Trigger the ripple
    rippleField->Reset();
    
    std::cout << "Basic ripple field created and triggered" << std::endl;
}

void ExampleTouchRipple() 
{
    // Create ripple field for touch interactions
    auto rippleField = std::make_shared<ParticleRippleField>();
    
    // Configure for touch response
    rippleField->waveSpeed_ = 300.0f;         // Faster wave
    rippleField->waveWidth_ = 30.0f;          // Narrower wave
    rippleField->strength_ = 200.0f;          // Stronger push
    rippleField->damping_ = 0.3f;             // Less damping
    rippleField->maxRadius_ = 400.0f;         
    rippleField->fadeInTime_ = 0.05f;         // Quick fade in
    rippleField->fadeOutTime_ = 0.15f;        
    
    // Simulate touch at position
    float touchX = 250.0f;
    float touchY = 450.0f;
    rippleField->Trigger({touchX, touchY});
    
    std::cout << "Touch ripple triggered at (" << touchX << ", " << touchY << ")" << std::endl;
}

void ExampleEllipticalRipple() 
{
    // Create an elliptical ripple field
    auto rippleField = std::make_shared<ParticleRippleField>();
    
    rippleField->center_ = {400.0f, 600.0f};
    rippleField->waveSpeed_ = 150.0f;
    rippleField->waveWidth_ = 60.0f;
    rippleField->strength_ = 100.0f;
    rippleField->damping_ = 0.4f;
    rippleField->maxRadius_ = 600.0f;
    
    // Set elliptical shape
    rippleField->waveShape_ = RippleWaveShape::ELLIPTICAL;
    rippleField->ellipseRatio_ = {1.5f, 1.0f};  // Wider horizontally
    
    rippleField->Reset();
    
    std::cout << "Elliptical ripple field created" << std::endl;
}

void ExampleMultipleRipples() 
{
    // Create a container for multiple ripple fields
    auto rippleFields = std::make_shared<ParticleRippleFields>();
    
    // Create multiple ripples with different characteristics
    for (int i = 0; i < 3; ++i) {
        auto ripple = std::make_shared<ParticleRippleField>();
        
        ripple->center_ = {200.0f + i * 200.0f, 400.0f};
        ripple->waveSpeed_ = 150.0f + i * 50.0f;  // Different speeds
        ripple->waveWidth_ = 40.0f + i * 10.0f;   // Different widths
        ripple->strength_ = 100.0f + i * 30.0f;   // Different strengths
        ripple->damping_ = 0.3f + i * 0.1f;
        ripple->maxRadius_ = 300.0f + i * 100.0f;
        ripple->fadeInTime_ = 0.1f;
        ripple->fadeOutTime_ = 0.2f;
        
        ripple->Reset();
        rippleFields->AddRippleField(ripple);
    }
    
    std::cout << "Created " << rippleFields->GetRippleFieldCount() 
              << " ripple fields" << std::endl;
}

void ExampleIntegrationWithParticleSystem() 
{
    // Create separate containers for noise and ripple fields (completely independent)
    auto noiseFields = std::make_shared<ParticleNoiseFields>();
    auto rippleFields = std::make_shared<ParticleRippleFields>();
    
    // Add a noise field
    auto noiseField = std::make_shared<ParticleNoiseField>(
        100,                              // field strength
        ShapeType::CIRCLE,                // field shape
        Vector2f{400.0f, 400.0f},        // field size
        Vector2f{400.0f, 600.0f},        // field center
        20,                               // feather
        1.0f,                            // noise scale
        0.5f,                            // noise frequency
        10.0f                            // noise amplitude
    );
    noiseFields->AddField(noiseField);
    
    // Add a ripple field
    auto rippleField = std::make_shared<ParticleRippleField>();
    rippleField->center_ = {400.0f, 600.0f};
    rippleField->waveSpeed_ = 200.0f;
    rippleField->waveWidth_ = 50.0f;
    rippleField->strength_ = 150.0f;
    rippleField->damping_ = 0.5f;
    rippleField->maxRadius_ = 500.0f;
    rippleField->Reset();
    
    rippleFields->AddRippleField(rippleField);
    
    // Simulate particle system update
    float deltaTime = 0.016f;  // 60 FPS
    Vector2f particlePos{450.0f, 620.0f};
    
    // Apply fields separately and combine
    Vector2f noiseForce = noiseFields->ApplyAllFields(particlePos, deltaTime);
    Vector2f rippleForce = rippleFields->ApplyAllRippleFields(particlePos, deltaTime);
    Vector2f totalForce = noiseForce + rippleForce;
    
    std::cout << "Noise force: (" << noiseForce.x_ << ", " << noiseForce.y_ << ")" << std::endl;
    std::cout << "Ripple force: (" << rippleForce.x_ << ", " << rippleForce.y_ << ")" << std::endl;
    std::cout << "Total force on particle at (" << particlePos.x_ << ", " 
              << particlePos.y_ << "): (" << totalForce.x_ << ", " 
              << totalForce.y_ << ")" << std::endl;
}

void ExampleRippleLifecycle() 
{
    auto rippleField = std::make_shared<ParticleRippleField>();
    
    // Configure ripple
    rippleField->center_ = {400.0f, 600.0f};
    rippleField->waveSpeed_ = 200.0f;
    rippleField->waveWidth_ = 50.0f;
    rippleField->strength_ = 100.0f;
    rippleField->damping_ = 0.5f;
    rippleField->maxRadius_ = 300.0f;
    
    // Start ripple
    rippleField->Reset();
    
    // Simulate several frames
    float deltaTime = 0.016f;  // 60 FPS
    Vector2f testParticle{450.0f, 600.0f};
    
    for (int frame = 0; frame < 100; ++frame) {
        Vector2f force = rippleField->ApplyRippleField(testParticle, deltaTime);
        
        if (frame % 20 == 0) {
            std::cout << "Frame " << frame << ": ";
            std::cout << "Radius=" << rippleField->currentRadius_ << ", ";
            std::cout << "Active=" << rippleField->isActive_ << ", ";
            std::cout << "Force=(" << force.x_ << ", " << force.y_ << ")" << std::endl;
        }
        
        // Stop if ripple is no longer active
        if (!rippleField->isActive_) {
            std::cout << "Ripple completed at frame " << frame << std::endl;
            break;
        }
    }
}

int main() 
{
    std::cout << "=== Particle Ripple Field Examples ===" << std::endl << std::endl;
    
    std::cout << "1. Basic Ripple:" << std::endl;
    ExampleBasicRipple();
    std::cout << std::endl;
    
    std::cout << "2. Touch Ripple:" << std::endl;
    ExampleTouchRipple();
    std::cout << std::endl;
    
    std::cout << "3. Elliptical Ripple:" << std::endl;
    ExampleEllipticalRipple();
    std::cout << std::endl;
    
    std::cout << "4. Multiple Ripples:" << std::endl;
    ExampleMultipleRipples();
    std::cout << std::endl;
    
    std::cout << "5. Integration with Particle System:" << std::endl;
    ExampleIntegrationWithParticleSystem();
    std::cout << std::endl;
    
    std::cout << "6. Ripple Lifecycle:" << std::endl;
    ExampleRippleLifecycle();
    std::cout << std::endl;
    
    return 0;
}