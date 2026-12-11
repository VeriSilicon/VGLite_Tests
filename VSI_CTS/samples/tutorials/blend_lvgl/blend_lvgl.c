/*
 Resolution: 128 x 128
 Format: VG_LITE_RGBA8888
 Alpha Blending: None
 Related APIs: vg_lite_clear/vg_lite_draw/vg_lite_blit/vg_lite_blit_rect
 Description: Test the results of four lvgl blend modes in different formats.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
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
        printf("[%s: %d] failed.error type is %s\n", __func__, __LINE__,error_type[error]);\
        continue; \
    }

static int   fb_width = 128, fb_height = 128;

static vg_lite_buffer_t buffer1, src_buffer, image;
static vg_lite_buffer_t* fb1;
static vg_lite_path_t path;

static vg_lite_buffer_format_t src_format[10] = {
        VG_LITE_RGBA8888,
        VG_LITE_ARGB8888,
        VG_LITE_RGBA4444,
        VG_LITE_ARGB4444,
        VG_LITE_RGB565,
        VG_LITE_BGR565,
        VG_LITE_ABGR1555,
        VG_LITE_ARGB1555,
        VG_LITE_ARGB2222,
        VG_LITE_BGRA2222,
};
static vg_lite_blend_t blend_mode[4] = {
        VG_LITE_BLEND_NORMAL_LVGL,          /*!  S*Sa + D*(1 - Sa) !*/
        VG_LITE_BLEND_ADDITIVE_LVGL,        /*!  (S + D)*Sa + D*(1 - Sa) !*/
        VG_LITE_BLEND_SUBTRACT_LVGL,        /*!  (S - D)*Sa + D*(1 - Sa) !*/
        VG_LITE_BLEND_MULTIPLY_LVGL,        /*!  (S*D)*Sa + D*(1 - Sa) !*/
};

static vg_lite_string blend_name[4] = {
        "NORMAL_LVGL",
        "ADDITIVE_LVGL",
        "SUBTRACT_LVGL",
        "MULTIPLY_LVGL",
};

static vg_lite_string format_name[10] = {
        "RGBA8888",
        "ARGB8888",
        "RGBA4444",
        "ARGB4444",
        "RGB565",
        "BGR565",
        "ABGR1555",
        "ARGB1555",
        "ARGB2222",
        "BGRA2222",
};

static uint8_t sides_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END
};

float sides_data_left[] = {
    0, 0,
    110, 0,
    110, 110,
    0, 110,
};

static vg_lite_uint8_t blend_result1[40][3] = {
    /*
    * S: src_buffer/image  0x80808080 RGBA(128, 128, 96, 128(0.5)),  Premultiplied: (64, 64, 48, 0.5)
    * D: fb1 framebuffer   0xA0BBBBBB RGBA(187, 187, 187, 160(0.62745),  Premultiplied: (117, 117, 117, 0.62745)
    */
            {156, 156, 143},  /* NORMAL_LVGL   VG_LITE_RGBA8888        ! S * Sa + (1 - Sa) * D      */
            {156, 156, 143},  /* NORMAL_LVGL   VG_LITE_ARGB8888        ! S * Sa + (1 - Sa) * D      */
            {160, 160, 142},  /* NORMAL_LVGL   VG_LITE_RGBA4444        ! S * Sa + (1 - Sa) * D      */
            {160, 160, 142},  /* NORMAL_LVGL   VG_LITE_ARGB4444        ! S * Sa + (1 - Sa) * D      */
            {132, 130, 99 },  /* NORMAL_LVGL   VG_LITE_RGB565          ! S * Sa + (1 - Sa) * D      */
            {132, 130, 99 },  /* NORMAL_LVGL   VG_LITE_BGR565          ! S * Sa + (1 - Sa) * D      */
            {132, 132, 99 },  /* NORMAL_LVGL   VG_LITE_ABGR1555        ! S * Sa + (1 - Sa) * D      */
            {132, 132, 99 },  /* NORMAL_LVGL   VG_LITE_ARGB1555        ! S * Sa + (1 - Sa) * D      */
            {176, 176, 119},  /* NORMAL_LVGL   VG_LITE_ARGB2222        ! S * Sa + (1 - Sa) * D      */
            {176, 176, 119},  /* NORMAL_LVGL   VG_LITE_BGRA2222        ! S * Sa + (1 - Sa) * D      */

            {251, 251, 238},  /* ADDITIVE_LVGL   VG_LITE_RGBA8888      ! (S + D) * Sa + D * (1 - Sa)      */
            {251, 251, 238},  /* ADDITIVE_LVGL   VG_LITE_ARGB8888      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 242},  /* ADDITIVE_LVGL   VG_LITE_RGBA4444      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 242},  /* ADDITIVE_LVGL   VG_LITE_ARGB4444      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_RGB565        ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_BGR565        ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_ABGR1555      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_ARGB1555      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 244},  /* ADDITIVE_LVGL   VG_LITE_ARGB2222      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 244},  /* ADDITIVE_LVGL   VG_LITE_BGRA2222      ! (S + D) * Sa + D * (1 - Sa)      */

            {123, 123, 135},  /* SUBTRACT_LVGL   VG_LITE_RGBA8888      ! (D - S) * Sa + D * (1 - Sa)      */
            {123, 123, 135},  /* SUBTRACT_LVGL   VG_LITE_ARGB8888      ! (D - S) * Sa + D * (1 - Sa)      */
            {115, 115, 132},  /* SUBTRACT_LVGL   VG_LITE_RGBA4444      ! (D - S) * Sa + D * (1 - Sa)      */
            {115, 115, 132},  /* SUBTRACT_LVGL   VG_LITE_ARGB4444      ! (D - S) * Sa + D * (1 - Sa)      */
            {55,  57,  88},   /* SUBTRACT_LVGL   VG_LITE_RGB565        ! (D - S) * Sa + D * (1 - Sa)      */
            {55,  57,  88},   /* SUBTRACT_LVGL   VG_LITE_BGR565        ! (D - S) * Sa + D * (1 - Sa)      */
            {55,  55,  88},   /* SUBTRACT_LVGL   VG_LITE_ABGR1555      ! (D - S) * Sa + D * (1 - Sa)      */
            {55,  55,  88},   /* SUBTRACT_LVGL   VG_LITE_ARGB1555      ! (D - S) * Sa + D * (1 - Sa)      */
            {73,  73,  130},  /* SUBTRACT_LVGL   VG_LITE_ARGB2222      ! (D - S) * Sa + D * (1 - Sa)      */
            {73,  73,  130},  /* SUBTRACT_LVGL   VG_LITE_BGRA2222      ! (D - S) * Sa + D * (1 - Sa)      */

            {139, 139, 130},  /* MULTIPLY_LVGL   VG_LITE_RGBA8888      ! (S * D) * Sa + D * (1 - Sa)      */
            {139, 139, 130},  /* MULTIPLY_LVGL   VG_LITE_ARGB8888      ! (S * D) * Sa + D * (1 - Sa)      */
            {140, 140, 128},  /* MULTIPLY_LVGL   VG_LITE_RGBA4444      ! (S * D) * Sa + D * (1 - Sa)      */
            {140, 140, 128},  /* MULTIPLY_LVGL   VG_LITE_ARGB4444      ! (S * D) * Sa + D * (1 - Sa)      */
            {97,  95,  73},   /* MULTIPLY_LVGL   VG_LITE_RGB565        ! (S * D) * Sa + D * (1 - Sa)      */
            {97,  95,  73},   /* MULTIPLY_LVGL   VG_LITE_BGR565        ! (S * D) * Sa + D * (1 - Sa)      */
            {97,  97,  73},   /* MULTIPLY_LVGL   VG_LITE_ABGR1555      ! (S * D) * Sa + D * (1 - Sa)      */
            {97,  97,  73},   /* MULTIPLY_LVGL   VG_LITE_ARGB1555      ! (S * D) * Sa + D * (1 - Sa)      */
            {145, 145, 104},  /* MULTIPLY_LVGL   VG_LITE_ARGB2222      ! (S * D) * Sa + D * (1 - Sa)      */
            {145, 145, 104},  /* MULTIPLY_LVGL   VG_LITE_BGRA2222      ! (S * D) * Sa + D * (1 - Sa)      */
};

static vg_lite_uint8_t blend_result2[40][3] = {
    /*
    * S: src_buffer/image  0x80808080 RGBA(128, 128, 96, 128(0.5)),  Premultiplied: (64, 64, 48, 0.5)
    * D: fb1 framebuffer   0xA0BBBBBB RGBA(187, 187, 187, 160(0.62745),  Premultiplied: (117, 117, 117, 0.62745)
    */
            {156, 156, 143},  /* NORMAL_LVGL   VG_LITE_RGBA8888        ! S * Sa + (1 - Sa) * D      */
            {156, 156, 143},  /* NORMAL_LVGL   VG_LITE_ARGB8888        ! S * Sa + (1 - Sa) * D      */
            {154, 154, 137},  /* NORMAL_LVGL   VG_LITE_RGBA4444        ! S * Sa + (1 - Sa) * D      */
            {154, 154, 137},  /* NORMAL_LVGL   VG_LITE_ARGB4444        ! S * Sa + (1 - Sa) * D      */
            {132, 130, 99 },  /* NORMAL_LVGL   VG_LITE_RGB565          ! S * Sa + (1 - Sa) * D      */
            {132, 130, 99 },  /* NORMAL_LVGL   VG_LITE_BGR565          ! S * Sa + (1 - Sa) * D      */
            {132, 132, 99 },  /* NORMAL_LVGL   VG_LITE_ABGR1555        ! S * Sa + (1 - Sa) * D      */
            {132, 132, 99 },  /* NORMAL_LVGL   VG_LITE_ARGB1555        ! S * Sa + (1 - Sa) * D      */
            {146, 146, 146},  /* NORMAL_LVGL   VG_LITE_ARGB2222        ! S * Sa + (1 - Sa) * D      */
            {146, 146, 146},  /* NORMAL_LVGL   VG_LITE_BGRA2222        ! S * Sa + (1 - Sa) * D      */

            {251, 251, 238},  /* ADDITIVE_LVGL   VG_LITE_RGBA8888      ! (S + D) * Sa + D * (1 - Sa)      */
            {251, 251, 238},  /* ADDITIVE_LVGL   VG_LITE_ARGB8888      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 240},  /* ADDITIVE_LVGL   VG_LITE_RGBA4444      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 240},  /* ADDITIVE_LVGL   VG_LITE_ARGB4444      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_RGB565        ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_BGR565        ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_ABGR1555      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_ARGB1555      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 232},  /* ADDITIVE_LVGL   VG_LITE_ARGB2222      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 232},  /* ADDITIVE_LVGL   VG_LITE_BGRA2222      ! (S + D) * Sa + D * (1 - Sa)      */

            {123, 123, 135},  /* SUBTRACT_LVGL   VG_LITE_RGBA8888      ! (D - S) * Sa + D * (1 - Sa)      */
            {123, 123, 135},  /* SUBTRACT_LVGL   VG_LITE_ARGB8888      ! (D - S) * Sa + D * (1 - Sa)      */
            {121, 121, 137},  /* SUBTRACT_LVGL   VG_LITE_RGBA4444      ! (D - S) * Sa + D * (1 - Sa)      */
            {121, 121, 137},  /* SUBTRACT_LVGL   VG_LITE_ARGB4444      ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  56,  90},   /* SUBTRACT_LVGL   VG_LITE_RGB565        ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  56,  90},   /* SUBTRACT_LVGL   VG_LITE_BGR565        ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  57,  90},   /* SUBTRACT_LVGL   VG_LITE_ABGR1555      ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  57,  90},   /* SUBTRACT_LVGL   VG_LITE_ARGB1555      ! (D - S) * Sa + D * (1 - Sa)      */
            {62,  62,  146},  /* SUBTRACT_LVGL   VG_LITE_ARGB2222      ! (D - S) * Sa + D * (1 - Sa)      */
            {62,  62,  146},  /* SUBTRACT_LVGL   VG_LITE_BGRA2222      ! (D - S) * Sa + D * (1 - Sa)      */

            {139, 139, 130},  /* MULTIPLY_LVGL   VG_LITE_RGBA8888      ! (S * D) * Sa + D * (1 - Sa)      */
            {139, 139, 130},  /* MULTIPLY_LVGL   VG_LITE_ARGB8888      ! (S * D) * Sa + D * (1 - Sa)      */
            {137, 137, 121},  /* MULTIPLY_LVGL   VG_LITE_RGBA4444      ! (S * D) * Sa + D * (1 - Sa)      */
            {137, 137, 121},  /* MULTIPLY_LVGL   VG_LITE_ARGB4444      ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  93,  74},   /* MULTIPLY_LVGL   VG_LITE_RGB565        ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  93,  74},   /* MULTIPLY_LVGL   VG_LITE_BGR565        ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  99,  74},   /* MULTIPLY_LVGL   VG_LITE_ABGR1555      ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  99,  74},   /* MULTIPLY_LVGL   VG_LITE_ARGB1555      ! (S * D) * Sa + D * (1 - Sa)      */
            {146,  146,  62},  /* MULTIPLY_LVGL   VG_LITE_ARGB2222     ! (S * D) * Sa + D * (1 - Sa)      */
            {146,  146,  62},  /* MULTIPLY_LVGL   VG_LITE_BGRA2222     ! (S * D) * Sa + D * (1 - Sa)      */
};

static vg_lite_uint8_t blend_result3[40][3] = {
    /*
    * S: src_buffer/image  0x80808080 RGBA(128, 128, 96, 128(0.5)),  Premultiplied: (64, 64, 48, 0.5)
    * D: fb1 framebuffer   0xA0BBBBBB RGBA(187, 187, 187, 160(0.62745),  Premultiplied: (117, 117, 117, 0.62745)
    */
            {156, 156, 143},  /* NORMAL_LVGL   VG_LITE_RGBA8888        ! S * Sa + (1 - Sa) * D      */
            {156, 156, 143},  /* NORMAL_LVGL   VG_LITE_ARGB8888        ! S * Sa + (1 - Sa) * D      */
            {159, 159, 140},  /* NORMAL_LVGL   VG_LITE_RGBA4444        ! S * Sa + (1 - Sa) * D      */
            {159, 159, 140},  /* NORMAL_LVGL   VG_LITE_ARGB4444        ! S * Sa + (1 - Sa) * D      */
            {132, 130, 99 },  /* NORMAL_LVGL   VG_LITE_RGB565          ! S * Sa + (1 - Sa) * D      */
            {132, 130, 99 },  /* NORMAL_LVGL   VG_LITE_BGR565          ! S * Sa + (1 - Sa) * D      */
            {132, 132, 99 },  /* NORMAL_LVGL   VG_LITE_ABGR1555        ! S * Sa + (1 - Sa) * D      */
            {132, 132, 99 },  /* NORMAL_LVGL   VG_LITE_ARGB1555        ! S * Sa + (1 - Sa) * D      */
            {175, 175, 118},  /* NORMAL_LVGL   VG_LITE_ARGB2222        ! S * Sa + (1 - Sa) * D      */
            {175, 175, 118},  /* NORMAL_LVGL   VG_LITE_BGRA2222        ! S * Sa + (1 - Sa) * D      */

            {251, 251, 238},  /* ADDITIVE_LVGL   VG_LITE_RGBA8888      ! (S + D) * Sa + D * (1 - Sa)      */
            {251, 251, 238},  /* ADDITIVE_LVGL   VG_LITE_ARGB8888      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 240},  /* ADDITIVE_LVGL   VG_LITE_RGBA4444      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 240},  /* ADDITIVE_LVGL   VG_LITE_ARGB4444      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_RGB565        ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_BGR565        ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_ABGR1555      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 255},  /* ADDITIVE_LVGL   VG_LITE_ARGB1555      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 232},  /* ADDITIVE_LVGL   VG_LITE_ARGB2222      ! (S + D) * Sa + D * (1 - Sa)      */
            {255, 255, 232},  /* ADDITIVE_LVGL   VG_LITE_BGRA2222      ! (S + D) * Sa + D * (1 - Sa)      */

            {123, 123, 135},  /* SUBTRACT_LVGL   VG_LITE_RGBA8888      ! (D - S) * Sa + D * (1 - Sa)      */
            {123, 123, 135},  /* SUBTRACT_LVGL   VG_LITE_ARGB8888      ! (D - S) * Sa + D * (1 - Sa)      */
            {121, 121, 137},  /* SUBTRACT_LVGL   VG_LITE_RGBA4444      ! (D - S) * Sa + D * (1 - Sa)      */
            {121, 121, 137},  /* SUBTRACT_LVGL   VG_LITE_ARGB4444      ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  56,  90},   /* SUBTRACT_LVGL   VG_LITE_RGB565        ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  56,  90},   /* SUBTRACT_LVGL   VG_LITE_BGR565        ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  57,  90},   /* SUBTRACT_LVGL   VG_LITE_ABGR1555      ! (D - S) * Sa + D * (1 - Sa)      */
            {57,  57,  90},   /* SUBTRACT_LVGL   VG_LITE_ARGB1555      ! (D - S) * Sa + D * (1 - Sa)      */
            {62,  62,  146},  /* SUBTRACT_LVGL   VG_LITE_ARGB2222      ! (D - S) * Sa + D * (1 - Sa)      */
            {62,  62,  146},  /* SUBTRACT_LVGL   VG_LITE_BGRA2222      ! (D - S) * Sa + D * (1 - Sa)      */

            {139, 139, 130},  /* MULTIPLY_LVGL   VG_LITE_RGBA8888      ! (S * D) * Sa + D * (1 - Sa)      */
            {139, 139, 130},  /* MULTIPLY_LVGL   VG_LITE_ARGB8888      ! (S * D) * Sa + D * (1 - Sa)      */
            {137, 137, 121},  /* MULTIPLY_LVGL   VG_LITE_RGBA4444      ! (S * D) * Sa + D * (1 - Sa)      */
            {137, 137, 121},  /* MULTIPLY_LVGL   VG_LITE_ARGB4444      ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  93,  74},   /* MULTIPLY_LVGL   VG_LITE_RGB565        ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  93,  74},   /* MULTIPLY_LVGL   VG_LITE_BGR565        ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  99,  74},   /* MULTIPLY_LVGL   VG_LITE_ABGR1555      ! (S * D) * Sa + D * (1 - Sa)      */
            {99,  99,  74},   /* MULTIPLY_LVGL   VG_LITE_ARGB1555      ! (S * D) * Sa + D * (1 - Sa)      */
            {146,  146,  62},  /* MULTIPLY_LVGL   VG_LITE_ARGB2222     ! (S * D) * Sa + D * (1 - Sa)      */
            {146,  146,  62},  /* MULTIPLY_LVGL   VG_LITE_BGRA2222     ! (S * D) * Sa + D * (1 - Sa)      */
};
vg_lite_uint8_t blend_result[40][3];

void checkresultpixel(vg_lite_buffer_t* fb, uint32_t i, uint32_t j)
{
    uint32_t x = 10;
    uint32_t y = 10;
    uint32_t addr = y * fb->stride + x * 4;
    vg_lite_uint8_t* fbmem = (vg_lite_uint8_t*)fb->memory;
    vg_lite_uint8_t  r, g, b;

    r = fbmem[addr];
    g = fbmem[addr + 1];
    b = fbmem[addr + 2];

    if (abs(blend_result[i * 10 + j][0] - r) > 1 || abs(blend_result[i * 10 + j][1] - g) > 1 || abs(blend_result[i * 10 + j][2] - b) > 1) {
        printf("###### Blend mode %s source format %s pixel result is NOT correct! ######\n", blend_name[i], format_name[j]);
    }
    else {
        printf("Blend mode %s source format %s pixel result is correct! \n", blend_name[i], format_name[j]);
    }
}

void cleanup(void)
{
    if (src_buffer.handle != NULL) {
        vg_lite_free(&src_buffer);
    }
    if (image.handle != NULL) {
        vg_lite_free(&image);
    }
    if (buffer1.handle != NULL) {
        /* Free the raw memory. */
        vg_lite_free(&buffer1);
    }
    vg_lite_close();
}

int main(int argc, const char* argv[])
{
    vg_lite_matrix_t matrix, matPath;
    vg_lite_filter_t filter;
    char fname[64];
    int i, j;
    vg_lite_rectangle_t rect = { 0, 0, 100, 100 };
    uint32_t data_size;

    vg_lite_error_t error = vg_lite_init(128, 128);
    /* Due to the accuracy difference between hardware and software implementation of low-digit 
       format conversion in lvgl blend mode, there are two different set of result. */
    if (vg_lite_query_feature(gcFEATURE_BIT_VG_LVGL_SUPPORT)) {
        memcpy(blend_result, blend_result1, sizeof(blend_result));
    }
    else if (vg_lite_query_feature(gcFEATURE_BIT_VG_SRC_PREMULTIPLIED)) {
        memcpy(blend_result, blend_result2, sizeof(blend_result));
    }
    else {
        memcpy(blend_result, blend_result3, sizeof(blend_result));
    }
    if (error) {
        printf("vg_lite engine init failed: vg_lite_init() returned error %d\n", error);
        cleanup();
        return -1;
    }
    filter = VG_LITE_FILTER_POINT;

    buffer1.width = fb_width;
    buffer1.height = fb_height;
    buffer1.format = VG_LITE_RGBA8888;
    error = vg_lite_allocate(&buffer1);
    if (error) {
        printf("vg_lite_allocate() returned error %d\n", error);
        cleanup();
        return -1;
    }
    fb1 = &buffer1;
    for (i = 0; i < sizeof(blend_mode) / sizeof(blend_mode[0]); i++)
    {
        data_size = vg_lite_get_path_length(sides_cmd, sizeof(sides_cmd), VG_LITE_FP32);
        vg_lite_init_path(&path, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);
        vg_lite_append_path(&path, sides_cmd, sides_data_left, sizeof(sides_cmd));

        for (j = 0; j < sizeof(src_format) / sizeof(src_format[0]); j++)
        {
            vg_lite_free(&src_buffer);
            vg_lite_free(&image);
            src_buffer.width = fb_width;
            src_buffer.height = fb_height;
            src_buffer.format = src_format[j];
            error = vg_lite_allocate(&src_buffer);
            if (error) {
                printf("vg_lite_allocate() returned error %d\n", error);
                cleanup();
                return -1;
            }
            image.width = 100;
            image.height = 100;
            image.format = src_format[j];
            error = vg_lite_allocate(&image);
            if (error) {
                printf("vg_lite_allocate() returned error %d\n", error);
                cleanup();
                return -1;
            }
            vg_lite_clear(&src_buffer, NULL, 0X80668080);
            vg_lite_clear(&image, NULL, 0X80668080);
            vg_lite_clear(fb1, NULL, 0XA0BBBBBB);
            vg_lite_identity(&matrix);
            CHECK_ERROR(vg_lite_finish());
            vg_lite_save_png("blend_lvgl_fb1_image.png", fb1);
            vg_lite_save_png("blend_lvgl_src_buffer.png", &src_buffer);

            CHECK_ERROR(vg_lite_blit(fb1, &src_buffer, &matrix, blend_mode[i], 0, filter));
            CHECK_ERROR(vg_lite_finish());
            sprintf(fname, "blend_lvgl_format_%s_blend_mode_%s_1.png", format_name[j], blend_name[i]);
            vg_lite_save_png(fname, fb1);
            checkresultpixel(fb1, i, j);

            CHECK_ERROR(vg_lite_clear(fb1, NULL, 0XA0BBBBBB));
            CHECK_ERROR(vg_lite_blit_rect(fb1, &src_buffer, &rect, &matrix, blend_mode[i], 0, filter));
            CHECK_ERROR(vg_lite_finish());
            sprintf(fname, "blend_lvgl_format_%s_blend_mode_%s_2.png", format_name[j], blend_name[i]);
            vg_lite_save_png(fname, fb1);
            checkresultpixel(fb1, i, j);

            vg_lite_identity(&matPath);

            CHECK_ERROR(vg_lite_clear(fb1, NULL, 0XA0BBBBBB));
            CHECK_ERROR(vg_lite_draw_pattern(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matPath, &image, &matrix, blend_mode[i], VG_LITE_PATTERN_COLOR, 0XFF800000, 0, filter));
            CHECK_ERROR(vg_lite_finish());
            sprintf(fname, "blend_lvgl_format_%s_blend_mode_%s_4.png", format_name[j], blend_name[i]);
            vg_lite_save_png(fname, fb1);
            checkresultpixel(fb1, i, j);
             
            /* CHECK_ERROR(vg_lite_clear(fb1, NULL, 0XA0BBBBBB));
            CHECK_ERROR(vg_lite_draw(fb1, &path, VG_LITE_FILL_EVEN_ODD, &matrix, blend_mode[i], 0X80668080));
            CHECK_ERROR(vg_lite_finish());
            sprintf(fname, "blend_lvgl_format_%s_blend_mode_%s_3.png", format_name[j], blend_name[i]);
            vg_lite_save_png(fname, fb1);
            checkresultpixel(fb1, i, j); */

        }
    }

    cleanup();
    return 0;
}