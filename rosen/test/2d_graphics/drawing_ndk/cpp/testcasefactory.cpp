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

#include "testcasefactory.h"

#include "dm/aa_rect_modes.h"
#include "dm/add_arc.h"
#include "dm/alpha_gradients.h"
#include "dm/alpha_image.h"
#include "dm/anisotropic.h"
#include "dm/arcofzorro.h"
#include "dm/bitmaprect.h"
#include "dm/blur_circles.h"
#include "dm/blur_large_rrects.h"
#include "dm/bugfix7792.h"
#include "dm/circular_arcs.h"
#include "dm/clip_cubic.h"
#include "dm/clipped_cubic.h"
#include "dm/conic_paths.h"
#include "dm/convex_paths.h"
#include "dm/dashing.h"
#include "dm/drawbitmaprect.h"
#include "dm/fill_types_persp.h"
#include "dm/filltypes.h"
#include "dm/font_regen.h"
#include "dm/gradient_dirty_laundry.h"
#include "dm/largeclippedpath.h"
#include "dm/luma_filter.h"
#include "dm/newsurface.h"
#include "dm/onebadarc.h"
#include "dm/path_interior.h"
#include "dm/points.h"
#include "dm/points_mask_filter.h"
#include "dm/shadowutils.h"
#include "dm/skbug_8955.h"
#include "dm/stroke_rect_shader.h"
#include "dm/strokes.h"
#include "interface/bitmap_test.h"
#include "interface/brush_test.h"
#include "interface/canvas_test.h"
#include "interface/color_test.h"
#include "interface/font_test.h"
#include "interface/mask_filter_test.h"
#include "interface/matrix_test.h"
#include "interface/memory_stream_test.h"
#include "interface/path_test.h"
#include "interface/pen_test.h"
#include "interface/sample_option_test.h"
#include "interface/shader_effect_test.h"
#include "interface/surface_test.h"
#include "interface/text_blob_test.h"
#include "interface/typeface_test.h"
#include "simpleperformance/simple_performance_bitmap_test.h"
#include "simpleperformance/simple_performance_brush_test.h"
#include "simpleperformance/simple_performance_canvas_test.h"
#include "simpleperformance/simple_performance_color_test.h"
#include "simpleperformance/simple_performance_filter_test.h"
#include "simpleperformance/simple_performance_font_mgr_test.h"
#include "simpleperformance/simple_performance_font_test.h"
#include "simpleperformance/simple_performance_image_filter_test.h"
#include "simpleperformance/simple_performance_image_test.h"
#include "simpleperformance/simple_performance_mask_filter_test.h"
#include "simpleperformance/simple_performance_matrix_test.h"
#include "simpleperformance/simple_performance_memory_stream_test.h"
#include "simpleperformance/simple_performance_path_effect_test.h"
#include "simpleperformance/simple_performance_path_test.h"
#include "simpleperformance/simple_performance_pen_test.h"
#include "simpleperformance/simple_performance_pixel_map_test.h"
#include "simpleperformance/simple_performance_point_test.h"
#include "simpleperformance/simple_performance_rect_test.h"
#include "simpleperformance/simple_performance_region_test.h"
#include "simpleperformance/simple_performance_round_rect_test.h"
#include "simpleperformance/simple_performance_sample_option_test.h"
#include "simpleperformance/simple_performance_shader_effect_test.h"
#include "simpleperformance/simple_performance_shadow_layer_test.h"
#include "simpleperformance/simple_performance_text_blob_test.h"
#include "simpleperformance/simple_performance_typeface_test.h"

#include "common/log_common.h"

namespace {
std::unordered_map<std::string, std::function<std::shared_ptr<TestBase>()>> FunctionalCpuMap = {
    // DM
    { "aarectmodes", []() -> std::shared_ptr<TestBase> { return std::make_shared<AARectModes>(); } },
    { "blurcircles", []() -> std::shared_ptr<TestBase> { return std::make_shared<BlurCircles>(); } },
    { "blur_large_rrects", []() -> std::shared_ptr<TestBase> { return std::make_shared<BlurLargeRrects>(); } },
    { "addarc_meas", []() -> std::shared_ptr<TestBase> { return std::make_shared<AddArcMeas>(); } },
    { "addarc", []() -> std::shared_ptr<TestBase> { return std::make_shared<AddArc>(); } },
    { "badapple",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<BadApple>(); } }, // 字体相关问题，函数缺失
    { "alpha_image_alpha_tint", []() -> std::shared_ptr<TestBase> { return std::make_shared<AlphaImageAlphaTint>(); } },
    { "shadowutils",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShadowUtils>(ShadowUtils::K_NO_OCCLUDERS);
        } }, // maprect 接口计算不对
    { "shadowutils_occl",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShadowUtils>(ShadowUtils::K_OCCLUDERS);
        } }, // maprect 接口计算不对
    { "shadowutils_gray",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShadowUtils>(ShadowUtils::K_GRAY_SCALE);
        } }, // maprect 接口计算不对
    { "circular_arc_stroke_matrix",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CircularArcStrokeMatrix>(); } },
    { "clippedcubic", []() -> std::shared_ptr<TestBase> { return std::make_shared<ClippedCubic>(); } },
    { "largeclippedpath_winding",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<LargeClippedPath>(PATH_FILL_TYPE_WINDING); } },
    { "largeclippedpath_evenodd",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<LargeClippedPath>(PATH_FILL_TYPE_EVEN_ODD); } },
    { "filltypes", []() -> std::shared_ptr<TestBase> { return std::make_shared<FillType>(); } },
    { "dashing", []() -> std::shared_ptr<TestBase> { return std::make_shared<Dashing>(); } },
    { "pathinterior", []() -> std::shared_ptr<TestBase> { return std::make_shared<PathInterior>(); } },
    { "dashing2", []() -> std::shared_ptr<TestBase> { return std::make_shared<Dashing2>(); } },
    { "alphagradients", []() -> std::shared_ptr<TestBase> { return std::make_shared<AlphaGradients>(); } },
    { "dashing4", []() -> std::shared_ptr<TestBase> { return std::make_shared<Dashing4>(); } },
    { "convexpaths", []() -> std::shared_ptr<TestBase> { return std::make_shared<ConvexPaths>(); } },
    { "gradient_dirty_laundry",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<Gradients>(); } }, // 内部形状和颜色差异较大
    { "arcofzorro", []() -> std::shared_ptr<TestBase> { return std::make_shared<ArcOfZorro>(); } },
    { "stroke_rect_shader", []() -> std::shared_ptr<TestBase> { return std::make_shared<StrokeRectShader>(); } },
    { "lumafilter",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<LumaFilter>(); } }, // 字体粗细、位置有差异
    { "points_maskfilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PointsMaskFilter>();
        } }, // drawpoints argb参数存在部分偏差
    { "clipcubic", []() -> std::shared_ptr<TestBase> { return std::make_shared<ClipCubic>(); } },
    { "filltypespersp", []() -> std::shared_ptr<TestBase> { return std::make_shared<FillTypePersp>(); } },
    { "strokes_poly", []() -> std::shared_ptr<TestBase> { return std::make_shared<Strokes2>(); } },
    { "bug7792", []() -> std::shared_ptr<TestBase> { return std::make_shared<BugFix7792>(); } },
    { "points", []() -> std::shared_ptr<TestBase> { return std::make_shared<Points>(); } },
    { "alpha_image",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<AlphaImage>(); } }, // 第二个三角形虚化不对
    { "conicpaths",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ConicPaths>();
        } }, // 有部分线条cpu出图部分缺失,gpu正常出图，颜色为黑色
    { "onebadarc",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<OneBadArc>(); } }, // 完全按照逻辑所画出的图形不一致
    { "skbug_8955",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SkBug8955>();
        } }, // font.textToGlyphs、font.getPos接口缺失
    { "surfacenew", []() -> std::shared_ptr<TestBase> { return std::make_shared<NewSurfaceGM>(); } },
    { "bitmaprect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<DrawBitmapRect2>();
        } }, // OH_Drawing_CanvasDrawRect接口有问题内部逻辑并未用画笔而是用画刷
    { "bigbitmaprect", []() -> std::shared_ptr<TestBase> { return std::make_shared<DrawBitmapRect4>(false); } },
    { "anisotropic_hq",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<Anisotropic>();
        } }, // 该用例OH_Drawing_SamplingOptionsCreate接口mode对应内容未开放,无法实现
};

std::unordered_map<std::string, std::function<std::shared_ptr<TestBase>()>> PerformanceCpuMap = {

    // interface canvas
    { "canvas_drawrect",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasDrawRect>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_rotate",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasRotate>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawimagerect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawImageRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_translate",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasTranslate>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_scale",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasScale>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_clear",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasClear>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_setmatrix",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasSetMatrix>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_resetmatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasResetMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_readpixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasReadPixels>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_readpixelstobitmap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasReadPixelsToBitmap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawimagerectwithsrc",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawImageRectWithSrc>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawshadow",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawShadow>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_skew",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasSkew>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawvertices",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawVertices>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawbitmaprect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawBitmapRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawcircle",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawCircle>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawoval",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasDrawOval>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawarc",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasDrawArc>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawroundrect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawRoundRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawtextblob",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawTextBlob>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawcliprect",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasClipRect>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawcliproundrect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasClipRoundRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawclippath",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasClipPath>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawpath",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasDrawPath>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawbitmap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawBitmap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawlayer",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasDrawLayer>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawpoints",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawPoints>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawline",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasDrawLine>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawbackground",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawBackground>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_drawregion",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawRegion>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_restoretocount",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasRestoreToCount>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_save",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasSave>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_drawpixelmaprect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasDrawPixelMapRect>(TestBase::DRAW_STYLE_COMPLEX);
        } }, // OH_PixelMap_CreatePixelMap传入参数napi_env env无法获取，无法实现
    { "canvas_gettotalmatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasGetTotalMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_restore",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasRestore>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_getlocalclipbounds",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasGetLocalClipBounds>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_getsavecount",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<CanvasGetSaveCount>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "canvas_getheight",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasGetHeight>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "canvas_getwidth",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<CanvasGetWidth>(TestBase::DRAW_STYLE_COMPLEX); } },

    // path
    { "path_create",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathCreate>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_lineto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathLineTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_arcto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathArcTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_quadto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathQuadTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_copy",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathCopy>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_effectcreatedashpatheffect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathEffectCreateDashPathEffect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "path_addovalwithinitialpoint",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathAddOvalWithInitialPoint>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "path_addarc",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathAddArc>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_addpathwithmatrixandmode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathAddPathWithMatrixAndMode>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "path_conicto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathConicTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_transformwithclip",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathTransformWithPerspectiveClip>(TestBase::DRAW_STYLE_COMPLEX, false);
        } },
    { "path_setfilltype",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathSetFillType>(
                TestBase::DRAW_STYLE_COMPLEX, OH_Drawing_PathFillType::PATH_FILL_TYPE_WINDING);
        } },
    { "path_getlength",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathGetLength>(TestBase::DRAW_STYLE_COMPLEX, true);
        } },
    { "path_close",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathClose>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_offset",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathOffset>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_reset",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathReset>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_transform",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathTransform>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_addoval",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathAddOval>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_contain",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathContains>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_cubicto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathCubicTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_rmoveto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathRMoveTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_rlineto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathRLineTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_rquadto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathRQuadTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_rconicto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathRConicTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_rcubicto",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathRCubicTo>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_addrect",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathAddRect>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_addrect_withcorner",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathAddRectWithInitialCorner>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "path_addroundrect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathAddRoundRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "path_addpath",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PathAddPath>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "path_addpathwithmode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathAddPathWithMode>(
                TestBase::DRAW_STYLE_COMPLEX, OH_Drawing_PathAddMode::PATH_ADD_MODE_APPEND);
        } },
    { "path_addpathwithoffsetmode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<PathAddPathWithOffsetAndMode>(
                TestBase::DRAW_STYLE_COMPLEX, OH_Drawing_PathAddMode::PATH_ADD_MODE_APPEND);
        } },

    // textblob
    { "textblob_createbuilder",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobBuilderCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "textblob_createfrom_text",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobCreateFromText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "textblob_createfrom_postext",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobCreateFromPosText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "textblob_createfrom_string",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobCreateFromString>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "textblob_getbounds",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobGetBounds>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "textblob_builderallocrunpos",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobBuilderAllocRunPos>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // shader_effect
    { "shader_effectcreatelineargradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShaderEffectCreateLinearGradient>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "shader_effectcreateradialgradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShaderEffectCreateRadialGradient>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "shader_effectcreateimageshader",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShaderEffectCreateImageShader>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "shader_effectcreatesweepgradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ShaderEffectCreateSweepGradient>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // typeface
    { "typeface_createdefault",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TypefaceCreateDefault>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "typeface_createfromfile",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TypefaceCreateFromFile>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "typeface_createfromstream",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TypefaceCreateFromStream>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // matrix
    { "matrix_reset",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<MatrixReset>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "matrix_concat",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<MatrixConcat>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "matrix_invert",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<MatrixInvert>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "matrix_setpolytopoly",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<MatrixSetPolyToPoly>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "matrix_prerotate",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<MatrixPreRotate>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "matrix_postscale",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<MatrixPostScale>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "matrix_posttranslate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<MatrixPostTranslate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "matrix_is_equal",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<MatrixIsEqual>(TestBase::DRAW_STYLE_COMPLEX); } },

    // mask_filter
    { "mask_filter_createblur",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<MaskFilterCreateBlur>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // color
    { "color_filtercreateblendmode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorFilterCreateBlendMode>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_filtercreatecompose",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorFilterCreateCompose>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_filtercreatematrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorFilterCreateMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_filtercreatelineartosrgbgamma",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorFilterCreateLinearToSrgbGamma>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_filtercreatesrgbgammatolinear",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorFilterCreateSrgbGammaToLinear>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_filtercreateluma",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorFilterCreateLuma>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_spacecreatesrgb",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorSpaceCreateSrgb>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "color_spacecreatesrgblinear",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ColorSpaceCreateSrgbLinear>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // bitmap and image
    { "bitmap_readpixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<BitmapReadPixels>(
                TestBase::DRAW_STYLE_COMPLEX, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE);
        } },
    { "image_buildfrombitmap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<ImageBuildFromBitmap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "bitmap_build",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<BitmapBuild>(TestBase::DRAW_STYLE_COMPLEX); } },
    { "bitmap_createfrompixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<BitmapCreateFromPixels>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // textblob
    { "textblob_builderallocrunpos",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<TextBlobBuilderAllocRunPos>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    // pen
    { "pen_reset",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<PenReset>(TestBase::DRAW_STYLE_COMPLEX); } },

    // sampling_option
    { "sampling_options_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SamplingOptionsCreate>(TestBase::DRAW_STYLE_COMPLEX,
                OH_Drawing_FilterMode::FILTER_MODE_LINEAR, OH_Drawing_MipmapMode::MIPMAP_MODE_NEAREST);
        } },

    // memory_stream
    { "memory_stream_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<MemoryStreamCreate>(TestBase::DRAW_STYLE_COMPLEX, true);
        } },
    { "surface_create_from_gpu_context",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SurfaceCreateFromGpuContext>(TestBase::DRAW_STYLE_COMPLEX, false);
        } }, // 只能用gpu来画，用cpu会闪退

    // font
    { "fontcounttext",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<FontCountText>(TestBase::DRAW_STYLE_COMPLEX); } },

    // brush
    { "brushrest",
        []() -> std::shared_ptr<TestBase> { return std::make_shared<BrushReset>(TestBase::DRAW_STYLE_COMPLEX); } },
    // performance test
    { "simple_performance_bitmap_readPixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapReadPixels>(
                TestBase::DRAW_STYLE_COMPLEX, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE);
        } },
    { "simple_performance_bitmap_build",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapBuild>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_createFromPixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapCreateFromPixels>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_getWidth",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapGetWidth>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_getHeight",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapGetHeight>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_getPixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapGetPixels>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_getColorFormat",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapGetColorFormat>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_getAlphaFormat",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapGetAlphaFormat>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_bitmap_getImageInfo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBitmapGetImageInfo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_copy",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushCopy>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_getAlpha",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushGetAlpha>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setAlpha",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetAlpha>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setBlendMode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetBlendMode>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_isAntiAlias",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushIsAntiAlias>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setAntiAlias",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetAntiAlias>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_getColor",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushGetColor>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setColor",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetColor>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setShaderEffect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetShaderEffect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_setShadowLayer",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushSetShadowLayer>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_getFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushGetFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_brush_reset",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceBrushReset>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_rotate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasRotate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawImageRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawImageRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_translate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasTranslate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_scale",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasScale>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_clear",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasClear>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_setMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasSetMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_resetMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasResetMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_readPixels",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasReadPixels>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_readPixelsToBitmap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasReadPixelsToBitmap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawImageRectWithSrc",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawImageRectWithSrc>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawShadow",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawShadow>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_skew",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasSkew>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawVertices",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawVertices>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawBitmapRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawBitmapRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawCircle",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawCircle>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawOval",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawOval>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawArc",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawArc>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawRoundRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawRoundRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawTextBlob",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawTextBlob>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_clipRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasClipRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_clipRoundRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasClipRoundRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_clipPath",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasClipPath>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawPath",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawPath>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawBitmap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawBitmap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawLayer",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawLayer>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawPoints",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawPoints>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawLine",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawLine>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawBackground",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawBackground>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawRegion",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawRegion>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_restoreToCount",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasRestoreToCount>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_save",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasSave>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawPixelMapRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawPixelMapRect>(TestBase::DRAW_STYLE_COMPLEX);
        } }, // OH_PixelMap_CreatePixelMap传入参数napi_env env无法获取，无法实现
    { "simple_performance_canvas_getTotalMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasGetTotalMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_concatMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasConcatMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_restore",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasRestore>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_getLocalClipBounds",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasGetLocalClipBounds>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_getSaveCount",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasGetSaveCount>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_getHeight",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasGetHeight>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_getWidth",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasGetWidth>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_destroy",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDestroy>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_attachPen",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasAttachPen>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_detachPen",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDetachPen>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_attachBrush",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasAttachBrush>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_detachBrush",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDetachBrush>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawPoint",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawPoint>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawColor",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawColor>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_drawSingleCharacter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasDrawSingleCharacter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_clipRegion",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasClipRegion>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_isClipEmpty",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasIsClipEmpty>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_canvas_getImageInfo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceCanvasGetImageInfo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_filter_createBlendMode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorFilterCreateBlendMode>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_filter_createCompose",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorFilterCreateCompose>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_filter_createMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorFilterCreateMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_filter_createLinearToSrgbGamma",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorFilterCreateLinearToSrgbGamma>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_filter_createSrgbGammaToLinear",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorFilterCreateSrgbGammaToLinear>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_filter_createLuma",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorFilterCreateLuma>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_space_createSrgb",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorSpaceCreateSrgb>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_space_createSrgbLinear",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorSpaceCreateSrgbLinear>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_color_setArgb",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceColorSetArgb>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_filter_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFilterCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_filter_setMaskFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFilterSetMaskFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_filter_setImageFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFilterSetImageFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_filter_setColorFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFilterSetColorFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_filter_getColorFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFilterGetColorFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_getFamilyCount",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrGetFamilyCount>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_matchFamilyStyle",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrMatchFamilyStyle>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_matchFamilyStyleCharacter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrMatchFamilyStyleCharacter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_matchFamily",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrMatchFamily>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_getFamilyName",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrGetFamilyName>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_createFontStyleSet",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrCreateFontStyleSet>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_mgr_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMgrCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    { "simple_performance_font_styleSet_createTypeface",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontStyleSetCreateTypeface>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_styleSet_getStyle",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontStyleSetFreeStyleName>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_styleSet_freeStyleName",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontStyleSetFreeStyleName>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_styleSet_matchStyle",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontStyleSetMatchStyle>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_styleSet_count",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontStyleSetCount>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_countText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontCountText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setBaselineSnap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetBaselineSnap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_isBaselineSnap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontIsBaselineSnap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_isSubpixel",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontIsSubpixel>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setForceAutoHinting",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetForceAutoHinting>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_isForceAutoHinting",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontIsForceAutoHinting>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getTextSize",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetTextSize>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_isLinearText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontIsLinearText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getTextSkewX",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetTextSkewX>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_isFakeBoldText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontIsFakeBoldText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setSubpixel",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetSubpixel>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setScaleX",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetScaleX>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getScaleX",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetScaleX>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setHinting",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetHinting>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getHinting",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetHinting>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setEmbeddedBitmaps",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetEmbeddedBitmaps>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_isEmbeddedBitmaps",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontIsEmbeddedBitmaps>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setEdging",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetEdging>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getEdging",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetEdging>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setFakeBoldText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetFakeBoldText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setLinearText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetLinearText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setTextSize",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetTextSize>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setTextSkewX",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetTextSkewX>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_setTypeface",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontSetTypeface>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getMetrics",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetMetrics>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getTypeface",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetTypeface>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_getWidths",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontGetWidths>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_textToGlyphs",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontTextToGlyphs>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_measureText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMeasureText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_font_measureSingleCharacter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceFontMeasureSingleCharacter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_image_filter_createBlur",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageFilterCreateBlur>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_image_filter_createFromColorFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageFilterCreateFromColorFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_image_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_image_buildFromBitmap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageBuildFromBitmap>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    { "simple_performance_image_getWidth",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageGetWidth>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_image_getHeight",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageGetHeight>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_image_getImageInfo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceImageGetImageInfo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_mask_filter_createBlur",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMaskFilterCreateBlur>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_reset",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixReset>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_concat",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixConcat>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_invert",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixInvert>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_setPolyToPoly",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixSetPolyToPoly>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_preRotate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixPreRotate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_postScale",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixPostScale>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_postTranslate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixPostTranslate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_is_equal",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixIsEqual>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_createRotation",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixCreateRotation>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_createScale",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixCreateScale>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_createTranslation",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixCreateTranslation>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_setMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixSetMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_getValue",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixGetValue>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_rotate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixRotate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_translate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixTranslate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_scale",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixScale>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_isIdentity",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixIsIdentity>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_setRectToRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixSetRectToRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_preScale",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixPreScale>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_preTranslate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixPreTranslate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_postRotate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixPostRotate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_mapPoints",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixMapPoints>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_mapRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixMapRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_matrix_getAll",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMatrixGetAll>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    { "simple_performance_path_effect_createDashPathEffect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathEffectCreateDashPathEffect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_lineTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathLineTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_arcTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathArcTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_quadTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathQuadTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_copy",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathCopy>(TestBase::DRAW_STYLE_COMPLEX);
        } },

    { "simple_performance_path_addOvalWithInitialPoint",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddOvalWithInitialPoint>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addArc",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddArc>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addPathWithMatrixAndMode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddPathWithMatrixAndMode>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_conicTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathConicTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_transformWithClip",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathTransformWithPerspectiveClip>(
                TestBase::DRAW_STYLE_COMPLEX, false);
        } },
    { "simple_performance_path_setFillType",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathSetFillType>(
                TestBase::DRAW_STYLE_COMPLEX, OH_Drawing_PathFillType::PATH_FILL_TYPE_WINDING);
        } },
    { "simple_performance_path_getLength",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathGetLength>(TestBase::DRAW_STYLE_COMPLEX, true);
        } },
    { "simple_performance_path_close",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathClose>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_offset",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathOffset>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_reset",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathReset>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_transform",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathTransform>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addOval",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddOval>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_contain",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathContains>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_cubicTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathCubicTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_rMoveTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathRMoveTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_rLineto",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathRLineTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_rQuadTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathRQuadTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_rConicTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathRConicTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_rCubicTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathRCubicTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addRectWithInitialCorner",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddRectWithInitialCorner>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addRoundRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddRoundRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addPath",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddPath>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addPathWithMode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddPathWithMode>(
                TestBase::DRAW_STYLE_COMPLEX, OH_Drawing_PathAddMode::PATH_ADD_MODE_APPEND);
        } },
    { "simple_performance_path_addPathWithOffsetAndMode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddPathWithOffsetAndMode>(
                TestBase::DRAW_STYLE_COMPLEX, OH_Drawing_PathAddMode::PATH_ADD_MODE_APPEND);
        } },
    { "simple_performance_path_moveTo",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathMoveTo>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addCircle",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddCircle>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_addPolygon",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathAddPolygon>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_getBounds",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathGetBounds>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_isClosed",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathIsClosed>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_getPositionTangent",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathGetPositionTangent>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_op",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathOp>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_getMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathGetMatrix>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_path_buildFromSvgString",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePathBuildFromSvgString>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_copy",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenCopy>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getAlpha",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetAlpha>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setAlpha",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetAlpha>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setBlendMode",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetBlendMode>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_isAntiAlias",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenIsAntiAlias>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setAntiAlias",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetAntiAlias>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getColor",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetColor>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setColor",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetColor>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getWidth",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetWidth>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setWidth",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetWidth>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getMiterLimit",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetMiterLimit>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setMiterLimit",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetMiterLimit>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getCap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetCap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setCap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetCap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getJoin",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetJoin>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setJoin",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetJoin>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getFilter",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetFilter>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setShaderEffect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetShaderEffect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setPathEffect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetPathEffect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_setShadowLayer",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenSetShadowLayer>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_getFillPath",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenGetFillPath>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pen_reset",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePenReset>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pixel_map_getFromNativePixelMap",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePixelMapGetFromNativePixelMap>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pixel_map_getFromOhPixelMapNative",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePixelMapGetFromOhPixelMapNative>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_pixel_map_dissolve",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePixelMapDissolve>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_point_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePointCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_point_getX",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePointGetX>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_point_getY",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePointGetY>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_point_set",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformancePointSet>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_intersect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectIntersect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_join",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectJoin>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_setLeft",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectSetLeft>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_setTop",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectSetTop>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_setRight",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectSetRight>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_setBottom",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectSetBottom>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_getLeft",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectGetLeft>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_getTop",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectGetTop>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_getRight",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectGetRight>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_getBottom",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectGetBottom>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_getHeight",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectGetHeight>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_getWidth",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectGetWidth>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_rect_copy",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRectCopy>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_region_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRegionCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_region_setRect",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRegionSetRect>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_region_contains",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRegionContains>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_region_op",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRegionOp>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_region_setPath",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRegionSetPath>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_round_rect_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRoundRectCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_round_rect_setCorner",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRoundRectSetCorner>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_round_rect_getCorner",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRoundRectGetCorner>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_round_rect_offset",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceRoundRectOffset>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_sampling_options_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceSamplingOptionsCreate>(TestBase::DRAW_STYLE_COMPLEX,
                OH_Drawing_FilterMode::FILTER_MODE_LINEAR, OH_Drawing_MipmapMode::MIPMAP_MODE_NEAREST);
        } },
    { "simple_performance_shader_effect_createLinearGradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateLinearGradient>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createRadialGradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateRadialGradient>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createImageShader",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateImageShader>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createSweepGradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateSweepGradient>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createLinearGradientWithLocalMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateLinearGradientWithLocalMatrix>(
                TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createRadialGradientWithLocalMatrix",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateRadialGradientWithLocalMatrix>(
                TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createColorShader",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateColorShader>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shader_effect_createTwoPointConicalGradient",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShaderEffectCreateTwoPointConicalGradient>(
                TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_shadow_layer_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceShadowLayerCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_builderCreate",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobBuilderCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_createFromText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobCreateFromText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_createFromPosText",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobCreateFromPosText>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_createFromString",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobCreateFromString>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_getBounds",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobGetBounds>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_builderAllocRunPos",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobBuilderAllocRunPos>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_uniqueID",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobUniqueID>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_text_blob_builderMake",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTextBlobBuilderMake>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_typeface_createDefault",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTypefaceCreateDefault>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_typeface_createFromFile",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTypefaceCreateFromFile>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_typeface_createFromStream",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceTypefaceCreateFromStream>(TestBase::DRAW_STYLE_COMPLEX);
        } },
    { "simple_performance_memory_stream_create",
        []() -> std::shared_ptr<TestBase> {
            return std::make_shared<SimplePerformanceMemoryStreamCreate>(TestBase::DRAW_STYLE_COMPLEX);
        } },
};

std::unordered_map<std::string, std::function<std::shared_ptr<TestBase>()>> StabilityCpuMap = {
    { "aarectmodes", []() -> std::shared_ptr<TestBase> { return std::make_shared<AARectModes>(); } },
};
} // namespace

std::shared_ptr<TestBase> TestCaseFactory::GetFunctionCpuCase(std::string caseName)
{
    if (FunctionalCpuMap.find(caseName) == FunctionalCpuMap.end()) {
        DRAWING_LOGE("caseName error");
        return nullptr;
    }

    return FunctionalCpuMap.find(caseName)->second();
}

std::shared_ptr<TestBase> TestCaseFactory::GetPerformanceCpuCase(std::string caseName)
{
    if (PerformanceCpuMap.find(caseName) == PerformanceCpuMap.end()) {
        DRAWING_LOGE("caseName error");
        return nullptr;
    }

    return PerformanceCpuMap.find(caseName)->second();
}

std::shared_ptr<TestBase> TestCaseFactory::GetStabilityCpuCase(std::string caseName)
{
    if (StabilityCpuMap.find(caseName) == StabilityCpuMap.end()) {
        DRAWING_LOGE("caseName error");
        return nullptr;
    }

    return StabilityCpuMap.find(caseName)->second();
}

std::unordered_map<std::string, std::function<std::shared_ptr<TestBase>()>> TestCaseFactory::GetFunctionCpuCaseAll()
{
    return FunctionalCpuMap;
}

std::unordered_map<std::string, std::function<std::shared_ptr<TestBase>()>> TestCaseFactory::GetStabilityCpuCaseAll()
{
    return StabilityCpuMap;
}
