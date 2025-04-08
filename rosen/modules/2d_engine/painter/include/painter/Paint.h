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

#ifndef PAINTER_INCLUDE_PAINTER_PAINT_H
#define PAINTER_INCLUDE_PAINTER_PAINT_H

#include <variant>

#include "painter/BlendMode.h"
#include "utils/utils.h"
#include "Types.h"
#include "utils/MatrixX.h"

#include "painter/image/SamplerInfo.h"
#include "painter/color/Color.h"
#include "painter/geometry/Rect.h"
#include "draw/PaintProperties.h"

class Paint {
public:
    Paint();
    ~Paint() = default;

    Paint(const Paint& paint) = default;
    Paint& operator=(const Paint& paint) = default;
    /**
     * @brief Set fill color
     * @return Color type variable
     * @version 1.0
     */
    void SetFillColor(Color c)
    {
        mFillColor = c;
    }

    /**
     * @brief Set paint style
     * @return PaintStyle type variable
     * @version 1.0
     */
    void SetStyle(PaintStyle style)
    {
        mStyle = ECast(style);
    }

    /**
     * @brief Set fill rule
     * @return PathFillRule type variable
     * @version 1.0
     */
    void SetFillRule(PathFillRule pathFillRule)
    {
        mPathFillRule = ECast(pathFillRule);
    }

    /**
     * @brief Set fill type
     * @return PaintStyle type variable
     * @version 1.0
     */
    void SetFillType(FillType fillType)
    {
        mFillType = ECast(fillType);
    }

    /**
     * @brief Set Anti Alas
     * @return boolean type
     * @version 1.0
     */
    void SetAA(bool isAA)
    {
        mAA = isAA;
    }

    /**
     * @brief Set join type
     * @return StrokeJoin type variable
     * @version 1.0
     */
    void SetJoinType(StrokeJoin joinType)
    {
        mJoinType = ECast(joinType);
    }

    /**
     * @brief Set cap type
     * @return StrokeCap type variable
     * @version 1.0
     */
    void SetCapType(StrokeCap capType)
    {
        mCapType = ECast(capType);
    }

    /**
     * @brief Set cap type
     * @return StrokeCap type variable
     * @version 1.0
     */
    void SetSrcStrict(SrcRectConstraint srcConstraint)
    {
        mSrcStrict = static_cast<uint32_t>(srcConstraint == SrcRectConstraint::E_STRICT);
    }

    /**
     * @brief Set stroke width
     * @return float type variable
     * @version 1.0
     */
    void SetStrokeWidth(float strokeWidth)
    {
        if (strokeWidth >= 0) {
            mStrokeWidth = strokeWidth;
        }
    }

    /**
     * @brief Set stroke miter
     * @return float type variable
     * @version 1.0
     */
    void SetStrokeMiter(float strokeMiter)
    {
        if (strokeMiter >= 0) {
            mStrokeMiter = strokeMiter;
        }
    }

    /**
     * @brief Set alpha of fill alpha
     * @return float type variable
     * @version 1.0
     */
    void SetAlpha(float alpha)
    {
        mFillColor.a = alpha;
    }

    /**
     * @brief Set packed flags
     * @return uint32_t type variable
     * @version 1.0
     */
    void SetPackedFlags(uint32_t val)
    {
        packed = val;
    }

    /**
     * @brief Get paint style.
     * @param newval uint32_t type variable
     * @version 1.0
     */
    PaintStyle GetStyle() const
    {
        return static_cast<PaintStyle>(mStyle);
    }

    /**
     * @brief Get path fill rule.
     * @param newval uint32_t type variable
     * @version 1.0
     */
    PathFillRule GetFillRule() const
    {
        return static_cast<PathFillRule>(mPathFillRule);
    }

    /**
     * @brief Get fill type.
     * @param newval uint32_t type variable
     * @version 1.0
     */
    FillType GetFillType() const
    {
        return static_cast<FillType>(mFillType);
    }

    /**
     * @brief Get stroke join type.
     * @param newval uint32_t type variable
     * @version 1.0
     */

    StrokeJoin GetJoinType() const
    {
        return static_cast<StrokeJoin>(mJoinType);
    }

    /**
     * @brief Get stroke cap type.
     * @param newval uint32_t type variable
     * @version 1.0
     */
    StrokeCap GetCapType() const
    {
        return static_cast<StrokeCap>(mCapType);
    }

    /**
     * @brief Get src strict.
     * @param newval boolean type
     * @version 1.0
     */
    bool GetSrcStrict() const
    {
        return mSrcStrict != 0;
    }

    /**
     * @brief Get fill color alpha.
     * @param newval float type
     * @version 1.0
     */
    float GetAlpha() const
    {
        return mFillColor.a;
    }

    /**
     * @brief Get stroke width.
     * @param newval float type
     * @version 1.0
     */
    float GetStrokeWidth() const
    {
        return mStrokeWidth;
    }

    /**
     * @brief Get stroke miter.
     * @param newval float type
     * @version 1.0
     */
    float GetStrokeMiter() const
    {
        return mStrokeMiter;
    }

    /**
     * @brief Get packed flags.
     * @return uint32_t type variable
     * @version 1.0
     */
    uint32_t GetPackedFlags() const
    {
        return packed;
    }

    /**
     * @brief Get fill color.
     * @param newval Const reference of fill color
     * @version 1.0
     */
    const Color& GetFillColor() const
    {
        return mFillColor;
    }

    /**
     * @brief if anti alias.
     * @param newval boolean type
     * @version 1.0
     */
    bool IsAntiAlias() const
    {
        return mAA;
    }

private:
    using PackedType = uint32_t;
    union {
        struct {
            uint32_t mStyle : 2;
            uint32_t mPathFillRule : 3;
            uint32_t mFillType : 4;
            uint32_t mAA : 1;
            uint32_t mJoinType : 2;
            uint32_t mCapType : 2;
            uint32_t mSrcStrict : 1;
            uint32_t padding : 17;
            // 20 = 2 + 3 + 4 + 1 + 2 + 2 + 1
        };
        PackedType packed;
    };

    Color mFillColor;
    float mStrokeWidth;
    float mStrokeMiter;
};
#endif // PAINTER_INCLUDE_PAINTER_PAINT_H