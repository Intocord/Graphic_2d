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
#ifndef RS_UNI_HWC_RECT_H
#define RS_UNI_HWC_RECT_H

#include "utils/scalar.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
class HwcRectF;

typedef HwcRectF HwcRect;

class HwcRectI final : public Drawing::RectI {
public:
    inline HwcRectI() noexcept;
    inline HwcRectI(const HwcRectI& r) noexcept;
    inline HwcRectI(const int32_t l, const int32_t t, const int32_t r, const int32_t b) noexcept;

    ~HwcRectI() {}

    /*
    * @brief        If RectF and another RectF do not intersect, the result is [0, 0, 0, 0].
    * @param other  limit of result.
    * @return       true if other and RectF have area in common.
    */
    inline void IntersectRect(const HwcRectI& other);

private:
    int32_t left_;
    int32_t top_;
    int32_t right_;
    int32_t bottom_;
};

inline HwcRectI::HwcRectI() noexcept : RectI() {}

inline HwcRectI::HwcRectI(const HwcRectI& r) noexcept
{
    // Tell the compiler there is no alias and to select wider load/store instructions.
    int32_t left = r.GetLeft();
    int32_t top = r.GetTop();
    int32_t right = r.GetRight();
    int32_t bottom = r.GetBottom();
    left_ = left;
    top_ = top;
    right_ = right;
    bottom_ = bottom;
}

inline HwcRectI::HwcRectI(const int l, const int t, const int r, const int b) noexcept
    : RectI(l, t, r, b)
{}

inline void HwcRectI::IntersectRect(const HwcRectI& other)
{
    HwcRectI hwcRectI(left_ > other.left_ ? left_ : other.left_, top_ > other.top_ ? top_ : other.top_,
        right_ > other.right_ ? right_ : other.right_, bottom_ > other.bottom_ ? bottom_ : other.bottom_);
    if (!hwcRectI.IsValid()) {
        *this = HwcRectI();
        return false;
    }
    *this = hwcRectI;
    return true;
}

class HwcRectF final : public Drawing::RectF {
public:
    inline HwcRectF() noexcept;
    inline HwcRectF(const HwcRectF& r) noexcept;
    inline HwcRectF(const HwcRectI& r) noexcept;
    inline HwcRectF(const scalar l, const scalar t, const scalar r, const scalar b) noexcept;

    ~HwcRectF() {}

    /*
    * @brief        If RectF and another RectF do not intersect, the result is [0, 0, 0, 0].
    * @param other  limit of result.
    * @return       true if other and RectF have area in common.
    */
    inline void IntersectRect(const HwcRectF& other);

private:
    scalar left_;
    scalar top_;
    scalar right_;
    scalar bottom_;
};

inline HwcRectF::HwcRectF() noexcept : RectF() {}

inline HwcRectF::HwcRectF(const HwcRectF& r) noexcept
{
    // Tell the compiler there is no alias and to select wider load/store instructions.
    scalar left = r.GetLeft();
    scalar top = r.GetTop();
    scalar right = r.GetRight();
    scalar bottom = r.GetBottom();
    left_ = left;
    top_ = top;
    right_ = right;
    bottom_ = bottom;
}

inline HwcRectF::HwcRectF(const HwcRectI& r) noexcept
{
    // Tell the compiler there is no alias and to select wider load/store instructions.
    scalar left = r.GetLeft();
    scalar top = r.GetTop();
    scalar right = r.GetRight();
    scalar bottom = r.GetBottom();
    left_ = left;
    top_ = top;
    right_ = right;
    bottom_ = bottom;
}

inline HwcRectF::HwcRectF(const scalar l, const scalar t, const scalar r, const scalar b) noexcept
    : RectF(l, t, r, b)
{}

inline void HwcRectF::IntersectRect(const HwcRectF& other)
{
    HwcRectF hwcRectF(left_ > other.left_ ? left_ : other.left_, top_ > other.top_ ? top_ : other.top_,
        right_ > other.right_ ? right_ : other.right_, bottom_ > other.bottom_ ? bottom_ : other.bottom_);
    if (!hwcRectF.IsValid()) {
        *this = HwcRectF();
        return false;
    }
    *this = hwcRectF;
    return true;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif
