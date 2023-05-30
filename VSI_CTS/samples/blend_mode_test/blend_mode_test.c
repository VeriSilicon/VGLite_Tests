/*
 Resolution: 128 x 128
 Format: VG_LITE_RGBA8888
 Alpha Blending: None
 Related APIs: vg_lite_clear/vg_lite_draw/vg_lite_blit/vg_lite_blit_rect
 Description: Test the blend feature of gc265, mainly including api such as vg_lite_blit, vg_lite_blit_rect, vg_lite_draw.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define __func__ __FUNCTION__
char* error_type[] =
{
    "VG_LITE_SUCCESS",
    "VG_LITE_INVALID_ARGUMENT",
    "VG_LITE_OUT_OF_MEMORY",
    "VG_LITE_NO_CONTEXT",
    "VG_LITE_TIMEOUT",
    "VG_LITE_OUT_OF_RESOURCES",
    "VG_LITE_GENERIC_IO",
    "VG_LITE_NOT_SUPPORT",
};
#define IS_ERROR(status)         (status > 0)
#define CHECK_ERROR(Function) \
    error = Function; \
    if (IS_ERROR(error)) \
    { \
        printf("[%s: %d] failed.error type is %s\n", __func__, __LINE__,error_type[error]);\
        goto ErrorHandler; \
    }

static int   fb_width = 128, fb_height = 128;
static float fb_scale = 1.0f;

static vg_lite_buffer_t buffer1, src_buffer; 
static vg_lite_buffer_t* fb1;
static vg_lite_path_t path;
static vg_lite_blend_t blend_mode[6] = {
        VG_LITE_BLEND_SRC_OVER,
        VG_LITE_BLEND_DST_OVER,
        VG_LITE_BLEND_SRC_IN,
        VG_LITE_BLEND_DST_IN,
        VG_LITE_BLEND_ADDITIVE,
        VG_LITE_BLEND_SUBTRACT
};

static uint8_t sides_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left[] = {
    0, 0,
    110, 0,
    110, 110,
    0, 110,
};

void cleanup(void)
{
    int i;
    if (src_buffer.handle != NULL) {
        vg_lite_free(&src_buffer);
    }
    if (fb1->handle != NULL) {
        /* Free the raw memory. */
        vg_lite_free(fb1);
    }
    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    uint32_t feature_check = 0;
    vg_lite_matrix_t mat_src, mat_yuv[4], mat_bg, matrix;
    vg_lite_filter_t filter;
    char fname[64];
    int i;
    vg_lite_rectangle_t rect = { 0, 0, 100, 100 };
    uint32_t data_size;

    vg_lite_error_t error = vg_lite_init(128, 128);

    if (error) {
        printf("vg_lite engine init failed: vg_lite_init() returned error %d\n", error);
        cleanup();
        return -1;
    }
    filter = VG_LITE_FILTER_POINT;

    buffer1.width = fb_width;
    buffer1.height = fb_height;
    buffer1.format = VG_LITE_RGBA8888;
    error = vg_lite_allocate(&buffer1);
    if (error) {
        printf("vg_lite_allocate() returned error %d\n", error);
        cleanup();
        return -1;
    }
    fb1 = &buffer1;

    src_buffer.width = fb_width;
    src_buffer.height = fb_height;
    src_buffer.format = VG_LITE_RGBA8888;
    error = vg_lite_allocate(&src_buffer);
    if (error) {
        printf("vg_lite_allocate() returned error %d\n", error);
        cleanup();
        return -1;
    }

    data_size = vg_lite_get_path_length(sides_cmd, sizeof(sides_cmd), VG_LITE_FP32);
    vg_lite_init_path(&path, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);
    CHECK_ERROR(vg_lite_append_path(&path, sides_cmd, sides_data_left, sizeof(sides_cmd)));

    CHECK_ERROR(vg_lite_clear(&src_buffer, NULL, 0X80808080));

    for (i = 0; i < sizeof(blend_mode) / sizeof(blend_mode[0]); i++)
    {
        CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80FFFFFF));
        vg_lite_identity(&matrix);
        CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, blend_mode[i], 0, filter));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "blend_mode_%d.png", i*3+1);
        vg_lite_save_png(fname, fb1);

        CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80FFFFFF));
        CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, blend_mode[i], 0, filter));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "blend_mode_%d.png", i*3+2);
        vg_lite_save_png(fname, fb1);

        CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80FFFFFF));
        CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, blend_mode[i], 0X80808080));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "blend_mode_%d.png", i*3+3);
        vg_lite_save_png(fname, fb1);
    }

     /* D - S,D - S * Sa */
    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, VG_LITE_BLEND_SUBTRACT_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_19.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, VG_LITE_BLEND_SUBTRACT_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_20.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_SUBTRACT_LVGL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_21.png", fb1);

    /* S * Sa + (1 - Sa) * D */
    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80FFFFFF));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, VG_LITE_BLEND_NORMAL_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_22.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80FFFFFF));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, VG_LITE_BLEND_NORMAL_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_23.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80FFFFFF));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NORMAL_LVGL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_24.png", fb1);

    /* (S + D) * Sa + D * (1 - Sa) */
    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, VG_LITE_BLEND_ADDITIVE_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_25.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, VG_LITE_BLEND_ADDITIVE_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_26.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_ADDITIVE_LVGL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_27.png", fb1);

    /* (S * D) * Sa + D * (1 - Sa) */
    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, VG_LITE_BLEND_MULTIPLY_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_28.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, VG_LITE_BLEND_MULTIPLY_LVGL, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_29.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_MULTIPLY_LVGL, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_30.png", fb1);

    /* S * Sa + (1 - Sa) * D */
    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, VG_LITE_BLEND_PREMULTIPLY_SRC_OVER, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_31.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, VG_LITE_BLEND_PREMULTIPLY_SRC_OVER, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_32.png", fb1);

    CHECK_ERROR(vg_lite_clear(fb1, NULL, 0X80666666));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_PREMULTIPLY_SRC_OVER, 0X80808080));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("blend_mode_33.png", fb1);

ErrorHandler:
    cleanup();
    return 0;
}