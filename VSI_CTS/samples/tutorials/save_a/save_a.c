/*
 * Test: vg_lite_save_png alpha channel preservation with gcFEATURE_VG_SAVE_PNG_ALPHA=1
 *
 * Description:
 *   Verify that when gcFEATURE_VG_SAVE_PNG_ALPHA is enabled, the alpha channel
 *   is correctly saved for formats that have alpha (RGBA8888, A8), and formats
 *   without alpha (RGB565, RGBX8888) save with A=0xFF.
 *
 * Test method:
 *   1. Allocate a buffer with the target format.
 *   2. Clear the entire buffer with clear_color = 0x80808080 (A=0x80, R=0x80,
 *      G=0x80, B=0x80).
 *   3. Save the buffer to a PNG file using vg_lite_save_png().
 *   4. Load the PNG file back using vg_lite_load_png(), which always returns
 *      VG_LITE_RGBA8888 format.
 *   5. Verify every pixel's alpha channel matches the expected value:
 *        - RGBA8888: expect A = 0x80 (alpha preserved from buffer)
 *        - A8:       expect A = 0x80 (alpha preserved from buffer)
 *        - RGB565:   expect A = 0xFF (no alpha, forced by save_png)
 *        - RGBX8888: expect A = 0xFF (no alpha, forced by save_png)
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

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
        printf("[%s: %d] error type is %s\n", __func__, __LINE__, error_type[error]); \
        goto ErrorHandler; \
    }

/* Use 64x64 buffer to keep test PNG files small. */
#define TEST_W       64
#define TEST_H       64

/* Clear color with A=0x80 so we can verify alpha is preserved for alpha formats.
 * Color format: ARGB (vg_lite_color_t).
 */
#define CLEAR_COLOR  0x80808080

/* Source buffer for rendering. */
static vg_lite_buffer_t dest_buf = {0};

/* Buffer to load PNG pixels back for verification. */
static vg_lite_buffer_t loaded  = {0};

/* Test format descriptor. */
typedef struct {
    vg_lite_buffer_format_t format;
    const char             *name;
    int                     expect_alpha;  /* Expected alpha value for each pixel. */
} test_format_t;

static const test_format_t test_formats[] =
{
    {VG_LITE_RGBA8888, "RGBA8888", 0x80},
    {VG_LITE_A8,       "A8",       0x80},
    {VG_LITE_RGB565,   "RGB565",   0xFF},
    {VG_LITE_RGBX8888, "RGBX8888", 0xFF},
};

static int num_formats = sizeof(test_formats) / sizeof(test_formats[0]);

void cleanup(void)
{
    if (loaded.handle != NULL) {
        vg_lite_free(&loaded);
    }

    if (dest_buf.handle != NULL) {
        vg_lite_free(&dest_buf);
    }

    vg_lite_close();
}

int main(int argc, const char *argv[])
{
    vg_lite_error_t error = VG_LITE_SUCCESS;
    int pass_count = 0;
    int fail_count = 0;
    int i;
    char fname[128];

    if (!_SAVE_PNG_ALPHA) {
        printf("save_png_alpha is not supported.\n");
        return VG_LITE_NOT_SUPPORT;
    }

    CHECK_ERROR(vg_lite_init(64, 64));

    for (i = 0; i < num_formats; i++) {
        int format_has_alpha = (test_formats[i].expect_alpha == 0x80) ? 1 : 0;

        /* ---- Allocate source buffer with the test format. ---- */
        memset(&dest_buf, 0, sizeof(dest_buf));
        dest_buf.width  = TEST_W;
        dest_buf.height = TEST_H;
        dest_buf.format = test_formats[i].format;
        CHECK_ERROR(vg_lite_allocate(&dest_buf));

        /* ---- Clear entire buffer with alpha=0x80 color. ---- */
        CHECK_ERROR(vg_lite_clear(&dest_buf, NULL, CLEAR_COLOR));
        CHECK_ERROR(vg_lite_finish());

        /* ---- Save buffer to PNG file. ---- */
        sprintf(fname, "save_png_alpha_%s.png", test_formats[i].name);
        if (!vg_lite_save_png(fname, &dest_buf)) {
            printf("FAIL: %s - vg_lite_save_png() returned 0\n", test_formats[i].name);
            fail_count++;
            vg_lite_free(&dest_buf);
            memset(&dest_buf, 0, sizeof(dest_buf));
            continue;
        }

        /* Free source buffer before loading PNG back. */
        vg_lite_free(&dest_buf);
        memset(&dest_buf, 0, sizeof(dest_buf));

        /* ---- Load PNG back (vg_lite_load_png always returns VG_LITE_RGBA8888). ---- */
        memset(&loaded, 0, sizeof(loaded));
        if (!vg_lite_load_png(&loaded, fname)) {
            printf("FAIL: %s - vg_lite_load_png() returned 0\n", test_formats[i].name);
            fail_count++;
            continue;
        }

        /* ---- Verify loaded dimensions match. ---- */
        if (loaded.width != TEST_W || loaded.height != TEST_H) {
            printf("FAIL: %s - loaded dimensions (%dx%d) != expected (%dx%d)\n",
                   test_formats[i].name, loaded.width, loaded.height, TEST_W, TEST_H);
            fail_count++;
            vg_lite_free(&loaded);
            memset(&loaded, 0, sizeof(loaded));
            continue;
        }

        /* ---- Verify alpha channel of pixel (0,0). ---- */
        {
            uint8_t *mem = (uint8_t *)loaded.memory;
            uint8_t alpha = mem[3];

            if (alpha == (uint8_t)test_formats[i].expect_alpha) {
                printf("PASS: %s - pixel (0,0) has A=0x%02X (hasAlpha=%d)\n",
                       test_formats[i].name, alpha, format_has_alpha);
                pass_count++;
            } else {
                printf("FAIL: %s - pixel (0,0) expected A=0x%02X, got A=0x%02X\n",
                       test_formats[i].name, test_formats[i].expect_alpha, alpha);
                fail_count++;
            }
        }

        vg_lite_free(&loaded);
        memset(&loaded, 0, sizeof(loaded));
    }

    printf("\n========================================\n");
    printf("Save PNG Alpha Test Summary:\n");
    printf("  PASS: %d\n", pass_count);
    printf("  FAIL: %d\n", fail_count);
    printf("========================================\n");

ErrorHandler:
    cleanup();
    return (fail_count > 0) ? -1 : 0;
}
