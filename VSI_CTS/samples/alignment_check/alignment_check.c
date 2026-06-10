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

static int   fb_width = 199, fb_height = 199;

static vg_lite_buffer_t buffer, buffer1;
static vg_lite_buffer_t* fb;

vg_lite_int32_t check_width[] = {
    199,
    200,
    256,
};

vg_lite_buffer_format_t check_format[] = {
     VG_LITE_BGRX8888,
     VG_LITE_RGBX8888,
     VG_LITE_BGRA8888,
     VG_LITE_RGBA8888,
     VG_LITE_RGB888,
     VG_LITE_BGR888,
};

vg_lite_int32_t check_bpp[] = {
     32,
     32,
     32,
     32,
     24,
     24,
};

void cleanup(void)
{
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }

    if (buffer1.handle != NULL) {
        vg_lite_free(&buffer1);
    }
    vg_lite_close();
}

int main(int argc, const char* argv[])
{

    vg_lite_rectangle_t rect = { 64, 64, 64, 64 };
    vg_lite_error_t error = VG_LITE_SUCCESS;
    vg_lite_matrix_t matrix;
    vg_lite_blend_t blend = VG_LITE_BLEND_SRC_OVER;
    char filename[30];
    int i, j;

    CHECK_ERROR(vg_lite_init(0, 0));

    for (i = 0; i < sizeof(check_width) / sizeof(check_width[0]); i++)
    {
        for (j = 0; j < sizeof(check_format) / sizeof(check_format[0]); j++)
        {
            if (check_format[j] >= VG_LITE_RGB888 && check_format[j] <= VG_LITE_RGBA5658){
                if(!vg_lite_query_feature(gcFEATURE_BIT_VG_24BIT)) {
                    continue;
                }
            }              
            sprintf(filename, "alignment_check_%d_%d.png", i + 1, j + 1);
            buffer.width = check_width[i];
            buffer.height = fb_height;
            buffer.stride = check_bpp[j] / 8 * check_width[i];
            buffer.format = check_format[j];
            error = vg_lite_get_parameter(VG_LITE_SRC_BUF_ALIGNED_CHECK, 0, &buffer);
            if (error == VG_LITE_NOT_ALIGNED) {
                printf("src_%d_%d not aligned\n", i + 1, j + 1);
                continue;
            }
            error = vg_lite_get_parameter(VG_LITE_DST_BUF_ALIGNED_CHECK, 0, &buffer);
            if (error == VG_LITE_NOT_ALIGNED) {
                printf("src_%d_%d not aligned\n", i + 1, j + 1);
                continue;
            }

            buffer1.width = check_width[i];
            buffer1.height = fb_height;
            buffer1.stride = check_bpp[j] / 8 * check_width[i];
            buffer1.format = check_format[j];
            error = vg_lite_get_parameter(VG_LITE_DST_BUF_ALIGNED_CHECK, 0, &buffer1);
            if (error == VG_LITE_NOT_ALIGNED) {
                printf("dst_%d_%d not aligned\n", i + 1, j + 1);
                continue;
            }

            CHECK_ERROR(vg_lite_allocate(&buffer));
            CHECK_ERROR(vg_lite_clear(&buffer, NULL, 0xFFFF0000));
            CHECK_ERROR(vg_lite_clear(&buffer, &rect, 0xFF0000FF));
            CHECK_ERROR(vg_lite_finish());

            CHECK_ERROR(vg_lite_allocate(&buffer1));
            vg_lite_clear(&buffer1, NULL, 0xFF0000ff);
            vg_lite_identity(&matrix);
            CHECK_ERROR(vg_lite_blit(&buffer1, &buffer, &matrix, blend, 0xFF00FF00, VG_LITE_FILTER_POINT));
            CHECK_ERROR(vg_lite_finish());
            vg_lite_save_png(filename, &buffer1);
            vg_lite_free(&buffer1);
            vg_lite_free(&buffer);
        }
    }

ErrorHandler:
    cleanup();
    return 0;

}
