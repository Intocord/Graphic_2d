/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "canvas_draw_vertices1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_region.h>
#include "common/log_common.h"

void CanvasDrawVertices1::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    OH_Drawing_VertexMode vertexMode[] = {VERTEX_MODE_TRIANGLES, VERTEX_MODE_TRIANGLES_STRIP, VERTEX_MODE_TRIANGLE_FAN};
    OH_Drawing_BlendMode blendMode[] = {
        BLEND_MODE_CLEAR,      BLEND_MODE_SRC,        BLEND_MODE_DST,         BLEND_MODE_SRC_OVER,
        BLEND_MODE_DST_OVER,   BLEND_MODE_SRC_IN,     BLEND_MODE_DST_IN,      BLEND_MODE_SRC_OUT,
        BLEND_MODE_DST_OUT,    BLEND_MODE_SRC_ATOP,   BLEND_MODE_DST_ATOP,    BLEND_MODE_XOR,
        BLEND_MODE_PLUS,       BLEND_MODE_MODULATE,   BLEND_MODE_SCREEN,      BLEND_MODE_OVERLAY,
        BLEND_MODE_DARKEN,     BLEND_MODE_LIGHTEN,    BLEND_MODE_COLOR_DODGE, BLEND_MODE_COLOR_BURN,
        BLEND_MODE_HARD_LIGHT, BLEND_MODE_SOFT_LIGHT, BLEND_MODE_DIFFERENCE,  BLEND_MODE_EXCLUSION,
        BLEND_MODE_MULTIPLY,   BLEND_MODE_HUE,        BLEND_MODE_SATURATION,  BLEND_MODE_COLOR,
        BLEND_MODE_LUMINOSITY};
    OH_Drawing_Point2D texs[] = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {0.5f, 1.0f}};                    // 0.0f, 1.0f, 0.5f, 1.0f defined three texture coordinates in the texs array
    const uint16_t indices[] = {0, 1, 2}; // 0, 1, 2 defined the index values in the indices array
    uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF}; // 0xFFFF0000, 0xFF00FF00, 0xFF0000FF color
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    
    OH_Drawing_Point2D positions1[] = {{100, 100}, {200, 100}, {150, 200}}; // 100,100,200,100,150,200 three vertices
    int32_t vertexCount1 = sizeof(positions1) / sizeof(positions1[0]);
    OH_Drawing_CanvasDrawVertices(canvas, vertexMode[0], vertexCount1, positions1, texs, colors, indexCount, indices,
                                  blendMode[i]); // 0 vertexMode is VERTEX_MODE_TRIANGLES
    
    OH_Drawing_Point2D positions2[] = {{300, 100}, {400, 100}, {350, 200}}; // 300,100,400,100,350,200 three vertices
    int32_t vertexCount2 = sizeof(positions2) / sizeof(positions2[0]);
    OH_Drawing_CanvasDrawVertices(canvas, vertexMode[1], vertexCount2, positions2, texs, colors, indexCount, indices,
                                  blendMode[i]); // 1 vertexMode is VERTEX_MODE_TRIANGLES_STRIP
    
    OH_Drawing_Point2D positions3[] = {{500, 100}, {600, 100}, {550, 200}}; // 500,100,600,100,550,200 three vertices
    int32_t vertexCount3 = sizeof(positions3) / sizeof(positions3[0]);
    OH_Drawing_CanvasDrawVertices(canvas, vertexMode[2], vertexCount3, positions3, texs, colors, indexCount, indices,
                                  blendMode[i]); // 2 vertexMode is VERTEX_MODE_TRIANGLE_FAN
}

void CanvasDrawVertices1::OnTestPerformance(OH_Drawing_Canvas *canvas) {}