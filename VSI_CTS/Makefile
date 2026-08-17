SDK_DIR ?= /srv/armv7-thumb-min-debug/root/VGLite

.phony: all install

all: test_cases

test_cases:
	@$(MAKE) -C samples/clear
	@$(MAKE) -C samples/clock
	@$(MAKE) -C samples/rotate
	@$(MAKE) -C samples/vector
	@$(MAKE) -C samples/vector_upload
	@$(MAKE) -C samples/ft255
	@$(MAKE) -C samples/multi_draw
	@$(MAKE) -C samples/tiger
	@$(MAKE) -C samples/ui
	@$(MAKE) -C samples/tiled
	@$(MAKE) -C samples/linearGrad
	@$(MAKE) -C samples/radialGrad
	@$(MAKE) -C samples/patternFill
	@$(MAKE) -C samples/glyphs2
	@$(MAKE) -C samples/unit_test
	@$(MAKE) -C samples/unit_test1
	@$(MAKE) -C samples/imgA4
	@$(MAKE) -C samples/imgA8
	@$(MAKE) -C samples/imgIndex
	@$(MAKE) -C samples/parking
	@$(MAKE) -C samples/global_alpha
	@$(MAKE) -C samples/rgba8_etc2
	@$(MAKE) -C samples/colorkey
	@$(MAKE) -C samples/lossy
	@$(MAKE) -C samples/double_image
	@$(MAKE) -C samples/format24bit
	@$(MAKE) -C samples/ARGB2222
	@$(MAKE) -C samples/dither
	@$(MAKE) -C samples/yuv_input
	@$(MAKE) -C samples/arc_path
	@$(MAKE) -C samples/decnano_compress
	@$(MAKE) -C samples/stroke
	@$(MAKE) -C samples/linearGradient
	@$(MAKE) -C samples/mask
	@$(MAKE) -C samples/scissor
	@$(MAKE) -C samples/mirror
	@$(MAKE) -C samples/gamma
	@$(MAKE) -C samples/new_blend_mode
	@$(MAKE) -C samples/color_transformation
	@$(MAKE) -C samples/24bit_planar
	@$(MAKE) -C samples/imgIndex_endian
	@$(MAKE) -C samples/recolor
	@$(MAKE) -C samples/blend_lvgl
	@$(MAKE) -C samples/pixel_matrix
	@$(MAKE) -C samples/gaussian_blur3x3
	@$(MAKE) -C samples/stencil
	@$(MAKE) -C samples/16pixels_align
	@$(MAKE) -C samples/blend_premultiply
	@$(MAKE) -C samples/wrap_user_memory
	@$(MAKE) -C samples/scale
	@$(MAKE) -C samples/blend_mode_test
	@$(MAKE) -C samples/rotate_along_point
	@$(MAKE) -C samples/decnano_2_0
	@$(MAKE) -C samples/decnano_3_0
	@$(MAKE) -C samples/blend_blit_pattern_test
	@$(MAKE) -C samples/call_second_round
	@$(MAKE) -C samples/yuv_tiled_input
	@$(MAKE) -C samples/yuy2_input
	@$(MAKE) -C samples/render_accuracy_test
	@$(MAKE) -C samples/blend_global_test
	@$(MAKE) -C samples/pool
	@$(MAKE) -C samples/yuv_nv24_input
	@$(MAKE) -C samples/scale_performance_test
	@$(MAKE) -C samples/arc_stroke_test
	@$(MAKE) -C samples/painttype
	@$(MAKE) -C samples/screen_copy
	@$(MAKE) -C samples/alignment_check
	@$(MAKE) -C samples/character
	@$(MAKE) -C samples/character_pre_upload
	@$(MAKE) -C samples/yuv_map_input
	@$(MAKE) -C samples/clippath_mask
	@$(MAKE) -C samples/A124_A8L8
	@$(MAKE) -C samples/conicGradient
install: all $(SDK_DIR)/samples
	@cp -rf bin/* $(SDK_DIR)/samples

clean:
	@rm -rf bin
	@$(MAKE) -C samples/clear clean
	@$(MAKE) -C samples/clock clean
	@$(MAKE) -C samples/rotate clean
	@$(MAKE) -C samples/vector clean
	@$(MAKE) -C samples/vector_upload clean
	@$(MAKE) -C samples/ft255 clean
	@$(MAKE) -C samples/multi_draw clean
	@$(MAKE) -C samples/tiger clean
	@$(MAKE) -C samples/ui clean
	@$(MAKE) -C samples/tiled clean
	@$(MAKE) -C samples/linearGrad clean
	@$(MAKE) -C samples/patternFill clean
	@$(MAKE) -C samples/glyphs2 clean
	@$(MAKE) -C samples/unit_test clean
	@$(MAKE) -C samples/unit_test1 clean
	@$(MAKE) -C samples/imgA4 clean
	@$(MAKE) -C samples/imgA8 clean
	@$(MAKE) -C samples/imgIndex clean
	@$(MAKE) -C samples/parking clean
	@$(MAKE) -C samples/global_alpha clean
	@$(MAKE) -C samples/rgba8_etc2 clean
	@$(MAKE) -C samples/colorkey clean
	@$(MAKE) -C samples/lossy clean
	@$(MAKE) -C samples/double_image clean
	@$(MAKE) -C samples/format24bit clean
	@$(MAKE) -C samples/ARGB2222 clean
	@$(MAKE) -C samples/dither clean
	@$(MAKE) -C samples/yuv_input clean
	@$(MAKE) -C samples/arc_path clean
	@$(MAKE) -C samples/decnano_compress clean
	@$(MAKE) -C samples/stroke clean
	@$(MAKE) -C samples/linearGradient clean
	@$(MAKE) -C samples/mask clean
	@$(MAKE) -C samples/scissor clean
	@$(MAKE) -C samples/mirror clean
	@$(MAKE) -C samples/gamma clean
	@$(MAKE) -C samples/new_blend_mode clean
	@$(MAKE) -C samples/color_transformation clean
	@$(MAKE) -C samples/24bit_planar clean
	@$(MAKE) -C samples/imgIndex_endian clean
	@$(MAKE) -C samples/recolor clean
	@$(MAKE) -C samples/blend_lvgl clean
	@$(MAKE) -C samples/pixel_matrix clean
	@$(MAKE) -C samples/gaussian_blur3x3 clean
	@$(MAKE) -C samples/stencil clean
	@$(MAKE) -C samples/16pixels_align clean
	@$(MAKE) -C samples/blend_premultiply clean
	@$(MAKE) -C samples/wrap_user_memory clean
	@$(MAKE) -C samples/scale clean
	@$(MAKE) -C samples/blend_mode_test clean
	@$(MAKE) -C samples/rotate_along_point clean
	@$(MAKE) -C samples/decnano_2_0 clean
	@$(MAKE) -C samples/blend_blit_pattern_test clean
	@$(MAKE) -C samples/call_second_round clean
	@$(MAKE) -C samples/yuv_tiled_input clean
	@$(MAKE) -C samples/yuy2_input clean
	@$(MAKE) -C samples/render_accuracy_test clean
	@$(MAKE) -C samples/blend_global_test clean
	@$(MAKE) -C samples/pool clean
	@$(MAKE) -C samples/yuv_nv24_input clean
	@$(MAKE) -C samples/scale_performance_test clean
	@$(MAKE) -C samples/arc_stroke_test clean
	@$(MAKE) -C samples/painttype clean
	@$(MAKE) -C samples/screen_copy clean
	@$(MAKE) -C samples/alignment_check clean
	@$(MAKE) -C samples/character clean
	@$(MAKE) -C samples/character_pre_upload clean
	@$(MAKE) -C samples/clippath_mask clean
	@$(MAKE) -C samples/A124_A8L8 clean
	@$(MAKE) -C samples/conicGradient clean
$(SDK_DIR)/samples:
	@mkdir -p $(SDK_DIR)/samples
