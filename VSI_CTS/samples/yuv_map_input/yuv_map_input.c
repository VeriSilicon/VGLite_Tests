/*
 Resolution: 640 x 480
 Format: VG_LITE_NV12,VG_LITE_NV16,VG_LITE_YV12,VG_LITE_YV16,VG_LITE_BGRA8888
 Transformation: None
 Alpha Blending: None
 Related APIs: vg_lite_clear/vg_lite_blit/
 Description: Load outside yuv source, blit it to blue dest buffer with BGRA8888 format.
 Image filter type is selected by hardware feature gcFEATURE_BIT_VG_IM_FILTER(
 ON: VG_LITE_FILTER_BI_LINEAR, OFF: VG_LITE_FILTER_POINT).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#define DEFAULT_SIZE 640.0f;
#define DEFAULT_WIDTH 640
#define DEFAULT_HEIGHT 480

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

static int fb_width = DEFAULT_WIDTH, fb_height = DEFAULT_HEIGHT;
static float fb_scale = 1.0f;
static vg_lite_buffer_t srcbuffer, srcbuffer1;

static vg_lite_buffer_t dstbuffer;
static vg_lite_buffer_t image;
static vg_lite_buffer_t* fb;

void cleanup(void)
{

    vg_lite_unmap(&srcbuffer);
    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    int i = 0;
    vg_lite_filter_t filter;
    vg_lite_matrix_t matrix;
    uint32_t feature_check = 0;
    char fname[64];
    /* Initialize vg_lite engine. */
    vg_lite_error_t error = VG_LITE_SUCCESS;
    CHECK_ERROR(vg_lite_init(fb_width, fb_height));
    filter = VG_LITE_FILTER_POINT;
    feature_check = vg_lite_query_feature(gcFEATURE_BIT_VG_YUV_INPUT);
    if (!feature_check) {
        printf("yuv input is not supported.\n");
        cleanup();
        return -1;
    }
    srcbuffer.width = 640;
    srcbuffer.height = 480;
    srcbuffer.format = VG_LITE_YV12;
    dstbuffer.width = fb_width;
    dstbuffer.height = fb_height;
    dstbuffer.format = VG_LITE_BGRA8888;

    CHECK_ERROR(vg_lite_allocate(&dstbuffer));


    if (0 != vg_lite_load_raw_yuv(&srcbuffer, "yv12.raw")) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }

    uint32_t y_plane_memory = (uint32_t)srcbuffer.memory;
    uint32_t uv_plane_memory = (uint32_t)srcbuffer.yuv.uv_memory;
    uint32_t v_plane_memory = (uint32_t)srcbuffer.yuv.v_memory;

    srcbuffer1.width = 640;
    srcbuffer1.height = 480;
    srcbuffer1.format = VG_LITE_YV12;

    srcbuffer1.memory = (void*)y_plane_memory;
    srcbuffer1.yuv.uv_memory = (void*)uv_plane_memory;
    srcbuffer1.yuv.v_memory = (void*)v_plane_memory;
    CHECK_ERROR(vg_lite_map(&srcbuffer1, VG_LITE_MAP_USER_MEMORY, -1));
	if(!srcbuffer1.address)
	{
		printf("[%s: %d] error type is %s\n", __func__, __LINE__,"VG_LITE_OUT_OF_RESOURCES");
		goto ErrorHandler;
	}

    vg_lite_identity(&matrix);
    CHECK_ERROR(vg_lite_blit(&dstbuffer, &srcbuffer1, &matrix, VG_LITE_BLEND_NONE, 0, filter));

    CHECK_ERROR(vg_lite_finish());
    sprintf(fname, "yuvmap_input.png");
    vg_lite_save_png(fname, &dstbuffer);

ErrorHandler:
    /* Cleanup. */
    cleanup();
    return 0;
}