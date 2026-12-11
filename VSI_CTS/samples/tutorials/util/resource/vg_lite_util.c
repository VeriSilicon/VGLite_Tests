#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vg_lite_util.h"
#include "os_fs_port.h"


/* Get the bpp information of a color format. */
void get_format_bytes_util(vg_lite_buffer_format_t format,
    uint32_t* mul,
    uint32_t* div,
    uint32_t* bytes_align)
{
    *mul = *div = 1;
    *bytes_align = 4;
    switch (format) {
    case VG_LITE_L8:
    case VG_LITE_A8:
    case VG_LITE_RGBA8888_ETC2_EAC:
        break;

    case VG_LITE_A4:
        *div = 2;
        break;

    case VG_LITE_ABGR1555:
    case VG_LITE_ARGB1555:
    case VG_LITE_BGRA5551:
    case VG_LITE_RGBA5551:
    case VG_LITE_RGBA4444:
    case VG_LITE_BGRA4444:
    case VG_LITE_ABGR4444:
    case VG_LITE_ARGB4444:
    case VG_LITE_RGB565:
    case VG_LITE_BGR565:
    case VG_LITE_YUY2:
        /* AYUY2 buffer memory = YUY2 + alpha. */
    case VG_LITE_AYUY2:
        /* ABGR8565_PLANAR buffer memory = RGB565 + alpha. */
    case VG_LITE_ABGR8565_PLANAR:
    case VG_LITE_ARGB8565_PLANAR:
    case VG_LITE_RGBA5658_PLANAR:
    case VG_LITE_BGRA5658_PLANAR:
        *mul = 2;
        break;

    case VG_LITE_RGBA8888:
    case VG_LITE_BGRA8888:
    case VG_LITE_ABGR8888:
    case VG_LITE_ARGB8888:
    case VG_LITE_RGBX8888:
    case VG_LITE_BGRX8888:
    case VG_LITE_XBGR8888:
    case VG_LITE_XRGB8888:
        *mul = 4;
        break;

    case VG_LITE_NV12:
        *mul = 1;
        break;

    case VG_LITE_ANV12:
        *mul = 4;
        break;

    case VG_LITE_INDEX_1:
        *div = 8;
        *bytes_align = 8;
        break;

    case VG_LITE_INDEX_2:
        *div = 4;
        *bytes_align = 8;
        break;

    case VG_LITE_INDEX_4:
        *div = 2;
        *bytes_align = 8;
        break;

    case VG_LITE_INDEX_8:
        *bytes_align = 1;
        break;

    case VG_LITE_RGBA2222:
    case VG_LITE_BGRA2222:
    case VG_LITE_ABGR2222:
    case VG_LITE_ARGB2222:
        *mul = 1;
        break;

    case VG_LITE_RGB888:
    case VG_LITE_BGR888:
    case VG_LITE_ABGR8565:
    case VG_LITE_BGRA5658:
    case VG_LITE_ARGB8565:
    case VG_LITE_RGBA5658:
        *mul = 3;
        break;

        /* OpenVG format*/
    case OPENVG_sRGBX_8888:
    case OPENVG_sRGBX_8888_PRE:
    case OPENVG_sRGBA_8888:
    case OPENVG_sRGBA_8888_PRE:
    case OPENVG_lRGBX_8888:
    case OPENVG_lRGBX_8888_PRE:
    case OPENVG_lRGBA_8888:
    case OPENVG_lRGBA_8888_PRE:
    case OPENVG_sXRGB_8888:
    case OPENVG_sARGB_8888:
    case OPENVG_sARGB_8888_PRE:
    case OPENVG_lXRGB_8888:
    case OPENVG_lARGB_8888:
    case OPENVG_lARGB_8888_PRE:
    case OPENVG_sBGRX_8888:
    case OPENVG_sBGRA_8888:
    case OPENVG_sBGRA_8888_PRE:
    case OPENVG_lBGRX_8888:
    case OPENVG_lBGRA_8888:
    case OPENVG_sXBGR_8888:
    case OPENVG_sABGR_8888:
    case OPENVG_lBGRA_8888_PRE:
    case OPENVG_sABGR_8888_PRE:
    case OPENVG_lXBGR_8888:
    case OPENVG_lABGR_8888:
    case OPENVG_lABGR_8888_PRE:
        *mul = 4;
        break;

    case OPENVG_sRGBA_5551:
    case OPENVG_sRGBA_5551_PRE:
    case OPENVG_lRGBA_5551:
    case OPENVG_lRGBA_5551_PRE:
    case OPENVG_sRGBA_4444:
    case OPENVG_sRGBA_4444_PRE:
    case OPENVG_lRGBA_4444:
    case OPENVG_lRGBA_4444_PRE:
    case OPENVG_sARGB_1555:
    case OPENVG_sARGB_4444:
    case OPENVG_sBGRA_5551:
    case OPENVG_sBGRA_4444:
    case OPENVG_sABGR_1555:
    case OPENVG_sABGR_4444:
    case OPENVG_sRGB_565:
    case OPENVG_sRGB_565_PRE:
    case OPENVG_sBGR_565:
    case OPENVG_lRGB_565:
    case OPENVG_lRGB_565_PRE:
        *mul = 2;
        break;

    case OPENVG_sL_8:
    case OPENVG_lL_8:
    case OPENVG_A_8:
        break;

    case OPENVG_BW_1:
    case OPENVG_A_4:
    case OPENVG_A_1:
        *div = 2;
        break;

    default:
        break;
    }
}

#ifndef FREERTOS
static vg_lite_float_t _calc_decnano_compress_ratio(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
    )
{
    vg_lite_float_t ratio = 1.0f;

    switch(compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch(format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
            ratio = 0.625;
            break;
        case VG_LITE_XBGR8888:
        case VG_LITE_XRGB8888:
        case VG_LITE_BGRX8888:
        case VG_LITE_RGBX8888:
            ratio = 0.5;
            break;
        case VG_LITE_RGB888:
        case VG_LITE_BGR888:
            ratio = 0.667;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch(format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
        case VG_LITE_RGB888:
        case VG_LITE_BGR888:
            ratio = 0.5;
            break;
        case VG_LITE_XBGR8888:
        case VG_LITE_XRGB8888:
        case VG_LITE_BGRX8888:
        case VG_LITE_RGBX8888:
            ratio = 0.375;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch(format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
            ratio = 0.375;
            break;
        case VG_LITE_XBGR8888:
        case VG_LITE_XRGB8888:
        case VG_LITE_BGRX8888:
        case VG_LITE_RGBX8888:
            ratio = 0.25;
            break;
        default:
            return ratio;
        }
        break;
    default:
        return ratio;
    }
    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_2_0(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = 1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
        case VG_LITE_BGR888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.385f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.385f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.385f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    default:
        return -1;
    }

    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_2_1(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = 1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
        case VG_LITE_BGR888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.385f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.385f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    default:
        return -1;
    }

    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_2_2(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = -1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.375f;
            break;
        case VG_LITE_BGR888:
        case VG_LITE_YUY2:
            ratio = 0.5f;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.375f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.25f;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HIGH_QUALITY:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.625;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.667f;
            break;
        default:
            return ratio;
        }
        break;

    default:
        return ratio;
    }

    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_3_0(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = -1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.375f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGR565:
            ratio = 0.75f;
            break;
        case VG_LITE_BGRA5658:
            ratio = 0.667f;
            break;
        case VG_LITE_L8:
            ratio =  0.5f;
            break;
        default:
            return ratio;
        }
        break;

    default:
        return ratio;
    }

    return ratio;
}

static int write_int(FILE_ptr fp,int  l)
{
    FILEPUTC(l, fp);
    return (FILEPUTC(l >> 8, fp));
}

static int read_int(FILE_ptr fp)
{
    unsigned char b0, b1; /* Bytes from file */

    b0 = FILEGETC(fp);
    b1 = FILEGETC(fp);

    return ((int)b0 | b1 << 8 );
}

static int read_int_inverse(FILE_ptr fp)
{
    unsigned char b0, b1; /* Bytes from file */

    b0 = FILEGETC(fp);
    b1 = FILEGETC(fp);

    return ((int)b1 | b0 << 8 );
}

// Read a 32-bit signed integer.
static int read_long(FILE_ptr fp)
{
    unsigned char b0, b1, b2, b3; /* Bytes from file */
    
    b0 = FILEGETC(fp);
    b1 = FILEGETC(fp);
    b2 = FILEGETC(fp);
    b3 = FILEGETC(fp);
    
    return ((int)(((((b3 << 8) | b2) << 8) | b1) << 8) | b0);
}

// Write a 32-bit signed integer.
static int write_long(FILE_ptr fp,int  l)
{
    FILEPUTC(l, fp);
    FILEPUTC(l >> 8, fp);
    FILEPUTC(l >> 16, fp);
    return (FILEPUTC(l >> 24, fp));
}

int vg_lite_yv12toyv24(vg_lite_buffer_t * buffer1, vg_lite_buffer_t * buffer2)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_yv12toyv24)(buffer1, buffer2);
#endif
    int status = 0;
    int i=0;
    int j=0;
    int width = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_YV24;

    if(buffer2->format != VG_LITE_YV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->memory + j*width + i) = *((uint8_t*)buffer2->memory + j*width + i);
        }
    }

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->yuv.uv_memory +j*width + i) = *((uint8_t*)buffer2->yuv.uv_memory + (j>>1)*width/2 + (i>>1));
        }
    }

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->yuv.v_memory + j*width + i) = *((uint8_t*)buffer2->yuv.v_memory + (j>>1)*width/2 + (i>>1));
        }
    }

    status = 0;
    return status;
}

int vg_lite_yv12toyv16(vg_lite_buffer_t * buffer1, vg_lite_buffer_t * buffer2)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_yv12toyv16)(buffer1, buffer2);
#endif
    int status = 0;
    int i=0;
    int j=0;
    int width  = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_YV16;

    if(buffer2->format != VG_LITE_YV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->memory + j*width + i) = *((uint8_t*)buffer2->memory + j*width + i);
        }
    }

    for( j=0;j<height;j++) {
        for( i=0;i<width/2;i++) {
            *((uint8_t*)buffer1->yuv.uv_memory + j*width/2 + i) = *((uint8_t*)buffer2->yuv.uv_memory + (j>>1)*width/2 + i);
        }
    }

    for(j=0; j<height; j++) {
        for(i=0; i<width/2; i++) {
            *((uint8_t*)buffer1->yuv.v_memory + j*width/2 + i) = *((uint8_t*)buffer2->yuv.v_memory + (j>>1)*width/2 + i);
        }
    }

    status = 0;
    return status;
}

int vg_lite_save_nv24_raw(const char* name, vg_lite_buffer_t* buffer)
{
    FILE_ptr fp;
    int status = 1;

    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);

    if (fp != NULL) {
        // Save buffer info.
        FILEWRITE(buffer->memory, 1, buffer->stride * buffer->height, fp);
        FILEWRITE(buffer->yuv.uv_memory, 1, buffer->yuv.uv_stride * buffer->yuv.uv_height, fp);
        FILECLOSE(&fp);

        status = 0;
    }

    FILEUNMOUNT();

    // Return the status.
    return status;
}

int vg_lite_yv12tonv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2)
{
    int status = 0;
    int i = 0;
    int j = 0;
    int width = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_NV24;

    if (buffer2->format != VG_LITE_YV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->memory + j * width + i) = *((uint8_t*)buffer2->memory + j * width + i);
        }
    }

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2) = *((uint8_t*)buffer2->yuv.uv_memory + (j >> 1) * width / 2 + (i >> 1));
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2 + 1) = *((uint8_t*)buffer2->yuv.v_memory + (j >> 1) * width / 2 + (i >> 1));
        }
    }

    status = 0;
    return status;
}

int vg_lite_nv12tonv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2)
{
    int status = 0;
    int i = 0;
    int j = 0;
    int width = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_NV24;

    if (buffer2->format != VG_LITE_NV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->memory + j * width + i) = *((uint8_t*)buffer2->memory + j * width + i);
        }
    }

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2) = *((uint8_t*)buffer2->yuv.uv_memory + (j >> 1) * width + ((i >> 1) << 1));
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2 + 1) = *((uint8_t*)buffer2->yuv.uv_memory + (j >> 1) * width + ((i >> 1) << 1) + 1);
        }
    }

    status = 0;
    return status;
}

int vg_lite_load_raw_yuv(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_raw_yuv)(buffer, name);
#endif
    FILE_ptr fp;
    uint8_t* p = NULL;
    uint32_t pos_line;
    int status = 0;
    int i,j,k;
    int Y_height;
    int U_height;
    int V_height;
    int Y_width;
    int U_width;
    int V_width;
    int width = buffer->width;
    int height = buffer->height;

    if(buffer->width == 0 || buffer->height == 0) {
        return -1;
    }

    switch (buffer->format) {
        case VG_LITE_NV12:
            Y_height = height;
            U_height = height / 2;
            V_height = 0;
            Y_width = width;
            U_width = width;
            V_width = 0;
            break;

        case VG_LITE_YV12:
            Y_height = height;
            U_height = height / 2;
            V_height = height / 2;
            Y_width = width;
            U_width = width / 2;
            V_width = width / 2;
            break;

        case VG_LITE_NV16:
            Y_height = height;
            U_height = height;
            V_height = 0;
            Y_width = width;
            U_width = width;
            V_width = 0;
            break;

        case VG_LITE_NV24:
            Y_height = height;
            U_height = height;
            V_height = 0;
            Y_width = width;
            U_width = width * 2;
            V_width = 0;
            break;
       
        case VG_LITE_YUY2:
            Y_height = height;
            U_height = 0;
            V_height = 0;
            Y_width = 2 * width;
            U_width = 0;
            V_width = 0;
            break;
            
       default:
            return -1;
    }

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;
        if (vg_lite_allocate(buffer) != VG_LITE_SUCCESS) {
            FILECLOSE(&fp);
            return -1;
        }

        p = (uint8_t*) buffer->memory;
        pos_line = FILETELL(fp);
        for(i = 0; i < Y_height; i++) {
            pos_line = FILETELL(fp);
            flag = FILEREAD(p, 1, Y_width, fp);
            if(flag != Y_width) {
                printf("failed to read raw buffer data\n");
                FILECLOSE(&fp);
                FILEUNMOUNT();
                return -1;
            }
            p += buffer->stride;
            FILESEEKSET(fp, pos_line + Y_width);
        }

        p = (uint8_t*) buffer->yuv.uv_memory;
        pos_line = FILETELL(fp);
        for(j = 0; j < U_height; j++) {
            pos_line = FILETELL(fp);
            flag = FILEREAD(p, 1, U_width, fp);
            if(flag != U_width) {
                printf("failed to read raw buffer data\n");
                FILECLOSE(&fp);
                FILEUNMOUNT();
                return -1;
            }
            p += buffer->yuv.uv_stride;
            FILESEEKSET(fp, pos_line + U_width);
        }

        p = (uint8_t*) buffer->yuv.v_memory;
        pos_line = FILETELL(fp);
        for(k = 0; k < V_height; k++) {
            pos_line = FILETELL(fp);
            flag = FILEREAD(p, 1, V_width, fp);
            if(flag != V_width) {
                printf("failed to read raw buffer data\n");
                FILECLOSE(&fp);
                FILEUNMOUNT();
                return -1;
            }
            p += buffer->yuv.v_stride;
            FILESEEKSET(fp, pos_line + V_width);
        }

        FILECLOSE(&fp);
        FILEUNMOUNT();

        status = 0;
        return status;
    }

    FILEUNMOUNT();
    return -1;
}

int vg_lite_load_pkm_info_to_buffer(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_pkm_info_to_buffer)(buffer, name);
#endif
    FILE_ptr fp;

    int status = 1;

    if(buffer == NULL)
        return -1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        read_long(fp);
        read_long(fp);
        buffer->width = read_int_inverse(fp);
        buffer->height = read_int_inverse(fp);
        buffer->format = VG_LITE_RGBA8888_ETC2_EAC;
        buffer->tiled = VG_LITE_TILED;
        fclose(fp);
        fp = NULL;
        status = 0;
    }
    FILEUNMOUNT();
    return status;
}

int vg_lite_load_pkm_info_to_buffer_rgb888(vg_lite_buffer_t* buffer, const char* name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_pkm_info_to_buffer)(buffer, name);
#endif
    FILE_ptr fp;

    int status = 1;

    if (buffer == NULL)
        return -1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        read_long(fp);
        read_long(fp);
        buffer->width = read_int_inverse(fp);
        buffer->height = read_int_inverse(fp);
        buffer->format = VG_LITE_RGB888_ETC2_EAC;
        buffer->tiled = VG_LITE_TILED;
        FILECLOSE(&fp);
        status = 0;
    }
    FILEUNMOUNT();
    return status;
}

int vg_lite_load_pkm(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_pkm)(buffer, name);
#endif
    FILE_ptr fp;

    int status = 1;

    if(buffer == NULL)
        return -1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;

        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, buffer->stride * buffer->height, 1, fp);
        if(flag != 1) {
            printf("failed to read pkm buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_load_raw(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_raw)(buffer, name);
#endif
    FILE_ptr fp;

    // Set status.
    int status = 1;
    int format;
    // Check the result with golden.
    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;
        
        // Get width, height, stride and format info.
        buffer->width  = read_long(fp);
        buffer->height = read_long(fp);
        buffer->stride = read_long(fp);
        format = read_long(fp);

        switch (format) {
        case 0:
            buffer->format = VG_LITE_RGBA8888;
            break;
	    case VG_LITE_L8:
            buffer->format = VG_LITE_L8;
            break;
        default:
            buffer->format = VG_LITE_RGBA8888;
        }

        // Allocate the VGLite buffer memory.
        if (vg_lite_allocate(buffer) != VG_LITE_SUCCESS)
        {
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, buffer->stride * buffer->height, 1, fp);
        if(flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            return -1;
        }
        
        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    
    // Return the status.
    return status;
}

int vg_lite_load_raw_byline(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_raw_byline)(buffer, name);
#endif
    FILE_ptr fp;
    
    // Set status.
    int status = 1;
    
    // Check the result with golden.
    FILEMOUNT();
    FILEOPEN(name, "r", &fp);
    if (fp != NULL) {
        int flag;
        
        // Get width, height, stride and format info.
        buffer->width  = read_long(fp);
        buffer->height = read_long(fp);
        buffer->stride = read_long(fp);
        buffer->format = read_long(fp);
        
        // Allocate the VGLite buffer memory.
        if (vg_lite_allocate(buffer) != VG_LITE_SUCCESS)
        {
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, buffer->width * buffer->height * (buffer->stride / buffer->width), 1, fp);
        if(flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }
        
        FILECLOSE(&fp);
        status = 0;
    }
    
    FILEUNMOUNT();

    // Return the status.
    return status;
}

int vg_lite_load_dev_info_to_buffer(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_dev_info_to_buffer)(buffer, name);
#endif
    FILE_ptr fp;

    int status = 1;

    if(buffer == NULL)
        return -1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        buffer->width  = read_long(fp);
        buffer->height = read_long(fp);
        buffer->stride = read_long(fp);
        buffer->compress_mode = read_int(fp);
        buffer->format = read_int(fp);
        FILECLOSE(&fp);
        fp = NULL;
        status = 0;
    }
    FILEUNMOUNT();
    return status;
}

int vg_lite_load_decnano_compressd_data(vg_lite_buffer_t * buffer, const char * name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, name);
#endif
    FILE_ptr fp;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;

        ratio = _calc_decnano_compress_ratio(buffer->format, buffer->compress_mode);
        stride = (int)(buffer->stride * ratio);
        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, stride * buffer->height, 1, fp);
        if(flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_save_decnano_compressd_data(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_decnano_compressd_data)(buffer, name);
#endif
    FILE_ptr fp;
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;

    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);
    if (fp != NULL) {

        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_int(fp, buffer->compress_mode);
        write_int(fp, buffer->format);

        ratio = _calc_decnano_compress_ratio(buffer->format, buffer->compress_mode);
        stride = (int)(buffer->stride * ratio);

        FILEWRITE(buffer->memory, 1, stride * buffer->height, fp);

        FILECLOSE(&fp);

        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_load_decnano_2_0_compressd_data(vg_lite_buffer_t* buffer, const char* name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, name);
#endif
    FILE_ptr fp;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;

        ratio = _calc_decnano_compress_ratio_2_0(buffer->format, buffer->compress_mode);
        stride = (int)(buffer->stride * ratio);
        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, stride * buffer->height, 1, fp);
        if (flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_save_decnano_2_0_compressd_data(const char* name, vg_lite_buffer_t* buffer)
{
    FILE_ptr fp;
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;

    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);
    if (fp != NULL) {

        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_int(fp, buffer->compress_mode);
        write_int(fp, buffer->format);

        ratio = _calc_decnano_compress_ratio_2_0(buffer->format, buffer->compress_mode);
        if (ratio == -1) {
            printf("unsupported format or compress mode");
            FILEUNMOUNT();
            return VG_LITE_NOT_SUPPORT;
        }
        stride = (int)(buffer->stride * ratio);

        FILEWRITE(buffer->memory, 1, stride * buffer->height, fp);

        FILECLOSE(&fp);

        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_load_decnano_2_1_compressd_data(vg_lite_buffer_t* buffer, const char* name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, name);
#endif
    FILE_ptr fp;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;

        ratio = _calc_decnano_compress_ratio_2_1(buffer->format, buffer->compress_mode);
        stride = (int)(buffer->stride * ratio);
        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, stride * buffer->height, 1, fp);
        if (flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_save_decnano_2_1_compressd_data(const char* name, vg_lite_buffer_t* buffer)
{
    FILE_ptr fp;
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;

    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);

    if (fp != NULL) {

        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_int(fp, buffer->compress_mode);
        write_int(fp, buffer->format);

        ratio = _calc_decnano_compress_ratio_2_1(buffer->format, buffer->compress_mode);
        if (ratio == -1) {
            printf("unsupported format or compress mode");
            FILEUNMOUNT();
            return VG_LITE_NOT_SUPPORT;
        }
        stride = (int)(buffer->stride * ratio);

        FILEWRITE(buffer->memory, 1, stride * buffer->height, fp);

        FILECLOSE(&fp);

        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_load_decnano_2_2_compressd_data(vg_lite_buffer_t* buffer, const char* name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, name);
#endif
    FILE_ptr fp;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;

        ratio = _calc_decnano_compress_ratio_2_2(buffer->format, buffer->compress_mode);
        stride = (int)(buffer->stride * ratio);
        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, stride * buffer->height, 1, fp);
        if (flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_save_decnano_2_2_compressd_data(const char* name, vg_lite_buffer_t* buffer)
{
    FILE* fp;
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;

    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);

    if (fp != NULL) {

        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_int(fp, buffer->compress_mode);
        write_int(fp, buffer->format);

        ratio = _calc_decnano_compress_ratio_2_2(buffer->format, buffer->compress_mode);
        if (ratio == -1) {
            printf("unsupported format or compress mode");
            FILEUNMOUNT();
            return VG_LITE_NOT_SUPPORT;
        }
        stride = (int)(buffer->stride * ratio);

        FILEWRITE(buffer->memory, 1, stride * buffer->height, fp);

        FILECLOSE(&fp);

        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_load_decnano_3_0_compressd_data(vg_lite_buffer_t* buffer, const char* name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, name);
#endif
    FILE_ptr fp;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;

    FILEMOUNT();
    FILEOPEN(name, "rb", &fp);
    if (fp != NULL) {
        int flag;

        ratio = _calc_decnano_compress_ratio_3_0(buffer->format, buffer->compress_mode);
        stride = (int)(buffer->stride * ratio);
        FILESEEKSET(fp, 16);
        flag = FILEREAD(buffer->memory, stride * buffer->height, 1, fp);
        if (flag != 1) {
            printf("failed to read raw buffer data\n");
            FILECLOSE(&fp);
            FILEUNMOUNT();
            return -1;
        }

        FILECLOSE(&fp);
        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_save_decnano_3_0_compressd_data(const char* name, vg_lite_buffer_t* buffer)
{
    FILE* fp;
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;

    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);

    if (fp != NULL) {

        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_int(fp, buffer->compress_mode);
        write_int(fp, buffer->format);

        ratio = _calc_decnano_compress_ratio_3_0(buffer->format, buffer->compress_mode);
        if (ratio == -1) {
            printf("unsupported format or compress mode");
            FILEUNMOUNT();
            return VG_LITE_NOT_SUPPORT;
        }
        stride = (int)(buffer->stride * ratio);

        FILEWRITE(buffer->memory, 1, stride * buffer->height, fp);

        FILECLOSE(&fp);

        status = 0;
    }

    FILEUNMOUNT();
    return status;
}

int vg_lite_save_raw(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_raw)(name, buffer);
#endif
    FILE_ptr fp;
    int status = 1;
    
    FILEMOUNT();
    FILEOPEN(name, "wb", &fp);
    
    if (fp != NULL) {
        // Save width, height, stride and format info.
        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_long(fp, buffer->format);
        
        // Save buffer info.
        FILEWRITE(buffer->memory, 1, buffer->stride * buffer->height, fp);
        
        FILECLOSE(&fp);
        
        status = 0;
    }
    
    FILEUNMOUNT();

    // Return the status.
    return status;
}

int vg_lite_save_raw_byline(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_raw_byline)(name, buffer);
#endif
    FILE_ptr fp;
    int status = 1;
    unsigned char* pt;
    int loop, mem;
    
    FILEMOUNT();
    FILEOPEN(name, "w", &fp);
    
    if (fp != NULL) {
        // Save width, height, stride and format info.
        write_long(fp, buffer->width);
        write_long(fp, buffer->height);
        write_long(fp, buffer->stride);
        write_long(fp, buffer->format);
        
        // Save buffer info.
        pt = (unsigned char*) buffer->memory;
        for (loop = 0; loop < buffer->height; loop++) {
            for (mem = 0; mem < buffer->width * (buffer->stride / buffer->width); mem++) {
                FILEPUTC(pt[mem], fp);
            }
        }
        
        FILECLOSE(&fp);
        
        status = 0;
    }
    
    FILEUNMOUNT();

    // Return the status.
    return status;
}

const resource_t* resource_find_by_name(const char* name)
{
    return NULL;
}

#else /* FREERTOS */
    
#include "resource_table.h"
#include "uart_driver.h"

const resource_t* resource_find_by_name(const char* name)
{
    for(int i = 0; i < RESOURCE_TABLE_COUNT; i++){
        if(strcmp(name, RESOURCE_TABLE[i].name) == 0)
            return &RESOURCE_TABLE[i];
    }
    printf("error: resource not found.\r\n");
    return NULL;
}


static vg_lite_float_t _calc_decnano_compress_ratio(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
    )
{
    vg_lite_float_t ratio = 1.0f;

    switch(compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch(format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
            ratio = 0.625;
            break;
        case VG_LITE_XBGR8888:
        case VG_LITE_XRGB8888:
        case VG_LITE_BGRX8888:
        case VG_LITE_RGBX8888:
            ratio = 0.5;
            break;
        case VG_LITE_RGB888:
        case VG_LITE_BGR888:
            ratio = 0.667;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch(format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
        case VG_LITE_RGB888:
        case VG_LITE_BGR888:
            ratio = 0.5;
            break;
        case VG_LITE_XBGR8888:
        case VG_LITE_XRGB8888:
        case VG_LITE_BGRX8888:
        case VG_LITE_RGBX8888:
            ratio = 0.375;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch(format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
            ratio = 0.375;
            break;
        case VG_LITE_XBGR8888:
        case VG_LITE_XRGB8888:
        case VG_LITE_BGRX8888:
        case VG_LITE_RGBX8888:
            ratio = 0.25;
            break;
        default:
            return ratio;
        }
        break;
    default:
        return ratio;
    }
    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_2_0(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = 1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
        case VG_LITE_BGR888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.385f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.385f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.385f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    default:
        return -1;
    }

    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_2_1(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = 1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_ABGR8888:
        case VG_LITE_ARGB8888:
        case VG_LITE_BGRA8888:
        case VG_LITE_RGBA8888:
        case VG_LITE_BGR888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.385f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.385f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return -1;
        }
        break;

    default:
        return -1;
    }

    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_2_2(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = -1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.375f;
            break;
        case VG_LITE_BGR888:
        case VG_LITE_YUY2:
        case VG_LITE_YUY2_TILED:
            ratio = 0.5f;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HSAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.375f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.25f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.334f;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HV_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.25f;
            break;
        default:
            return ratio;
        }
        break;

    case VG_LITE_DEC_HIGH_QUALITY:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.625;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.667f;
            break;
        default:
            return ratio;
        }
        break;

    default:
        return ratio;
    }

    return ratio;
}

static vg_lite_float_t _calc_decnano_compress_ratio_3_0(
    vg_lite_buffer_format_t format,
    vg_lite_compress_mode_t compress_mode
)
{
    vg_lite_float_t ratio = -1.0f;

    switch (compress_mode) {
    case VG_LITE_DEC_NON_SAMPLE:
        switch (format) {
        case VG_LITE_BGRA8888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGRX8888:
            ratio = 0.375f;
            break;
        case VG_LITE_BGR888:
            ratio = 0.5f;
            break;
        case VG_LITE_BGR565:
            ratio = 0.75f;
            break;
        case VG_LITE_BGRA5658:
            ratio = 0.667f;
            break;
        case VG_LITE_L8:
            ratio =  0.5f;
            break;
        default:
            return ratio;
        }
        break;

    default:
        return ratio;
    }

    return ratio;
}

static int read_int(const uint8_t *data, uint32_t *pos)
{
    uint8_t b0, b1;

    b0 = data[(*pos)++];
    b1 = data[(*pos)++];

    return ((int)b0 | b1 << 8);
}

static int read_int_inverse(const uint8_t *data, uint32_t *pos)
{
    uint8_t b0, b1;

    b0 = data[(*pos)++];
    b1 = data[(*pos)++];

    return ((int)b1 | b0 << 8);
}

static int read_long(const uint8_t *data, uint32_t *pos)
{
    uint8_t b0, b1, b2, b3;

    b0 = data[(*pos)++];
    b1 = data[(*pos)++];
    b2 = data[(*pos)++];
    b3 = data[(*pos)++];

    return ((int)(((((b3 << 8) | b2) << 8) | b1) << 8) | b0);
}

static int write_int(int l)
{
    uint8_t buf[2];
    buf[0] = l & 0xFF;
    buf[1] = (l >> 8) & 0xFF;
    uart_send_buffer(UART_NUM_1, buf, 2);
    return 0;
}

static int write_long(int l)
{
    uint8_t buf[4];
    buf[0] = l & 0xFF;
    buf[1] = (l >> 8) & 0xFF;
    buf[2] = (l >> 16) & 0xFF;
    buf[3] = (l >> 24) & 0xFF;
    uart_send_buffer(UART_NUM_1, buf, 4);
    return 0;
}

int vg_lite_yv12toyv24(vg_lite_buffer_t * buffer1, vg_lite_buffer_t * buffer2)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_yv12toyv24)(buffer1, buffer2);
#endif
    int status = 0;
    int i=0;
    int j=0;
    int width = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_YV24;

    if(buffer2->format != VG_LITE_YV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->memory + j*width + i) = *((uint8_t*)buffer2->memory + j*width + i);
        }
    }

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->yuv.uv_memory +j*width + i) = *((uint8_t*)buffer2->yuv.uv_memory + (j>>1)*width/2 + (i>>1));
        }
    }

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->yuv.v_memory + j*width + i) = *((uint8_t*)buffer2->yuv.v_memory + (j>>1)*width/2 + (i>>1));
        }
    }

    status = 0;
    return status;
}

int vg_lite_yv12toyv16(vg_lite_buffer_t * buffer1, vg_lite_buffer_t * buffer2)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_yv12toyv16)(buffer1, buffer2);
#endif
    int status = 0;
    int i=0;
    int j=0;
    int width  = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_YV16;

    if(buffer2->format != VG_LITE_YV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for( j=0;j<height;j++) {
        for( i=0;i<width;i++) {
            *((uint8_t*)buffer1->memory + j*width + i) = *((uint8_t*)buffer2->memory + j*width + i);
        }
    }

    for( j=0;j<height;j++) {
        for( i=0;i<width/2;i++) {
            *((uint8_t*)buffer1->yuv.uv_memory + j*width/2 + i) = *((uint8_t*)buffer2->yuv.uv_memory + (j>>1)*width/2 + i);
        }
    }

    for(j=0; j<height; j++) {
        for(i=0; i<width/2; i++) {
            *((uint8_t*)buffer1->yuv.v_memory + j*width/2 + i) = *((uint8_t*)buffer2->yuv.v_memory + (j>>1)*width/2 + i);
        }
    }

    status = 0;
    return status;
}

int vg_lite_save_nv24_raw(const char *name, vg_lite_buffer_t* buffer)
{
    int status = 1;
#if ENABLE_UART_OUTPUT_RAW
    if (buffer->memory != NULL && buffer->yuv.uv_memory != NULL) {
        uart_send_buffer(UART_NUM_1, buffer->memory, buffer->stride * buffer->height);
        uart_send_buffer(UART_NUM_1, buffer->yuv.uv_memory, buffer->yuv.uv_stride * buffer->yuv.uv_height);

        vg_lite_crc32_verify_buffer(name, buffer);

        status = 0;
    }
#endif
    return status;
}

int vg_lite_yv12tonv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2)
{
    int status = 0;
    int i = 0;
    int j = 0;
    int width = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_NV24;

    if (buffer2->format != VG_LITE_YV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->memory + j * width + i) = *((uint8_t*)buffer2->memory + j * width + i);
        }
    }

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2) = *((uint8_t*)buffer2->yuv.uv_memory + (j >> 1) * width / 2 + (i >> 1));
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2 + 1) = *((uint8_t*)buffer2->yuv.v_memory + (j >> 1) * width / 2 + (i >> 1));
        }
    }

    status = 0;
    return status;
}

int vg_lite_nv12tonv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2)
{
    int status = 0;
    int i = 0;
    int j = 0;
    int width = buffer2->width;
    int height = buffer2->height;
    buffer1->width = buffer2->width;
    buffer1->height = buffer2->height;
    buffer1->format = VG_LITE_NV24;

    if (buffer2->format != VG_LITE_NV12) {
        return -1;
    }

    vg_lite_allocate(buffer1);

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->memory + j * width + i) = *((uint8_t*)buffer2->memory + j * width + i);
        }
    }

    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2) = *((uint8_t*)buffer2->yuv.uv_memory + (j >> 1) * width + ((i >> 1) << 1));
            *((uint8_t*)buffer1->yuv.uv_memory + j * width * 2 + i * 2 + 1) = *((uint8_t*)buffer2->yuv.uv_memory + (j >> 1) * width + ((i >> 1) << 1) + 1);
        }
    }

    status = 0;
    return status;
}

int vg_lite_load_raw_yuv(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_raw_yuv)(buffer, data);
#endif
    uint8_t* p = NULL;
    uint32_t pos = 0;
    int status = 0;
    int i,j,k;
    int Y_height;
    int U_height;
    int V_height;
    int Y_width;
    int U_width;
    int V_width;
    int width = buffer->width;
    int height = buffer->height;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer->width == 0 || buffer->height == 0) {
        return -1;
    }

    switch (buffer->format) {
        case VG_LITE_NV12:
        case VG_LITE_NV12_TILED:
            Y_height = height;
            U_height = height / 2;
            V_height = 0;
            Y_width = width;
            U_width = width;
            V_width = 0;
            break;

        case VG_LITE_YV12:
            Y_height = height;
            U_height = height / 2;
            V_height = height / 2;
            Y_width = width;
            U_width = width / 2;
            V_width = width / 2;
            break;

        case VG_LITE_NV16:
            Y_height = height;
            U_height = height;
            V_height = 0;
            Y_width = width;
            U_width = width;
            V_width = 0;
            break;

        case VG_LITE_NV24:
        case VG_LITE_NV24_TILED:
            Y_height = height;
            U_height = height;
            V_height = 0;
            Y_width = width;
            U_width = width * 2;
            V_width = 0;
            break;

        case VG_LITE_YUY2:
        case VG_LITE_YUY2_TILED:
            Y_height = height;
            U_height = 0;
            V_height = 0;
            Y_width = 2 * width;
            U_width = 0;
            V_width = 0;
            break;

       default:
            return -1;
    }


    if (vg_lite_allocate(buffer) != VG_LITE_SUCCESS) {
        return -1;
    }

    p = (uint8_t*) buffer->memory;
    for(i = 0; i < Y_height; i++) {
        memcpy(p, data + pos, Y_width);
        pos += Y_width;
        p += buffer->stride;
    }

    p = (uint8_t*) buffer->yuv.uv_memory;
    for(j = 0; j < U_height; j++) {
        memcpy(p, data + pos, U_width);
        pos += U_width;
        p += buffer->yuv.uv_stride;
    }

    p = (uint8_t*) buffer->yuv.v_memory;
    for(k = 0; k < V_height; k++) {
        memcpy(p, data + pos, V_width);
        pos += V_width;
        p += buffer->yuv.v_stride;
    }

    status = 0;
    return status;
}

int vg_lite_load_pkm_info_to_buffer(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_pkm_info_to_buffer)(buffer, data);
#endif

    int status = 1;
    uint32_t pos = 0;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    read_long(data, &pos);
    read_long(data, &pos);
    buffer->width = read_int_inverse(data, &pos);
    buffer->height = read_int_inverse(data, &pos);
    buffer->format = VG_LITE_RGBA8888_ETC2_EAC;
    buffer->tiled = VG_LITE_TILED;
    status = 0;

    return status;
}

int vg_lite_load_pkm_info_to_buffer_rgb888(vg_lite_buffer_t* buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_pkm_info_to_buffer)(buffer, data);
#endif

    int status = 1;
    uint32_t pos = 0;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if (buffer == NULL || data == NULL)
        return -1;

    read_long(data, &pos);
    read_long(data, &pos);
    buffer->width = read_int_inverse(data, &pos);
    buffer->height = read_int_inverse(data, &pos);
    buffer->format = VG_LITE_RGB888_ETC2_EAC;
    buffer->tiled = VG_LITE_TILED;
    status = 0;

    return status;
}

int vg_lite_load_pkm(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_pkm)(buffer, data);
#endif

    int status = 1;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    memcpy(buffer->memory, data + 16, buffer->stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_load_raw(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_raw)(buffer, data);
#endif

    int status = 1;
    int format;
    uint32_t pos = 0;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    buffer->width  = read_long(data, &pos);
    buffer->height = read_long(data, &pos);
    buffer->stride = read_long(data, &pos);
    format = read_long(data, &pos);

    switch (format) {
    case 0:
        buffer->format = VG_LITE_RGBA8888;
        break;
    case VG_LITE_L8:
        buffer->format = VG_LITE_L8;
        break;
    default:
        buffer->format = VG_LITE_RGBA8888;
    }

    if (vg_lite_allocate(buffer) != VG_LITE_SUCCESS) {
        return -1;
    }


    memcpy(buffer->memory, data + pos, buffer->stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_load_raw_byline(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_raw_byline)(buffer, data);
#endif

    int status = 1;
    uint32_t pos = 0;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    buffer->width  = read_long(data, &pos);
    buffer->height = read_long(data, &pos);
    buffer->stride = read_long(data, &pos);
    buffer->format = read_long(data, &pos);

    if (vg_lite_allocate(buffer) != VG_LITE_SUCCESS) {
        return -1;
    }


    memcpy(buffer->memory, data + pos, buffer->width * buffer->height * (buffer->stride / buffer->width));
    status = 0;

    return status;
}

int vg_lite_load_dev_info_to_buffer(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_dev_info_to_buffer)(buffer, data);
#endif

    int status = 1;
    uint32_t pos = 0;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    buffer->width  = read_long(data, &pos);
    buffer->height = read_long(data, &pos);
    buffer->stride = read_long(data, &pos);
    buffer->compress_mode = read_int(data, &pos);
    buffer->format = read_int(data, &pos);
    status = 0;

    return status;
}

int vg_lite_load_decnano_compressd_data(vg_lite_buffer_t * buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, data);
#endif
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    ratio = _calc_decnano_compress_ratio(buffer->format, buffer->compress_mode);
    stride = (int)(buffer->stride * ratio);


    memcpy(buffer->memory, data + 16, stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_save_decnano_compressd_data(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_decnano_compressd_data)(buffer, uart_num);
#endif
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
#if ENABLE_UART_OUTPUT_DEC
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_int(buffer->compress_mode);
    write_int(buffer->format);

    ratio = _calc_decnano_compress_ratio(buffer->format, buffer->compress_mode);
    stride = (int)(buffer->stride * ratio);

    uart_send_buffer(UART_NUM_1, buffer->memory, stride * buffer->height);

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}

int vg_lite_load_decnano_2_0_compressd_data(vg_lite_buffer_t* buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, data);
#endif
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    ratio = _calc_decnano_compress_ratio_2_0(buffer->format, buffer->compress_mode);
    stride = (int)(buffer->stride * ratio);


    memcpy(buffer->memory, data + 16, stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_save_decnano_2_0_compressd_data(const char *name, vg_lite_buffer_t* buffer)
{
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
#if ENABLE_UART_OUTPUT_DEC
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_int(buffer->compress_mode);
    write_int(buffer->format);

    ratio = _calc_decnano_compress_ratio_2_0(buffer->format, buffer->compress_mode);
    if (ratio == -1) {
        printf("unsupported format or compress mode");
        return VG_LITE_NOT_SUPPORT;
    }
    stride = (int)(buffer->stride * ratio);

    uart_send_buffer(UART_NUM_1, buffer->memory, stride * buffer->height);

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}

int vg_lite_load_decnano_2_1_compressd_data(vg_lite_buffer_t* buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, data);
#endif
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    ratio = _calc_decnano_compress_ratio_2_1(buffer->format, buffer->compress_mode);
    stride = (int)(buffer->stride * ratio);


    memcpy(buffer->memory, data + 16, stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_save_decnano_2_1_compressd_data(const char *name, vg_lite_buffer_t* buffer)
{
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
#if ENABLE_UART_OUTPUT_DEC
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_int(buffer->compress_mode);
    write_int(buffer->format);

    ratio = _calc_decnano_compress_ratio_2_1(buffer->format, buffer->compress_mode);
    if (ratio == -1) {
        printf("unsupported format or compress mode");
        return VG_LITE_NOT_SUPPORT;
    }
    stride = (int)(buffer->stride * ratio);

    uart_send_buffer(UART_NUM_1, buffer->memory, stride * buffer->height);

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}

int vg_lite_load_decnano_2_2_compressd_data(vg_lite_buffer_t* buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, data);
#endif
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    ratio = _calc_decnano_compress_ratio_2_2(buffer->format, buffer->compress_mode);
    stride = (int)(buffer->stride * ratio);


    memcpy(buffer->memory, data + 16, stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_save_decnano_2_2_compressd_data(const char *name, vg_lite_buffer_t* buffer)
{
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
#if ENABLE_UART_OUTPUT_DEC
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_int(buffer->compress_mode);
    write_int(buffer->format);

    ratio = _calc_decnano_compress_ratio_2_2(buffer->format, buffer->compress_mode);
    if (ratio == -1) {
        printf("unsupported format or compress mode");
        return VG_LITE_NOT_SUPPORT;
    }
    stride = (int)(buffer->stride * ratio);

    uart_send_buffer(UART_NUM_1, buffer->memory, stride * buffer->height);

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}

int vg_lite_load_decnano_3_0_compressd_data(vg_lite_buffer_t* buffer, const char *name)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_load_decnano_compressd_data)(buffer, data);
#endif
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
    int status = 1;
    const resource_t* resource = resource_find_by_name(name);
    if (resource == NULL) return status;
    const uint8_t* data = resource->data;
    
    if(buffer == NULL || data == NULL)
        return -1;

    ratio = _calc_decnano_compress_ratio_3_0(buffer->format, buffer->compress_mode);
    stride = (int)(buffer->stride * ratio);


    memcpy(buffer->memory, data + 16, stride * buffer->height);
    status = 0;

    return status;
}

int vg_lite_save_decnano_3_0_compressd_data(const char *name, vg_lite_buffer_t* buffer)
{
    int status = 1;
    int stride = 0;
    vg_lite_float_t ratio = 1.0f;
#if ENABLE_UART_OUTPUT_DEC
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_int(buffer->compress_mode);
    write_int(buffer->format);

    ratio = _calc_decnano_compress_ratio_3_0(buffer->format, buffer->compress_mode);
    if (ratio == -1) {
        printf("unsupported format or compress mode");
        return VG_LITE_NOT_SUPPORT;
    }
    stride = (int)(buffer->stride * ratio);

    uart_send_buffer(UART_NUM_1, buffer->memory, stride * buffer->height);

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}

int vg_lite_save_raw(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_raw)(uart_num, buffer);
#endif
    int status = 1;
#if ENABLE_UART_OUTPUT_RAW
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_long(buffer->format);

    uart_send_buffer(UART_NUM_1, buffer->memory, buffer->stride * buffer->height);

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}

int vg_lite_save_raw_byline(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_raw_byline)(uart_num, buffer);
#endif
    int status = 1;
    unsigned char* pt;
    int loop;
#if ENABLE_UART_OUTPUT_RAW
    write_long(buffer->width);
    write_long(buffer->height);
    write_long(buffer->stride);
    write_long(buffer->format);

    pt = (unsigned char*) buffer->memory;
    for (loop = 0; loop < buffer->height; loop++) {
        uart_send_buffer(UART_NUM_1, pt, buffer->stride);
        pt += buffer->stride;
    }

    vg_lite_crc32_verify_buffer(name, buffer);
#endif
    status = 0;
    return status;
}
#endif

#if ENABLE_CRC_VERIFICATION
static uint32_t crc32_table[256];

void vg_lite_crc32_init(void) {
    uint32_t i, j, crc;

    for (i = 0; i < 256; i++) {
        crc = i;
        for (j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ CRC32_POLYNOMIAL;
            else
                crc >>= 1;
        }
        crc32_table[i] = crc;
    }
}

uint32_t vg_lite_crc32_calculate(const void* data, size_t length) {
    const uint8_t* bytes = (const uint8_t*)data;
    uint32_t crc = 0xFFFFFFFF;
    size_t i;

    for (i = 0; i < length; i++)
    {
    
        crc = (crc >> 8) ^ crc32_table[(crc ^ bytes[i]) & 0xFF];
        if ((i & 0xFFFF) == 0 || i == length-1) {
            printf("[crc32 calculate]   %u / %u (%u%%)\n",
                (unsigned)i, (unsigned)length,
                length ? (unsigned)((i+1) * 100 / length) : 0);
        }
    }
    return crc ^ 0xFFFFFFFF;
}

void vg_lite_crc32_verify_buffer(const char *name, vg_lite_buffer_t *buffer){
    uint32_t mul, div, align, length, crc_value;

    get_format_bytes_util(buffer->format, &mul, &div, &align);
    length = buffer->width * buffer->height * mul / div;

    vg_lite_crc32_init();
    crc_value = vg_lite_crc32_calculate(buffer->memory, length);

    printf("===========================\n");
    printf("%s\n", name);
    printf("CRC_value: %X \n", crc_value);
}
#else
void vg_lite_crc32_init(void){}
uint32_t vg_lite_crc32_calculate(const void* data, size_t length){ return 0;}
void vg_lite_crc32_verify_buffer(const char *name, vg_lite_buffer_t *buffer){}
#endif