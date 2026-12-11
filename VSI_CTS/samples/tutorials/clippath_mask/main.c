/*
 Resolution: 480 x 480
 Format: VG_LITE_RGBA8888
 Mask Operation: VG_CLEAR_MASK/VG_FILL_MASK/VG_SET_MASK/VG_UNION_MASK/VG_INTERSECT_MASK/VG_SUBTRACT_MASK
 Related APIs: vg_lite_create_mask_layer/vg_lite_fill_mask_layer/vg_lite_blend_mask_layer/vg_lite_generate_mask_layer_by_path/
               vg_lite_enable_mask/vg_lite_blit/vg_lite_draw/vg_lite_set_mask_layer
 Description: Test mask function.
 Image filter type is selected by hardware feature gcFEATURE_BIT_VG_IM_FILTER(ON: VG_LITE_FILTER_BI_LINEAR, OFF: VG_LITE_FILTER_POINT).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define DEFAULT_SIZE   480.0f;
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

static int   fb_width = 120, fb_height = 120;
static float fb_scale = 1.0f;

static vg_lite_buffer_t* fb;
static vg_lite_buffer_t image;
static vg_lite_mask_operation_t operations[] = {
    VG_LITE_CLEAR_MASK,
    VG_LITE_FILL_MASK,
    VG_LITE_SET_MASK,
    VG_LITE_UNION_MASK,
    VG_LITE_INTERSECT_MASK,
    VG_LITE_SUBTRACT_MASK,
};
static vg_lite_buffer_t buffer;

static uint8_t sides_cmd1[] = {
    VLC_OP_MOVE,  
    VLC_OP_LINE,  
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left1[] = {
    0, 0,
    75, 0,
    75, 75,
    0, 75,
};

static vg_lite_path_t path1;

static uint8_t sides_cmd2[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left2[] = {
    25, 25,
    100, 25,
    100, 100,
    25, 100,
};

static vg_lite_path_t path2;

void cleanup(void)
{
    int i;
    if (image.handle != NULL) {
        vg_lite_free(&image);
    }

    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }

    vg_lite_clear_path(&path1);
    vg_lite_clear_path(&path2);
    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    vg_lite_filter_t filter;
    vg_lite_matrix_t matrix;
    vg_lite_buffer_t mask_layer1;
    vg_lite_buffer_t mask_layer2;
    char fname[64];
    vg_lite_error_t error;
    int i;
    uint32_t data_size;
    vg_lite_rectangle_t rectangle;

    filter = VG_LITE_FILTER_POINT;
    error = VG_LITE_SUCCESS;

    if (!vg_lite_query_feature(gcFEATURE_BIT_VG_MASK)) {
        printf("mask is not supported.\n");
        return VG_LITE_NOT_SUPPORT;
    }

    CHECK_ERROR(vg_lite_init(fb_width, fb_height));
    if (vg_lite_load_png(&image, "map.png") == 0) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }

    rectangle.x = 0;
    rectangle.y = 0;
    rectangle.width = fb_width;
    rectangle.height = fb_height;

    buffer.width = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGBA8888;

    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    memset(&mask_layer1, 0, sizeof(vg_lite_buffer_t));
    memset(&mask_layer2, 0, sizeof(vg_lite_buffer_t));
    mask_layer1.format = VG_LITE_A8;
    mask_layer2.format = VG_LITE_A8;

    CHECK_ERROR(vg_lite_create_masklayer(&mask_layer1, fb_width, fb_height));
    CHECK_ERROR(vg_lite_create_masklayer(&mask_layer2, fb_width, fb_height));

    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer1, NULL, 0x00));
    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer2, NULL, 0x00));

    data_size = vg_lite_get_path_length(sides_cmd1, sizeof(sides_cmd1), VG_LITE_FP32);
    CHECK_ERROR(vg_lite_init_path(&path1, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0));
    path1.path = malloc(data_size);
    CHECK_ERROR(vg_lite_append_path(&path1, sides_cmd1, sides_data_left1, sizeof(sides_cmd1)));

    data_size = vg_lite_get_path_length(sides_cmd2, sizeof(sides_cmd2), VG_LITE_FP32);
    CHECK_ERROR(vg_lite_init_path(&path2, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0));
    path2.path = malloc(data_size);
    CHECK_ERROR(vg_lite_append_path(&path2, sides_cmd2, sides_data_left2, sizeof(sides_cmd2)));

    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer1, VG_LITE_FILL_MASK, &path1, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer2, VG_LITE_FILL_MASK, &path2, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_blend_masklayer(&mask_layer1, &mask_layer2, VG_LITE_UNION_MASK, &rectangle));
    CHECK_ERROR(vg_lite_finish());

    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_enable_masklayer());
    CHECK_ERROR(vg_lite_set_masklayer(&mask_layer1, 0, 0));
    CHECK_ERROR(vg_lite_enable_masklayer());
    CHECK_ERROR(vg_lite_set_masklayer(&mask_layer1, 0, 0));
    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    vg_lite_identity(&matrix);
    vg_lite_translate(5, 5, &matrix);
    CHECK_ERROR(vg_lite_blit(fb, &image, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_disable_masklayer());
    vg_lite_save_png("clippath_mask_union.png", fb);

    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer1, NULL, 0x00));
    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer2, NULL, 0x00));
    CHECK_ERROR(vg_lite_finish())
    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer1, VG_LITE_FILL_MASK, &path1, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer2, VG_LITE_FILL_MASK, &path2, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_finish())
    CHECK_ERROR(vg_lite_blend_masklayer(&mask_layer1, &mask_layer2, VG_LITE_INTERSECT_MASK, &rectangle));
    CHECK_ERROR(vg_lite_finish());

    CHECK_ERROR(vg_lite_enable_masklayer());
    CHECK_ERROR(vg_lite_set_masklayer(&mask_layer1, 0, 0));
    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    vg_lite_identity(&matrix);
    vg_lite_translate(5, 5, &matrix);
    CHECK_ERROR(vg_lite_blit(fb, &image, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("clippath_mask_intersect.png", fb);

    CHECK_ERROR(vg_lite_disable_masklayer());

    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer1, NULL, 0x00));
    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer2, NULL, 0x00));
    CHECK_ERROR(vg_lite_finish())
    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer1, VG_LITE_FILL_MASK, &path1, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer2, VG_LITE_FILL_MASK, &path2, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_finish())
    CHECK_ERROR(vg_lite_blend_masklayer(&mask_layer1, &mask_layer2, VG_LITE_SUBTRACT_MASK, &rectangle));
    CHECK_ERROR(vg_lite_finish());

    CHECK_ERROR(vg_lite_enable_masklayer());
    CHECK_ERROR(vg_lite_set_masklayer(&mask_layer1, 0, 0));
    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    vg_lite_identity(&matrix);
    vg_lite_translate(5, 5, &matrix);
    CHECK_ERROR(vg_lite_blit(fb, &image, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("clippath_mask_subtract.png", fb);

    CHECK_ERROR(vg_lite_disable_masklayer());

    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer1, NULL, 0x00));
    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer2, NULL, 0x00));
    CHECK_ERROR(vg_lite_finish())
    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer1, VG_LITE_FILL_MASK, &path1, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer2, VG_LITE_FILL_MASK, &path2, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_finish())
    CHECK_ERROR(vg_lite_blend_masklayer(&mask_layer1, &mask_layer2, VG_LITE_INTERSECT_MASK, &rectangle));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_fill_masklayer(&mask_layer2, NULL, 0x00));
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer2, VG_LITE_FILL_MASK, &path1, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_render_masklayer(&mask_layer2, VG_LITE_FILL_MASK, &path2, VG_LITE_FILL_EVEN_ODD, 0xFF, &matrix));
    CHECK_ERROR(vg_lite_finish())
    CHECK_ERROR(vg_lite_blend_masklayer(&mask_layer2, &mask_layer1, VG_LITE_SUBTRACT_MASK, &rectangle));
    CHECK_ERROR(vg_lite_finish());

    CHECK_ERROR(vg_lite_enable_masklayer());
    CHECK_ERROR(vg_lite_set_masklayer(&mask_layer2, 0, 0));
    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    vg_lite_identity(&matrix);
    vg_lite_translate(5, 5, &matrix);
    CHECK_ERROR(vg_lite_blit(fb, &image, &matrix, VG_LITE_BLEND_NONE, 0, filter));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("clippath_mask_xor.png", fb);

    CHECK_ERROR(vg_lite_disable_masklayer());
    CHECK_ERROR(vg_lite_destroy_masklayer(&mask_layer1));
    CHECK_ERROR(vg_lite_destroy_masklayer(&mask_layer2));

ErrorHandler:
    cleanup();
    return 0;
}
