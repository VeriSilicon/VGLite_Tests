#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vg_lite_util.h"
#include "png.h"
#include "os_fs_port.h"
#include "os_mem_port.h"

#if VG_GL_SUPPORT
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

static int _save_png(const char *name, vg_lite_buffer_t *buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_png)(name, buffer);
#endif
    uint8_t *memory, *p, *q;
    int x, y;
    png_image image;
    int status;
    uint16_t color;

    FILEMOUNT();

    if (buffer->format == VG_LITE_L8) {
        /* Construct the PNG image structure. */
        png_image image;
        memset(&image, 0, (sizeof image));

        image.version = PNG_IMAGE_VERSION;
        image.width   = buffer->width;
        image.height  = buffer->height;
        image.format  = (  buffer->format == VG_LITE_L8 ? PNG_FORMAT_GRAY
                         : buffer->format == VG_LITE_RGBA8888 ? PNG_FORMAT_ARGB
                         : PNG_FORMAT_ABGR);

        /* Write the PNG image. */
        return png_image_write_to_file(&image, name, 0, buffer->memory, buffer->stride, NULL);
    }

    /* Allocate RGB memory buffer. */
    memory = MALLOC(buffer->width * buffer->height * 3);
    if (memory == NULL) {
        return 0;
    }

    for (y = 0; y < buffer->height; y++) {
        p = (uint8_t*) buffer->memory + y * buffer->stride;
        q = memory + y * buffer->width * 3;
        for (x = 0; x < buffer->width; x++, q += 3) {
            switch (buffer->format) {
#if defined(GPU_CHIP_ID_GCNanoUltraV)
                case VG_LITE_RGBA5658_PLANAR:
                case VG_LITE_ARGB8565_PLANAR:
#endif
                case VG_LITE_RGB565:
                    color = *(uint16_t *)p;
                    p += 2;
                    q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                    q[2] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                    break;

#if defined(GPU_CHIP_ID_GCNanoUltraV)
                case VG_LITE_ABGR8565_PLANAR:
                case VG_LITE_BGRA5658_PLANAR:
#endif
                case VG_LITE_BGR565:
                    color = *(uint16_t *)p;
                    p += 2;
                    q[0] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                    q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                    q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

#if defined(GPU_CHIP_ID_GCNanoUltraV)
                case VG_LITE_ABGR8565:
                    p += 1;
                    color = *(uint8_t *)p | *(uint8_t *)(p + 1) << 8;
                    p += 2;
                    q[0] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                    q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                    q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

                case VG_LITE_BGRA5658:
                    color = *(uint8_t *)p | *(uint8_t *)(p + 1) << 8;
                    p += 3;
                    q[0] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                    q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                    q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

                case VG_LITE_ARGB8565:
                    p += 1;
                    color = *(uint8_t *)p | *(uint8_t *)(p + 1) << 8;
                    p += 2;
                    q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                    q[2] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                    break;

                case VG_LITE_RGBA5658:
                    color = *(uint8_t *)p | *(uint8_t *)(p + 1) << 8;
                    p += 3;
                    q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                    q[2] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                    break;

                case VG_LITE_RGB888:
                    q[0] = p[0];
                    q[1] = p[1];
                    q[2] = p[2];
                    p += 3;
                    break;

                case VG_LITE_BGR888:
                    q[0] = p[2];
                    q[1] = p[1];
                    q[2] = p[0];
                    p += 3;
                    break;
#endif

                case VG_LITE_RGBA8888:
                case VG_LITE_RGBX8888:
                case OPENVG_sABGR_8888:
                case OPENVG_sXBGR_8888:
                    q[0] = p[0];
                    q[1] = p[1];
                    q[2] = p[2];
                    p += 4;
                    break;

                case VG_LITE_ARGB8888:
                case VG_LITE_XRGB8888:
                case OPENVG_sBGRA_8888:
                case OPENVG_sBGRX_8888:
                    q[0] = p[1];
                    q[1] = p[2];
                    q[2] = p[3];
                    p += 4;
                    break;

                case VG_LITE_BGRA8888:
                case VG_LITE_BGRX8888:
                case OPENVG_sARGB_8888:
                case OPENVG_sXRGB_8888:
                    q[0] = p[2];
                    q[1] = p[1];
                    q[2] = p[0];
                    p += 4;
                    break;

                case VG_LITE_ABGR8888:
                case VG_LITE_XBGR8888:
                case OPENVG_sRGBA_8888:
                case OPENVG_sRGBX_8888:
                    q[0] = p[3];
                    q[1] = p[2];
                    q[2] = p[1];
                    p += 4;
                    break;

                case VG_LITE_RGBA4444:
                case OPENVG_sABGR_4444:
                    color = *(uint16_t*)p;
                    p += 2;
                    q[0] = (color & 0x000F) << 4;
                    q[1] = (color & 0x00F0);
                    q[2] = (color & 0x0F00) >> 4;
                    break;

                case VG_LITE_BGRA4444:
                case OPENVG_sARGB_4444:
                    color = *(uint16_t*)p;
                    p += 2;
                    q[2] = (color & 0x000F) << 4;
                    q[1] = (color & 0x00F0);
                    q[0] = (color & 0x0F00) >> 4;
                    break;

                case VG_LITE_ABGR4444:
                case OPENVG_sRGBA_4444:
                    color = *(uint16_t*)p;
                    color = (color >> 4);
                    p += 2;
                    q[2] = (color & 0x000F) << 4;
                    q[1] = (color & 0x00F0);
                    q[0] = (color & 0x0F00) >> 4;
                    break;

                case VG_LITE_ARGB4444:
                case OPENVG_sBGRA_4444:
                    color = *(uint16_t*)p;
                    color = (color >> 4);
                    p += 2;
                    q[0] = (color & 0x000F) << 4;
                    q[1] = (color & 0x00F0);
                    q[2] = (color & 0x0F00) >> 4;
                    break;

                case VG_LITE_BGRA5551:
                case OPENVG_sARGB_1555:
                    color = *(uint16_t*)p;
                    p += 2;
                    q[0] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                    q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                    q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

                case VG_LITE_ABGR1555:
                case OPENVG_sRGBA_5551:
                    color = *(uint16_t*)p;
                    color = (color >> 1);
                    p += 2;
                    q[0] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                    q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                    q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

                case VG_LITE_RGBA5551:
                case OPENVG_sABGR_1555:
                    color = *(uint16_t*)p;
                    p += 2;
                    q[2] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                    q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                    q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

                case VG_LITE_ARGB1555:
                case OPENVG_sBGRA_5551:
                    color = *(uint16_t*)p;
                    color = (color >> 1);
                    p += 2;
                    q[2] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                    q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                    q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                    break;

                case VG_LITE_RGBA2222:
                    color = *(uint8_t*)p;
                    p += 1;
                    q[0] = (color & 0x03) << 2 | (color & 0x03) << 4 | (color & 0x03) << 6 |(color & 0x03);
                    q[1] = (color & 0x0C) << 2 | (color & 0x0C) << 4 | (color & 0x0C) << 6 |(color & 0x0C);
                    q[2] = (color & 0x30) << 2 | (color & 0x30) << 4 | (color & 0x30) << 6 |(color & 0x30);
                    break;
                    
                case VG_LITE_BGRA2222:
                    color = *(uint8_t*)p;
                    p += 1;
                    q[2] = (color & 0x03) << 2 | (color & 0x03) << 4 | (color & 0x03) << 6 |(color & 0x03);
                    q[1] = (color & 0x0C) << 2 | (color & 0x0C) << 4 | (color & 0x0C) << 6 |(color & 0x0C);
                    q[0] = (color & 0x30) << 2 | (color & 0x30) << 4 | (color & 0x30) << 6 |(color & 0x30);
                    break;

                case VG_LITE_ARGB2222:
                    color = *(uint8_t*)p;
                    p += 1;
                    q[0] = (color & 0x0C) << 2 | (color & 0x0C) << 4 | (color & 0x0C) << 6 |(color & 0x0C);
                    q[1] = (color & 0x30) << 2 | (color & 0x30) << 4 | (color & 0x30) << 6 |(color & 0x30);
                    q[2] = (color & 0xC0) << 2 | (color & 0xC0) << 4 | (color & 0xC0) << 6 |(color & 0xC0);
                    break;

                case VG_LITE_ABGR2222:
                    color = *(uint8_t*)p;
                    p += 1;
                    q[2] = (color & 0x0C) << 2 | (color & 0x0C) << 4 | (color & 0x0C) << 6 |(color & 0x0C);
                    q[1] = (color & 0x30) << 2 | (color & 0x30) << 4 | (color & 0x30) << 6 |(color & 0x30);
                    q[0] = (color & 0xC0) << 2 | (color & 0xC0) << 4 | (color & 0xC0) << 6 |(color & 0xC0);
                    break;

                case VG_LITE_A8:
                case VG_LITE_L8:
                    q[0] = q[1] = q[2] = p[0];
                    p++;
                    break;

                case VG_LITE_YUYV:
                    /* YUYV not supported yet. */

                default:
                    break;
            }
        }
    }

    /* Construct the PNG image structure. */
    memset(&image, 0, (sizeof image));

    image.version = PNG_IMAGE_VERSION;
    image.width   = buffer->width;
    image.height  = buffer->height;
    image.format  = PNG_FORMAT_RGB;

    /* Write the PNG image. */
    status = png_image_write_to_file(&image, name, 0, memory, buffer->width * 3, NULL);

    /* Free the RGB memory buffer.*/
    FREE(memory);

    FILEUNMOUNT();

    /* Success. */
    return status;
}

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
    case VG_LITE_YUYV:
    case VG_LITE_YUY2:
    case VG_LITE_YUY2_TILED:
        /* AYUY2 buffer memory = YUY2 + alpha. */
    case VG_LITE_AYUY2:
    case VG_LITE_AYUY2_TILED:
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
    case VG_LITE_NV12_TILED:
        *mul = 1;
        break;

    case VG_LITE_ANV12:
    case VG_LITE_ANV12_TILED:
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

#if ENABLE_UART_OUTPUT_TGA

#include "uart_driver.h"

#pragma pack(1)
typedef struct {
    uint8_t id_length;
    uint8_t colormap_type;     // 0,1
    uint8_t image_type;        // 1,2,3,9,10,11
    uint16_t colormap_start;
    uint16_t colormap_length;
    uint8_t colormap_depth;
    uint16_t x_origin;
    uint16_t y_origin;
    uint16_t width;
    uint16_t height;
    uint8_t pixel_depth;       // 8,16,24,32
    uint8_t image_desc;
} TGA_Header;
#pragma pack()

void uart_send_tga_image(vg_lite_buffer_t* buffer)
{
    TGA_Header header;
    uint32_t mul, div, align, size;
      uint8_t* send_buf;
      vg_lite_buffer_t fb;

    memset(&header, 0, sizeof(header));
    header.image_type = 2;
    header.width = buffer->width;
    header.height = buffer->height;
    get_format_bytes_util(buffer->format, &mul, &div, &align);
    header.pixel_depth = mul / div * 8;
    header.image_desc = 0x20; // top-left
    
    size = buffer->width * buffer->height * mul / div;
    
    /* Change R chanel and B channel. */
    fb.width = buffer->width;
    fb.height = buffer->height;
    fb.format = buffer->format;
    vg_lite_allocate(&fb);

    send_buf = (uint8_t*)fb.memory;  
    if(send_buf == NULL) return;
    
    memcpy(send_buf, buffer->memory, size);
      
    for(uint32_t i = 0; i < size; i += mul / div){
          uint8_t tmp = send_buf[i];
          send_buf[i] = send_buf[i + 2];
          send_buf[i + 2] = tmp;
    }
    
    /* Send TGA header data. */
    uart_send_buffer(UART_NUM_1, (uint8_t*)&header, 18);
    /* Send pixels data. */
    uart_send_buffer(UART_NUM_1, send_buf, size);
        
    vg_lite_free(&fb);
    
    return;
}
#endif

int vg_lite_save_png(const char *name, vg_lite_buffer_t *buffer)
{
    int status = 0;

#ifndef FREERTOS
    vg_lite_buffer_t* linearBuffer;
   
#if VG_GL_SUPPORT
    uint8_t needResolveToLinear = buffer->private_buffer != NULL && (buffer->msaa_enable || buffer->tiled);
    if (needResolveToLinear)
    {
        linearBuffer = MALLOC(sizeof(vg_lite_buffer_t));
        memset(linearBuffer, 0, sizeof(vg_lite_buffer_t));
        glResolveToLinearVIV(buffer, linearBuffer);
        status= _save_png(name,linearBuffer);
        glDeleteRenderTargetVIV(linearBuffer);
        FREE(linearBuffer);
    }else
#endif
    {
        status= _save_png(name,buffer);
    }

#else /* Defined FREERTOS */

#if ENABLE_UART_OUTPUT_TGA
    uart_send_tga_image(buffer);
#endif

#endif

#if ENABLE_CRC_VERIFICATION
    uint32_t mul, div, align, length, crc_value;

    get_format_bytes_util(buffer->format, &mul, &div, &align);
    length = buffer->width * buffer->height * mul / div;

    vg_lite_crc32_init();
    crc_value = vg_lite_crc32_calculate(buffer->memory, length);

    printf("===========================\n");
    printf("%s\n", name);
    printf("CRC_value: %X \n", crc_value);
#endif

    return status;
}