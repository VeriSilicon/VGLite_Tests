/*
 Resolution: 256 x 256
 Format: VG_LITE_RGB888 (source VG_LITE_A1)
 Transformation: None
 Alpha Blending: DST_IN
 Related APIs: vg_lite_append_path/vg_lite_draw/vg_lite_blit
 Description: Test the A124_A8L8 feature (requires gcFEATURE_BIT_VG_A124_A8L8): draw a path into an A1 buffer, then blit it onto the RGB888 buffer with VG_LITE_BLEND_DST_IN to apply it as a mask.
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
static vg_lite_buffer_t A1_buffer;
static vg_lite_buffer_t A2_buffer;
static vg_lite_buffer_t A4_buffer;
static vg_lite_buffer_t A8L8_buffer;
static vg_lite_buffer_t L4_buffer;

static uint8_t sides_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,
    VLC_OP_SCCWARC,
    VLC_OP_LINE,
    VLC_OP_SCCWARC,

    VLC_OP_END
};

float sides_data_left[] = {
    50, 0,
    50, 50, 0, 0, 50,
    0, 100,
    50, 50, 0, 50, 150,
    200, 150,
    50, 50, 0, 250, 100,
    250, 50,
    50, 50, 0, 200, 0
};

static vg_lite_path_t path;
void cleanup(void)
{
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }
    if (A1_buffer.handle != NULL) {
        vg_lite_free(&A1_buffer);
    }
    if (A2_buffer.handle != NULL) {
        vg_lite_free(&A2_buffer);
    }
    if (A4_buffer.handle != NULL) {
        vg_lite_free(&A4_buffer);
    }
    if (A8L8_buffer.handle != NULL) {
        vg_lite_free(&A8L8_buffer);
    }
    if (L4_buffer.handle != NULL) {
        vg_lite_free(&L4_buffer);
    }
    vg_lite_clear_path(&path);

    vg_lite_close();
}
uint8_t nums[] = { 0x0,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xAA,0xBB,0xCC,0xDD,0xEE,0xFF };
int main(int argc, const char* argv[])
{
    uint32_t feature_check = 0;
    vg_lite_filter_t filter;
    vg_lite_error_t error = VG_LITE_SUCCESS;
    vg_lite_matrix_t matrix;
    uint32_t data_size;
 
    if (!vg_lite_query_feature(gcFEATURE_BIT_VG_A124_A8L8)) {
        printf("A124_A8L8 is not supported.\n");
        return VG_LITE_NOT_SUPPORT;
    }
    
    /* Initialize the draw. */
    CHECK_ERROR(vg_lite_init(fb_width, fb_height));

    filter = VG_LITE_FILTER_POINT;

    fb_scale = (float)fb_width / DEFAULT_SIZE;
    printf("Framebuffer size: %d x %d\n", fb_width, fb_height);

    /* Allocate the off-screen buffer. */
    buffer.width = fb_width;
    buffer.height = fb_height;
    buffer.format = VG_LITE_RGB888;
    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    CHECK_ERROR(vg_lite_finish());

    data_size = vg_lite_get_path_length(sides_cmd, sizeof(sides_cmd), VG_LITE_FP32);
    vg_lite_init_path(&path, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);

    CHECK_ERROR(vg_lite_append_path(&path, sides_cmd, sides_data_left, sizeof(sides_cmd)));

    vg_lite_identity(&matrix);

    A1_buffer.width = fb_width;
    A1_buffer.height = fb_height;
    A1_buffer.format = VG_LITE_A1;
    CHECK_ERROR(vg_lite_allocate(&A1_buffer));
    CHECK_ERROR(vg_lite_clear(&A1_buffer, NULL, 0xFFFFFFFF));
    vg_lite_finish();

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    CHECK_ERROR(vg_lite_draw(&A1_buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0x00000000));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb, &A1_buffer, &matrix, VG_LITE_BLEND_DST_IN, 0, 0));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("arc_path_A1.png", fb);

    A2_buffer.width = fb_width;
    A2_buffer.height = fb_height;
    A2_buffer.format = VG_LITE_A2;
    CHECK_ERROR(vg_lite_allocate(&A2_buffer));
    CHECK_ERROR(vg_lite_clear(&A2_buffer, NULL, 0xFFFFFFFF));
    vg_lite_finish();

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    CHECK_ERROR(vg_lite_draw(&A2_buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0x00000000));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb, &A2_buffer, &matrix, VG_LITE_BLEND_DST_IN, 0, 0));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("arc_path_A2.png", fb);


    A4_buffer.width = fb_width;
    A4_buffer.height = fb_height;
    A4_buffer.format = VG_LITE_A4;
    CHECK_ERROR(vg_lite_allocate(&A4_buffer));
    CHECK_ERROR(vg_lite_clear(&A4_buffer, NULL, 0xFFFFFFFF));
    vg_lite_finish();

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    CHECK_ERROR(vg_lite_draw(&A4_buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0x00000000));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb, &A4_buffer, &matrix, VG_LITE_BLEND_DST_IN, 0, 0));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("arc_path_A4.png", fb);

    A8L8_buffer.width = fb_width;
    A8L8_buffer.height = fb_height;
    A8L8_buffer.format = VG_LITE_A8L8;
    CHECK_ERROR(vg_lite_allocate(&A8L8_buffer));
    CHECK_ERROR(vg_lite_clear(&A8L8_buffer, NULL, 0xFFFFFFFF));
    vg_lite_finish();

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    CHECK_ERROR(vg_lite_draw(&A8L8_buffer, &path, VG_LITE_FILL_EVEN_ODD, &matrix, VG_LITE_BLEND_NONE, 0x00000000));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb, &A8L8_buffer, &matrix, VG_LITE_BLEND_DST_IN, 0, 0));
    CHECK_ERROR(vg_lite_finish());

    vg_lite_save_png("arc_path_A8L8.png", fb);

    L4_buffer.width = fb_width;
    L4_buffer.height = fb_height/2;
    L4_buffer.format = VG_LITE_L4;
    CHECK_ERROR(vg_lite_allocate(&L4_buffer));
    uint8_t* memory1 = (uint8_t*)L4_buffer.memory;
    for (int i = 0; i < 16; i++)
    {
        memset(memory1, nums[i], 128 * 8);
        memory1 += 128 * 8;
    }
    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFF0000));
    CHECK_ERROR(vg_lite_finish());
    CHECK_ERROR(vg_lite_blit(fb, &L4_buffer, &matrix, VG_LITE_BLEND_NONE, 0, 0));
    CHECK_ERROR(vg_lite_finish());

    vg_lite_save_png("L4_to_rgb.png", fb);

ErrorHandler:
    cleanup();
    return 0;
}