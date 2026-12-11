/*
 Resolution: 640 x 480
 Format: VG_LITE_RGBA8888
 Transformation: Translate/Scale
 Alpha Blending: None
 Related APIs: vg_lite_set_memory_pool/vg_lite_draw
 Description: Test vg_lite_set_memory_pool: draw the tiger paths scaled 4x for each combination of buffer type (3) and memory pool (2), and save every result.
 */
#pragma warning(disable:4996)
#include <stdio.h>
#include <stdlib.h>
#include "vg_lite.h"
#include "vg_lite_util.h"
#include "tiger_paths.h"

#define __func__ __FUNCTION__
#define BUFFER_TYPE_COUNT 3
#define MEMORY_POOL_COUNT 2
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
	    cleanup();\
        goto ErrorHandler; \
    }
static int fb_width = 640, fb_height = 480;
static vg_lite_buffer_t buffer;     //offscreen framebuffer object for rendering.
static vg_lite_buffer_t* fb;

void cleanup(void)
{
    if (buffer.handle != NULL) {
        // Free the buffer memory.
        vg_lite_free(&buffer);
    }

    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    int type, pool;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    int k = sizeof(vg_lite_buffer_type_t);
    for (type = 0; type < BUFFER_TYPE_COUNT; type++)
    {
        for (pool = 0; pool < MEMORY_POOL_COUNT; pool++)
        {
            CHECK_ERROR(vg_lite_set_memory_pool(type, pool));
            
            int i;
            vg_lite_filter_t filter;
            vg_lite_matrix_t matrix;

            /* Initialize vglite. */
            
            CHECK_ERROR(vg_lite_init(fb_width, fb_height));

            filter = VG_LITE_FILTER_POINT;

            printf("Framebuffer size: %d x %d\n", fb_width, fb_height);

            /* Allocate the off-screen buffer. */
            buffer.width = fb_width;
            buffer.height = fb_height;
            buffer.format = VG_LITE_RGBA8888;
            CHECK_ERROR(vg_lite_allocate(&buffer));
            fb = &buffer;

            // Clear the buffer with blue.
            CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
            // Setup a scale at center of buffer.
            vg_lite_identity(&matrix);
            vg_lite_translate(fb_width / 2 - 20 * fb_width / 640.0f,
                fb_height / 2 - 100 * fb_height / 480.0f, &matrix);
            vg_lite_scale(4, 4, &matrix);
            vg_lite_scale(fb_width / 640.0f, fb_height / 480.0f, &matrix);

            // Draw the path using the matrix.
            for (i = 0; i < pathCount; i++)
            {
                CHECK_ERROR(vg_lite_draw(fb, &path[i], VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, color_data[i]));
            }
            CHECK_ERROR(vg_lite_finish());
            // Save PNG file.
            char filename[30];

            sprintf(filename, "tiger_type%d_pool%d.png", type, pool);
            vg_lite_save_png(filename, fb);
            cleanup();
        }
    }

ErrorHandler:
    for (int32_t i = 0; i < pathCount; i++)
    {
        vg_lite_clear_path(&path[i]);
    }

    return 0;
}
