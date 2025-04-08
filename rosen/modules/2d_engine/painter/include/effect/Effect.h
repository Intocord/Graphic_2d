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

#ifndef PAINTER_INCLUDE_EFFECT_H
#define PAINTER_INCLUDE_EFFECT_H

/**
 Effect is the base class for SHADER/BLENDER/COLOR_FILTER/IMAGE_FILTER/MASK_FILTER
 */

class Effect {
public:
    enum class EffectType : uint8_t {
        SHADER = 0,
        COLOR_FILTER,
        IMAGE_FILTER,
        MASK_FILTER,
        BLENDER,
        INVALID = 255
    };

    /**
     *  Returns the type of the object.
     */
    virtual EffectType GetEffectType() const = 0;
    virtual ~Effect() = default;

    /**
     * @brief Writes text representation of Effect to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into Effect's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const = 0;
};
#endif // PAINTER_INCLUDE_EFFECT_H