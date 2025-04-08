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

#ifndef PAINTER_INCLUDE_EFFECT_MASKFILTER_H
#define PAINTER_INCLUDE_EFFECT_MASKFILTER_H

#include <cstdint>
#include <memory>
#include "painter/image/Image.h"
#include "effect/Effect.h"
#include "data_stream/DataRef.h"

enum class BlurStyle : uint8_t {
    NORMAL_BLURSTYLE,
    SOLID_BLURSTYLE,
    OUTER_BLURSTYLE,
    INNER_BLURSTYLE
};

struct BlurInfo {
    BlurStyle style = BlurStyle::NORMAL_BLURSTYLE;
    float sigma = 0.0f;
    bool respectCTM = true;
};

class MaskFilter : public Effect {
public:
    ~MaskFilter() override = default;

    enum class Type : uint8_t {
        BLUR = 0
    };

    static std::shared_ptr<MaskFilter> MakeBlur(BlurStyle style, float sigma, bool respectCTM = true);

    static std::shared_ptr<MaskFilter> MakeFromData(std::shared_ptr<DataRef> data);

    static std::shared_ptr<DataRef> DumpToData(std::shared_ptr<MaskFilter> filter);

    virtual bool Equal(const MaskFilter& other) const = 0;
    EffectType GetEffectType() const override
    {
        return EffectType::MASK_FILTER;
    }
    virtual Type GetType() const = 0;

    /**
     * @brief Writes text representation of MaskFilter to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into MaskFilter's information.
     */
    virtual std::string DumpInfo(uint32_t indentNum = 0) const override;

    virtual bool CanComputeFastBounds() const
    {
        return false;
    }

    virtual Rect ComputeFastBounds(const Rect& srcRect) const
    {
        auto rect = srcRect;
        return rect;
    }

protected:
    MaskFilter() = default;
};
#endif // PAINTER_INCLUDE_EFFECT_MASKFILTER_H