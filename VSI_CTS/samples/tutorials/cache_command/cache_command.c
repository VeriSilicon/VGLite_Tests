/*
 Resolution: 468 x 468
 Format: VG_LITE_RGBA8888
 Transformation: Translate
 Alpha Blending: None
 Related APIs: vg_lite_clear/vg_lite_draw/vg_lite_cache_command/
 Description: test the "cache command" mechanism that can improve performance.
 
 Running this case should
 set gcFEATURE_VG_COMMAND_BUFFER_CACHE to 1 in VGLite\vg_lite_options.h,
 set gcdVG_ENABLE_COMMAND_BUFFER_CACHE to 1 in VGLiteKernel\vg_lite_option.h.
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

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

static vg_lite_buffer_t buffer;

void cleanup(void)
{
    vg_lite_free(&buffer);

    vg_lite_close();
}

static uint8_t sides_cmd1[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left1[] = {
    230, 240,
    250, 240,
    240, 30,
};

static vg_lite_path_t path1;

uint8_t sides_cmd2[] =
{
    2, 6, 6, 6, 6, 6, 6, 6, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    2, 6, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 2, 6, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 2, 4, 2, 6, 6, 6, 6,
    4, 4, 4, 6, 6, 6, 2, 4, 2, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 2, 4, 2, 6, 6, 6, 6, 6, 6, 6, 6,
};

float sides_data_left2[] =
{
     28, -44,  29, -44,  31, -43,  33, -42,  34, -41,  35, -40,  35, -39,  35, -36,  33, -36,  32, -36,  29,
    -39,  27, -43,  27, -44,  27, -44,  28, -44,  16, -38,  18, -38,  18, -37,  18, -35,  18, -34,  18, -33,
     18, -30,  16, -28,  13, -27,  13, -25,  13, -25,  12, -25,  11, -26,  11, -27,  11, -27,  11, -29,  11,
    -30,  13, -32,  16, -38,  16, -38,  16, -38,  49, -40,  51, -40,  54, -37,  57, -34,  57, -33,  57, -32,
     54, -32,  51, -32,  45, -29,  45, -29,  45, -29,  47, -34,  47, -35,  47, -35,  46, -36,  37, -36,  21,
    -33,  20, -33,  20, -33,  18, -33,  16, -34,  15, -35,  15, -35,  15, -36,  17, -36,  17, -36,  18, -36,
     30, -36,  47, -38,  49, -40,  49, -40,  15, -34,  15, -34,  15, -34,  41, -28,  42, -28,  44, -27,  45,
    -27,  45, -26,  45, -26,  44, -25,  42, -25,  36, -23,  27, -22,  24, -22,  21, -22,  20, -23,  19, -24,
     19, -24,  19, -24,  22, -24,  27, -25,  33, -27,  37, -27,  40, -28,  41, -28,  41, -28,  19, -23,  19,
    -23,  19, -23,  39, -15,  39, -15,  41, -15,  44, -14,  44, -14,  44, -14,  42, -12,  39, -12,  39, -12,
     35, -12,  28, -12,  25, -12,  25, -10,  24, -10,  22, -10,  21, -10,  21, -12,  21, -12,  23, -12,  29,
    -12,  36, -15,  39, -15,  39, -15,  21, -11,  21, -11,  30, -24,  31, -24,  33, -24,  35, -23,  35, -22,
     35, -22,  34, -21,  34, -20,  34, -19,  33,   0,  30,   0,  30, -20,  30, -21,  30, -22,  29, -23,  29,
    -23,  29, -24,  30, -24,  32, -24,  32, -24,  50,  -3,  51,  -3,  53,  -2,  56,   0,  56,   1,  56,   2,
     52,   2,  48,   2,  43,   2,  38,   2,  30,   2,  25,   2,  18,   4,  17,   4,  16,   4,  15,   4,  12,
      3,  10,   1,  10,   0,  10,   0,  12,   0,  19,  -1,  22,  -1,  29,  -2,  36,  -2,  44,  -2,  48,  -2,
     50,  -3,  50,  -3,  10,   3,  10,   3,  42, -10,  43, -10,  44, -10,  47,  -9,  48,  -9,  49,  -8,  49,
     -6,  49,  -4,  47,  -4,  46,  -4,  46,  -4,  45,  -5,  42,  -8,  41,  -8,  41,  -9,  42,  -9,  42, -10,
};
static vg_lite_path_t path2;

int main(int argc, const char* argv[])
{
    vg_lite_filter_t filter;
    vg_lite_matrix_t matrix1;

    // Initialize vg_lite engine.
    vg_lite_error_t error = VG_LITE_SUCCESS;
    CHECK_ERROR(vg_lite_init(468, 468));

    filter = VG_LITE_FILTER_POINT;

    buffer.width = 468;
    buffer.height = 468;
    buffer.format = VG_LITE_RGBA8888;
    CHECK_ERROR(vg_lite_allocate(&buffer));

    vg_lite_identity(&matrix1);
    CHECK_ERROR(vg_lite_clear(&buffer, NULL, 0xFFFFFF00));
    CHECK_ERROR(vg_lite_finish());

    int data_size = vg_lite_get_path_length(sides_cmd1, sizeof(sides_cmd1), VG_LITE_FP32);
    vg_lite_init_path(&path1, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);
    CHECK_ERROR(vg_lite_append_path(&path1, sides_cmd1, sides_data_left1, sizeof(sides_cmd1)));
    int index1;
    vg_lite_cache_command(VG_LITE_CMDCACHE_START, &index1, &matrix1);
    CHECK_ERROR(vg_lite_draw(&buffer, &path1, VG_LITE_FILL_EVEN_ODD, &matrix1, VG_LITE_BLEND_NONE, 0xFF000000));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_cache_command(VG_LITE_CMDCACHE_END, &index1, &matrix1);

    data_size = vg_lite_get_path_length(sides_cmd2, sizeof(sides_cmd2), VG_LITE_FP32);
    vg_lite_init_path(&path2, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);
    CHECK_ERROR(vg_lite_append_path(&path2, sides_cmd2, sides_data_left2, sizeof(sides_cmd2)));

    int index2;
    vg_lite_cache_command(VG_LITE_CMDCACHE_START, &index2, &matrix1);
    vg_lite_translate(50, 50, &matrix1);
    CHECK_ERROR(vg_lite_draw(&buffer, &path2, VG_LITE_FILL_EVEN_ODD, &matrix1, VG_LITE_BLEND_NONE, 0xFF000000));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_cache_command(VG_LITE_CMDCACHE_END, &index2, &matrix1);
    vg_lite_save_png("1.png", &buffer);

    CHECK_ERROR(vg_lite_clear(&buffer, NULL, 0xFFFFFF00));
    CHECK_ERROR(vg_lite_finish());
    vg_lite_translate(50, 50, &matrix1);
    vg_lite_cache_command(VG_LITE_CMDCACHE_EXECUTE, &index1, NULL);
    vg_lite_cache_command(VG_LITE_CMDCACHE_EXECUTE, &index2, &matrix1);

    vg_lite_save_png("2.png", &buffer);
    vg_lite_cache_command(VG_LITE_CMDCACHE_CLEAR, &index1, NULL);

ErrorHandler:
    // Cleanup.
    cleanup();

    return 0;
}
