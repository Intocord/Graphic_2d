/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "skia_matrix.h"

#include "utils/matrix.h"
#include "utils/performanceCaculate.h"
#include "skia_matrix44.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
SkiaMatrix::SkiaMatrix() : skMatrix_() {}

SkiaMatrix::SkiaMatrix(const Matrix& other) : skMatrix_(other.GetImpl<SkiaMatrix>()->ExportSkiaMatrix()) {}

const SkMatrix& SkiaMatrix::ExportSkiaMatrix() const
{
    return skMatrix_;
}

void SkiaMatrix::ImportMatrix(const SkMatrix& skMatrix)
{
    skMatrix_ = skMatrix;
}

SkMatrix& SkiaMatrix::ExportMatrix()
{
    return skMatrix_;
}

void SkiaMatrix::Rotate(scalar degree, scalar px, scalar py)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.setRotate(degree, px, py);
}

void SkiaMatrix::Translate(scalar dx, scalar dy)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.setTranslate(dx, dy);
}

void SkiaMatrix::Scale(scalar sx, scalar sy, scalar px, scalar py)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.setScale(sx, sy, px, py);
}

void SkiaMatrix::SetScale(scalar sx, scalar sy)
{
    skMatrix_.setScale(sx, sy);
}

void SkiaMatrix::SetScaleTranslate(scalar sx, scalar sy, scalar dx, scalar dy)
{
    skMatrix_.setScaleTranslate(sx, sy, dx, dy);
}

void SkiaMatrix::SetSkew(scalar kx, scalar ky)
{
    skMatrix_.setSkew(kx, ky);
}

void SkiaMatrix::SetSkew(scalar kx, scalar ky, scalar px, scalar py)
{
    skMatrix_.setSkew(kx, ky, px, py);
}

void SkiaMatrix::PreRotate(scalar degree)
{
    skMatrix_.preRotate(degree);
}

void SkiaMatrix::PostRotate(scalar degree)
{
    skMatrix_.postRotate(degree);
}

void SkiaMatrix::PostRotate(scalar degree, scalar px, scalar py)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.postRotate(degree, px, py);
}

void SkiaMatrix::PreTranslate(scalar dx, scalar dy)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.preTranslate(dx, dy);
}

void SkiaMatrix::PostTranslate(scalar dx, scalar dy)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.postTranslate(dx, dy);
}

void SkiaMatrix::PreScale(scalar sx, scalar sy)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.preScale(sx, sy);
}

void SkiaMatrix::PostScale(scalar sx, scalar sy)
{
    skMatrix_.postScale(sx, sy);
}

void SkiaMatrix::PostScale(scalar sx, scalar sy, scalar px, scalar py)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.postScale(sx, sy, px, py);
}

void SkiaMatrix::PreSkew(scalar kx, scalar ky)
{
    skMatrix_.preSkew(kx, ky);
}

void SkiaMatrix::PreSkew(scalar kx, scalar ky, scalar px, scalar py)
{
    skMatrix_.preSkew(kx, ky, px, py);
}
void SkiaMatrix::PostSkew(scalar kx, scalar ky)
{
    skMatrix_.postSkew(kx, ky);
}

void SkiaMatrix::PostSkew(scalar kx, scalar ky, scalar px, scalar py)
{
    skMatrix_.postSkew(kx, ky, px, py);
}

void SkiaMatrix::PreConcat(const Matrix& other)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.preConcat(other.GetImpl<SkiaMatrix>()->ExportSkiaMatrix());
}

void SkiaMatrix::PreConcat(const Matrix44& other)
{
    skMatrix_.preConcat(other.GetImpl<SkiaMatrix44>()->GetSkMatrix44().asM33());
}

void SkiaMatrix::PostConcat(const Matrix& other)
{
    skMatrix_.postConcat(other.GetImpl<SkiaMatrix>()->ExportSkiaMatrix());
}

void SkiaMatrix::PostConcat(const Matrix44& other)
{
    skMatrix_.postConcat(other.GetImpl<SkiaMatrix44>()->GetSkMatrix44().asM33());
}

bool SkiaMatrix::Invert(Matrix& inverse) const
{
    SkMatrix skMatrix;
    if (skMatrix_.invert(&skMatrix)) {
        DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
        inverse.GetImpl<SkiaMatrix>()->ImportMatrix(skMatrix);
        return true;
    }
    return false;
}

void SkiaMatrix::Multiply(const Matrix& a, const Matrix& b)
{
    auto m1 = a.GetImpl<SkiaMatrix>();
    auto m2 = b.GetImpl<SkiaMatrix>();
    if (m1 != nullptr && m2 != nullptr) {
        skMatrix_.setConcat(m1->ExportSkiaMatrix(), m2->ExportSkiaMatrix());
    }
}

bool SkiaMatrix::Equals(const Matrix& a, const Matrix& b) const
{
    auto m1 = a.GetImpl<SkiaMatrix>();
    auto m2 = b.GetImpl<SkiaMatrix>();
    if (m1 != nullptr && m2 != nullptr) {
        return (m1->ExportSkiaMatrix() == m2->ExportSkiaMatrix());
    }
    return false;
}

void SkiaMatrix::SetMatrix(scalar scaleX, scalar skewX, scalar transX, scalar skewY, scalar scaleY, scalar transY,
    scalar persp0, scalar persp1, scalar persp2)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.setAll(scaleX, skewX, transX, skewY, scaleY, transY, persp0, persp1, persp2);
}

bool SkiaMatrix::SetRectToRect(const Rect& src, const Rect& dst, ScaleToFit stf)
{
    SkRect skSrc = SkRect::MakeLTRB(src.GetLeft(), src.GetTop(), src.GetRight(), src.GetBottom());
    SkRect skDst = SkRect::MakeLTRB(dst.GetLeft(), dst.GetTop(), dst.GetRight(), dst.GetBottom());
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    bool ret = skMatrix_.setRectToRect(skSrc, skDst, static_cast<SkMatrix::ScaleToFit>(stf));
    return ret;
}

void SkiaMatrix::MapPoints(std::vector<Point>& dst, const std::vector<Point>& src, uint32_t count) const
{
    if (count == 0) {
        return;
    }
    if (dst.size() > count) {
        for (size_t i = dst.size(); i > count; --i) {
            dst.pop_back();
        }
    }
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.mapPoints(
        reinterpret_cast<SkPoint*>(dst.data()), reinterpret_cast<const SkPoint*>(src.data()), count);
}

bool SkiaMatrix::MapRect(Rect& dst, const Rect& src) const
{
    SkRect skSrc = SkRect::MakeXYWH(src.GetLeft(), src.GetTop(), src.GetWidth(), src.GetHeight());
    SkRect skDst;
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    bool ret = skMatrix_.mapRect(&skDst, skSrc);
    dst = Rect(skDst.fLeft, skDst.fTop, skDst.fRight, skDst.fBottom);
    return ret;
}

bool SkiaMatrix::SetPolyToPoly(const Point src[], const Point dst[], uint32_t count)
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skMatrix_.setPolyToPoly(
        reinterpret_cast<const SkPoint*>(src), reinterpret_cast<const SkPoint*>(dst), count);
}

void SkiaMatrix::Set(int index, scalar value)
{
    skMatrix_.set(index, value);
}

scalar SkiaMatrix::Get(int index) const
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(0.f);
    return skMatrix_.get(index);
}

void SkiaMatrix::GetAll(std::array<scalar, MatrixImpl::MATRIX_SIZE>& buffer) const
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.get9(buffer.data());
}

void SkiaMatrix::SetAll(std::array<scalar, MatrixImpl::MATRIX_SIZE>& buffer)
{
    skMatrix_.set9(buffer.data());
}

bool SkiaMatrix::IsIdentity() const
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skMatrix_.isIdentity();
}

void SkiaMatrix::Clone(const Matrix& other)
{
    skMatrix_ = other.GetImpl<SkiaMatrix>()->ExportSkiaMatrix();
}

void SkiaMatrix::PreRotate(scalar degree, scalar px, scalar py)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.preRotate(degree, px, py);
}

void SkiaMatrix::PreScale(scalar sx, scalar sy, scalar px, scalar py)
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.preScale(sx, sy, px, py);
}

void SkiaMatrix::Reset()
{
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skMatrix_.reset();
}

bool SkiaMatrix::GetMinMaxScales(scalar scaleFactors[2])
{
    return skMatrix_.getMinMaxScales(scaleFactors);
}

bool SkiaMatrix::HasPerspective() const
{
    return skMatrix_.hasPerspective();
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
