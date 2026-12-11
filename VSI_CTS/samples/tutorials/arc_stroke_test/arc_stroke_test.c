/*
 Resolution: 1024 x 256
 Format: VG_LITE_RGB565
 Transformation: None
 Alpha Blending: SRC_OVER
 Related APIs: vg_lite_set_stroke/vg_lite_set_path_type/vg_lite_draw
 Description: Stroke the arc-square path with cap BUTT/join ROUND, line width 40 and dash 8, in HIGH/MEDIUM/LOW quality.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define DEFAULT_SIZE   256.0f;
#define __func__ __FUNCTION__
char *error_type[] =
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
static int   fb_width = 1024, fb_height = 256;
static float fb_scale = 1.0f;

static vg_lite_buffer_t buffer;
static vg_lite_buffer_t * fb;

vg_lite_quality_t quality[] = {
        VG_LITE_HIGH,   /*! High quality 16x anti-aliasing path. */
        VG_LITE_MEDIUM, /*! Medium quality 4x anti-aliasing path. */
        VG_LITE_LOW,    /*! Low quality pat without any anti-aliasing. */
};

static uint8_t sides_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,

    VLC_OP_END
};

float sides_data_left[] = {
    130.000000, 120.000000, 10.000000, 10.0000000,
    0.000000, 120.000000, 130.000000, 120.000000, 170.000000,
    10.000000, 10.000000, 0.000000, 130.000000, 180.000000,
    270.000000, 180.000000, 10.000000, 10.000000, 0.000000, 280.000000,
    170.000000, 280.000000, 130.000000, 10.000000, 10.000000,
    0.000000, 270.000000, 120.000000, 130.000000, 120.000000
};

static vg_lite_path_t path;
void cleanup(void)
{
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }

    vg_lite_clear_path(&path);

    vg_lite_close();
}

int main(int argc, const char * argv[])
{
    uint32_t feature_check = 0;
    vg_lite_filter_t filter;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    vg_lite_matrix_t matrix;
    uint32_t data_size;
    char fname[64];
    int i = 0;
    /* Initialize the draw. */
    CHECK_ERROR(vg_lite_init(fb_width, fb_height));

    filter = VG_LITE_FILTER_POINT;

    fb_scale = (float)fb_width / DEFAULT_SIZE;
    printf("Framebuffer size: %d x %d\n", fb_width, fb_height);

    /* Allocate the off-screen buffer. */
    buffer.width  = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGB565;
    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    data_size = vg_lite_get_path_length(sides_cmd, sizeof(sides_cmd), VG_LITE_FP32);
    path.path = malloc(data_size);

    for (i = 0; i < sizeof(quality) / sizeof(quality[0]); i++) {
        CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));

        vg_lite_identity(&matrix);

        vg_lite_init_path(&path, VG_LITE_FP32, quality[i], data_size, NULL, 0, 0, 0, 0);
        CHECK_ERROR(vg_lite_append_path(&path, sides_cmd, sides_data_left, sizeof(sides_cmd)));
        CHECK_ERROR(vg_lite_set_stroke(&path, VG_LITE_CAP_BUTT, VG_LITE_JOIN_ROUND, 40, 8, NULL, 0, 0, 0xFF404040));
        CHECK_ERROR(vg_lite_update_stroke(&path));
        CHECK_ERROR(vg_lite_set_path_type(&path, VG_LITE_DRAW_STROKE_PATH));
        CHECK_ERROR(vg_lite_draw(&buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_SRC_OVER, 0xFF808080));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "arc_stroke_test_%d.png", quality[i]);
        vg_lite_save_png(fname, &buffer);
    }
    

ErrorHandler:
    cleanup();
    return 0;
}
