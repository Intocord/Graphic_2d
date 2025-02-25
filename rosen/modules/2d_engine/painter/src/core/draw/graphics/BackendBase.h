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

#ifndef PAINTER_SRC_CORE_DRAW_GRAPHICS_BACKENDBASE_H
#define PAINTER_SRC_CORE_DRAW_GRAPHICS_BACKENDBASE_H

// META_BEGIN
// FIELD: BASIC_PIPELINE
// META_END
#include "painter/Canvas.h"
#include "painter/Paint.h"
#include "painter/Types.h"
#include "painter/color/Color.h"
#include "painter/geometry/Rect.h"
#include "painter/geometry/Region.h"
#include "painter/image/Pixmap.h"
#include "dstl/Vector.h"
#include "utils/MatrixX.h"

class BackendBase {
public:
    explicit BackendBase(const ImageInfo& imageInfo) : mImageInfo(imageInfo) {}
    virtual ~BackendBase() { }

    GETTER(GetImageInfo, auto, mImageInfo)

    virtual std::shared_ptr<Surface> MakeSurface(const ImageInfo& imageInfo)
    {
        return nullptr;
    }

    virtual void Reset(int32_t width, int32_t height) {}

    virtual uint32_t Save()
    {
        return 0;
    }
    virtual uint32_t SaveLayer(const Rect *bound, const Paint& paint,
        SaveLayerFlag saveLayerFlag = SaveLayerFlag::E_NONE)
        { return 0; }
    virtual void Restore() { }
    virtual uint32_t GetSaveCount() const
    {
        return 0;
    }

    virtual Matrix3 GetTotalMatrix() const
    {
        return Matrix3::Identity();
    }
    virtual void Translate(float x, float y) { }
    virtual void Scale(float x, float y) { }
    virtual void Rotate(float degrees) { }
    virtual void Rotate(float degrees, float x, float y) { }
    virtual void Skew(float x, float y) { }
    virtual void Concat(const Matrix3& mat) { }
    virtual void SetTransform(const Matrix3& mat) { }

    virtual void Clear(const Color&  color) { }
    virtual void DrawPaint(const Paint&  paint) { }
    virtual void DrawPoint(float x, float y, const Paint&  paint) { }
    virtual void DrawLine(float x0, float y0, float x1, float y1, const Paint& paint) { }
    virtual void DrawRect(const Rect& rect, const Paint& paint) { }
    virtual void DrawIRect(const IRect& rect, const Paint& paint) { }
    virtual void DrawRegion(const Region& region, const Paint& paint) { }

    virtual void DrawOval(const Rect& bound, const Paint& paint) { }
    virtual void DrawCircle(const Rect& bounds, const Paint& paint) { }
    virtual void DrawArc(const Rect& bound, float startAngle, float sweepAngle, bool useCenter, const Paint& paint) { }

    virtual void DrawPath(const Path& path, const Paint& paint) { }

    virtual void Flush() { }

    virtual bool QuickReject(const Rect& rect) const
    {
        return false;
    }

    virtual bool IsClipEmpty() const
    {
        return false;
    }

    virtual bool IsClipRect() const
    {
        return false;
    }

    virtual void SetClipBounds(const Rect& bounds) { }

    virtual Rect GetGlobalClipBounds() const
    {
        return {};
    }

    virtual Rect GetLocalClipBounds() const
    {
        return {};
    }

    virtual std::shared_ptr<Image> MakeImageSnapshot(const IRect& bound, bool isBudgeted = false,
        bool allowRefCache = true)
    {
        return {};
    }
   
    virtual void WritePixels(const Pixmap& src, int dstX, int dstY) { }

    virtual bool ReadPixels(const Pixmap& dst, int srcX, int srcY)
    {
        return false;
    }

    virtual void BeginOpRecording(const Rect* localBound, bool useDynamicOp) { }
    virtual std::shared_ptr<OpList> EndOpRecording()
    {
        return {};
    }

    virtual void SetDrawingArea(const DSTL::Vector<IRect>& rects) { }
    virtual void ClearDrawingArea() { }

    // opinc_begin
#ifdef PAINTER_VERSION_DEBUG
    virtual void OpincDrawAbsDfxRect(const Rect& drawArea, const Color& color) { }
    virtual void OpincDrawAbsDfxRect(std::shared_ptr<DSTL::Vector<Rect>> drawAreas) { }
#endif
    virtual Canvas::OpListDrawInfo GetOpListDrawInfo()
    {
        return { nullptr, 0, 0, {} };
    }
    virtual bool IsCanComputeDrawArea(const Rect& localBound)
    {
        return false;
    }
    virtual void SetOpincTransform(const Matrix3& mat) { }
    // opinc_end

    virtual uint32_t GetDrawPassNum() const
    {
        return 0;
    }

    virtual uint32_t GetOpNum() const
    {
        return 0;
    }

    virtual std::array<int, 2> CalcHpsBluredImageDimension(const HpsBlurArgs& hpsArgs) const
    {
        return {0, 0};
    }
}
#endif // PAINTER_SRC_CORE_DRAW_GRAPHICS_BACKENDBASE_H
