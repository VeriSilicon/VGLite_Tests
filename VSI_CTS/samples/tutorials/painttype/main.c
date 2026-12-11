/*
 Resolution: 64 x 64 (paint buffers)
 Format: VG_LITE_RGBA8888
 Transformation: None
 Alpha Blending: None (VG_LITE_MULTIPLY_IMAGE_MODE)
 Related APIs: vg_lite_set_linear_grad/vg_lite_draw_linear_grad/vg_lite_set_radial_grad/vg_lite_draw_radial_grad/vg_lite_draw_pattern/vg_lite_blit
 Description: Test the buffer paintType feature: paint the image buffer with VG_LITE_PAINT_COLOR, VG_LITE_PAINT_LINEAR_GRADIENT, VG_LITE_PAINT_RADIAL_GRADIENT and VG_LITE_PAINT_PATTERN, then blit it onto the background in multiply mode. Linear/radial parts are gated by gcFEATURE_BIT_VG_LINEAR_GRADIENT_EXT / gcFEATURE_BIT_VG_RADIAL_GRADIENT.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

vg_lite_buffer_t buffer_bg;
vg_lite_buffer_t buffer_image;
vg_lite_buffer_t buffer_radial_paint;
vg_lite_buffer_t buffer_linear_paint;
vg_lite_buffer_t buffer_pattern_paint;
vg_lite_buffer_t buffer_pattern_image;

char path_data[] = {
    2, 0, 0,
    4, 64, 0,
    4, 64, 64,
    4, 0, 64,
    0,
};

vg_lite_path_t path = {
    { 0,   0,
      64, 64 },
    VG_LITE_HIGH,
    VG_LITE_S8,
    {0},
    sizeof(path_data),
    path_data,
    1
};

void cleanup(void)
{
    if (buffer_bg.handle != NULL) {
        vg_lite_free(&buffer_bg);
    }
    if (buffer_image.handle != NULL) {
        vg_lite_free(&buffer_image);
    }
	if (buffer_radial_paint.handle != NULL) {
        vg_lite_free(&buffer_radial_paint);
    }
	if (buffer_linear_paint.handle != NULL) {
        vg_lite_free(&buffer_linear_paint);
    }
	if (buffer_pattern_paint.handle != NULL) {
        vg_lite_free(&buffer_pattern_paint);
    }
    if (buffer_pattern_image.handle != NULL) {
        vg_lite_free(&buffer_pattern_image);
    }
	
    vg_lite_clear_path(&path);

    vg_lite_close();
}

int main(int argc, const char* argv[])
{

    vg_lite_init(64, 64);

    buffer_image.width = 64;
    buffer_image.height = 64;
    buffer_image.format = VG_LITE_RGBA8888;
    vg_lite_allocate(&buffer_image);
    vg_lite_clear(&buffer_image, NULL, 0XFFFF8000);
    vg_lite_finish();

    vg_lite_matrix_t mat_buff;
    buffer_bg.width = 64;
    buffer_bg.height = 64;
    buffer_bg.format = VG_LITE_RGBA8888;
    vg_lite_allocate(&buffer_bg);
    vg_lite_identity(&mat_buff);
    vg_lite_clear(&buffer_bg, NULL, 0XFFCC00FF);
    vg_lite_finish();

    buffer_image.image_mode = VG_LITE_MULTIPLY_IMAGE_MODE;
    buffer_image.paintType = VG_LITE_PAINT_COLOR;
    vg_lite_clear(&buffer_bg, NULL, 0XFFCC00FF);
    vg_lite_blit(&buffer_bg, &buffer_image, &mat_buff, VG_LITE_BLEND_NONE, 0xff808080, VG_LITE_FILTER_LINEAR);
    vg_lite_finish();
    vg_lite_save_png("painttype_color.png", &buffer_bg);

    if (vg_lite_query_feature(gcFEATURE_BIT_VG_LINEAR_GRADIENT_EXT))
    {
        vg_lite_ext_linear_gradient_t linear_grad;
        vg_lite_color_ramp_t vg_color_ramp[] =
        {
            {
                0.1f,
                0.9f, 0.2f, 0.0f, 1.0f
            },
            {
                0.45f,
                0.0f, 8.0f, 0.3f, 0.8f
            },
            {
                0.75f,
                0.2f, 0.1f, 0.8f, 0.9f
            },
            {
                0.9f,
                0.8f, 0.3f, 0.1f, 1.0f
            }
        };
        vg_lite_linear_gradient_parameter_t linear_gradient = { 0.0f ,0.0f ,0.0f ,64.0f };
        vg_lite_matrix_t* mat_grad;
        vg_lite_matrix_t mat_path;
        buffer_linear_paint.width = 64;
        buffer_linear_paint.height = 64;
        buffer_linear_paint.format = VG_LITE_RGBA8888;
        vg_lite_allocate(&buffer_linear_paint);
        memset(&linear_grad, 0, sizeof(linear_grad));
        vg_lite_set_linear_grad(&linear_grad, 4, vg_color_ramp, linear_gradient, VG_LITE_GRADIENT_SPREAD_PAD, 1);
        mat_grad = vg_lite_get_linear_grad_matrix(&linear_grad);
        vg_lite_identity(mat_grad);
        vg_lite_update_linear_grad(&linear_grad);
        vg_lite_clear(&buffer_linear_paint, NULL, 0xffffffff);
        vg_lite_identity(&mat_path);
        vg_lite_draw_linear_grad(&buffer_linear_paint, &path, VG_LITE_FILL_EVEN_ODD, &mat_path, &linear_grad, 0, VG_LITE_BLEND_NONE, VG_LITE_FILTER_LINEAR);
        vg_lite_finish();

        vg_lite_clear(&buffer_bg, NULL, 0XFFCC00FF);
        vg_lite_clear(&buffer_image, NULL, 0XFFFF8000);
        buffer_image.image_mode = VG_LITE_MULTIPLY_IMAGE_MODE;
        buffer_image.paintType = VG_LITE_PAINT_LINEAR_GRADIENT;
        vg_lite_identity(&mat_path);
        vg_lite_blit(&buffer_bg, &buffer_image, &mat_path, VG_LITE_BLEND_NONE, 0xff000000, VG_LITE_FILTER_LINEAR);
        vg_lite_finish();
        vg_lite_clear_linear_grad(&linear_grad);
        vg_lite_save_png("painttype_linear.png", &buffer_bg);
    }
    else
        printf("linearGradient is not supported.\n");
    
    if (vg_lite_query_feature(gcFEATURE_BIT_VG_RADIAL_GRADIENT))
    {
        vg_lite_radial_gradient_t radial_grad;
        vg_lite_matrix_t* matGrad;
        vg_lite_matrix_t matPath;
        vg_lite_radial_gradient_parameter_t radialGradient = { 32.0f ,32.0f ,40.0f ,32.0f,32.0f };
        vg_lite_color_ramp_t vgColorRamp[] =
        {
            {
                0.0f,
                1.0f, 0.75f, 0.0f, 1.0f
            },
            {
                1.0f,
                0.5f, 0.0f, 1.0f, 0.5f
            },
        };
        buffer_radial_paint.width = 64;
        buffer_radial_paint.height = 64;
        buffer_radial_paint.format = VG_LITE_RGBA8888;
        vg_lite_allocate(&buffer_radial_paint);
        memset(&radial_grad, 0, sizeof(radial_grad));
        vg_lite_set_radial_grad(&radial_grad, (sizeof(vgColorRamp) / sizeof(vgColorRamp[0])), vgColorRamp, radialGradient, VG_LITE_GRADIENT_SPREAD_PAD, 1);
        vg_lite_update_radial_grad(&radial_grad);
        matGrad = vg_lite_get_radial_grad_matrix(&radial_grad);
        vg_lite_identity(matGrad);
        vg_lite_clear(&buffer_radial_paint, NULL, 0xffffffff);
        vg_lite_identity(&matPath);
        vg_lite_draw_radial_grad(&buffer_radial_paint, &path, VG_LITE_FILL_EVEN_ODD, &matPath, &radial_grad, 0, VG_LITE_BLEND_NONE, VG_LITE_FILTER_LINEAR);
        vg_lite_finish();
        vg_lite_clear(&buffer_bg, NULL, 0XFFCC00FF);
        vg_lite_clear(&buffer_image, NULL, 0XFFFF8000);
        buffer_image.image_mode = VG_LITE_MULTIPLY_IMAGE_MODE;
        buffer_image.paintType = VG_LITE_PAINT_RADIAL_GRADIENT;
        vg_lite_identity(&matPath);
        vg_lite_blit(&buffer_bg, &buffer_image, &matPath, VG_LITE_BLEND_NONE, 0xff000000, VG_LITE_FILTER_LINEAR);
        vg_lite_finish();
        vg_lite_save_png("painttype_radial.png", &buffer_bg);

        buffer_pattern_paint.width = 64;
        buffer_pattern_paint.height = 64;
        buffer_pattern_paint.format = VG_LITE_RGBA8888;
        vg_lite_allocate(&buffer_pattern_paint);
        // Load the image.
        if (vg_lite_load_png(&buffer_pattern_image, "16.png") == 0) {
            printf("load png file error\n");
            cleanup();
            return -1;
        }
        vg_lite_identity(&matPath);
        path.path_type = VG_LITE_DRAW_FILL_PATH;
        buffer_pattern_image.paintType = VG_LITE_PAINT_PATTERN;
        vg_lite_draw_pattern(&buffer_pattern_paint, &path, VG_LITE_FILL_EVEN_ODD, &matPath, &buffer_pattern_image, &matPath, VG_LITE_BLEND_NONE, VG_LITE_PATTERN_PAD, 0, 0, VG_LITE_FILTER_POINT);
        vg_lite_finish();
        vg_lite_clear(&buffer_bg, NULL, 0XFFCC00FF);
        vg_lite_clear(&buffer_image, NULL, 0XFFFF8000);
        buffer_image.image_mode = VG_LITE_MULTIPLY_IMAGE_MODE;
		buffer_image.paintType = VG_LITE_PAINT_PATTERN;
        vg_lite_blit(&buffer_bg, &buffer_image, &matPath, VG_LITE_BLEND_NONE, 0xff000000, VG_LITE_FILTER_LINEAR);
        vg_lite_finish();
        vg_lite_clear_radial_grad(&radial_grad);
        vg_lite_save_png("painttype_pattern.png", &buffer_bg);
    }
    else
        printf("radialGradient/paintPattern is not supported.\n");
    
	cleanup();
	
	return 0;
}