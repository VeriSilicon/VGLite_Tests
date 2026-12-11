/*
 Resolution: 640 x 480
 Format: VG_LITE_BGRA8888 (source VG_LITE_NV12)
 Transformation: None
 Alpha Blending: None
 Related APIs: vg_lite_load_raw_yuv
 Description: Load a NV12 image with vg_lite_load_raw_yuv and convert it to RGB with 4 YUV-to-RGB coefficient sets (BT.601 limited/full, BT.709 limited/full) in software, saving each result.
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
#define DEFAULT_ALPHA 0xFF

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
#define RGBA8888(R ,G ,B ,A) ((uint32_t)((A)<<24 | (R)<<16 | (G)<<8 | (B)))

#define CHECK_ERROR(Function) \
    error = Function; \
    if (IS_ERROR(error)) \
    { \
        printf("[%s: %d] error type is %s\n", __func__, __LINE__,error_type[error]);\
        goto ErrorHandler; \
    }

static int fb_width = DEFAULT_WIDTH, fb_height = DEFAULT_HEIGHT;
static float fb_scale = 1.0f;
static vg_lite_buffer_t srcbuffer[5];
static vg_lite_buffer_t dstbuffer;
static vg_lite_buffer_t image;
static vg_lite_buffer_t* fb;
static vg_lite_buffer_format_t formats[] = {
    VG_LITE_NV12,
    VG_LITE_NV16,
    VG_LITE_YV12,
    VG_LITE_YV16,
    VG_LITE_YV24,
};

static vg_lite_yuv2rgb_t yuv2rgb[] = {
        0,//VG_LITE_YUV601,
        1,//VG_LITE_YUV709,
        2,//VG_LITE_YUV601_FULL,
        3,//VG_LITE_YUV709_FULL,
};

void cleanup(void)
{
    int i;
    for (i = 0; i < sizeof(srcbuffer) / sizeof(srcbuffer[0]); i++) {
        if (srcbuffer[i].handle != NULL) {
            vg_lite_free(&srcbuffer[i]);
        }
        if (dstbuffer.handle != NULL) {
            vg_lite_free(&dstbuffer);
        }
    }
    vg_lite_close();
}

static uint8_t clamp(float val) {
    if (val < 0.0f) return 0;
    if (val > 255.0f) return 255;
    return (uint8_t)(val + 0.5f);
}

void yuv2rgb_601_limit(uint8_t* y_addr, uint8_t* uv_addr, uint32_t* rgb_buf, int width, int height)
{
    int x, y;
    uint32_t* dst = rgb_buf;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            uint8_t Y = y_addr[y * width + x];
            int uv_idx = (y / 2) * width + (x / 2) * 2;
            uint8_t U = uv_addr[uv_idx];
            uint8_t V = uv_addr[uv_idx + 1];

            float Ey = (Y - 16.0f) / 219.0f;
            float Ecb = (U - 128.0f) / 224.0f;
            float Ecr = (V - 128.0f) / 224.0f;

            float r = (Ey + 1.402f * Ecr) * 255.0f;
            float g = (Ey - 0.344f * Ecb - 0.714f * Ecr) * 255.0f;
            float b = (Ey + 1.772f * Ecb) * 255.0f;

            uint8_t R = clamp(r);
            uint8_t G = clamp(g);
            uint8_t B = clamp(b);
            *dst = RGBA8888(R, G, B, DEFAULT_ALPHA);
            dst ++;
        }
    }
}

void yuv2rgb_601_full(uint8_t* y_addr, uint8_t* uv_addr, uint32_t* rgb_buf, int width, int height)
{
    int x, y;
    uint32_t* dst = rgb_buf;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            uint8_t Y = y_addr[y * width + x];
            int uv_idx = (y / 2) * width + (x / 2) * 2;
            uint8_t U = uv_addr[uv_idx];
            uint8_t V = uv_addr[uv_idx + 1];

            float Ey = Y / 255.0f;
            float Ecb = (U - 128.0f) / 255.0f;
            float Ecr = (V - 128.0f) / 255.0f;

            float r = (Ey + 1.402f * Ecr) * 255.0f;
            float g = (Ey - 0.344f * Ecb - 0.714f * Ecr) * 255.0f;
            float b = (Ey + 1.772f * Ecb) * 255.0f;

            uint8_t R = clamp(r);
            uint8_t G = clamp(g);
            uint8_t B = clamp(b);
            *dst = RGBA8888(R, G, B, DEFAULT_ALPHA);
            dst++;
        }
    }
}

void yuv2rgb_709_limit(uint8_t* y_addr, uint8_t* uv_addr, uint32_t* rgb_buf, int width, int height)
{
    int x, y;
    uint32_t* dst = rgb_buf;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            uint8_t Y = y_addr[y * width + x];
            int uv_idx = (y / 2) * width + (x / 2) * 2;
            uint8_t U = uv_addr[uv_idx];
            uint8_t V = uv_addr[uv_idx + 1];

            float Ey = (Y - 16.0f) / 219.0f;
            float Ecb = (U - 128.0f) / 224.0f;
            float Ecr = (V - 128.0f) / 224.0f;

            float r = (Ey + 1.5748f * Ecr) * 255.0f;
            float g = (Ey - 0.1873f * Ecb - 0.4681f * Ecr) * 255.0f;
            float b = (Ey + 1.8556f * Ecb) * 255.0f;

            uint8_t R = clamp(r);
            uint8_t G = clamp(g);
            uint8_t B = clamp(b);
            *dst = RGBA8888(R, G, B, DEFAULT_ALPHA);
            dst++;
        }
    }
}

void yuv2rgb_709_full(uint8_t* y_addr, uint8_t* uv_addr, uint32_t* rgb_buf, int width, int height)
{
    int x, y;
    uint32_t* dst = rgb_buf;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            uint8_t Y = y_addr[y * width + x];
            int uv_idx = (y / 2) * width + (x / 2) * 2;
            uint8_t U = uv_addr[uv_idx];
            uint8_t V = uv_addr[uv_idx + 1];

            float Ey = Y / 255.0f;
            float Ecb = (U - 128.0f) / 255.0f;
            float Ecr = (V - 128.0f) / 255.0f;

            float r = (Ey + 1.5748f * Ecr) * 255.0f;
            float g = (Ey - 0.1873f * Ecb - 0.4681f * Ecr) * 255.0f;
            float b = (Ey + 1.8556f * Ecb) * 255.0f;

            uint8_t R = clamp(r);
            uint8_t G = clamp(g);
            uint8_t B = clamp(b);
            *dst = RGBA8888(R, G, B, DEFAULT_ALPHA);
            dst++;
        }
    }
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
    feature_check = vg_lite_query_feature(gcFEATURE_BIT_VG_FULL_RANGE_YUV2RGB);
    if (!feature_check) {
        printf("full range yuv2rgb is not supported.\n");
        cleanup();
        return -1;
    }
    for (i = 0; i < 4; i++) {
        srcbuffer[i].width = 640;
        srcbuffer[i].height = 480;
        srcbuffer[i].format = VG_LITE_NV12;
        srcbuffer[i].yuv.yuv2rgb = yuv2rgb[i];
    }
    dstbuffer.width = fb_width;
    dstbuffer.height = fb_height;
    dstbuffer.format = VG_LITE_BGRA8888;

    CHECK_ERROR(vg_lite_allocate(&dstbuffer));
    if (0 != vg_lite_load_raw_yuv(&srcbuffer[0], "nature_640x480.nv12")) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }
    if (0 != vg_lite_load_raw_yuv(&srcbuffer[1], "nature_640x480.nv12")) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }
    if (0 != vg_lite_load_raw_yuv(&srcbuffer[2], "nature_640x480.nv12")) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }
    if (0 != vg_lite_load_raw_yuv(&srcbuffer[3], "nature_640x480.nv12")) {
        printf("load raw file error\n");
        cleanup();
        return -1;
    }

    CHECK_ERROR(vg_lite_clear(&dstbuffer, NULL, 0xFFFF0000));
    yuv2rgb_601_limit(srcbuffer[0].memory, srcbuffer[0].yuv.uv_memory, dstbuffer.memory, fb_width, fb_height);
    vg_lite_save_png("yuv2rgb_601_limit.png", &dstbuffer);

    CHECK_ERROR(vg_lite_clear(&dstbuffer, NULL, 0xFFFF0000));
    yuv2rgb_601_full(srcbuffer[1].memory, srcbuffer[1].yuv.uv_memory, dstbuffer.memory, fb_width, fb_height);
    vg_lite_save_png("yuv2rgb_601_full.png", &dstbuffer);

    CHECK_ERROR(vg_lite_clear(&dstbuffer, NULL, 0xFFFF0000));
    yuv2rgb_709_limit(srcbuffer[2].memory, srcbuffer[2].yuv.uv_memory, dstbuffer.memory, fb_width, fb_height);
    vg_lite_save_png("yuv2rgb_709_limit.png", &dstbuffer);

    CHECK_ERROR(vg_lite_clear(&dstbuffer, NULL, 0xFFFF0000));
    yuv2rgb_709_full(srcbuffer[3].memory, srcbuffer[3].yuv.uv_memory, dstbuffer.memory, fb_width, fb_height);
    vg_lite_save_png("yuv2rgb_709_full.png", &dstbuffer);

    for (i = 0; i < 4; i++) {
        CHECK_ERROR(vg_lite_clear(&dstbuffer, NULL, 0xFFFF0000));
        vg_lite_identity(&matrix);
        CHECK_ERROR(vg_lite_blit(&dstbuffer, &srcbuffer[i], &matrix, VG_LITE_BLEND_NONE, 0, filter));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "yuv_input_%d_nv12.png", i);
        vg_lite_save_png(fname, &dstbuffer);
    }

ErrorHandler:
    /* Cleanup. */
    cleanup();
    return 0;
}