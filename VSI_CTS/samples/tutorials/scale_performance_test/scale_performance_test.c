/*
 Resolution: 320 x 480
 Format: VG_LITE_RGB565
 Transformation: Rotate/Scale/Translate
 Alpha Blending: None
 Related APIs: vg_lite_clear/vg_lite_translate/vg_lite_scale/vg_lite_rotate/vg_lite_blit
 Description: Load outside landscape image, then blit it to blue dest buffer with rotate/scale/translate.
 Image filter type is selected by hardware feature gcFEATURE_BIT_VG_IM_FILTER(ON: VG_LITE_FILTER_BI_LINEAR, OFF: VG_LITE_FILTER_POINT).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"
#ifndef _WIN32
#include <sys/time.h>
#endif

#define DEFAULT_SIZE   320.0f;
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

static vg_lite_buffer_t buffer;     //offscreen framebuffer object for rendering.
static vg_lite_buffer_t* fb;

static vg_lite_buffer_t buffer2;

void cleanup(void)
{
    if (buffer.handle != NULL) {
        // Free the buffer memory.
        vg_lite_free(&buffer);
    }

    if (buffer2.handle != NULL) {
        // Free the image memory.
        vg_lite_free(&buffer2);
    }

    vg_lite_close();
}

#ifndef _WIN32
long gettick()
{
    long time;
    struct timeval t;
    gettimeofday(&t, NULL);

    time = t.tv_sec * 1000000 + t.tv_usec;

    return time;
}
#endif

int main(int argc, const char* argv[])
{
#ifndef _WIN32
    long time;
#endif

    vg_lite_filter_t filter;
    vg_lite_matrix_t matrix;

    // Initialize vg_lite engine.
    vg_lite_error_t error = VG_LITE_SUCCESS;
    CHECK_ERROR(vg_lite_init(32, 32));

    // Set image filter type according to hardware feature.
    filter = VG_LITE_FILTER_POINT;

    // Allocate the off-screen buffer.
    buffer.width  = 384;
    buffer.height = 384;
    buffer.format = VG_LITE_RGBA8888;

    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    buffer2.width = 128;
    buffer2.height = 128;

    buffer2.format = VG_LITE_RGBA8888;

    CHECK_ERROR(vg_lite_allocate(&buffer2));

    // Clear the buffer with blue.
    CHECK_ERROR(vg_lite_clear(&buffer2, NULL, 0xFFFFFF00));
    // Build a 33 degree rotation matrix from the center of the buffer.
    vg_lite_identity(&matrix);

    // Scale matrix according to buffer size.
    vg_lite_scale(3, 3, &matrix);

#ifndef _WIN32
    time = gettick();
#endif
    for (int k = 0; k < 10; k++)
    {
        // Blit the image using the matrix.
        CHECK_ERROR(vg_lite_blit(fb, &buffer2, &matrix, VG_LITE_BLEND_NONE, 0, filter));
        CHECK_ERROR(vg_lite_finish());
    }
#ifndef _WIN32
    time = gettick() - time;
    printf("Render   time used %ld us, average time used %lf us , FPS %lf.\n", time, (double)time / 10, 1 / ((double)time / 10000000));
#endif
    // Save PNG file.
    vg_lite_save_png("scale_performance_test.png", fb);

ErrorHandler:
    // Cleanup.
    cleanup();
    return 0;
}
