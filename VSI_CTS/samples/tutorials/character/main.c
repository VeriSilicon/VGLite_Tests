/*
 Resolution: 256 x 256
 Format: VG_LITE_RGB565
 Transformation: Translate
 Alpha Blending: None
 Related APIs: vg_lite_append_path/vg_lite_draw
 Description: Draw a simple square path, then append and draw a second path translated by (100, 100).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define DEFAULT_SIZE   256.0f;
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
        printf("[%s: %d] error type is %s\n", __func__, __LINE__,error_type[error]);\
        goto ErrorHandler; \
    }
static int   fb_width = 256, fb_height = 256;
static float fb_scale = 1.0f;

static vg_lite_buffer_t buffer;
static vg_lite_buffer_t* fb;

static uint8_t sides_cmd1[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left1[] = {
    0, 0,
    0, 100,
    100, 100,
    100, 0,
};
static vg_lite_path_t path1;


static char path_data[100];

static uint8_t sides_cmd2[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left2[] = {
    0,0,
    50,50,
    -50,50,
};

static vg_lite_path_t path2;

void cleanup(void)
{
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }

    vg_lite_clear_path(&path1);

    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    uint32_t feature_check = 0;
    vg_lite_filter_t filter;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    vg_lite_matrix_t matrix;
    uint32_t data_size;
    /* Initialize the draw. */
    CHECK_ERROR(vg_lite_init(fb_width, fb_height));

    filter = VG_LITE_FILTER_POINT;

    fb_scale = (float)fb_width / DEFAULT_SIZE;
    printf("Framebuffer size: %d x %d\n", fb_width, fb_height);

    /* Allocate the off-screen buffer. */
    buffer.width = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGB565;
    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));

    vg_lite_identity(&matrix);

    data_size = vg_lite_get_path_length(sides_cmd1, sizeof(sides_cmd1), VG_LITE_FP32);
    vg_lite_init_path(&path1, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);
    CHECK_ERROR(vg_lite_append_path(&path1, sides_cmd1, sides_data_left1, sizeof(sides_cmd1)));
    CHECK_ERROR(vg_lite_draw(fb, &path1, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0xFF00FFFF));
    CHECK_ERROR(vg_lite_finish());

    data_size = vg_lite_get_path_length(sides_cmd2, sizeof(sides_cmd2), VG_LITE_FP32);
    vg_lite_init_path(&path2, VG_LITE_FP32, VG_LITE_HIGH, data_size, path_data, 0, 0, 0, 0);
    CHECK_ERROR(vg_lite_append_path(&path2, sides_cmd2, sides_data_left2, sizeof(sides_cmd2)));
    vg_lite_translate(100, 100, &matrix);
    CHECK_ERROR(vg_lite_draw(fb, &path2, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0xFF00FF00));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("simple_geometry.png", fb);

ErrorHandler:
    cleanup();
    return 0;
}
