SDK_DIR ?= /srv/armv7-thumb-min-debug/root/VGLite

.phony: all install

all: test_cases


test_cases: 
	@$(MAKE) -C samples/tutorials/clear
	@$(MAKE) -C samples/tutorials/clock
	@$(MAKE) -C samples/tutorials/cache_command
	@$(MAKE) -C samples/tutorials/rotate
	@$(MAKE) -C samples/tutorials/vector
	@$(MAKE) -C samples/tutorials/vector_upload
	@$(MAKE) -C samples/tutorials/ft255
	@$(MAKE) -C samples/tutorials/multi_draw
	@$(MAKE) -C samples/tutorials/tiger
	@$(MAKE) -C samples/tutorials/ui
	@$(MAKE) -C samples/tutorials/tiled
	@$(MAKE) -C samples/tutorials/linearGrad
	@$(MAKE) -C samples/tutorials/radialGrad
	@$(MAKE) -C samples/tutorials/patternFill
	@$(MAKE) -C samples/tutorials/glyphs2
	@$(MAKE) -C samples/tutorials/unit_test
	@$(MAKE) -C samples/tutorials/unit_test1
	@$(MAKE) -C samples/tutorials/imgA4
	@$(MAKE) -C samples/tutorials/imgA8
	@$(MAKE) -C samples/tutorials/imgIndex
	@$(MAKE) -C samples/tutorials/parking
	@$(MAKE) -C samples/tutorials/global_alpha
	@$(MAKE) -C samples/tutorials/rgba8_etc2
	@$(MAKE) -C samples/tutorials/colorkey
	@$(MAKE) -C samples/tutorials/lossy
	@$(MAKE) -C samples/tutorials/double_image
	@$(MAKE) -C samples/tutorials/format24bit
	@$(MAKE) -C samples/tutorials/ARGB2222
	@$(MAKE) -C samples/tutorials/dither
	@$(MAKE) -C samples/tutorials/yuv_input
	@$(MAKE) -C samples/tutorials/arc_path
	@$(MAKE) -C samples/tutorials/decnano_compress
	@$(MAKE) -C samples/tutorials/stroke
	@$(MAKE) -C samples/tutorials/linearGradient
	@$(MAKE) -C samples/tutorials/mask
	@$(MAKE) -C samples/tutorials/scissor
	@$(MAKE) -C samples/tutorials/mirror
	@$(MAKE) -C samples/tutorials/gamma
	@$(MAKE) -C samples/tutorials/new_blend_mode
	@$(MAKE) -C samples/tutorials/color_transformation
	@$(MAKE) -C samples/tutorials/24bit_planar
	@$(MAKE) -C samples/tutorials/imgIndex_endian
	@$(MAKE) -C samples/tutorials/recolor
	@$(MAKE) -C samples/tutorials/blend_lvgl
	@$(MAKE) -C samples/tutorials/pixel_matrix
	@$(MAKE) -C samples/tutorials/gaussian_blur3x3
	@$(MAKE) -C samples/tutorials/stencil
	@$(MAKE) -C samples/tutorials/16pixels_align
	@$(MAKE) -C samples/tutorials/blend_premultiply
	@$(MAKE) -C samples/tutorials/scale
	@$(MAKE) -C samples/tutorials/blend_mode_test
	@$(MAKE) -C samples/tutorials/rotate_along_point
	@$(MAKE) -C samples/tutorials/decnano_2_0
	@$(MAKE) -C samples/tutorials/decnano_3_0
	@$(MAKE) -C samples/tutorials/blend_blit_pattern_test
	@$(MAKE) -C samples/tutorials/call_second_round
	@$(MAKE) -C samples/tutorials/yuv_tiled_input
	@$(MAKE) -C samples/tutorials/yuy2_input
	@$(MAKE) -C samples/tutorials/uyvy_input
	@$(MAKE) -C samples/tutorials/render_accuracy_test
	@$(MAKE) -C samples/tutorials/blend_global_test
	@$(MAKE) -C samples/tutorials/pool
	@$(MAKE) -C samples/tutorials/yuv_nv24_input
	@$(MAKE) -C samples/tutorials/scale_performance_test
	@$(MAKE) -C samples/tutorials/arc_stroke_test
	@$(MAKE) -C samples/tutorials/painttype
	@$(MAKE) -C samples/tutorials/screen_copy
	@$(MAKE) -C samples/tutorials/alignment_check
	@$(MAKE) -C samples/tutorials/character
	@$(MAKE) -C samples/tutorials/character_pre_upload
	@$(MAKE) -C samples/tutorials/clippath_mask
	@$(MAKE) -C samples/tutorials/A124_A8L8
	@$(MAKE) -C samples/tutorials/blend_premul_combo
	@$(MAKE) -C samples/tutorials/yuv_to_rgb
	@$(MAKE) -C samples/tutorials/mask_A24
	@$(MAKE) -C samples/tutorials/save_a
	@$(MAKE) -C samples/tutorials/ellipse
	@$(MAKE) -C samples/tutorials/stroke_fast_mode
	@$(MAKE) -C samples/tutorials/conicGrad

	
install: all $(SDK_DIR)/samples
	@cp -rf bin/* $(SDK_DIR)/samples

clean:
	@rm -rf bin
#	@$(MAKE) -C samples/tiger_compress_test clean
	@$(MAKE) -C samples/tutorials/clear clean
	@$(MAKE) -C samples/tutorials/clock clean
	@$(MAKE) -C samples/tutorials/cache_command clean
	@$(MAKE) -C samples/tutorials/rotate clean
	@$(MAKE) -C samples/tutorials/vector clean
	@$(MAKE) -C samples/tutorials/vector_upload clean
	@$(MAKE) -C samples/tutorials/ft255 clean
	@$(MAKE) -C samples/tutorials/multi_draw clean
	@$(MAKE) -C samples/tutorials/tiger clean
	@$(MAKE) -C samples/tutorials/ui clean
	@$(MAKE) -C samples/tutorials/tiled clean
	@$(MAKE) -C samples/tutorials/linearGrad clean
	@$(MAKE) -C samples/tutorials/radialGrad clean
	@$(MAKE) -C samples/tutorials/patternFill clean
	@$(MAKE) -C samples/tutorials/glyphs2 clean
	@$(MAKE) -C samples/tutorials/unit_test clean
	@$(MAKE) -C samples/tutorials/unit_test1 clean
	@$(MAKE) -C samples/tutorials/imgA4 clean
	@$(MAKE) -C samples/tutorials/imgA8 clean
	@$(MAKE) -C samples/tutorials/imgIndex clean
	@$(MAKE) -C samples/tutorials/parking clean
	@$(MAKE) -C samples/tutorials/global_alpha clean
	@$(MAKE) -C samples/tutorials/rgba8_etc2 clean
	@$(MAKE) -C samples/tutorials/colorkey clean
	@$(MAKE) -C samples/tutorials/lossy clean
	@$(MAKE) -C samples/tutorials/double_image clean
	@$(MAKE) -C samples/tutorials/format24bit clean
	@$(MAKE) -C samples/tutorials/ARGB2222 clean
	@$(MAKE) -C samples/tutorials/dither clean
	@$(MAKE) -C samples/tutorials/yuv_input clean
	@$(MAKE) -C samples/tutorials/uyvy_input clean
	@$(MAKE) -C samples/tutorials/arc_path clean
	@$(MAKE) -C samples/tutorials/decnano_compress clean
	@$(MAKE) -C samples/tutorials/stroke clean
	@$(MAKE) -C samples/tutorials/linearGradient clean
	@$(MAKE) -C samples/tutorials/mask clean
	@$(MAKE) -C samples/tutorials/scissor clean
	@$(MAKE) -C samples/tutorials/mirror clean
	@$(MAKE) -C samples/tutorials/gamma clean
	@$(MAKE) -C samples/tutorials/new_blend_mode clean
	@$(MAKE) -C samples/tutorials/color_transformation clean
	@$(MAKE) -C samples/tutorials/24bit_planar clean
	@$(MAKE) -C samples/tutorials/imgIndex_endian clean
	@$(MAKE) -C samples/tutorials/recolor clean
	@$(MAKE) -C samples/tutorials/blend_lvgl clean
	@$(MAKE) -C samples/tutorials/pixel_matrix clean
	@$(MAKE) -C samples/tutorials/gaussian_blur3x3 clean
	@$(MAKE) -C samples/tutorials/stencil clean
	@$(MAKE) -C samples/tutorials/16pixels_align clean
	@$(MAKE) -C samples/tutorials/blend_premultiply clean
	@$(MAKE) -C samples/tutorials/scale clean
	@$(MAKE) -C samples/tutorials/blend_mode_test clean
	@$(MAKE) -C samples/tutorials/rotate_along_point clean
	@$(MAKE) -C samples/tutorials/decnano_2_0 clean
	@$(MAKE) -C samples/tutorials/decnano_3_0 clean
	@$(MAKE) -C samples/tutorials/blend_blit_pattern_test clean
	@$(MAKE) -C samples/tutorials/call_second_round clean
	@$(MAKE) -C samples/tutorials/yuv_tiled_input clean
	@$(MAKE) -C samples/tutorials/yuy2_input clean
	@$(MAKE) -C samples/tutorials/render_accuracy_test clean
	@$(MAKE) -C samples/tutorials/blend_global_test clean
	@$(MAKE) -C samples/tutorials/pool clean
	@$(MAKE) -C samples/tutorials/yuv_nv24_input clean
	@$(MAKE) -C samples/tutorials/scale_performance_test clean
	@$(MAKE) -C samples/tutorials/arc_stroke_test clean
	@$(MAKE) -C samples/tutorials/painttype clean
	@$(MAKE) -C samples/tutorials/screen_copy clean
	@$(MAKE) -C samples/tutorials/alignment_check clean
	@$(MAKE) -C samples/tutorials/character clean
	@$(MAKE) -C samples/tutorials/character_pre_upload clean
	@$(MAKE) -C samples/tutorials/clippath_mask clean
	@$(MAKE) -C samples/tutorials/A124_A8L8 clean
	@$(MAKE) -C samples/tutorials/blend_premul_combo clean
	@$(MAKE) -C samples/tutorials/yuv_to_rgb clean
	@$(MAKE) -C samples/tutorials/mask_A24 clean
	@$(MAKE) -C samples/tutorials/save_a clean
	@$(MAKE) -C samples/tutorials/ellipse clean
	@$(MAKE) -C samples/tutorials/stroke_fast_mode clean
	@$(MAKE) -C samples/tutorials/conicGrad clean
	
$(SDK_DIR)/samples:
	@mkdir -p $(SDK_DIR)/samples
