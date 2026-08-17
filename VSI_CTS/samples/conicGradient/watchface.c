/*
 * watchface_palette.c
 *
 * Palette-style watch face inspired by watchOS 10 Palette.
 * Same 4-layer conic-gradient background as watchface.c with an
 * accumulating second-hand sweep (trapezoid wedges) plus two
 * static-position capsule hands with white stroke:
 *
 *   Minute hand: rose-pink capsule (core width 6, +1.5 white stroke each
 *                side), outer tip at r = 180, pointing 3 o'clock (+x).
 *   Hour hand:   flesh-pink capsule (same width),
 *                outer tip at r = 120, pointing 6 o'clock (+y, 90 deg CW).
 *
 * Each hand:
 *   - white outer capsule (total width 9)
 *   - coloured inner capsule (width 6, rose for minute / flesh for hour)
 *   - short white connector rectangle (15 x 2) from disc edge (r = 7)
 *     to hand inner cap centre (r = 22)
 *   - central disc: red inner (r = 5) + white outer ring (r = 7)
 *
 * Draw / redraw schedule (60 wedges sweep CW at 6 deg / frame with a
 * +3 deg offset so wedge boundaries — not centres — fall on the hand
 * positions; each hand is therefore grazed by ~6 consecutive frames):
 *   base                    - full scene + both hands + disc (no wedge)
 *   frames  0..2 & 57..59   - wedges near 90 deg graze the hour hand
 *                             (6 o'clock); hour-hand widget redrawn
 *   frames 41..47           - wedges near 0/360 deg graze the minute
 *                             hand (3 o'clock); minute widget redrawn
 *   every frame             - every wedge slices through the disc area
 *                             as a thin 2-3 px sliver, so the disc is
 *                             repainted every frame to stay clean.
 *
 * PNGs are saved for the base scene plus every WATCHFACE_SAVE_STRIDE
 * frame and the final frame (currently WATCHFACE_SAVE_STRIDE = 1 ->
 * one PNG per frame, useful for inspecting the sweep frame-by-frame).
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "vg_lite.h"
#include "vg_lite_util.h"

 /* --------------------------------------------------------------------- */
 /* Buffer / geometry constants                                           */
 /* --------------------------------------------------------------------- */

#define FB_W                 480
#define FB_H                 480
#define CX                   240.0f
#define CY                   240.0f

#define R_MAX                340.0f
#define R_C1                 180.0f
#define R_C2                 120.0f
#define R_C3                  60.0f

#define TOTAL_FRAMES         60
#define WATCHFACE_SAVE_STRIDE 1

/* Hand geometry (canonical path space, +x axis, origin at watch centre) */
#define MIN_TIP_R            180.0f      /* minute hand outer cap centre */
#define HOU_TIP_R            120.0f      /* hour   hand outer cap centre */
#define HAND_INNER_R          22.0f      /* inner cap centre for both    */

/* Colours (ABGR order: high byte alpha, low byte red) */
#define COLOR_WHITE          0xFFFFFFFFu
#define COLOR_RED            0xFF3030FFu   /* central disc core             */
#define COLOR_FLESH_PINK     0xFFA8BAFFu   /* hour   hand */
#define COLOR_ROSE_PINK      0xFF6634FFu   /* minute hand */

static vg_lite_buffer_t  buffer;
static vg_lite_buffer_t* fb;

/* --------------------------------------------------------------------- */
/* Path data                                                             */
/* --------------------------------------------------------------------- */

static short square_data[] = {
    2,   0,   0,
    4, 480,   0,
    4, 480, 480,
    4,   0, 480,
    0
};

/* Circle command sequence, reused for the three background circles and
 * for the central disc's white/red rings. */
static uint8_t circle_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_CUBIC,
    VLC_OP_CUBIC,
    VLC_OP_CUBIC,
    VLC_OP_CUBIC,
    VLC_OP_END,
};

static float circle_data_c1[] = {                   /* R = 180, k*R = 99.411255 */
    420.000000f, 240.000000f,
    420.000000f, 339.411255f, 339.411255f, 420.000000f, 240.000000f, 420.000000f,
    140.588745f, 420.000000f,  60.000000f, 339.411255f,  60.000000f, 240.000000f,
    60.000000f, 140.588745f, 140.588745f,  60.000000f, 240.000000f,  60.000000f,
    339.411255f,  60.000000f, 420.000000f, 140.588745f, 420.000000f, 240.000000f,
};
static float circle_data_c2[] = {                   /* R = 120, k*R = 66.274170 */
    360.000000f, 240.000000f,
    360.000000f, 306.274170f, 306.274170f, 360.000000f, 240.000000f, 360.000000f,
    173.725830f, 360.000000f, 120.000000f, 306.274170f, 120.000000f, 240.000000f,
    120.000000f, 173.725830f, 173.725830f, 120.000000f, 240.000000f, 120.000000f,
    306.274170f, 120.000000f, 360.000000f, 173.725830f, 360.000000f, 240.000000f,
};
static float circle_data_c3[] = {                   /* R =  60, k*R = 33.137085 */
    300.000000f, 240.000000f,
    300.000000f, 273.137085f, 273.137085f, 300.000000f, 240.000000f, 300.000000f,
    206.862915f, 300.000000f, 180.000000f, 273.137085f, 180.000000f, 240.000000f,
    180.000000f, 206.862915f, 206.862915f, 180.000000f, 240.000000f, 180.000000f,
    273.137085f, 180.000000f, 300.000000f, 206.862915f, 300.000000f, 240.000000f,
};

/* Trapezoid wedge paths.  Same shape family as watchface.c but bg is
 * extended to R = 340 for full coverage of the 480x480 square, and
 * the inner-layer (c1/c2/c3) lower bases are progressively widened
 * (extra beyond 2*R*sin3 grows 1,2,3,4 for bg/c1/c2/c3) to avoid
 * visible seams where a layer's wedge meets the layer outside it. */
static uint8_t tri_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END,
};

static float tri_data_bg[] = {              /* R = 340 (over square)         */
    239.000000f, 240.000000f,
    241.000000f, 240.000000f,
    258.794225f, 579.534041f,
    221.205775f, 579.534041f,
};
static float tri_data_c1[] = {              /* R = 180 (over circle R1)      */
    239.000000f, 240.000000f,
    241.000000f, 240.000000f,
    251.420472f, 419.753316f,
    228.579528f, 419.753316f,
};
static float tri_data_c2[] = {              /* R = 120 (over circle R2)      */
    239.000000f, 240.000000f,
    241.000000f, 240.000000f,
    249.280315f, 359.835544f,
    230.719685f, 359.835544f,
};
static float tri_data_c3[] = {              /* R =  60 (over circle R3)      */
    239.000000f, 240.000000f,
    241.000000f, 240.000000f,
    247.140157f, 299.917772f,
    232.859843f, 299.917772f,
};

/*
 * Capsule (stadium/discorectangle) path in canonical +x orientation:
 *   inner cap centre at (r_in, 0),  outer cap centre at (r_out, 0),
 *   half-width w,  cubic control offset kw = w * 0.5522847498.
 *
 * 8 opcodes, 30 floats total.
 */
static uint8_t capsule_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_CUBIC,
    VLC_OP_CUBIC,
    VLC_OP_LINE,
    VLC_OP_CUBIC,
    VLC_OP_CUBIC,
    VLC_OP_END,
};

/* Minute hand inner capsule (r_in = 22, r_out = 180, w = 3, kw = 1.656854) */
static float capsule_min_inner[] = {
     22.000000f, -3.000000f,
    180.000000f, -3.000000f,
    181.656854f, -3.000000f, 183.000000f, -1.656854f, 183.000000f,  0.000000f,
    183.000000f,  1.656854f, 181.656854f,  3.000000f, 180.000000f,  3.000000f,
     22.000000f,  3.000000f,
     20.343146f,  3.000000f,  19.000000f,  1.656854f,  19.000000f,  0.000000f,
     19.000000f, -1.656854f,  20.343146f, -3.000000f,  22.000000f, -3.000000f,
};

/* Minute hand white shell (r_in = 22, r_out = 180, w = 4.5, kw = 2.485281) */
static float capsule_min_white[] = {
     22.000000f, -4.500000f,
    180.000000f, -4.500000f,
    182.485281f, -4.500000f, 184.500000f, -2.485281f, 184.500000f,  0.000000f,
    184.500000f,  2.485281f, 182.485281f,  4.500000f, 180.000000f,  4.500000f,
     22.000000f,  4.500000f,
     19.514719f,  4.500000f,  17.500000f,  2.485281f,  17.500000f,  0.000000f,
     17.500000f, -2.485281f,  19.514719f, -4.500000f,  22.000000f, -4.500000f,
};

/* Hour hand inner capsule (r_in = 22, r_out = 120, w = 3) */
static float capsule_hou_inner[] = {
     22.000000f, -3.000000f,
    120.000000f, -3.000000f,
    121.656854f, -3.000000f, 123.000000f, -1.656854f, 123.000000f,  0.000000f,
    123.000000f,  1.656854f, 121.656854f,  3.000000f, 120.000000f,  3.000000f,
     22.000000f,  3.000000f,
     20.343146f,  3.000000f,  19.000000f,  1.656854f,  19.000000f,  0.000000f,
     19.000000f, -1.656854f,  20.343146f, -3.000000f,  22.000000f, -3.000000f,
};

/* Hour hand white shell (r_in = 22, r_out = 120, w = 4.5) */
static float capsule_hou_white[] = {
     22.000000f, -4.500000f,
    120.000000f, -4.500000f,
    122.485281f, -4.500000f, 124.500000f, -2.485281f, 124.500000f,  0.000000f,
    124.500000f,  2.485281f, 122.485281f,  4.500000f, 120.000000f,  4.500000f,
     22.000000f,  4.500000f,
     19.514719f,  4.500000f,  17.500000f,  2.485281f,  17.500000f,  0.000000f,
     17.500000f, -2.485281f,  19.514719f, -4.500000f,  22.000000f, -4.500000f,
};

/*
 * Connector rectangle: 15 x 2 in canonical +x orientation, from disc
 * outer edge (r = 7) to hand inner cap centre (r = 22).  Pure white,
 * no stroke.  Shared path used for both hands (rotated by matrix).
 */
static uint8_t conn_cmd[] = {
    VLC_OP_MOVE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_LINE,
    VLC_OP_END,
};
static float conn_data[] = {
     7.000000f, -1.000000f,
    22.000000f, -1.000000f,
    22.000000f,  1.000000f,
     7.000000f,  1.000000f,
};

/* Central disc red core (circle r = 5, kR = 2.761424). */
static float disc_red_data[] = {
      5.000000f,  0.000000f,
      5.000000f,  2.761424f,  2.761424f,  5.000000f,  0.000000f,  5.000000f,
     -2.761424f,  5.000000f, -5.000000f,  2.761424f, -5.000000f,  0.000000f,
     -5.000000f, -2.761424f, -2.761424f, -5.000000f,  0.000000f, -5.000000f,
      2.761424f, -5.000000f,  5.000000f, -2.761424f,  5.000000f,  0.000000f,
};

/* Central disc white ring outer boundary (circle r = 7, kR = 3.865993).
 * Red core r = 5 -> visible white ring width = 2. */
static float disc_white_data[] = {
      7.000000f,  0.000000f,
      7.000000f,  3.865993f,  3.865993f,  7.000000f,  0.000000f,  7.000000f,
     -3.865993f,  7.000000f, -7.000000f,  3.865993f, -7.000000f,  0.000000f,
     -7.000000f, -3.865993f, -3.865993f, -7.000000f,  0.000000f, -7.000000f,
      3.865993f, -7.000000f,  7.000000f, -3.865993f,  7.000000f,  0.000000f,
};

static vg_lite_path_t path_square = {
    {   0,   0, 480, 480 }, VG_LITE_HIGH, VG_LITE_S16, { 0 },
    sizeof(square_data),   square_data,   1
};
static vg_lite_path_t path_c1;
static vg_lite_path_t path_c2;
static vg_lite_path_t path_c3;
static vg_lite_path_t path_tri_bg;
static vg_lite_path_t path_tri_c1;
static vg_lite_path_t path_tri_c2;
static vg_lite_path_t path_tri_c3;
static vg_lite_path_t path_min_inner;
static vg_lite_path_t path_min_white;
static vg_lite_path_t path_hou_inner;
static vg_lite_path_t path_hou_white;
static vg_lite_path_t path_conn;
static vg_lite_path_t path_disc_red;
static vg_lite_path_t path_disc_white;

/* --------------------------------------------------------------------- */
/* Gradient colors (2 stops per gradient)                                */
/* --------------------------------------------------------------------- */

typedef struct { float r, g, b, a; } rgba_t;
typedef struct { rgba_t c0; rgba_t c1; } pair_t;

static const pair_t base_colors[4] = {
    {{ 0.941f, 0.576f, 0.616f, 1.0f },  /*   RGB(240,147,157) */
    { 0.851f, 0.173f, 0.420f, 1.0f }},  /*   RGB(217, 44,107) */
    {{ 0.957f, 0.431f, 0.475f, 1.0f },  /*   RGB(244,110,121) */
    { 0.867f, 0.149f, 0.408f, 1.0f }},  /*   RGB(221, 38,104) */
    {{ 0.957f, 0.624f, 0.604f, 1.0f },  /*   RGB(244,159,154) */
    { 0.925f, 0.416f, 0.322f, 1.0f }},  /*   RGB(236,106, 82) */
    {{ 0.953f, 0.443f, 0.451f, 1.0f },  /*   RGB(243,113,115) */
    { 0.918f, 0.404f, 0.325f, 1.0f }},  /*   RGB(234,103, 83) */
};

static const pair_t sweep_colors[4] = {
    {{ 0.965f, 0.553f, 0.337f, 0.0f },  /*   RGB(246,141, 86) */
    { 0.969f, 0.737f, 0.180f, 0.5f }},  /*   RGB(247,188, 46) */
    {{ 0.969f, 0.682f, 0.576f, 0.0f },  /*   RGB(247,174,147) */
    { 0.965f, 0.745f, 0.169f, 1.0f }},  /*   RGB(246,190, 43) */
    {{ 0.965f, 0.525f, 0.369f, 0.0f },  /*   RGB(246,134, 94) */
    { 0.965f, 0.714f, 0.129f, 1.0f }},  /*   RGB(246,182, 33) */
    {{ 0.965f, 0.659f, 0.620f, 0.0f },  /*   RGB(246,168,158) */
    { 0.965f, 0.529f, 0.137f, 1.0f }},  /*   RGB(246,135, 35) */
};

static vg_lite_conic_gradient_t grad_base[4];
static vg_lite_conic_gradient_t grad_sweep[4];

#define CHECK_ERROR(x) do {                                             \
    error = (x);                                                        \
    if (error != VG_LITE_SUCCESS) {                                     \
        printf("[%s:%d] error %d\n", __func__, __LINE__, error);        \
        goto ErrorHandler;                                              \
    } } while (0)

static const float layer_radius[4] = { R_MAX, R_C1, R_C2, R_C3 };

/* --------------------------------------------------------------------- */
/* Helpers                                                               */
/* --------------------------------------------------------------------- */

static vg_lite_error_t init_fp32_path(vg_lite_path_t* p,
    uint8_t* cmd, uint32_t cmd_size,
    void* data,
    vg_lite_quality_t quality)
{
    vg_lite_error_t error;
    uint32_t data_size = vg_lite_get_path_length(cmd, cmd_size, VG_LITE_FP32);
    CHECK_ERROR(vg_lite_init_path(p, VG_LITE_FP32, quality,
        data_size, NULL,
        0.0f, 0.0f, 0.0f, 0.0f));
    CHECK_ERROR(vg_lite_append_path(p, cmd, data, cmd_size));
    return VG_LITE_SUCCESS;
ErrorHandler:
    return error;
}

static vg_lite_error_t setup_gradient(vg_lite_conic_gradient_t* grad,
    const pair_t* p,
    float radius)
{
    vg_lite_error_t error;
    vg_lite_color_ramp_t stops[2];
    vg_lite_conic_gradient_parameter_t param = { CX, CY, radius, 0.0f };

    stops[0].stop = 0.0f;
    stops[0].red = p->c0.r;  stops[0].green = p->c0.g;
    stops[0].blue = p->c0.b;  stops[0].alpha = p->c0.a;
    stops[1].stop = 1.0f;
    stops[1].red = p->c1.r;  stops[1].green = p->c1.g;
    stops[1].blue = p->c1.b;  stops[1].alpha = p->c1.a;

    memset(grad, 0, sizeof(*grad));
    CHECK_ERROR(vg_lite_conic_grad_set(grad, 2, stops, param,
        VG_LITE_GRADIENT_SPREAD_PAD, 0));
    CHECK_ERROR(vg_lite_conic_grad_update(grad));
    return VG_LITE_SUCCESS;
ErrorHandler:
    return error;
}

static void cleanup(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        vg_lite_conic_grad_clear(&grad_base[i]);
        vg_lite_conic_grad_clear(&grad_sweep[i]);
    }
    vg_lite_clear_path(&path_c1);
    vg_lite_clear_path(&path_c2);
    vg_lite_clear_path(&path_c3);
    vg_lite_clear_path(&path_tri_bg);
    vg_lite_clear_path(&path_tri_c1);
    vg_lite_clear_path(&path_tri_c2);
    vg_lite_clear_path(&path_tri_c3);
    vg_lite_clear_path(&path_min_inner);
    vg_lite_clear_path(&path_min_white);
    vg_lite_clear_path(&path_hou_inner);
    vg_lite_clear_path(&path_hou_white);
    vg_lite_clear_path(&path_conn);
    vg_lite_clear_path(&path_disc_red);
    vg_lite_clear_path(&path_disc_white);
    if (buffer.handle != NULL) {
        vg_lite_free(&buffer);
    }
    vg_lite_close();
}

/* --------------------------------------------------------------------- */
/* Matrices                                                              */
/* --------------------------------------------------------------------- */

/* Rotate wedge paths around (CX, CY) CW by angle_deg (path space is
 * already in framebuffer coords). */
static void tri_matrix(vg_lite_matrix_t* mat, float angle_deg)
{
    vg_lite_identity(mat);
    vg_lite_translate(CX, CY, mat);
    vg_lite_rotate(angle_deg, mat);
    vg_lite_translate(-CX, -CY, mat);
}

/* Transform canonical origin-centred coords: rotate by angle_deg CW,
 * then translate to (CX, CY). */
static void hand_matrix(vg_lite_matrix_t* mat, float angle_deg)
{
    vg_lite_identity(mat);
    vg_lite_translate(CX, CY, mat);
    vg_lite_rotate(angle_deg, mat);
}

/* --------------------------------------------------------------------- */
/* Rendering                                                             */
/* --------------------------------------------------------------------- */

static vg_lite_error_t draw_gradient_layer(vg_lite_path_t* p,
    vg_lite_conic_gradient_t* g,
    vg_lite_matrix_t* m)
{
    return vg_lite_conic_grad_draw(fb, p, VG_LITE_FILL_EVEN_ODD, m, g,
        VG_LITE_BLEND_NONE, VG_LITE_FILTER_POINT);
}

static vg_lite_error_t draw_solid(vg_lite_path_t* p,
    vg_lite_matrix_t* m,
    uint32_t color)
{
    return vg_lite_draw(fb, p, VG_LITE_FILL_EVEN_ODD, m,
        VG_LITE_BLEND_NONE, color);
}

static vg_lite_error_t draw_base_scene(void)
{
    vg_lite_error_t error;
    vg_lite_matrix_t identity;

    CHECK_ERROR(vg_lite_clear(fb, NULL, 0xFFFFFFFFu));
    vg_lite_identity(&identity);

    CHECK_ERROR(draw_gradient_layer(&path_square, &grad_base[0], &identity));
    CHECK_ERROR(draw_gradient_layer(&path_c1, &grad_base[1], &identity));
    CHECK_ERROR(draw_gradient_layer(&path_c2, &grad_base[2], &identity));
    CHECK_ERROR(draw_gradient_layer(&path_c3, &grad_base[3], &identity));

ErrorHandler:
    return error;
}

static vg_lite_error_t draw_wedge_frame(float angle_deg)
{
    vg_lite_error_t error;
    vg_lite_matrix_t mat;

    tri_matrix(&mat, angle_deg);

    CHECK_ERROR(draw_gradient_layer(&path_tri_bg, &grad_sweep[0], &mat));
    CHECK_ERROR(draw_gradient_layer(&path_tri_c1, &grad_sweep[1], &mat));
    CHECK_ERROR(draw_gradient_layer(&path_tri_c2, &grad_sweep[2], &mat));
    CHECK_ERROR(draw_gradient_layer(&path_tri_c3, &grad_sweep[3], &mat));

ErrorHandler:
    return error;
}

/* Draw a single hand widget (white shell + connector + coloured core) at
 * the given angle.  Caller draws the central disc separately (once, on top). */
static vg_lite_error_t draw_hand(vg_lite_path_t* p_core,
    vg_lite_path_t* p_white,
    float angle_deg,
    uint32_t core_color)
{
    vg_lite_error_t error;
    vg_lite_matrix_t mat;

    hand_matrix(&mat, angle_deg);

    CHECK_ERROR(draw_solid(p_white, &mat, COLOR_WHITE));
    CHECK_ERROR(draw_solid(&path_conn, &mat, COLOR_WHITE));
    CHECK_ERROR(draw_solid(p_core, &mat, core_color));

ErrorHandler:
    return error;
}

static vg_lite_error_t draw_disc(void)
{
    vg_lite_error_t error;
    vg_lite_matrix_t mat;

    hand_matrix(&mat, 0.0f);

    CHECK_ERROR(draw_solid(&path_disc_white, &mat, COLOR_WHITE));
    CHECK_ERROR(draw_solid(&path_disc_red, &mat, COLOR_RED));

ErrorHandler:
    return error;
}

/* Minute hand -> 3 o'clock (canonical +x, no rotation).
 * Hour   hand -> 6 o'clock (canonical +x rotated 90 deg CW to image +y). */
#define MIN_ANGLE  0.0f
#define HOU_ANGLE 90.0f

 /* --------------------------------------------------------------------- */
 /* main                                                                  */
 /* --------------------------------------------------------------------- */

int main(int argc, const char* argv[])
{
    vg_lite_error_t error = VG_LITE_SUCCESS;
    int frame;
    int i;
    char png_name[64];

    (void)argc; (void)argv;

    CHECK_ERROR(vg_lite_init(FB_W, FB_H));

    buffer.width = FB_W;
    buffer.height = FB_H;
    buffer.format = VG_LITE_ARGB8888;
    CHECK_ERROR(vg_lite_allocate(&buffer));
    fb = &buffer;

    printf("watchface_palette: framebuffer %dx%d, %d frames total\n",
        FB_W, FB_H, TOTAL_FRAMES);

    for (i = 0; i < 4; i++) {
        CHECK_ERROR(setup_gradient(&grad_base[i], &base_colors[i],
            layer_radius[i]));
        CHECK_ERROR(setup_gradient(&grad_sweep[i], &sweep_colors[i],
            layer_radius[i]));
    }

    CHECK_ERROR(init_fp32_path(&path_c1, circle_cmd, sizeof(circle_cmd),
        circle_data_c1, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_c2, circle_cmd, sizeof(circle_cmd),
        circle_data_c2, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_c3, circle_cmd, sizeof(circle_cmd),
        circle_data_c3, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_tri_bg, tri_cmd, sizeof(tri_cmd),
        tri_data_bg, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_tri_c1, tri_cmd, sizeof(tri_cmd),
        tri_data_c1, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_tri_c2, tri_cmd, sizeof(tri_cmd),
        tri_data_c2, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_tri_c3, tri_cmd, sizeof(tri_cmd),
        tri_data_c3, VG_LITE_HIGH));

    CHECK_ERROR(init_fp32_path(&path_min_inner, capsule_cmd, sizeof(capsule_cmd),
        capsule_min_inner, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_min_white, capsule_cmd, sizeof(capsule_cmd),
        capsule_min_white, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_hou_inner, capsule_cmd, sizeof(capsule_cmd),
        capsule_hou_inner, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_hou_white, capsule_cmd, sizeof(capsule_cmd),
        capsule_hou_white, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_conn, conn_cmd, sizeof(conn_cmd),
        conn_data, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_disc_red, circle_cmd, sizeof(circle_cmd),
        disc_red_data, VG_LITE_HIGH));
    CHECK_ERROR(init_fp32_path(&path_disc_white, circle_cmd, sizeof(circle_cmd),
        disc_white_data, VG_LITE_HIGH));

    /* Base scene: gradient background + both hands + disc.  Saved once
     * before the sweep starts. */
    CHECK_ERROR(draw_base_scene());
    CHECK_ERROR(draw_hand(&path_min_inner, &path_min_white, MIN_ANGLE, COLOR_ROSE_PINK));
    CHECK_ERROR(draw_hand(&path_hou_inner, &path_hou_white, HOU_ANGLE, COLOR_FLESH_PINK));
    CHECK_ERROR(draw_disc());
    CHECK_ERROR(vg_lite_finish());
    vg_lite_save_png("watchface_palette_base.png", fb);
    printf("  wrote watchface_palette_base.png (background + hands)\n");

    /* 60 wedges, one per frame; framebuffer NOT cleared between frames
     * so wedges accumulate.  The +3 deg wedge-angle offset means wedge
     * edges (not centres) align with the hand positions, so each hand
     * is grazed by several consecutive frames on either side:
     *   hour   (6 o'clock,  90 deg): frames  0..2  and 57..59
     *   minute (3 o'clock,   0 deg): frames 41..46
     * All other frames leave the previously drawn hands intact.
     *
     * The central disc is redrawn every frame because every wedge's
     * inner edge slices through the disc region as a thin sliver. */
    for (frame = 0; frame < TOTAL_FRAMES; frame++) {
        float angle = (float)frame * 6.0f + 3;
        CHECK_ERROR(draw_wedge_frame(angle));

        if (frame == 0 || frame == 1 || frame == 2 || frame == 59 || frame == 58 || frame == 57) {
            CHECK_ERROR(draw_hand(&path_hou_inner, &path_hou_white, HOU_ANGLE, COLOR_FLESH_PINK));
        }
        if (frame == 41 || frame == 42 || frame == 43 || frame == 44 || frame == 45 || frame == 46 || frame == 47) {
            CHECK_ERROR(draw_hand(&path_min_inner, &path_min_white, MIN_ANGLE, COLOR_ROSE_PINK));
        }
        CHECK_ERROR(draw_disc());

        CHECK_ERROR(vg_lite_finish());

        if (((frame + 1) % WATCHFACE_SAVE_STRIDE) == 0
            || frame == TOTAL_FRAMES - 1) {
            snprintf(png_name, sizeof(png_name),
                "watchface_palette_frame%02d.png", frame + 1);
            vg_lite_save_png(png_name, fb);
            printf("  wrote %s (angle=%.0f deg, %d wedges drawn)\n",
                png_name, angle + 6.0f, frame + 1);
        }
    }

    printf("watchface_palette: done, %d frames rendered.\n", TOTAL_FRAMES);

ErrorHandler:
    cleanup();
    return (int)error;
}
