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

#include "core/utils/utils.h"
#include "draw/PaintProperties.h"
#include "painter/color/Color.h"
#include "Types.h"

class Paint {
public:
    Paint();
    ~Paint() = default;

    void SetFillColor(Color c)
    {
        mFillColor = c;
    }

    void SetStyle(PaintStyle style)
    {
        mStyle = ECast(style);
    }

    void SetFillRule(PathFillRule pathFillRule)
    {
        mPathFillRule = ECast(pathFillRule);
    }

    void SetFillType(FillType fillType)
    {
        mFillType = ECast(fillType);
    }

    void SetAA(bool isAA)
    {
        mAA = isAA;
    }

    void SetJoinType(StrokeJoin joinType)
    {
        mJoinType = ECast(joinType);
    }

    void SetCapType(StrokeCap capType)
    {
        mCapType = ECast(capType);
    }

    void SetSrcStrict(SrcRectConstraint srcConstraint)
    {
        mSrcStrict = static_cast<uint32_t>(srcConstraint == SrcRectConstraint::E_STRICT);
    }

    void SetStrokeWidth(float strokeWidth)
    {
        if (strokeWidth >= 0) {
            mStrokeWidth = strokeWidth;
        }
    }

    void SetStrokeMiter(float strokeMiter)
    {
        if (strokeMiter >= 0) {
            mStrokeMiter = strokeMiter;
        }
    }

    void SetAlpha(float alpha)
    {
        mFillColor.a = alpha;
    }

    void SetPackedFlags(uint32_t val)
    {
        packed = val;
    }

    PaintStyle GetStyle() const
    {
        return static_cast<PaintStyle>(mStyle);
    }

    PathFillRule GetFillRule() const
    {
        return static_cast<PathFillRule>(mPathFillRule);
    }

    FillType GetFillType() const
    {
        return static_cast<FillType>(mFillType);
    }

    StrokeJoin GetJoinType() const
    {
        return static_cast<StrokeJoin>(mJoinType);
    }

    StrokeCap GetCapType() const
    {
        return static_cast<StrokeCap>(mCapType);
    }

    bool GetSrcStrict() const
    {
        return mSrcStrict != 0;
    }

    float GetAlpha() const
    {
        return mFillColor.a;
    }

    float GetStrokeWidth() const
    {
        return mStrokeWidth;
    }

    float GetStrokeMiter() const
    {
        return mStrokeMiter;
    }

    uint32_t GetPackedFlags() const
    {
        return packed;
    }

    const Color& GetFillColor() const
    {
        return mFillColor;
    }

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