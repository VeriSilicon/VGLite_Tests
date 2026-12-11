/*
 Resolution: 128 x 128
 Format: OPENVG_sRGBA_8888 / OPENVG_sRGBA_8888_PRE
 Blend: OpenVG premultiplied blends only
 Related APIs: vg_lite_clear/vg_lite_draw/vg_lite_blit/vg_lite_blit_rect/vg_lite_draw_pattern
 Description: Test OpenVG premultiplied blend modes across 4 src/dst premul format combos:
     pre <-> non-pre, non-pre <-> non-pre, pre <-> pre, non-pre <-> pre
 Src semantic: (R=128,G=128,B=128,A=128) PE input (SP=64)
 Dst semantic: (R=187,G=187,B=187,A=160) PE input (DP=117)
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
        goto ErrorHandler; \
    }

static int fb_width = 128, fb_height = 128;

static vg_lite_buffer_t s_nn;       /* non-premul source */
static vg_lite_buffer_t s_pp;       /* premul source */
static vg_lite_buffer_t d_nn;       /* non-premul destination */
static vg_lite_buffer_t d_pp;       /* premul destination */
static vg_lite_buffer_t img_nn;     /* non-premul pattern image */
static vg_lite_buffer_t img_pp;     /* premul pattern image */
static vg_lite_path_t path;

static vg_lite_blend_t blend_mode[10] = {
    OPENVG_BLEND_SRC,
    OPENVG_BLEND_SRC_OVER,
    OPENVG_BLEND_DST_OVER,
    OPENVG_BLEND_SRC_IN,
    OPENVG_BLEND_DST_IN,
    OPENVG_BLEND_MULTIPLY,
    OPENVG_BLEND_SCREEN,
    OPENVG_BLEND_DARKEN,
    OPENVG_BLEND_LIGHTEN,
    OPENVG_BLEND_ADDITIVE,
};

static vg_lite_string blend_name[10] = {
    "OPENVG_SRC",
    "OPENVG_SRC_OVER",
    "OPENVG_DST_OVER",
    "OPENVG_SRC_IN",
    "OPENVG_DST_IN",
    "OPENVG_MULTIPLY",
    "OPENVG_SCREEN",
    "OPENVG_DARKEN",
    "OPENVG_LIGHTEN",
    "OPENVG_ADDITIVE",
};

/* Expected: A10 div ON (non->non / pre->non) */
static vg_lite_uint8_t expect_div[10][3] = {
    {128, 128, 128},  /* OPENVG_SRC        */
    {151, 151, 151},  /* OPENVG_SRC_OVER   */
    {174, 174, 174},  /* OPENVG_DST_OVER   */
    {128, 128, 128},  /* OPENVG_SRC_IN     */
    {187, 187, 187},  /* OPENVG_DST_IN     */
    {138, 138, 138},  /* OPENVG_MULTIPLY   */
    {187, 187, 187},  /* OPENVG_SCREEN     */
    {151, 151, 151},  /* OPENVG_DARKEN     */
    {174, 174, 174},  /* OPENVG_LIGHTEN    */
    {182, 182, 182},  /* OPENVG_ADDITIVE   */
};

/* Expected: A10 div OFF (pre->pre / non->pre) — PE raw output */
static vg_lite_uint8_t expect_no_div[10][3] = {
    { 64,  64,  64},  /* OPENVG_SRC        */
    {122, 122, 122},  /* OPENVG_SRC_OVER   */
    {141, 141, 141},  /* OPENVG_DST_OVER   */
    { 40,  40,  40},  /* OPENVG_SRC_IN     */
    { 59,  59,  59},  /* OPENVG_DST_IN     */
    {111, 111, 111},  /* OPENVG_MULTIPLY   */
    {152, 152, 152},  /* OPENVG_SCREEN     */
    {122, 122, 122},  /* OPENVG_DARKEN     */
    {141, 141, 141},  /* OPENVG_LIGHTEN    */
    {181, 181, 181},  /* OPENVG_ADDITIVE   */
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

/*
 * Read pixel. OPENVG_sRGBA_8888(_PRE) and VG_LITE_RGBA8888
 * share the same memory layout: [R, G, B, A] at byte[0..3].
 */
static void get_rgba(vg_lite_buffer_t* fb, int x, int y,
    vg_lite_uint8_t* r, vg_lite_uint8_t* g,
    vg_lite_uint8_t* b, vg_lite_uint8_t* a)
{
    uint32_t off = y * fb->stride + x * 4;
    vg_lite_uint8_t* m = (vg_lite_uint8_t*)fb->memory;
    *a = m[off]; *b = m[off + 1]; *g = m[off + 2]; *r = m[off + 3];
}

static void check_pixel(vg_lite_buffer_t *fb, int idx,
                        vg_lite_uint8_t expect[10][3])
{
    vg_lite_uint8_t r, g, b, a;
    get_rgba(fb, 10, 10, &r, &g, &b, &a);

    if (abs(expect[idx][0] - r) > 1 ||
        abs(expect[idx][1] - g) > 1 ||
        abs(expect[idx][2] - b) > 1) {
        printf("###### Blend mode %s pixel result is NOT correct! expected(%d,%d,%d) got(%d,%d,%d) ######\n",
               blend_name[idx],
               expect[idx][0], expect[idx][1], expect[idx][2],
               r, g, b);
    } else {
        printf("Blend mode %s pixel result is correct! \n", blend_name[idx]);
    }
}

void cleanup(void)
{
    if (s_nn.handle != NULL)   vg_lite_free(&s_nn);
    if (s_pp.handle != NULL)   vg_lite_free(&s_pp);
    if (d_nn.handle != NULL)   vg_lite_free(&d_nn);
    if (d_pp.handle != NULL)   vg_lite_free(&d_pp);
    if (img_nn.handle != NULL) vg_lite_free(&img_nn);
    if (img_pp.handle != NULL) vg_lite_free(&img_pp);
    vg_lite_close();
}

static void run_combo(vg_lite_buffer_t *src, vg_lite_buffer_t *dst,
                      vg_lite_color_t bg_color, vg_lite_buffer_t *image,
                      const char *combo, vg_lite_uint8_t expect[10][3])
{
    vg_lite_matrix_t matrix, matPath;
    vg_lite_rectangle_t rect = { 0, 0, 100, 100 };
    vg_lite_filter_t filter = VG_LITE_FILTER_POINT;
    vg_lite_error_t error;
    char fname[128];
    int i;

    for (i = 0; i < 10; i++) {
        if ((blend_mode[i] >= OPENVG_BLEND_MULTIPLY && blend_mode[i] <= OPENVG_BLEND_LIGHTEN)) {
            if (!vg_lite_query_feature(gcFEATURE_BIT_VG_NEW_BLEND_MODE)) {
                continue;
            }
        }

        /* blit */
        CHECK_ERROR(vg_lite_clear(dst, NULL, bg_color));
        vg_lite_identity(&matrix);
        CHECK_ERROR(vg_lite_blit(dst, src, &matrix, blend_mode[i], 0, filter));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "%s_%s_1.png", combo, blend_name[i]);
        vg_lite_save_png(fname, dst);
        check_pixel(dst, i, expect);

        /* blit_rect */
        CHECK_ERROR(vg_lite_clear(dst, NULL, bg_color));
        CHECK_ERROR(vg_lite_blit_rect(dst, src, &rect, &matrix, blend_mode[i], 0, filter));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "%s_%s_2.png", combo, blend_name[i]);
        vg_lite_save_png(fname, dst);
        check_pixel(dst, i, expect);

        /* draw */
        CHECK_ERROR(vg_lite_clear(dst, NULL, bg_color));
        vg_lite_identity(&matrix);
        CHECK_ERROR(vg_lite_draw(dst, &path, VG_LITE_FILL_EVEN_ODD, &matrix, blend_mode[i], 0x80808080));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "%s_%s_3.png", combo, blend_name[i]);
        vg_lite_save_png(fname, dst);
        check_pixel(dst, i, expect);

        /* draw_pattern */
        CHECK_ERROR(vg_lite_clear(dst, NULL, bg_color));
        vg_lite_identity(&matPath);
        vg_lite_translate(5, 5, &matrix);
        CHECK_ERROR(vg_lite_draw_pattern(dst, &path, VG_LITE_FILL_EVEN_ODD, &matPath, image, &matrix, blend_mode[i], VG_LITE_PATTERN_COLOR, 0xFF800000, 0, filter));
        CHECK_ERROR(vg_lite_finish());
        sprintf(fname, "%s_%s_4.png", combo, blend_name[i]);
        vg_lite_save_png(fname, dst);
        check_pixel(dst, i, expect);
    }
    return;

ErrorHandler:
    return;
}

int main(int argc, const char* argv[])
{
    uint32_t data_size;
    vg_lite_error_t error;

    error = vg_lite_init(fb_width, fb_height);
    if (error) {
        printf("vg_lite engine init failed: vg_lite_init() returned error %d\n", error);
        cleanup();
        return -1;
    }

    /* Check HW premultiply feature. */
    if (!vg_lite_query_feature(gcFEATURE_BIT_VG_HW_PREMULTIPLY)) {
        printf("HW premultiply not supported, skip.\n");
        cleanup();
        return 0;
    }

    /* Allocate non-premul buffers (OPENVG_sRGBA_8888).*/
    s_nn.width = fb_width; s_nn.height = fb_height;
    s_nn.format = OPENVG_sRGBA_8888;
    error = vg_lite_allocate(&s_nn);
    if (error) goto ErrorHandler;
    vg_lite_clear(&s_nn, NULL, 0x80808080);
    vg_lite_finish();

    d_nn.width = fb_width; d_nn.height = fb_height;
    d_nn.format = OPENVG_sRGBA_8888;
    error = vg_lite_allocate(&d_nn);
    if (error) goto ErrorHandler;
    vg_lite_clear(&d_nn, NULL, 0xA0BBBBBB); 
    vg_lite_finish();

    /* Allocate premul buffers (OPENVG_sRGBA_8888_PRE). */
    s_pp.width = fb_width; s_pp.height = fb_height;
    s_pp.format = OPENVG_sRGBA_8888_PRE;
    error = vg_lite_allocate(&s_pp);
    if (error) goto ErrorHandler;
    vg_lite_clear(&s_pp, NULL, 0x80404040);
    vg_lite_finish();

    d_pp.width = fb_width; d_pp.height = fb_height;
    d_pp.format = OPENVG_sRGBA_8888_PRE;
    error = vg_lite_allocate(&d_pp);
    if (error) goto ErrorHandler;
    vg_lite_clear(&d_pp, NULL, 0xA0757575); 
    vg_lite_finish();

    /* Pattern images (100x100). */
    img_nn.width  = 100; img_nn.height = 100;
    img_nn.format = OPENVG_sRGBA_8888;
    error = vg_lite_allocate(&img_nn);
    if (error) goto ErrorHandler;
    vg_lite_clear(&img_nn, NULL, 0x80808080); 
    vg_lite_finish();

    img_pp.width  = 100; img_pp.height = 100;
    img_pp.format = OPENVG_sRGBA_8888_PRE;
    error = vg_lite_allocate(&img_pp);
    if (error) goto ErrorHandler;
    vg_lite_clear(&img_pp, NULL, 0x80404040); 
    vg_lite_finish();

    /* Init path. */
    data_size = vg_lite_get_path_length(sides_cmd, sizeof(sides_cmd), VG_LITE_FP32);
    vg_lite_init_path(&path, VG_LITE_FP32, VG_LITE_HIGH, data_size, NULL, 0, 0, 0, 0);
    vg_lite_append_path(&path, sides_cmd, sides_data_left, sizeof(sides_cmd));

    /* (1) non->non: A00 mul ON,  A10 div ON */
    printf("\n=== (1) non->non  OPENVG_sRGBA_8888 -> OPENVG_sRGBA_8888 ===\n");
    run_combo(&s_nn, &d_nn, 0xA0BBBBBB, &img_nn, "non_non", expect_div);

    /* (2) pre->pre: A00 mul OFF, A10 div OFF */
    printf("\n=== (2) pre->pre  OPENVG_sRGBA_8888_PRE -> OPENVG_sRGBA_8888_PRE ===\n");
    run_combo(&s_pp, &d_pp, 0xA0757575, &img_pp, "pre_pre", expect_no_div);

    /* (3) non->pre: A00 mul ON,  A10 div OFF */
    printf("\n=== (3) non->pre  OPENVG_sRGBA_8888 -> OPENVG_sRGBA_8888_PRE ===\n");
    run_combo(&s_nn, &d_pp, 0xA0757575, &img_nn, "non_pre", expect_no_div);

    /* (4) pre->non: A00 src skip/dst mul, A10 div ON */
    printf("\n=== (4) pre->non  OPENVG_sRGBA_8888_PRE -> OPENVG_sRGBA_8888 ===\n");
    run_combo(&s_pp, &d_nn, 0xA0BBBBBB, &img_pp, "pre_non", expect_div);

ErrorHandler:
    cleanup();
    return 0;
}
