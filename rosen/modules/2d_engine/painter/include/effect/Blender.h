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

#ifndef PAINTER_INCLUDE_EFFECT_BLENDER_H
#define PAINTER_INCLUDE_EFFECT_BLENDER_H

#include <memory>
#include <optional>

#include "effect/Effect.h"
#include "painter/BlendMode.h"
#include "data_stream/DataRef.h"

class Blender : public Effect {
public:
    Blender() = default;
    ~Blender() override = default;

    enum class Type : uint8_t {
        RUNTIME = 0,
        MODE = 1,
        INVALID = 255,
    };

    virtual Type GetType() const = 0;

    static std::shared_ptr<Blender> MakeFromData(std::shared_ptr<DataRef> data);

    static std::shared_ptr<Blender> MakeFromBlendMode(BlendMode mode);

    static std::shared_ptr<DataRef> DumpToData(std::shared_ptr<Blender> blender);

    // virtual std::shared_ptr<Backend::FragmentProcessor> AsFragmentProcessor(
    //     const AsFPArgs& asFPArgs) const = 0;

    virtual bool Equal(const Blender& other) = 0;
    EffectType GetEffectType() const override
    {
        return EffectType::BLENDER;
    }

    /**
     * @brief Writes text representation of Blender to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into Blender's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const override;

    virtual std::optional<BlendMode> AsBlendMode() const
    {
        return {};
    }
};
#endif // PAINTER_INCLUDE_EFFECT_BLENDER_H