#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vg_lite_util.h"
#include "os_fs_port.h"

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
        crc = (crc >> 8) ^ crc32_table[(crc ^ bytes[i]) & 0xFF];

    return crc ^ 0xFFFFFFFF;
}
#else
void vg_lite_crc32_init(void){}
uint32_t vg_lite_crc32_calculate(const void* data, size_t length){ return 0;}
#endif