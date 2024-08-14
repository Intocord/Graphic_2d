#include "testcase/canvas_draw_vertices1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_region.h>
#include "common/log_common.h"

void CanvasDrawVertices1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_VertexMode vertexMode[] = {VERTEX_MODE_TRIANGLES, VERTEX_MODE_TRIANGLES_STRIP, VERTEX_MODE_TRIANGLE_FAN};
    OH_Drawing_BlendMode blendMode[] = {
    BLEND_MODE_CLEAR, BLEND_MODE_SRC, BLEND_MODE_DST, BLEND_MODE_SRC_OVER, BLEND_MODE_DST_OVER, BLEND_MODE_SRC_IN,
    BLEND_MODE_DST_IN, BLEND_MODE_SRC_OUT, BLEND_MODE_DST_OUT, BLEND_MODE_SRC_ATOP, BLEND_MODE_DST_ATOP, BLEND_MODE_XOR,
    BLEND_MODE_PLUS, BLEND_MODE_MODULATE, BLEND_MODE_SCREEN, BLEND_MODE_OVERLAY, BLEND_MODE_DARKEN, BLEND_MODE_LIGHTEN,
    BLEND_MODE_COLOR_DODGE, BLEND_MODE_COLOR_BURN, BLEND_MODE_HARD_LIGHT, BLEND_MODE_SOFT_LIGHT, BLEND_MODE_DIFFERENCE,
    BLEND_MODE_EXCLUSION, BLEND_MODE_MULTIPLY, BLEND_MODE_HUE, BLEND_MODE_SATURATION, BLEND_MODE_COLOR, BLEND_MODE_LUMINOSITY};
    OH_Drawing_Point2D texs[] = { { 0.0f, 0.0f }, { 1.0f, 0.0f },
        { 0.5f, 1.0f } }; // 0.0f, 1.0f, 0.5f, 1.0f 这些浮点数值定义了texs数组中三个纹理坐标
    const uint16_t indices[] = { 0, 1, 2 }; // 0, 1, 2 这些整数定义了indices数组中的索引值
    uint32_t colors[] = { 0xFFFF0000, 0xFF00FF00, 0xFF0000FF };
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    
    OH_Drawing_Point2D positions1[] = { { 100, 100 }, { 200, 100 }, { 150, 200 } };
    int32_t vertexCount1 = sizeof(positions1) / sizeof(positions1[0]);
    OH_Drawing_CanvasDrawVertices(canvas, vertexMode[0], vertexCount1, positions1, texs, colors, indexCount, indices, blendMode[i]);
    
    OH_Drawing_Point2D positions2[] = { { 300, 100 }, { 400, 100 }, { 350, 200 } };
    int32_t vertexCount2 = sizeof(positions2) / sizeof(positions2[0]);
    OH_Drawing_CanvasDrawVertices(canvas, vertexMode[1], vertexCount2, positions2, texs, colors, indexCount, indices, blendMode[i]);
    
    OH_Drawing_Point2D positions3[] = { { 500, 100 }, { 600, 100 }, { 550, 200 } };
    int32_t vertexCount3 = sizeof(positions3) / sizeof(positions3[0]);
    OH_Drawing_CanvasDrawVertices(canvas, vertexMode[2], vertexCount3, positions3, texs, colors, indexCount, indices, blendMode[i]);
}
void CanvasDrawVertices1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}