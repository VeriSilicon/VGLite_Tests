/*
 Resolution: 320 x 480
 Format: VG_LITE_RGBA8888
 Related APIs: vg_lite_set_color_key/vg_lite_blit
 Description: Test color key function.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define DEFAULT_SIZE   320.0f;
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
static int   fb_width = 320, fb_height = 480;

static vg_lite_buffer_t buffer;
static vg_lite_buffer_t * fb;

static vg_lite_buffer_t image;

void cleanup(void)
{
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }

    if (image.handle != NULL) {
        vg_lite_free(&image);
    }

    vg_lite_close();
}

vg_lite_color_key4_t image_buffer_colorkey;

int main(int argc, const char * argv[])
{
    vg_lite_filter_t filter;
    vg_lite_matrix_t matrix;

    vg_lite_error_t error = VG_LITE_SUCCESS;

    CHECK_ERROR(vg_lite_init(fb_width, fb_height));

    if(!vg_lite_query_feature(gcFEATURE_BIT_VG_COLOR_KEY)) {
        printf("color key is not support\n");
        goto ErrorHandler;
    }

    image_buffer_colorkey[0].enable = 1;
    image_buffer_colorkey[0].low_r = 0;
    image_buffer_colorkey[0].low_g = 0;
    image_buffer_colorkey[0].low_b = 0;
    image_buffer_colorkey[0].high_r = 128;
    image_buffer_colorkey[0].high_g = 128;
    image_buffer_colorkey[0].high_b = 128;
    image_buffer_colorkey[0].alpha = 0x55;

    image_buffer_colorkey[1].enable = 1;
    image_buffer_colorkey[1].low_r = 0;
    image_buffer_colorkey[1].low_g = 0;
    image_buffer_colorkey[1].low_b = 0;
    image_buffer_colorkey[1].high_r = 100;
    image_buffer_colorkey[1].high_g = 100;
    image_buffer_colorkey[1].high_b = 100;
    image_buffer_colorkey[1].alpha = 0x88;

    image_buffer_colorkey[2].enable = 0;
    image_buffer_colorkey[2].low_r = 0;
    image_buffer_colorkey[2].low_g = 0;
    image_buffer_colorkey[2].low_b = 0;
    image_buffer_colorkey[2].high_r = 128;
    image_buffer_colorkey[2].high_g = 128;
    image_buffer_colorkey[2].high_b = 128;
    image_buffer_colorkey[2].alpha = 0x55;

    image_buffer_colorkey[3].enable = 0;
    image_buffer_colorkey[3].low_r = 0;
    image_buffer_colorkey[3].low_g = 0;
    image_buffer_colorkey[3].low_b = 0;
    image_buffer_colorkey[3].high_r = 0;
    image_buffer_colorkey[3].high_g = 0;
    image_buffer_colorkey[3].high_b = 0;
    image_buffer_colorkey[3].alpha = 0;

    filter = VG_LITE_FILTER_POINT;

    if (vg_lite_load_raw(&image, "landscape.raw") != 0) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }
   
    buffer.width  = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGBA8888;

    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    vg_lite_set_color_key(image_buffer_colorkey);

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFF323232));
    vg_lite_finish();

    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_blit(fb, &image, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());

    vg_lite_save_png("colorkey_enable.png", fb);

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFF323232));
    vg_lite_finish();

    image_buffer_colorkey[0].enable = 0;
    image_buffer_colorkey[1].enable = 0;
    image_buffer_colorkey[2].enable = 0;
    image_buffer_colorkey[3].enable = 0;
    vg_lite_set_color_key(image_buffer_colorkey);

    CHECK_ERROR(vg_lite_blit(fb, &image, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("colorkey_disable.png", fb);

ErrorHandler:

    cleanup();
    return 0;
}
