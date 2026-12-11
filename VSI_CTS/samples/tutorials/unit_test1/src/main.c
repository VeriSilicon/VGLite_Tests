/*
 Resolution: 320 x 240 (per sub-case dst buffer, saved as BMP)
 Format: Various (per inner case)
 Transformation: Various (per inner case)
 Alpha Blending: Various (per inner case)
 Related APIs: vg_lite_draw_pattern/vg_lite_draw_grad/vg_lite_upload_buffer/vg_lite_get_info/vg_lite_get_productinfo/vg_lite_blit_rect/vg_lite_flush/vg_lite_allocate/vg_lite_free
 Description: SFT framework unit test 1. Runs Pattern (pattern draw with formats x qualities x filters x blends), Gradient, Matrix (path/blit/gradient/pattern matrix operations), API (upload buffer/get info/get productinfo/blit rect/flush) and Memory (allocate/free) sub-cases, and saves each result as a BMP file.
 */
#include <stdio.h>

#include "vg_lite.h"
#include "vg_lite_util.h"

#include "util.h"
#include "Common.h"
#include "SFT.h"


float   WINDSIZEX = 320.f;
float   WINDSIZEY = 240.f;


/* initialization */
int init()
{
    vg_lite_error_t error;
    CHECK_ERROR(vg_lite_init(384, 240));
    if (error != VG_LITE_SUCCESS)
    {
        printf("vg_lite engine initialization failed.\n");
    }
    else
    {
        printf("vg_lite engine initialization OK.\n");
    }

ErrorHandler:
    return error;
}

/* destroy VGLite resources */
void destroy()
{
    vg_lite_close();
}

int main (int argc, char** argv)
{
    vg_lite_error_t error = VG_LITE_SUCCESS;
    int ret;

    /* initialize */
    ret = init();
    if (ret != 0)
        return -1;

    /* Draw */
    CHECK_ERROR(Render());
    /* destroy */
    destroy();

ErrorHandler:
    return 1;
}


