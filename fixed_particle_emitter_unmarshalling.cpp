// 修复后的 Particle 和 Emitter 相关反序列化接口

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, std::shared_ptr<EmitterUpdater>& val)
{
    if (parcel.ReadInt32() == -1) {
        val = nullptr;
        return true;
    }
    int emitterIndex = 0;
    std::optional<Vector2f> position = std::nullopt;
    std::optional<Vector2f> emitSize = std::nullopt;
    std::optional<int> emitRate = std::nullopt;
    std::shared_ptr<Shape> shape = nullptr;

    bool success = Unmarshalling(parcel, emitterIndex);
    success &= Unmarshalling(parcel, position);
    success &= Unmarshalling(parcel, emitSize);
    success &= Unmarshalling(parcel, emitRate);
    success &= Unmarshalling(parcel, shape);
    
    if (success) {
        val = std::make_shared<EmitterUpdater>(emitterIndex, position, emitSize, emitRate);
        if (!val) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterUpdater failed to allocate memory");
            return false;
        }
        val->SetShape(shape);
    }
    return success;
}

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, std::vector<std::shared_ptr<EmitterUpdater>>& val)
{
    uint32_t size{0};
    if (!parcel.ReadUint32(size)) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterUpdater Read size failed");
        return false;
    }
    
    if (size > PARTICLE_EMMITER_UPPER_LIMIT) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterUpdater size exceeds limit: %{public}u", size);
        return false;
    }
    
    bool success = true;
    std::vector<std::shared_ptr<EmitterUpdater>> emitterUpdaters;
    emitterUpdaters.reserve(size);  // 预分配内存以提高性能
    
    for (size_t i = 0; i < size; i++) {
        std::shared_ptr<EmitterUpdater> emitterUpdater;
        success &= Unmarshalling(parcel, emitterUpdater);
        if (!success) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterUpdater failed at index %{public}zu", i);
            return false;
        }
        if (!emitterUpdater) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterUpdater null at index %{public}zu", i);
            return false;
        }
        emitterUpdaters.push_back(emitterUpdater);
    }
    
    if (success) {
        val = std::move(emitterUpdaters);
    }
    return success;
}

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, std::shared_ptr<ParticleNoiseField>& val)
{
    if (parcel.ReadInt32() == -1) {
        val = nullptr;
        return true;
    }
    
    int fieldStrength = 0;
    ShapeType fieldShape = ShapeType::RECT;
    float fieldSizeX = 0.f;
    float fieldSizeY = 0.f;
    float fieldCenterX = 0.f;
    float fieldCenterY = 0.f;
    uint16_t fieldFeather = 0;
    float noiseScale = 0.f;
    float noiseFrequency = 0.f;
    float noiseAmplitude = 0.f;

    bool success = Unmarshalling(parcel, fieldStrength);
    success &= Unmarshalling(parcel, fieldShape);
    success &= Unmarshalling(parcel, fieldSizeX) && Unmarshalling(parcel, fieldSizeY);
    if (!success) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseField failed to read field size");
        return false;
    }
    
    Vector2f fieldSize(fieldSizeX, fieldSizeY);
    success &= Unmarshalling(parcel, fieldCenterX) && Unmarshalling(parcel, fieldCenterY);
    if (!success) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseField failed to read field center");
        return false;
    }
    
    Vector2f fieldCenter(fieldCenterX, fieldCenterY);
    success &= Unmarshalling(parcel, fieldFeather);
    success &= Unmarshalling(parcel, noiseScale);
    success &= Unmarshalling(parcel, noiseFrequency);
    success &= Unmarshalling(parcel, noiseAmplitude);
    
    if (success) {
        val = std::make_shared<ParticleNoiseField>(fieldStrength, fieldShape, fieldSize, fieldCenter, fieldFeather,
            noiseScale, noiseFrequency, noiseAmplitude);
        if (!val) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseField failed to allocate memory");
            return false;
        }
    }
    return success;
}

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, std::shared_ptr<ParticleNoiseFields>& val)
{
    if (parcel.ReadInt32() == -1) {
        val = nullptr;
        return true;
    }
    
    uint32_t size = parcel.ReadUint32();
    if (size > PARTICLE_EMMITER_UPPER_LIMIT) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseFields size exceeds limit: %{public}u", size);
        return false;
    }
    
    bool success = true;
    std::shared_ptr<ParticleNoiseFields> noiseFields = std::make_shared<ParticleNoiseFields>();
    if (!noiseFields) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseFields failed to allocate memory");
        return false;
    }
    
    for (size_t i = 0; i < size; i++) {
        std::shared_ptr<ParticleNoiseField> particleNoiseField;
        success &= Unmarshalling(parcel, particleNoiseField);
        if (!success) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseField failed at index %{public}zu", i);
            return false;
        }
        if (!particleNoiseField) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleNoiseField null at index %{public}zu", i);
            return false;
        }
        noiseFields->AddField(particleNoiseField);
    }
    
    if (success) {
        val = noiseFields;
    }
    return success;
}

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, std::shared_ptr<ParticleRenderParams>& val)
{
    if (parcel.ReadInt32() == -1) {
        val = nullptr;
        return true;
    }
    
    EmitterConfig emitterConfig;
    ParticleVelocity velocity;
    RenderParticleParaType<float> accelerationValue;
    RenderParticleParaType<float> accelerationAngle;
    RenderParticleColorParaType color;
    RenderParticleParaType<float> opacity;
    RenderParticleParaType<float> scale;
    RenderParticleParaType<float> spin;
    
    bool success = Unmarshalling(parcel, emitterConfig);
    success &= Unmarshalling(parcel, velocity);
    success &= Unmarshalling(parcel, accelerationValue);
    success &= Unmarshalling(parcel, accelerationAngle);
    
    if (!success) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleRenderParams failed to read acceleration");
        return false;
    }
    
    RenderParticleAcceleration acceleration = RenderParticleAcceleration(accelerationValue, accelerationAngle);
    success &= Unmarshalling(parcel, color);
    success &= Unmarshalling(parcel, opacity);
    success &= Unmarshalling(parcel, scale);
    success &= Unmarshalling(parcel, spin);
    
    if (success) {
        val = std::make_shared<ParticleRenderParams>(emitterConfig, velocity, acceleration, color, opacity, scale, spin);
        if (!val) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleRenderParams failed to allocate memory");
            return false;
        }
    }
    return success;
}

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, std::vector<std::shared_ptr<ParticleRenderParams>>& val)
{
    uint32_t size{0};
    if (!parcel.ReadUint32(size)) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleRenderParams Read size failed");
        return false;
    }
    
    if (size > PARTICLE_EMMITER_UPPER_LIMIT) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleRenderParams size exceeds limit: %{public}u", size);
        return false;
    }
    
    bool success = true;
    std::vector<std::shared_ptr<ParticleRenderParams>> particlesRenderParams;
    particlesRenderParams.reserve(size);  // 预分配内存以提高性能
    
    for (size_t i = 0; i < size; i++) {
        std::shared_ptr<ParticleRenderParams> particleRenderParams;
        success &= Unmarshalling(parcel, particleRenderParams);
        if (!success) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleRenderParams failed at index %{public}zu", i);
            return false;
        }
        if (!particleRenderParams) {
            ROSEN_LOGE("RSMarshallingHelper::Unmarshalling ParticleRenderParams null at index %{public}zu", i);
            return false;
        }
        particlesRenderParams.push_back(particleRenderParams);
    }
    
    if (success) {
        val = std::move(particlesRenderParams);
    }
    return success;
}

bool RSMarshallingHelper::Unmarshalling(Parcel& parcel, EmitterConfig& val)
{
    int emitRate = 0;
    ShapeType emitShape = ShapeType::RECT;
    float positionX = 0.f;
    float positionY = 0.f;
    float emitSizeWidth = 0.f;
    float emitSizeHeight = 0.f;
    int particleCount = 0;
    int64_t lifeTimeStart = 0;
    int64_t lifeTimeEnd = 0;
    ParticleType particleType = ParticleType::POINTS;
    float radius = 0.f;
    std::shared_ptr<RSImage> image = nullptr;
    float imageWidth = 0.f;
    float imageHeight = 0.f;

    bool success = Unmarshalling(parcel, emitRate);
    success &= Unmarshalling(parcel, emitShape);
    success &= Unmarshalling(parcel, positionX);
    success &= Unmarshalling(parcel, positionY);
    if (!success) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterConfig failed to read position");
        return false;
    }
    
    Vector2f position(positionX, positionY);
    success &= Unmarshalling(parcel, emitSizeWidth);
    success &= Unmarshalling(parcel, emitSizeHeight);
    if (!success) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterConfig failed to read emit size");
        return false;
    }
    
    Vector2f emitSize(emitSizeWidth, emitSizeHeight);
    success &= Unmarshalling(parcel, particleCount);
    success &= Unmarshalling(parcel, lifeTimeStart);
    success &= Unmarshalling(parcel, lifeTimeEnd);
    success &= Unmarshalling(parcel, particleType);
    success &= Unmarshalling(parcel, radius);
    
    // 注意：image 可能为空，这是允许的
    Unmarshalling(parcel, image);
    
    success &= Unmarshalling(parcel, imageWidth);
    success &= Unmarshalling(parcel, imageHeight);
    if (!success) {
        ROSEN_LOGE("RSMarshallingHelper::Unmarshalling EmitterConfig failed to read image size");
        return false;
    }
    
    Vector2f imageSize(imageWidth, imageHeight);
    std::shared_ptr<Shape> shape = nullptr;
    success &= Unmarshalling(parcel, shape);
    
    if (success) {
        Range<int64_t> lifeTime(lifeTimeStart, lifeTimeEnd);
        val = EmitterConfig(
            emitRate, emitShape, position, emitSize, particleCount, lifeTime, particleType, radius, image, imageSize);
        val.SetConfigShape(shape);
    }
    return success;
}