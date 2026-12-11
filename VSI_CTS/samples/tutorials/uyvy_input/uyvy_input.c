/*
 Resolution: 64 x 64
 Format: VG_LITE_UYVY source, VG_LITE_BGRA8888 dest
 Transformation: None
 Alpha Blending: None
 Related APIs: vg_lite_clear / vg_lite_blit / vg_lite_finish
 Description: Fill a packed UYVY buffer (U Y0 V Y1) and blit it to BGRA8888.
              A neutral bar must stay gray; a blue bar must stay blue. That
              fails if the hardware format is decoded as YUY2.
              Blitting into a UYVY target must return VG_LITE_NOT_SUPPORT.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define WIDTH   64
#define HEIGHT  64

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

#define IS_ERROR(status)         (status > 0)

#define CHECK_ERROR(Function) \
    error = Function; \
    if (IS_ERROR(error)) \
    { \
        printf("[%s: %d] error type is %s\n", __func__, __LINE__, error_type[error]); \
        goto ErrorHandler; \
    }

static vg_lite_buffer_t srcbuffer;
static vg_lite_buffer_t dstbuffer;
static vg_lite_buffer_t uyvy_target;
static int failed;

static void cleanup(void)
{
    if (srcbuffer.handle != NULL) {
        vg_lite_free(&srcbuffer);
    }
    if (dstbuffer.handle != NULL) {
        vg_lite_free(&dstbuffer);
    }
    if (uyvy_target.handle != NULL) {
        vg_lite_free(&uyvy_target);
    }
    vg_lite_close();
}

/* Pack U Y0 V Y1. y0 and y1 share one chroma pair. */
static void fill_uyvy_pair(vg_lite_buffer_t* buffer, int x0, int x1,
                           uint8_t u, uint8_t y, uint8_t v)
{
    int row;
    int col;
    uint8_t* base = (uint8_t*)buffer->memory;

    for (row = 0; row < buffer->height; row++) {
        uint8_t* line = base + (row * buffer->stride);

        for (col = x0; col < x1; col += 2) {
            uint8_t* pair = line + (col * 2);
            pair[0] = u;
            pair[1] = y;
            pair[2] = v;
            pair[3] = y;
        }
    }
}

static int channel_span(uint8_t b, uint8_t g, uint8_t r)
{
    uint8_t max_c = b;
    uint8_t min_c = b;

    if (g > max_c) {
        max_c = g;
    }
    if (r > max_c) {
        max_c = r;
    }
    if (g < min_c) {
        min_c = g;
    }
    if (r < min_c) {
        min_c = r;
    }
    return (int)max_c - (int)min_c;
}

static void read_bgra(vg_lite_buffer_t* buffer, int x, int y,
                      uint8_t* b, uint8_t* g, uint8_t* r, uint8_t* a)
{
    uint8_t* pixel = (uint8_t*)buffer->memory + (y * buffer->stride) + (x * 4);

    *b = pixel[0];
    *g = pixel[1];
    *r = pixel[2];
    *a = pixel[3];
}

static int check_source_blit(void)
{
    uint8_t b;
    uint8_t g;
    uint8_t r;
    uint8_t a;
    int span;

    /* Y=180, U=128, V=128. Limited-range BT.601 is neutral gray. */
    read_bgra(&dstbuffer, 16, 16, &b, &g, &r, &a);
    span = channel_span(b, g, r);
    printf("neutral BGRA = %u %u %u %u, span %d\n", b, g, r, a, span);
    if (a != 0xFF || span > 8 || r < 140) {
        printf("neutral bar is not gray; UYVY byte order was not applied\n");
        return -1;
    }

    /* Y=41, U=240, V=110. High U and low V must come out blue, not luma-as-chroma. */
    read_bgra(&dstbuffer, 48, 16, &b, &g, &r, &a);
    printf("blue    BGRA = %u %u %u %u\n", b, g, r, a);
    if (a != 0xFF || b < r + 40 || b < g + 40) {
        printf("blue bar is not blue; UYVY byte order was not applied\n");
        return -1;
    }

    return 0;
}

int main(int argc, const char* argv[])
{
    vg_lite_filter_t filter = VG_LITE_FILTER_POINT;
    vg_lite_matrix_t matrix;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    uint32_t feature_check;

    (void)argc;
    (void)argv;

    CHECK_ERROR(vg_lite_init(WIDTH, HEIGHT));

    dstbuffer.width = WIDTH;
    dstbuffer.height = HEIGHT;
    dstbuffer.format = VG_LITE_BGRA8888;
    CHECK_ERROR(vg_lite_allocate(&dstbuffer));

    feature_check = vg_lite_query_feature(gcFEATURE_BIT_VG_NV24_INPUT);
    if (!feature_check) {
        printf("uyvy input is not supported.\n");
        failed = 1;
        goto ErrorHandler;
    }

    srcbuffer.width = WIDTH;
    srcbuffer.height = HEIGHT;
    srcbuffer.format = VG_LITE_UYVY;
    CHECK_ERROR(vg_lite_allocate(&srcbuffer));
    srcbuffer.yuv.swizzle = VG_LITE_SWIZZLE_UV;
    srcbuffer.yuv.yuv2rgb = VG_LITE_YUV601;

    fill_uyvy_pair(&srcbuffer, 0, WIDTH / 2, 128, 180, 128);
    fill_uyvy_pair(&srcbuffer, WIDTH / 2, WIDTH, 240, 41, 110);

    CHECK_ERROR(vg_lite_clear(&dstbuffer, NULL, 0xFF000000));
    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_blit(&dstbuffer, &srcbuffer, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("uyvy_input.png", &dstbuffer);

    if (check_source_blit() != 0) {
        failed = 1;
        goto ErrorHandler;
    }

    uyvy_target.width = WIDTH;
    uyvy_target.height = HEIGHT;
    uyvy_target.format = VG_LITE_UYVY;
    CHECK_ERROR(vg_lite_allocate(&uyvy_target));
    error = vg_lite_blit(&uyvy_target, &dstbuffer, &matrix, VG_LITE_BLEND_NONE, 0, filter);
    if (error != VG_LITE_NOT_SUPPORT) {
        printf("UYVY target returned %s, expected VG_LITE_NOT_SUPPORT\n",
               (error >= 0 && error <= VG_LITE_NOT_SUPPORT) ? error_type[error] : "unknown");
        failed = 1;
        goto ErrorHandler;
    }
    printf("UYVY target is not supported, as required.\n");
    printf("uyvy_input passed.\n");

ErrorHandler:
    cleanup();
    return failed ? -1 : 0;
}
