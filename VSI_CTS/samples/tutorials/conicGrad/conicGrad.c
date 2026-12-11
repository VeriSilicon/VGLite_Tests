/*
 Resolution: 466 x 466
 Format: VG_LITE_RGBA8888
 Transformation: None
 Alpha Blending: None
 Related APIs: vg_lite_set_conic_grad/vg_lite_update_conic_grad/vg_lite_draw_conic_grad/vg_lite_clear_conic_grad
 Description: Fill a path with a conic (angular) gradient of 5 color ramps in VG_LITE_GRADIENT_SPREAD_REPEAT mode with BI_LINEAR filter.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"
#pragma warning(disable:4996)

#define DEFAULT_WIDTH  466
#define DEFAULT_HEIGHT 466

#define __func__ __FUNCTION__
static char* error_type[] =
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
#define IS_ERROR(status)  ((status) > 0)
#define CHECK_ERROR(Function) \
    error = (Function); \
    if (IS_ERROR(error)) { \
        printf("[%s: %d] error type is %s\n", __func__, __LINE__, error_type[error]); \
        goto ErrorHandler; \
    }



static int fb_width = DEFAULT_WIDTH;
static int fb_height = DEFAULT_HEIGHT;

static vg_lite_buffer_t buffer;
static vg_lite_buffer_t* fb;

static short path_data[] = {
    2, 0, 0,
    4, 0, 466,
    4, 466, 466,
    4,466,0,
    1,
    0,
};

static vg_lite_path_t path = {
    { 0, 0, 640, 640 },
    VG_LITE_HIGH,
    VG_LITE_S16,
    { 0 },
    sizeof(path_data),
    path_data,
    1
};

static void cleanup(void)
{
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }
    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    vg_lite_filter_t filter;
    vg_lite_conic_gradient_t grad;
    vg_lite_matrix_t mat_path;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    uint64_t render_start_time;
    uint32_t render_end_time;

    vg_lite_color_ramp_t color_ramp[] = {
        { 0.00f, 1.0f, 0.0f, 0.0f, 1.0f },
        { 0.25f, 1.0f, 1.0f, 0.0f, 1.0f },
        { 0.50f, 0.0f, 1.0f, 0.0f, 1.0f },
        { 0.75f, 0.0f, 0.0f, 1.0f, 1.0f },
        { 1.00f, 1.0f, 0.0f, 1.0f, 1.0f },
    };

    vg_lite_conic_gradient_parameter_t conic_param = {
        233.0f, 233.0f, 233.0f, 0.0f, 0.0f
    };

    CHECK_ERROR(vg_lite_init(fb_width, fb_height));

    filter = VG_LITE_FILTER_POINT;

    buffer.width = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGBA8888;
    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;
    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xffffffff));
    CHECK_ERROR(vg_lite_finish());

    CHECK_ERROR(vg_lite_set_conic_grad(&grad, 5, color_ramp, conic_param,
        VG_LITE_GRADIENT_SPREAD_REPEAT, 1));
    CHECK_ERROR(vg_lite_update_conic_grad(&grad));

    vg_lite_identity(&mat_path);

    CHECK_ERROR(vg_lite_draw_conic_grad(fb, &path, VG_LITE_FILL_EVEN_ODD, &mat_path,
        &grad, VG_LITE_BLEND_NONE, VG_LITE_FILTER_BI_LINEAR));
    CHECK_ERROR(vg_lite_finish());

    vg_lite_save_png("conic_grad.png", fb);
    vg_lite_clear_conic_grad(&grad);

ErrorHandler:
    cleanup();
    return 0;
}
