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

#ifndef PAINTER_INCLUDE_PAINTER_CANVAS_H
#define PAINTER_INCLUDE_PAINTER_CANVAS_H

#include "Paint.h"
#include "painter/image/Bitmap.h"

#include "data_stream/DataRef.h"
#include "painter/ClipOp.h"
#include "painter/color/Color.h"
#include "painter/geometry/Path.h"
#include "painter/geometry/Rect.h"
#include "painter/geometry/Region.h"
#include "painter/Paint.h"
#include "painter/Point.h"
#include "painter/Types.h"
#include "utils/MatrixX.h"
#include "painter/Surface.h"
#include "core/draw/graphics/BackendBase.h"

class OpList;

class Canvas {
public:
    explicit Canvas(const Bitmap& bitmap);
    virtual ~Canvas();

    uint32_t Save();
    uint32_t SaveLayer(const Rect *bound, const Paint &paint, SaveLayerFlag saveLayerFlag = SaveLayerFlag::E_NONE);
    uint32_t SaveLayer(const Rect &bound, const Paint &paint, SaveLayerFlag saveLayerFlag = SaveLayerFlag::E_NONE);
    uint32_t SaveLayerAlpha(const Rect *bound, float alpha, SaveLayerFlag saveLayerFlag = SaveLayerFlag::E_NONE);
    void Restore();
    void RestoreToCount(uint32_t count);
    uint32_t GetSaveCount();
    IRect GetCanvasSize() const;
    Matrix3 GetTotalMatrix() const;

    void Translate(float x, float y);
    void Scale(float x, float y);
    void Rotate(float degrees);
    void Rotate(float degrees, float px, float py);
    void Skew(float x, float y);
    void Concat(const Matrix3 &mat);
    void SetTransform(const Matrix3 &mat);
    void ResetTransform();

    void Clear(const Color &color);
    void DrawColor(const Color &color, BlendMode mode = BlendMode::E_SRC_OVER);
    void DrawPaint(const Paint &paint);
    void DrawPoint(float x, float y, const Paint &paint);
    void DrawPoints(PointMode mode, const DSTL::Vector<Point>& pts, const Paint& paint);
    void DrawLine(float x0, float y0, float x1, float y1, const Paint &paint);
    void DrawRect(const Rect &rect, const Paint &paint);
    void DrawIRect(const IRect &irect, const Paint &paint);
    void DrawRegion(const Region& region, const Paint &paint);

    void DrawOval(const Rect &bound, const Paint &paint);
    void DrawCircle(float x, float y, float radius, const Paint &paint);
    void DrawArc(const Rect &bound, float startAngle, float sweepAngle, bool useCenter, const Paint &paint);

    void DrawPath(const Path &path, const Paint &paint);\

    /**
    * @brief Replay an op list, currently unused externally.
    * @param handle The op list to be replayed.
    * @version 1.0
    */
    void DrawOpList(std::shared_ptr<OpList> handle);
    /**
    * @brief Check if an op list can be replayed, currently unused externally.
    * @param handle The op list to be checked.
    * @return Return 0 if it is replayable, otherwise return the error code. See CanDrawOpErrType.
    * @version 1.0
    */
    int CanDrawOpList(std::shared_ptr<OpList> handle);
    struct OpListDrawInfo {
        // Sub drawareas on cached image, in local space
        std::shared_ptr<std::vector<Rect>> mDrawAreas;
        // Number of cached ops
        int mOpCount;
        // Percentage of op areas in total union area
        int mAreaPercent;
        // Bounding box of all cached ops
        Rect mUnionRect;
    };
    /**
    * @brief Get recorded op draw infos, must be called between Pre/PostOpListDrawArea.
    * @return Recorded draw info struct.
    * @version 1.0
    */
    OpListDrawInfo GetOpListDrawInfo();

protected:
    virtual void WillSave();
    virtual void WillSaveLayer(const Rect *bound, const Paint &paint);
    virtual void WillRestore();
    virtual void DidSave();
    virtual void DidSaveLayer(const Rect *bound, const Paint &paint);
    virtual void DidRestore();

    virtual void DidTranslate(float x, float y);
    virtual void DidScale(float x, float y);
    virtual void DidRotate(float degrees);
    virtual void DidRotate(float degrees, float x, float y);
    virtual void DidSkew(float x, float y);
    virtual void DidConcat(const Matrix3 &mat);
    virtual void DidSetTransform(const Matrix3 &mat);

    virtual void OnClipRect(const Rect &rect, ClipOp op, bool antiAlias = false);
    virtual void OnClipRRect(const RRect &rrect, ClipOp op, bool antiAlias = false);
    virtual void OnClipPath(const Path &path, ClipOp op, bool antiAlias = false);
    virtual void OnClipRegion(const Region& region, ClipOp op);

    virtual void OnClear(const Color &color);
    virtual void OnDrawPaint(const Paint &paint);
    virtual void OnDrawPoint(float x, float y, const Paint &paint);
    virtual void OnDrawLine(float x0, float y0, float x1, float y1, const Paint &paint);
    virtual void OnDrawRect(const Rect &rect, const Paint &paint);
    virtual void OnDrawRegion(const Region& region, const Paint &paint);

    virtual void OnDrawOval(const Rect &bound, const Paint &paint);
    virtual void OnDrawRRect(const RRect &rrect, const Paint &paint);
    virtual void OnDrawDRRect(const RRect &outer, const RRect &inner, const Paint &paint);
    virtual void OnDrawCircle(const Rect &bounds, const Paint &paint);
    virtual void OnDrawArc(const Rect &bound, float startAngle, float sweepAngle, bool useCenter, const Paint &paint);

    virtual void OnDrawPath(const Path &path, const Paint &paint);

private:
    void Reset(int32_t width, int32_t height);

    // Skips drawing if returns true
    bool InternalQuickReject(const Rect& bounds, const Paint& paint, const Matrix3* matrix = nullptr) const;

    std::shared_ptr<BackendBase> mBackend;
    // opinc_begin
    std::shared_ptr<BackendBase> mBackendNoDraw;
    // opinc_begin
    Surface* mSurface = nullptr;
    IRect mCanvasSize;
};
#endif // PAINTER_INCLUDE_PAINTER_CANVAS_H