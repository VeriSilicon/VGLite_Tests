/*
 Resolution: 256 x 256
 Format: VG_LITE_RGB565 (sources: VG_LITE_RGBA8888 linear/tiled)
 Transformation: Rotate 0/90/180/270 degrees
 Alpha Blending: None
 Related APIs: vg_lite_blit/vg_lite_draw
 Description: Test tiled vs linear source buffers: tessellate a path into both buffers, then blit them with fb->tiled = 0/1 at 4 rotations.
 */
#pragma warning(disable:4996)
#include <string.h>
#include <stdio.h>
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

static vg_lite_buffer_t buffer;     //offscreen framebuffer object for rendering.
static vg_lite_buffer_t* fb;

static vg_lite_buffer_t tiled_buffer;
static vg_lite_buffer_t linear_buffer;

static vg_lite_buffer_t* img[2] = { &linear_buffer,&tiled_buffer };
/*
 *-----*
 /       \
 /         \
 *           *
 |          /
 |         X
 |          \
 *           *
 \         /
 \       /
 *-----*
 */
static char path_data[] = {
    2, -5, -10, // moveto   -5,-10
    4, 5, -10,  // lineto    5,-10
    4, 10, -5,  // lineto   10, -5
    4, 0, 0,    // lineto    0,  0
    4, 10, 5,   // lineto   10,  5
    4, 5, 10,   // lineto    5, 10
    4, -5, 10,  // lineto   -5, 10
    4, -10, 5,  // lineto  -10,  5
    4, -10, -5, // lineto  -10, -5
    0, // end
};

static vg_lite_path_t path = {
    {-10, -10, // left,top
    10, 10}, // right,bottom
    VG_LITE_HIGH, // quality
    VG_LITE_S8, // -128 to 127 coordinate range
    {0}, // uploaded
    sizeof(path_data), // path length
    path_data, // path data
    1
};

void cleanup(void)
{
    if (buffer.handle != NULL) {
        // Free the buffer memory.
        vg_lite_free(&buffer);
    }
    if (tiled_buffer.handle != NULL) {
        vg_lite_free(&tiled_buffer);
    }
    if (linear_buffer.handle != NULL) {
        vg_lite_free(&linear_buffer);
    }

    vg_lite_clear_path(&path);
    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    vg_lite_filter_t filter;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    vg_lite_matrix_t matrix;
    uint32_t feature_check = 0;
    int i, j, k;
    char fname[60];

    /* Initialize vg_lite engine. */
    CHECK_ERROR(vg_lite_init(fb_width, fb_height));

    feature_check = vg_lite_query_feature(gcFEATURE_BIT_VG_TILED_MODE);
    if (!feature_check) {
        printf("TILED MODE is not supported.\n");
        cleanup();
        return -1;
    }

    filter = VG_LITE_FILTER_POINT;

    fb_scale = (float)fb_width / DEFAULT_SIZE;
    printf("Framebuffer size: %d x %d\n", fb_width, fb_height);

    /* Allocate the off-screen buffer. */
    buffer.width = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGB565;
    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    /* Setup the tiled buffer. */
    memset(&tiled_buffer, 0, sizeof(tiled_buffer));
    tiled_buffer.format = VG_LITE_RGBA8888;
    tiled_buffer.width = buffer.width;
    tiled_buffer.height = buffer.height;
    CHECK_ERROR(vg_lite_allocate(&tiled_buffer));
    CHECK_ERROR(vg_lite_clear(&tiled_buffer, NULL, 0xFFFF0000));
    memset(&linear_buffer, 0, sizeof(linear_buffer));
    linear_buffer.format = VG_LITE_RGBA8888;
    linear_buffer.width = buffer.width;
    linear_buffer.height = buffer.height;
    CHECK_ERROR(vg_lite_allocate(&linear_buffer));
    CHECK_ERROR(vg_lite_clear(&linear_buffer, NULL, 0xFFFF0000));

    /* Set tiled mode. */
    tiled_buffer.tiled = 1;

    /* *** DRAW *** */
    /* Setup a 10x10 scale at center of buffer. */
    vg_lite_identity(&matrix);
    vg_lite_translate(tiled_buffer.width / 2, tiled_buffer.height / 2, &matrix);
    vg_lite_scale(10, 10, &matrix);
    vg_lite_scale(fb_scale, fb_scale, &matrix);
    /* Draw the path to the tiled buffer using the matrix. */
    CHECK_ERROR(vg_lite_draw(&tiled_buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0xFF0000FF));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("tiled_test_tessellation_1.png", &tiled_buffer);
    CHECK_ERROR(vg_lite_draw(&linear_buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0xFF0000FF));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("tiled_test_tessellation_0.png", &linear_buffer);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                CHECK_ERROR(vg_lite_clear(&buffer, NULL, 0xFFFF0000));
                /* Render the tiled buffer to target. */
                vg_lite_identity(&matrix);
                vg_lite_translate(fb_width / 2, fb_height / 2, &matrix);
                vg_lite_rotate(90 * j, &matrix);
                vg_lite_translate(-fb_width / 2, -fb_height / 2, &matrix);
                vg_lite_translate((fb_width - tiled_buffer.width) / 2, (fb_height - tiled_buffer.height) / 2, &matrix);
                fb->tiled = k;
                CHECK_ERROR(vg_lite_blit(fb, img[i], &matrix, VG_LITE_BLEND_NONE, 0, filter));
                CHECK_ERROR(vg_lite_finish());
                /* Save the result. */
                sprintf(fname, "tiled_test_blit_%d_%d_%d.png", i, j, k);
                vg_lite_save_png(fname, &buffer);
            }
        }
    }


ErrorHandler:
    // Cleanup.
    cleanup();
    return 0;
}
