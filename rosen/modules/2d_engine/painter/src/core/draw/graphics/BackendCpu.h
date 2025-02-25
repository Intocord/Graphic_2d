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

#ifndef DDGR_SRC_CORE_DRAW_GRAPHICS_BACKENDCPU_H
#define DDGR_SRC_CORE_DRAW_GRAPHICS_BACKENDCPU_H

// META_BEGIN
// FIELD: BASIC_PIPELINE
// META_END
#include "graphics/BackendBase.h"

#include <memory>

#include "dstl/Vector.h"

namespace DDGR {

class BackendCpu : public BackendBase {
public:
    explicit BackendCpu(const ImageInfo& info);
    BackendCpu(const ImageInfo& info, size_t rowBytes, void* pixels);
    ~BackendCpu() override;

    uint32_t Save() override;
    uint32_t SaveLayer(const Rect* bound, const Paint& paint,
        SaveLayerFlag saveLayerFlag = SaveLayerFlag::E_NONE) override;
    void Restore() override;
    uint32_t GetSaveCount() const override;

    Matrix3 GetTotalMatrix() const override;
    void Translate(float x, float y) override;
    void Scale(float x, float y) override;
    void Rotate(float degrees) override;
    void Rotate(float degrees, float x, float y) override;
    void Skew(float x, float y) override;
    void Concat(const Matrix3& mat) override;
    void SetTransform(const Matrix3& mat) override;

    void ClipRect(const Rect& rect, ClipOp op, bool antiAlias) override;
    void ClipRRect(const RRect& rrect, ClipOp op, bool antiAlias) override;
    void ClipPath(const Path& path, ClipOp op, bool antiAlias) override;
    void ClipRegion(const Region& region, ClipOp op) override;
    bool IsClipRect() const override;
    bool IsClipEmpty() const override;

    void Clear(const Color& color) override;
    void DrawPaint(const Paint& paint) override;
    void DrawPoint(float x, float y, const Paint& paint) override;
    void DrawLine(float x0, float y0, float x1, float y1, const Paint& paint) override;
    void DrawRect(const Rect& rect, const Paint& paint) override;
    void DrawIRect(const IRect& rect, const Paint& paint) override;
    void DrawRegion(const Region& region, const Paint& paint) override;

    void DrawOval(const Rect& bound, const Paint& paint) override;
    void DrawCircle(const Rect& bounds, const Paint& paint) override;
    void DrawArc(const Rect& bound, float startAngle, float sweepAngle, bool useCenter, const Paint& paint) override;

    void DrawPath(const Path& path, const Paint& paint) override;

    void Flush() override;

    bool QuickReject(const Rect& rect) const override;
    void SetClipBounds(const Rect& bounds) override;

    Rect GetGlobalClipBounds() const override;
    Rect GetLocalClipBounds() const override;

    std::shared_ptr<Image> MakeImageSnapshot(const IRect& bound, bool isBudgeted = false,
        bool allowRefCache = true) override;
    void WritePixels(const Pixmap& src, int dstX, int dstY) override;
    bool ReadPixels(const Pixmap& dst, int srcX, int srcY) override;

    void BeginOpRecording(const Rect* localBound, bool useDynamicOp) override;
    std::shared_ptr<OpList> EndOpRecording() override;

    void SetDrawingArea(const DSTL::Vector<IRect>& rects) override;

    std::shared_ptr<Surface> MakeSurface(const ImageInfo& imageInfo) override;

private:
    friend class SurfaceCpu;
    Bitmap mBitmap;
};

} // namespace DDGR
#endif // DDGR_SRC_CORE_DRAW_GRAPHICS_BACKENDCPU_H
