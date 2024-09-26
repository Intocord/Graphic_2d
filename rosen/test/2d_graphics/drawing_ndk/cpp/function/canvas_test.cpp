/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_sampling_options.h>

#include "test_common.h"
#include "common/log_common.h"
#include "canvas_test.h"

const int PEN_WIDTH = 35;

// OH_Drawing_CanvasDrawLine接口绘制在画布外
void FunctionCanvasDrawLine1::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawLine1 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawLine(canvas, -100, -100, 0, 0); // -100, -100 for test
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawLine接口绘制在一半画布内一半画布外
void FunctionCanvasDrawLine2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawLine2 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawLine(canvas, -200, -200, 200, 200); // -200, -200, 200, 200 for test
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawRegion绘制在画布外
void FunctionCanvasDrawRegion::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawRegion OnTestReliability");
    OH_Drawing_Region *region = OH_Drawing_RegionCreate();
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(-200, -200, 0, 0); // -200, -200 for test
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate();
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_BrushDestroy(brush);
}
// OH_Drawing_CanvasDrawRegion一半绘制在画布内一半绘制在画布外
void FunctionCanvasDrawRegion2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawRegion2 OnTestReliability");
    OH_Drawing_Region *region = OH_Drawing_RegionCreate();
    // -200, -200, 200, 200 for test
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(-200, -200, 200, 200);
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate();
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_BrushDestroy(brush);
}
// OH_Drawing_CanvasDrawPoint点绘制在画布外
void FunctionCanvasDrawPoint::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawPoint OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Point2D pts;
    // -50 for test
    pts.x = -50;
    // -50 for test
    pts.y = -50;
    OH_Drawing_CanvasDrawPoint(canvas, &pts);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawPoints点绘制在画布外
void FunctionCanvasDrawPoints::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawPoints OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Point2D pts[2];                                                            // 2 for test
    pts[0].x = -50;                                                                       // -50 for test
    pts[0].y = -50;                                                                       // -50 for test
    pts[1].x = -100;                                                                      // -100 for test
    pts[1].y = -100;                                                                      // -100 for test
    OH_Drawing_CanvasDrawPoints(canvas, OH_Drawing_PointMode::POINT_MODE_POINTS, 2, pts); // 2 for test
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawPoints点个数一半绘制在画布内一半绘制在画布外
void FunctionCanvasDrawPoints2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawPoints2 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Point2D pts[2];
    pts[0].x = -50;                                                                       // -50 for test
    pts[0].y = -50;                                                                       // -50 for test
    pts[1].x = 100;                                                                       // 100 for test
    pts[1].y = 100;                                                                       // 100 for test
    OH_Drawing_CanvasDrawPoints(canvas, OH_Drawing_PointMode::POINT_MODE_POINTS, 2, pts); // 2 for test
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawOval绘制在画布外
void FunctionCanvasDrawOval::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawOval OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(-100, -100, -300, -300); // -100, -100, -300, -300 for test
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_PathAddOval(path, rect, OH_Drawing_PathDirection::PATH_DIRECTION_CW);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawOval(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawOval一半绘制在画布内一半绘制在画布外
void FunctionCanvasDrawOval2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawOval2 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(-200, 200, 200, 400); // -200, 200, 200, 400 for test
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_PathAddOval(path, rect, OH_Drawing_PathDirection::PATH_DIRECTION_CW);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawOval(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasClipRoundRect接口clipop传入INTERSECT
void FunctionCanvasClipRoundRect::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasClipRoundRect OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(0, 0, 100, 100);              // 100, 100 for test
    OH_Drawing_RoundRect *roundRect = OH_Drawing_RoundRectCreate(rect, 20, 20); // 20, 20 for test
    OH_Drawing_CanvasClipRoundRect(canvas, roundRect, OH_Drawing_CanvasClipOp::INTERSECT, true);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasClipRoundRect接口doAntialias遍历验证
void FunctionCanvasClipRoundRect2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasClipRoundRect2 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 200, 200);          // 100, 100, 200, 200 for test
    OH_Drawing_RoundRect *roundRect = OH_Drawing_RoundRectCreate(rect, 20, 20); // 20, 20 for test
    OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    OH_Drawing_CanvasDetachPen(canvas);

    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(210, 210, 300, 300);           // 210, 210, 300, 300 for test
    OH_Drawing_RoundRect *roundRect1 = OH_Drawing_RoundRectCreate(rect1, 40, 40); // 40, 40 for test
    OH_Drawing_CanvasClipRoundRect(canvas, roundRect1, OH_Drawing_CanvasClipOp::INTERSECT, false);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRoundRect(canvas, roundRect1);
    OH_Drawing_CanvasDetachPen(canvas);

    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RoundRectDestroy(roundRect);
    OH_Drawing_RoundRectDestroy(roundRect1);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasSkew参数sx设置为负数
void FunctionCanvasSkew::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasSkew OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasSkew(canvas, -0.5, 0);                        // -0.5, 0 for test
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(0, 0, 100, 100); // 100, 100 for test
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasSkew参数sy设置为正数
void FunctionCanvasSkew2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasSkew2 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasSkew(canvas, 0, 0.5);                         // 0.5 for test
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(0, 0, 400, 400); // 400, 400 for test
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasSkew参数sy设置为负数
void FunctionCanvasSkew3::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasSkew3 OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasSkew(canvas, 0, -0.5);                        // -0.5 for test
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(0, 0, 400, 400); // 400, 400 for test
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasDrawImageRectWithSrc参数src设置在画布外
void FunctionCanvasDrawImageRectWithSrc::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawImageRectWithSrc OnTestReliability");
    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Rect *srcR = OH_Drawing_RectCreate(0, 0, -200, -200); // -200, -200 for test
    OH_Drawing_SamplingOptions *option = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NONE);
    OH_Drawing_Rect *dstR = OH_Drawing_RectCreate(0, 0, 256, 256); // 256, 256 for test
    OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, srcR, dstR, option,
        OH_Drawing_SrcRectConstraint::STRICT_SRC_RECT_CONSTRAINT);
    OH_Drawing_CanvasDrawRect(canvas, srcR);
    OH_Drawing_CanvasDrawRect(canvas, dstR);
    OH_Drawing_SamplingOptionsDestroy(option);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_RectDestroy(srcR);
    OH_Drawing_RectDestroy(dstR);
}
// OH_Drawing_CanvasDrawImageRectWithSrc参数src设置为一半画布内一半画布外
void FunctionCanvasDrawImageRectWithSrc2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawImageRectWithSrc2 OnTestReliability");
    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Rect *srcR = OH_Drawing_RectCreate(-200, -200, 200, 200); // -200, -200, 200, 200 for test
    OH_Drawing_SamplingOptions *option = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NONE);
    OH_Drawing_Rect *dstR = OH_Drawing_RectCreate(250, 250, 350, 350); // 250, 250, 350, 350 for test
    OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, srcR, dstR, option,
        OH_Drawing_SrcRectConstraint::STRICT_SRC_RECT_CONSTRAINT);
    OH_Drawing_CanvasDrawRect(canvas, srcR);
    OH_Drawing_CanvasDrawRect(canvas, dstR);
    OH_Drawing_SamplingOptionsDestroy(option);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_RectDestroy(srcR);
    OH_Drawing_RectDestroy(dstR);
}
// OH_Drawing_CanvasDrawImageRectWithSrc参数dst设置在画布外
void FunctionCanvasDrawImageRectWithSrc3::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawImageRectWithSrc3 OnTestReliability");
    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Rect *srcR = OH_Drawing_RectCreate(0, 0, 200, 200); // 200, 200 for test
    OH_Drawing_SamplingOptions *option = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NONE);
    OH_Drawing_Rect *dstR = OH_Drawing_RectCreate(-100, -100, -200, -200); // -100, -100, -200, -200 for test
    OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, srcR, dstR, option,
        OH_Drawing_SrcRectConstraint::STRICT_SRC_RECT_CONSTRAINT);
    OH_Drawing_CanvasDrawRect(canvas, srcR);
    OH_Drawing_CanvasDrawRect(canvas, dstR);
    OH_Drawing_SamplingOptionsDestroy(option);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_RectDestroy(srcR);
    OH_Drawing_RectDestroy(dstR);
}
// OH_Drawing_CanvasDrawImageRectWithSrc参数dst设置为一半画布内一半画布外
void FunctionCanvasDrawImageRectWithSrc4::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawImageRectWithSrc4 OnTestReliability");
    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Rect *srcR = OH_Drawing_RectCreate(250, 250, 350, 350); // 250, 250, 350, 350 for test
    OH_Drawing_SamplingOptions *option = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NONE);
    OH_Drawing_Rect *dstR = OH_Drawing_RectCreate(-200, -200, 200, 200); // -200, -200, 200, 200 for test
    OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, srcR, dstR, option,
        OH_Drawing_SrcRectConstraint::STRICT_SRC_RECT_CONSTRAINT);
    OH_Drawing_CanvasDrawRect(canvas, srcR);
    OH_Drawing_CanvasDrawRect(canvas, dstR);
    OH_Drawing_SamplingOptionsDestroy(option);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_RectDestroy(srcR);
    OH_Drawing_RectDestroy(dstR);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC
void FunctionCanvasDrawVertices::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SRC);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST
void FunctionCanvasDrawVertices2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices2 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DST);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_OVER
void FunctionCanvasDrawVertices3::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices3 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SRC_OVER);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_OVER
void FunctionCanvasDrawVertices4::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices4 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DST_OVER);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_IN
void FunctionCanvasDrawVertices5::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices5 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SRC_IN);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_IN
void FunctionCanvasDrawVertices6::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices6 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DST_IN);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_OUT
void FunctionCanvasDrawVertices7::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices7 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SRC_OUT);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_OUT
void FunctionCanvasDrawVertices8::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices8 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DST_OUT);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_ATOP
void FunctionCanvasDrawVertices9::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices9 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SRC_ATOP);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_ATOP
void FunctionCanvasDrawVertices10::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices10 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DST_ATOP);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_XOR
void FunctionCanvasDrawVertices11::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices11 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_XOR);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_PLUS
void FunctionCanvasDrawVertices12::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices12 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_PLUS);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_MODULATE
void FunctionCanvasDrawVertices13::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices13 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_MODULATE);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SCREEN
void FunctionCanvasDrawVertices14::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices14 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SCREEN);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_OVERLAY
void FunctionCanvasDrawVertices15::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices15 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_OVERLAY);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DARKEN
void FunctionCanvasDrawVertices16::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices16 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DARKEN);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_LIGHTEN
void FunctionCanvasDrawVertices17::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices17 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_LIGHTEN);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_COLOR_DODGE
void FunctionCanvasDrawVertices18::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices18 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_COLOR_DODGE);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_COLOR_BURN
void FunctionCanvasDrawVertices19::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices19 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_COLOR_BURN);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_HARD_LIGHT
void FunctionCanvasDrawVertices20::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices20 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_HARD_LIGHT);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SOFT_LIGHT
void FunctionCanvasDrawVertices21::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices21 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SOFT_LIGHT);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DIFFERENCE
void FunctionCanvasDrawVertices22::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices22 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_DIFFERENCE);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_EXCLUSION
void FunctionCanvasDrawVertices23::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices23 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_EXCLUSION);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_MULTIPLY
void FunctionCanvasDrawVertices24::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices24 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_MULTIPLY);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_HUE
void FunctionCanvasDrawVertices25::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices25 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_HUE);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SATURATION
void FunctionCanvasDrawVertices26::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices26 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_SATURATION);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_COLOR
void FunctionCanvasDrawVertices27::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices27 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_COLOR);
}
// OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_LUMINOSITY
void FunctionCanvasDrawVertices28::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasDrawVertices28 OnTestReliability");
    OH_Drawing_Point2D positions[] = {
        {100, 100}, {200, 100}, {150, 200}}; // 100, 200, 150, 200 for test
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}}; // 0.0f, 1.0f, 0.5f, 1.0f for test
    const uint16_t indices[] = {0, 1, 2};                                         // 0, 1, 2 for test
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF};
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    OH_Drawing_CanvasDrawVertices(canvas, OH_Drawing_VertexMode::VERTEX_MODE_TRIANGLES, vertexCount, positions, texs,
        colors, indexCount, indices, OH_Drawing_BlendMode::BLEND_MODE_LUMINOSITY);
}
// OH_Drawing_CanvasIsClipEmpty参数isClipEmpty获取为true
void FunctionCanvasIsClipEmpty::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasIsClipEmpty OnTestReliability");
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);

    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 for test
    bool isClipEmpty = true;
    OH_Drawing_CanvasClipRect(canvas, rect, OH_Drawing_CanvasClipOp::INTERSECT, true);
    OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty);
    DRAWING_LOGI("CanvasIsClipEmpty isClipEmpty1 =%{public}d ", isClipEmpty);

    bool isClipEmpty1 = true;
    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 for test
    OH_Drawing_CanvasClipRect(canvas, rect, OH_Drawing_CanvasClipOp::DIFFERENCE, true);
    OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty1);
    DRAWING_LOGI("CanvasIsClipEmpty isClipEmpty2 =%{public}d ", isClipEmpty1);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_PenDestroy(pen);
}
// OH_Drawing_CanvasClipRegion参数clipop传入DIFFERENCE
void FunctionCanvasClipRegion::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionCanvasClipRegion OnTestReliability");
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xFFFF0000);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(0, 0, 100, 100); // 100, 100 for test
    OH_Drawing_Region *region = OH_Drawing_RegionCreate();
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_CanvasClipRegion(canvas, region, DIFFERENCE);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_BrushDestroy(brush);
}