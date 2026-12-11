/*
 * Stroke FastMode timing.
 *
 * ROUND cap + ROUND join uses hardware stroke. When
 * gcFEATURE_VG_STROKE_FAST_MODE is 1, vg_lite_set_stroke_fast_mode chooses
 * gcregVgStrokeControl bit 4 at runtime. Time vg_lite_finish with the system
 * clock for a cubic, an arc, and a polyline, then save one png each.
 * The same binary runs FastMode off and on. Curves should drop more than
 * the polyline, and the stroke joins look coarser with FastMode on.
 */
#include <stdio.h>
#include <string.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

#if defined(_WIN32)
#include <windows.h>
#elif defined(__linux__)
#include <sys/time.h>
#else
#include <stdint.h>
extern uint64_t platform_get_time_us(void);
#endif

static unsigned long long time_us(void)
{
#if defined(_WIN32)
    static LARGE_INTEGER freq = { 0 };
    LARGE_INTEGER        now;

    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    QueryPerformanceCounter(&now);
    return (unsigned long long)(now.QuadPart * 1000000ULL / (unsigned long long)freq.QuadPart);
#elif defined(__linux__)
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return (unsigned long long)tv.tv_sec * 1000000ULL + (unsigned long long)tv.tv_usec;
#else
    return (unsigned long long)platform_get_time_us();
#endif
}

#define FB_WIDTH    480
#define FB_HEIGHT   420
#define LINE_WIDTH  16.0f
#define FRAME_COUNT 100

static vg_lite_buffer_t buffer;

static uint8_t cubic_cmd[] = { VLC_OP_MOVE, VLC_OP_CUBIC, VLC_OP_END };
static float   cubic_data[] = {
    40.0f, 80.0f,
    150.0f, 20.0f, 300.0f, 160.0f, 440.0f, 70.0f
};

static uint8_t arc_cmd[] = { VLC_OP_MOVE, VLC_OP_SCCWARC, VLC_OP_END };
static float   arc_data[] = {
    400.0f, 180.0f,
    90.0f, 55.0f, 0.0f, 220.0f, 180.0f
};

static uint8_t line_cmd[] = { VLC_OP_MOVE, VLC_OP_LINE, VLC_OP_LINE, VLC_OP_LINE, VLC_OP_END };
static float   line_data[] = {
    40.0f, 260.0f,
    160.0f, 220.0f,
    280.0f, 300.0f,
    440.0f, 250.0f
};

static int build_path(vg_lite_path_t* path, uint8_t* cmd, float* data, int cmd_count)
{
    vg_lite_error_t  error;
    vg_lite_uint32_t length;

    memset(path, 0, sizeof(*path));
    length = vg_lite_get_path_length(cmd, (vg_lite_uint32_t)cmd_count, VG_LITE_FP32);
    error = vg_lite_init_path(path, VG_LITE_FP32, VG_LITE_HIGH, length, NULL,
        0.0f, 0.0f, (float)FB_WIDTH, (float)FB_HEIGHT);
    if (error != VG_LITE_SUCCESS) {
        printf("vg_lite_init_path failed: %d\n", (int)error);
        return -1;
    }

    error = vg_lite_append_path(path, cmd, data, (vg_lite_uint32_t)cmd_count);
    if (error != VG_LITE_SUCCESS) {
        printf("vg_lite_append_path failed: %d\n", (int)error);
        return -1;
    }

    return 0;
}

static int prepare_stroke(vg_lite_path_t* path, vg_lite_color_t color, const char* name)
{
    vg_lite_error_t error;

    error = vg_lite_set_stroke(path, VG_LITE_CAP_ROUND, VG_LITE_JOIN_ROUND, LINE_WIDTH, 4.0f,
        NULL, 0, 0.0f, color);
    if (error != VG_LITE_SUCCESS) {
        printf("%s vg_lite_set_stroke failed: %d\n", name, (int)error);
        return -1;
    }

    error = vg_lite_set_path_type(path, VG_LITE_DRAW_STROKE_PATH);
    if (error != VG_LITE_SUCCESS) {
        printf("%s vg_lite_set_path_type failed: %d\n", name, (int)error);
        return -1;
    }

    error = vg_lite_update_stroke(path);
    if (error != VG_LITE_SUCCESS) {
        printf("%s vg_lite_update_stroke failed: %d\n", name, (int)error);
        return -1;
    }

    return 0;
}

/* Wall-clock time of vg_lite_finish only. draw is outside the window. */
static int time_draw(vg_lite_path_t* path, vg_lite_matrix_t* matrix, vg_lite_color_t color,
    int frames, const char* name, unsigned long long* avg_us)
{
    vg_lite_error_t    error;
    unsigned long long t0;
    unsigned long long t1;
    unsigned long long sum_us = 0;
    int                i;

    error = vg_lite_draw(&buffer, path, VG_LITE_FILL_EVEN_ODD, matrix, VG_LITE_BLEND_NONE, color);
    if (error != VG_LITE_SUCCESS) {
        printf("%s warmup draw failed: %d\n", name, (int)error);
        return -1;
    }
    error = vg_lite_finish();
    if (error != VG_LITE_SUCCESS) {
        printf("%s warmup finish failed: %d\n", name, (int)error);
        return -1;
    }

    for (i = 0; i < frames; i++) {
        error = vg_lite_draw(&buffer, path, VG_LITE_FILL_EVEN_ODD, matrix, VG_LITE_BLEND_NONE, color);
        if (error != VG_LITE_SUCCESS) {
            printf("%s draw failed: %d\n", name, (int)error);
            return -1;
        }

        t0 = time_us();
        error = vg_lite_finish();
        t1 = time_us();
        if (error != VG_LITE_SUCCESS) {
            printf("%s finish failed: %d\n", name, (int)error);
            return -1;
        }

        sum_us += t1 - t0;
    }

    *avg_us = sum_us / (unsigned long long)frames;
    printf("  %-6s  finish %llu us/frame\n", name, *avg_us);
    return 0;
}

/* One clean frame, outside the timing window. */
static int save_stroke(vg_lite_path_t* path, vg_lite_matrix_t* matrix, vg_lite_color_t color,
    const char* name, const char* filename)
{
    vg_lite_error_t error;

    error = vg_lite_clear(&buffer, NULL, 0xFFFFFFFF);
    if (error != VG_LITE_SUCCESS) {
        printf("%s clear failed: %d\n", name, (int)error);
        return -1;
    }

    error = vg_lite_draw(&buffer, path, VG_LITE_FILL_EVEN_ODD, matrix, VG_LITE_BLEND_NONE, color);
    if (error != VG_LITE_SUCCESS) {
        printf("%s snapshot draw failed: %d\n", name, (int)error);
        return -1;
    }

    error = vg_lite_finish();
    if (error != VG_LITE_SUCCESS) {
        printf("%s snapshot finish failed: %d\n", name, (int)error);
        return -1;
    }

    vg_lite_save_png(filename, &buffer);
    printf("  %-6s  %s\n", name, filename);
    return 0;
}

static int run_mode(vg_lite_path_t* path_cubic, vg_lite_path_t* path_arc, vg_lite_path_t* path_line,
    vg_lite_matrix_t* matrix, int frames, const char* tag,
    const char* cubic_png, const char* arc_png, const char* line_png)
{
    unsigned long long cubic_us = 0;
    unsigned long long arc_us = 0;
    unsigned long long line_us = 0;

    printf("\nstroke_fast_mode %s  %d frames  %dx%d  ROUND/ROUND\n",
        tag, frames, FB_WIDTH, FB_HEIGHT);

    if (time_draw(path_cubic, matrix, 0xFFDC5000, frames, "cubic", &cubic_us)
        || time_draw(path_arc, matrix, 0xFF28A000, frames, "arc", &arc_us)
        || time_draw(path_line, matrix, 0xFF0064DC, frames, "line", &line_us)) {
        return -1;
    }

    if (line_us > 0) {
        printf("  cubic/line  %llu.%02llu\n",
            cubic_us / line_us, (cubic_us % line_us) * 100 / line_us);
        printf("  arc/line    %llu.%02llu\n",
            arc_us / line_us, (arc_us % line_us) * 100 / line_us);
    }

    if (save_stroke(path_cubic, matrix, 0xFFDC5000, "cubic", cubic_png)
        || save_stroke(path_arc, matrix, 0xFF28A000, "arc", arc_png)
        || save_stroke(path_line, matrix, 0xFF0064DC, "line", line_png)) {
        return -1;
    }

    return 0;
}

int main(int argc, const char* argv[])
{
    vg_lite_error_t  error;
    vg_lite_matrix_t matrix;
    vg_lite_path_t   path_cubic;
    vg_lite_path_t   path_arc;
    vg_lite_path_t   path_line;
    int frames = FRAME_COUNT;

    (void)argc;
    (void)argv;

    error = vg_lite_init(FB_WIDTH, FB_HEIGHT);
    if (error != VG_LITE_SUCCESS) {
        printf("vg_lite_init failed: %d\n", (int)error);
        return 1;
    }

    memset(&buffer, 0, sizeof(buffer));
    buffer.width = FB_WIDTH;
    buffer.height = FB_HEIGHT;
    buffer.format = VG_LITE_RGB565;
    error = vg_lite_allocate(&buffer);
    if (error != VG_LITE_SUCCESS) {
        printf("vg_lite_allocate failed: %d\n", (int)error);
        vg_lite_close();
        return 1;
    }

    error = vg_lite_clear(&buffer, NULL, 0xFFFFFFFF);
    if (error != VG_LITE_SUCCESS) {
        printf("vg_lite_clear failed: %d\n", (int)error);
        vg_lite_free(&buffer);
        vg_lite_close();
        return 1;
    }
    vg_lite_finish();

    if (build_path(&path_cubic, cubic_cmd, cubic_data, 3)
        || build_path(&path_arc, arc_cmd, arc_data, 3)
        || build_path(&path_line, line_cmd, line_data, 5)) {
        vg_lite_clear_path(&path_cubic);
        vg_lite_clear_path(&path_arc);
        vg_lite_clear_path(&path_line);
        vg_lite_free(&buffer);
        vg_lite_close();
        return 1;
    }

    vg_lite_identity(&matrix);

    if (prepare_stroke(&path_cubic, 0xFFDC5000, "cubic")
        || prepare_stroke(&path_arc, 0xFF28A000, "arc")
        || prepare_stroke(&path_line, 0xFF0064DC, "line")) {
        vg_lite_clear_path(&path_cubic);
        vg_lite_clear_path(&path_arc);
        vg_lite_clear_path(&path_line);
        vg_lite_free(&buffer);
        vg_lite_close();
        return 1;
    }

    error = vg_lite_enable_fast_stroke(0);
    if (error == VG_LITE_NOT_SUPPORT) {
        printf("stroke fast mode is not supported on this chip\n");
        if (run_mode(&path_cubic, &path_arc, &path_line, &matrix, frames, "unsupported",
            "stroke_fast_mode_cubic.png",
            "stroke_fast_mode_arc.png",
            "stroke_fast_mode_line.png")) {
            vg_lite_clear_path(&path_cubic);
            vg_lite_clear_path(&path_arc);
            vg_lite_clear_path(&path_line);
            vg_lite_free(&buffer);
            vg_lite_close();
            return 1;
        }
    }
    else if (error != VG_LITE_SUCCESS) {
        printf("vg_lite_enable_fast_stroke failed: %d\n", (int)error);
        vg_lite_clear_path(&path_cubic);
        vg_lite_clear_path(&path_arc);
        vg_lite_clear_path(&path_line);
        vg_lite_free(&buffer);
        vg_lite_close();
        return 1;
    }
    else if (run_mode(&path_cubic, &path_arc, &path_line, &matrix, frames, "off",
        "stroke_fast_mode_off_cubic.png",
        "stroke_fast_mode_off_arc.png",
        "stroke_fast_mode_off_line.png")) {
        vg_lite_clear_path(&path_cubic);
        vg_lite_clear_path(&path_arc);
        vg_lite_clear_path(&path_line);
        vg_lite_free(&buffer);
        vg_lite_close();
        return 1;
    }
    else {
        error = vg_lite_enable_fast_stroke(1);
        if (error != VG_LITE_SUCCESS) {
            printf("vg_lite_enable_fast_stroke failed: %d\n", (int)error);
            vg_lite_clear_path(&path_cubic);
            vg_lite_clear_path(&path_arc);
            vg_lite_clear_path(&path_line);
            vg_lite_free(&buffer);
            vg_lite_close();
            return 1;
        }
        if (run_mode(&path_cubic, &path_arc, &path_line, &matrix, frames, "on",
            "stroke_fast_mode_on_cubic.png",
            "stroke_fast_mode_on_arc.png",
            "stroke_fast_mode_on_line.png")) {
            vg_lite_clear_path(&path_cubic);
            vg_lite_clear_path(&path_arc);
            vg_lite_clear_path(&path_line);
            vg_lite_free(&buffer);
            vg_lite_close();
            return 1;
        }
    }

    vg_lite_clear_path(&path_cubic);
    vg_lite_clear_path(&path_arc);
    vg_lite_clear_path(&path_line);
    vg_lite_free(&buffer);
    vg_lite_close();
    return 0;
}