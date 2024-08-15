# the minimum version of CMake.
cmake_minimum_required(VERSION 3.4.1)
project(MyApplication_0202sdk)

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include)

add_library(entry SHARED
    hello.cpp
    plugin/plugin_manager.cpp
    my_xcomponent.cpp
    test_base.cpp
    test_common.cpp
    testcasefactory.cpp
    dm/aa_rect_modes.cpp
    dm/blur_circles.cpp
    dm/blur_large_rrects.cpp
    dm/add_arc.cpp
    dm/font_regen.cpp
    dm/alpha_image.cpp
    dm/shadowutils.cpp
    dm/clipped_cubic.cpp
    dm/circular_arcs.cpp
    dm/largeclippedpath.cpp
    dm/filltypes.cpp
    dm/dashing.cpp
    dm/path_interior.cpp
    dm/strokes.cpp
    dm/alpha_gradients.cpp
    dm/convex_paths.cpp
    dm/gradient_dirty_laundry.cpp
    dm/fill_types_persp.cpp
    dm/arcofzorro.cpp
    dm/stroke_rect_shader.cpp
    dm/luma_filter.cpp
    dm/bugfix7792.cpp
    dm/points_mask_filter.cpp
    dm/clip_cubic.cpp
    dm/points.cpp
    dm/onebadarc.cpp
    dm/skbug_8955.cpp
    dm/conic_paths.cpp
    dm/bitmaprect.cpp
    dm/newsurface.cpp
    dm/drawbitmaprect.cpp
    dm/anisotropic.cpp
    interface/canvas_test.cpp
    interface/text_blob_test.cpp
    interface/path_test.cpp
    interface/bitmap_test.cpp
    interface/color_test.cpp
    interface/matrix_test.cpp
    interface/mask_filter_test.cpp
    interface/shader_effect_test.cpp
    interface/typeface_test.cpp
    interface/pen_test.cpp
    interface/brush_test.cpp
    interface/font_test.cpp
    interface/memory_stream_test.cpp
    interface/sample_option_test.cpp
    interface/surface_test.cpp

    function/brush_is_anti_alias.cpp
    function/brush_set_color.cpp
    function/brush_get_color.cpp
    function/brush_get_alpha.cpp
    function/brush_set_shader_effect.cpp
    function/canvas_detach_pen_err.cpp
    function/canvas_detach_brush_err.cpp
    function/canvas_get_save_count1.cpp
    function/canvas_draw_line1.cpp
    function/canvas_draw_back_ground.cpp
    function/canvas_draw_region1.cpp
    function/canvas_draw_point.cpp
    function/canvas_draw_points1.cpp
    function/canvas_draw_oval1.cpp
    function/canvas_clip_round_rect1.cpp
    function/canvas_skew1.cpp
    function/canvas_reset_matrix1.cpp
    function/canvas_draw_image_rect_with_src1.cpp
    function/canvas_draw_vertices1.cpp
    function/color_set_argb.cpp
    function/pen_set_shader_effect.cpp
    function/pen_get_miter_limit.cpp
    function/pen_get_alpha.cpp
    function/pen_get_color.cpp
    function/pen_is_anti_alias.cpp
    function/filter_set_mask_filter.cpp
    function/filter_set_color_filter.cpp
    function/matrix_set_matrix.cpp
    function/matrix_set_poly_to_poly.cpp
    function/bitmap_create_from_pixels1.cpp
    function/bitmap_build1.cpp
    function/bitmap_get_width.cpp
    function/bitmap_get_height.cpp
    function/canvas_draw_color.cpp
    function/canvas_is_clip_empty.cpp
    function/canvas_get_image_info.cpp
    function/canvas_clip_region.cpp
    function/image_build_from_bitmap1.cpp
)

add_library(myxnode SHARED
    my_xnode.cpp
    test_base.cpp
    testcasefactory.cpp
    test_common.cpp
    dm/aa_rect_modes.cpp
    dm/blur_circles.cpp
    dm/blur_large_rrects.cpp
    dm/add_arc.cpp
    dm/font_regen.cpp
    dm/alpha_image.cpp
    dm/shadowutils.cpp
    dm/clipped_cubic.cpp
    dm/circular_arcs.cpp
    dm/largeclippedpath.cpp
    dm/filltypes.cpp
    dm/dashing.cpp
    dm/path_interior.cpp
    dm/strokes.cpp
    dm/alpha_gradients.cpp
    dm/convex_paths.cpp
    dm/gradient_dirty_laundry.cpp
    dm/fill_types_persp.cpp
    dm/arcofzorro.cpp
    dm/stroke_rect_shader.cpp
    dm/luma_filter.cpp
    dm/bugfix7792.cpp
    dm/points_mask_filter.cpp
    dm/clip_cubic.cpp
    dm/points.cpp
    dm/onebadarc.cpp
    dm/skbug_8955.cpp
    dm/conic_paths.cpp
    dm/bitmaprect.cpp
    dm/newsurface.cpp
    dm/drawbitmaprect.cpp
    dm/anisotropic.cpp
    interface/canvas_test.cpp
    interface/text_blob_test.cpp
    interface/path_test.cpp
    interface/bitmap_test.cpp
    interface/color_test.cpp
    interface/matrix_test.cpp
    interface/mask_filter_test.cpp
    interface/shader_effect_test.cpp
    interface/typeface_test.cpp
    interface/pen_test.cpp
    interface/brush_test.cpp
    interface/font_test.cpp
    interface/memory_stream_test.cpp
    interface/sample_option_test.cpp
    interface/surface_test.cpp

    function/brush_is_anti_alias.cpp
    function/brush_set_color.cpp
    function/brush_get_color.cpp
    function/brush_get_alpha.cpp
    function/brush_set_shader_effect.cpp
    function/canvas_detach_pen_err.cpp
    function/canvas_detach_brush_err.cpp
    function/canvas_get_save_count1.cpp
    function/canvas_draw_line1.cpp
    function/canvas_draw_back_ground.cpp
    function/canvas_draw_region1.cpp
    function/canvas_draw_point.cpp
    function/canvas_draw_points1.cpp
    function/canvas_draw_oval1.cpp
    function/canvas_clip_round_rect1.cpp
    function/canvas_skew1.cpp
    function/canvas_reset_matrix1.cpp
    function/canvas_draw_image_rect_with_src1.cpp
    function/canvas_draw_vertices1.cpp
    function/color_set_argb.cpp
    function/pen_set_shader_effect.cpp
    function/pen_get_miter_limit.cpp
    function/pen_get_alpha.cpp
    function/pen_get_color.cpp
    function/pen_is_anti_alias.cpp
    function/filter_set_mask_filter.cpp
    function/filter_set_color_filter.cpp
    function/matrix_set_matrix.cpp
    function/matrix_set_poly_to_poly.cpp
    function/bitmap_create_from_pixels1.cpp
    function/bitmap_build1.cpp
    function/bitmap_get_width.cpp
    function/bitmap_get_height.cpp
    function/canvas_draw_color.cpp
    function/canvas_is_clip_empty.cpp
    function/canvas_get_image_info.cpp
    function/canvas_clip_region.cpp
    function/image_build_from_bitmap1.cpp
)

find_library(
    # Sets the name of the path variable.
    hilog-lib
    # Specifies the name of the NDK library that
    # you want CMake to locate.
    hilog_ndk.z
)
target_link_libraries(entry PUBLIC EGL)
target_link_libraries(entry PUBLIC GLESv3)
target_link_libraries(entry PUBLIC ${hilog-lib})
target_link_libraries(entry PUBLIC libace_napi.z.so)
target_link_libraries(entry PUBLIC libace_ndk.z.so)
target_link_libraries(entry PUBLIC libnative_window.so)
target_link_libraries(entry PUBLIC libnative_drawing.so)
target_link_libraries(entry PUBLIC libimage_packer_ndk.z.so)
target_link_libraries(entry PUBLIC libpixelmap_ndk.z.so)
target_link_libraries(entry PUBLIC libimage_source.so)
target_link_libraries(entry PUBLIC libimage_packer.so)
target_link_libraries(entry PUBLIC libpixelmap.so)


target_link_libraries(myxnode PUBLIC ${hilog-lib})
target_link_libraries(myxnode PUBLIC libace_napi.z.so)
target_link_libraries(myxnode PUBLIC libace_ndk.z.so)
target_link_libraries(myxnode PUBLIC libnative_window.so)
target_link_libraries(myxnode PUBLIC libnative_drawing.so)
target_link_libraries(myxnode PUBLIC libimage_packer_ndk.z.so)
target_link_libraries(myxnode PUBLIC libpixelmap_ndk.z.so)
target_link_libraries(myxnode PUBLIC libimage_source.so)
target_link_libraries(myxnode PUBLIC libimage_packer.so)
target_link_libraries(myxnode PUBLIC libpixelmap.so)