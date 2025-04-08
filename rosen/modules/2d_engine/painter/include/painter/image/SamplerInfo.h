/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_SAMPLERINFO_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_SAMPLERINFO_H

#include <string>
#include "draw/PaintProperties.h"
#include "utils/Math.h"
enum class TileMode {
    CLAMP,
    REPEAT,
    MIRROR,
    DECAL,
    ENUM_COUNT,
    ENUM_MAX = ENUM_COUNT,
};

enum class MipmapMode {
    NONE,
    NEAREST,
    LINEAR,
    ENUM_COUNT,
    ENUM_MAX = ENUM_COUNT,
};

struct Cubic {
    float mB;
    float mC;
};

struct SamplerInfo {
    TileMode mTileModeX = TileMode::CLAMP;
    TileMode mTileModeY = TileMode::CLAMP;
    FilterMode mFilterMode = FilterMode::NEAREST;
    MipmapMode mMipmapMode = MipmapMode::NONE;
    bool mIsMNCubic = false;
    Cubic mCubic { 0.0f, 0.0f };

    SamplerInfo() = default;
    SamplerInfo(const SamplerInfo&) = default;
    explicit SamplerInfo(Cubic cubic) : mIsMNCubic(true)
    {
        mCubic = cubic;
    }
    ~SamplerInfo() = default;

    SamplerInfo& operator=(const SamplerInfo&) = default;

    bool operator==(const SamplerInfo& other) const
    {
        return mIsMNCubic == other.mIsMNCubic &&
            Math::Equal(mCubic.mB, other.mCubic.mB) && Math::Equal(mCubic.mC, other.mCubic.mC) &&
            mTileModeX == other.mTileModeX && mTileModeY == other.mTileModeY &&
            mFilterMode == other.mFilterMode && mMipmapMode == other.mMipmapMode;
    }
    bool operator!=(const SamplerInfo& other) const
    {
        return !(*this == other);
    }
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_SAMPLERINFO_H
