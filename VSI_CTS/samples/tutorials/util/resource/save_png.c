#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vg_lite_util.h"
#include "png.h"
#include "os_fs_port.h"
#include "os_mem_port.h"

#if defined(VG_3D_ENABLE) && VG_3D_ENABLE
#if defined(__linux__)
#include <dlfcn.h>
/* The resolve helpers are looked up in libGLESv2 at run time on first use,
** which keeps this library free of any link-time GL dependency. Consumers
** that hand over GL-managed buffers always carry libGLESv2 in the process
** already, so the lookup hits a loaded library; consumers that only save
** linear buffers never reach this path. */
typedef void (*_gl_resolve_to_linear_fn)(void* src, void* dst);
typedef void (*_gl_delete_render_target_fn)(void* render_buffer);
static _gl_resolve_to_linear_fn    _p_glResolveToLinearVIV;
static _gl_delete_render_target_fn _p_glDeleteRenderTargetVIV;
static int _gl_helpers(void)
{
    static int resolved = 0;
    if (!resolved)
    {
        void* handle = dlopen("libGLESv2.so", RTLD_NOW | RTLD_GLOBAL);
        if (handle)
        {
            _p_glResolveToLinearVIV =
                (_gl_resolve_to_linear_fn)dlsym(handle, "glResolveToLinearVIV");
            _p_glDeleteRenderTargetVIV =
                (_gl_delete_render_target_fn)dlsym(handle, "glDeleteRenderTargetVIV");
        }
        resolved = 1;
    }
    return _p_glResolveToLinearVIV && _p_glDeleteRenderTargetVIV;
}
#else
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#define _p_glResolveToLinearVIV    glResolveToLinearVIV
#define _p_glDeleteRenderTargetVIV glDeleteRenderTargetVIV
static int _gl_helpers(void) { return 1; }
#endif
#endif

static uint8_t _expand_alpha_1bit(uint8_t a)
{
    return a ? 255 : 0;
}

#if _SAVE_PNG_ALPHA
static uint8_t _expand_alpha_2bit(uint8_t a)
{
    return (a << 6) | (a << 4) | (a << 2) | a;
}
#endif

static uint8_t _expand_2bit(uint8_t value)
{
    return (value << 6) | (value << 4) | (value << 2) | value;
}

static uint8_t _expand_alpha_4bit(uint8_t a)
{
    return (a << 4) | a;
}

static int _save_png(const char* name, vg_lite_buffer_t* buffer)
{
#if DUMP_API
    FUNC_DUMP(vg_lite_save_png)(name, buffer);
#endif
    uint8_t* memory, * p, * q;
    int x, y;
    png_image image;
    int status;
    uint16_t color;
    uint8_t alpha;

#if _SAVE_PNG_ALPHA
    int bytes_per_pixel = 4;
    int png_format = PNG_FORMAT_RGBA;
#else
    int bytes_per_pixel = 3;
    int png_format = PNG_FORMAT_RGB;
#endif

    FILEMOUNT();

    if (buffer->format == VG_LITE_L8) {
        /* Construct the PNG image structure. */
        png_image gray_image;
        memset(&gray_image, 0, (sizeof gray_image));

        gray_image.version = PNG_IMAGE_VERSION;
        gray_image.width   = buffer->width;
        gray_image.height  = buffer->height;
        gray_image.format  = (  buffer->format == VG_LITE_L8 ? PNG_FORMAT_GRAY
                              : buffer->format == VG_LITE_RGBA8888 ? PNG_FORMAT_ARGB
                              : PNG_FORMAT_ABGR);

        /* Write the PNG image. */
        return png_image_write_to_file(&gray_image, name, 0, buffer->memory, buffer->stride, NULL);
    }

    /* Allocate pixel memory buffer. */
    memory = MALLOC(buffer->width * buffer->height * bytes_per_pixel);
    if (memory == NULL) {
        return 0;
    }

    for (y = 0; y < buffer->height; y++) {
        p = (uint8_t*)buffer->memory + y * buffer->stride;
        q = memory + y * buffer->width * bytes_per_pixel;
        for (x = 0; x < buffer->width; x++, q += bytes_per_pixel) {
            switch (buffer->format) {

#if defined(GPU_CHIP_ID_GCNanoUltraV)
            case VG_LITE_RGBA5658_PLANAR:
            case VG_LITE_ARGB8565_PLANAR:
#endif
            case VG_LITE_RGB565:
                color = *(uint16_t*)p;
                p += 2;
                q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                q[2] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                break;

#if defined(GPU_CHIP_ID_GCNanoUltraV)
            case VG_LITE_ABGR8565_PLANAR:
            case VG_LITE_BGRA5658_PLANAR:
#endif
            case VG_LITE_BGR565:
                color = *(uint16_t*)p;
                p += 2;
                q[0] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                break;

                /* GCNanoUltraV-specific 8565 formats. */
#if defined(GPU_CHIP_ID_GCNanoUltraV)
            case VG_LITE_ABGR8565:
#if _SAVE_PNG_ALPHA
                alpha = p[0];
                p += 1;
#else
                p += 1;
#endif
                color = *(uint8_t*)p | *(uint8_t*)(p + 1) << 8;
                p += 2;
                q[0] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_BGRA5658:
                color = *(uint8_t*)p | *(uint8_t*)(p + 1) << 8;
#if _SAVE_PNG_ALPHA
                alpha = p[2];
                p += 3;
#else
                p += 3;
#endif
                q[0] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
                q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_ARGB8565:
#if _SAVE_PNG_ALPHA
                alpha = p[0];
                p += 1;
#else
                p += 1;
#endif
                color = *(uint8_t*)p | *(uint8_t*)(p + 1) << 8;
                p += 2;
                q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                q[2] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_RGBA5658:
                color = *(uint8_t*)p | *(uint8_t*)(p + 1) << 8;
#if _SAVE_PNG_ALPHA
                alpha = p[2];
                p += 3;
#else
                p += 3;
#endif
                q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
                q[1] = ((color & 0x07E0) >> 3) | ((color & 0x0600) >> 9);
                q[2] = ((color & 0xF800) >> 8) | ((color & 0xE000) >> 13);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;
#endif /* GPU_CHIP_ID_GCNanoUltraV */

            case VG_LITE_RGB888:
                q[0] = p[0];
                q[1] = p[1];
                q[2] = p[2];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p += 3;
                break;

            case VG_LITE_BGR888:
                q[0] = p[2];
                q[1] = p[1];
                q[2] = p[0];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p += 3;
                break;

            case VG_LITE_RGBA8888:
            case OPENVG_sABGR_8888:
                q[0] = p[0];
                q[1] = p[1];
                q[2] = p[2];
#if _SAVE_PNG_ALPHA
                q[3] = p[3];
#endif
                p += 4;
                break;

            case VG_LITE_RGBX8888:
            case OPENVG_sXBGR_8888:
                q[0] = p[0];
                q[1] = p[1];
                q[2] = p[2];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p += 4;
                break;

            case VG_LITE_ARGB8888:
            case OPENVG_sBGRA_8888:
                q[0] = p[1];
                q[1] = p[2];
                q[2] = p[3];
#if _SAVE_PNG_ALPHA
                q[3] = p[0];
#endif
                p += 4;
                break;

            case VG_LITE_XRGB8888:
            case OPENVG_sBGRX_8888:
                q[0] = p[1];
                q[1] = p[2];
                q[2] = p[3];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p += 4;
                break;

            case VG_LITE_BGRA8888:
            case OPENVG_sARGB_8888:
                q[0] = p[2];
                q[1] = p[1];
                q[2] = p[0];
#if _SAVE_PNG_ALPHA
                q[3] = p[3];
#endif
                p += 4;
                break;

            case VG_LITE_BGRX8888:
            case OPENVG_sXRGB_8888:
                q[0] = p[2];
                q[1] = p[1];
                q[2] = p[0];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p += 4;
                break;

            case VG_LITE_ABGR8888:
            case OPENVG_sRGBA_8888:
            case OPENVG_sRGBA_8888_PRE:
                q[0] = p[3];
                q[1] = p[2];
                q[2] = p[1];
#if _SAVE_PNG_ALPHA
                q[3] = p[0];
#endif
                p += 4;
                break;

            case VG_LITE_XBGR8888:
            case OPENVG_sRGBX_8888:
                q[0] = p[3];
                q[1] = p[2];
                q[2] = p[1];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p += 4;
                break;

            case VG_LITE_RGBA4444:
            case OPENVG_sABGR_4444:
                color = *(uint16_t*)p;
                p += 2;
                q[0] = ((color & 0x000F) << 4) | (color & 0x000F);
                q[1] = (color & 0x00F0) | ((color & 0x00F0) >> 4);
                q[2] = ((color & 0x0F00) >> 4) | ((color & 0x0F00) >> 8);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_4bit((color & 0xF000) >> 12);
#endif
                break;

            case VG_LITE_BGRA4444:
            case OPENVG_sARGB_4444:
                color = *(uint16_t*)p;
                p += 2;
                q[2] = ((color & 0x000F) << 4) | (color & 0x000F);
                q[1] = (color & 0x00F0) | ((color & 0x00F0) >> 4);
                q[0] = ((color & 0x0F00) >> 4) | ((color & 0x0F00) >> 8);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_4bit((color & 0xF000) >> 12);
#endif
                break;

            case VG_LITE_ABGR4444:
            case OPENVG_sRGBA_4444:
                color = *(uint16_t*)p;
                alpha = _expand_alpha_4bit(color & 0x000F);
                color = (color >> 4);
                p += 2;
                q[2] = ((color & 0x000F) << 4) | (color & 0x000F);
                q[1] = (color & 0x00F0) | ((color & 0x00F0) >> 4);
                q[0] = ((color & 0x0F00) >> 4) | ((color & 0x0F00) >> 8);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_ARGB4444:
            case OPENVG_sBGRA_4444:
                color = *(uint16_t*)p;
                alpha = _expand_alpha_4bit(color & 0x000F);
                color = (color >> 4);
                p += 2;
                q[0] = ((color & 0x000F) << 4) | (color & 0x000F);
                q[1] = (color & 0x00F0) | ((color & 0x00F0) >> 4);
                q[2] = ((color & 0x0F00) >> 4) | ((color & 0x0F00) >> 8);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_BGRA5551:
            case OPENVG_sARGB_1555:
                color = *(uint16_t*)p;
                p += 2;
                q[0] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_1bit((color & 0x8000) >> 15);
#endif
                break;

            case VG_LITE_ABGR1555:
            case OPENVG_sRGBA_5551:
                color = *(uint16_t*)p;
                alpha = _expand_alpha_1bit(color & 0x0001);
                color = (color >> 1);
                p += 2;
                q[0] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                q[2] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_RGBA5551:
            case OPENVG_sABGR_1555:
                color = *(uint16_t*)p;
                p += 2;
                q[2] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_1bit((color & 0x8000) >> 15);
#endif
                break;

            case VG_LITE_ARGB1555:
            case OPENVG_sBGRA_5551:
                color = *(uint16_t*)p;
                alpha = _expand_alpha_1bit(color & 0x0001);
                color = (color >> 1);
                p += 2;
                q[2] = ((color & 0x7C00) >> 7) | ((color & 0x7000) >> 12);
                q[1] = ((color & 0x03E0) >> 2) | ((color & 0x0380) >> 7);
                q[0] = ((color & 0x001F) << 3) | ((color & 0x001C) >> 2);
#if _SAVE_PNG_ALPHA
                q[3] = alpha;
#endif
                break;

            case VG_LITE_RGBA2222:
                color = *(uint8_t*)p;
                p += 1;
                q[0] = _expand_2bit(color & 0x03);
                q[1] = _expand_2bit((color >> 2) & 0x03);
                q[2] = _expand_2bit((color >> 4) & 0x03);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_2bit((color >> 6) & 0x03);
#endif
                break;

            case VG_LITE_BGRA2222:
                color = *(uint8_t*)p;
                p += 1;
                q[2] = _expand_2bit(color & 0x03);
                q[1] = _expand_2bit((color >> 2) & 0x03);
                q[0] = _expand_2bit((color >> 4) & 0x03);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_2bit((color >> 6) & 0x03);
#endif
                break;

            case VG_LITE_ARGB2222:
                color = *(uint8_t*)p;
                p += 1;
                q[0] = _expand_2bit((color >> 2) & 0x03);
                q[1] = _expand_2bit((color >> 4) & 0x03);
                q[2] = _expand_2bit((color >> 6) & 0x03);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_2bit(color & 0x03);
#endif
                break;

            case VG_LITE_ABGR2222:
                color = *(uint8_t*)p;
                p += 1;
                q[2] = _expand_2bit((color >> 2) & 0x03);
                q[1] = _expand_2bit((color >> 4) & 0x03);
                q[0] = _expand_2bit((color >> 6) & 0x03);
#if _SAVE_PNG_ALPHA
                q[3] = _expand_alpha_2bit(color & 0x03);
#endif
                break;

            case VG_LITE_A8:
#if _SAVE_PNG_ALPHA
                q[0] = q[1] = q[2] = 255;
                q[3] = p[0];
#else
                q[0] = q[1] = q[2] = p[0];
#endif
                p++;
                break;

            case VG_LITE_A4:
                alpha = (x & 1) ? (p[0] & 0x0F) : ((p[0] >> 4) & 0x0F);
                if (x & 1) {
                    p++;
                }
#if _SAVE_PNG_ALPHA
                q[0] = q[1] = q[2] = 255;
                q[3] = _expand_alpha_4bit(alpha);
#else
                q[0] = q[1] = q[2] = _expand_alpha_4bit(alpha);
#endif
                break;

            case VG_LITE_L8:
                q[0] = q[1] = q[2] = p[0];
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                p++;
                break;

            case VG_LITE_YUY2:
                /* YUYV/YUY2 not supported yet. */

            default:
#if _SAVE_PNG_ALPHA
                q[3] = 255;
#endif
                break;
            }
        }
    }

    /* Construct the PNG image structure. */
    memset(&image, 0, (sizeof image));

    image.version = PNG_IMAGE_VERSION;
    image.width = buffer->width;
    image.height = buffer->height;
    image.format = png_format;

    /* Write the PNG image. */
    status = png_image_write_to_file(&image, name, 0, memory, buffer->width * bytes_per_pixel, NULL);

    /* Free the pixel memory buffer. */
    FREE(memory);

    FILEUNMOUNT();

    /* Success. */
    return status;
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
    memset(&fb, 0, sizeof(vg_lite_buffer_t));
    fb.width = buffer->width;
    fb.height = buffer->height;
    fb.format = buffer->format;
    vg_lite_allocate(&fb);

    send_buf = (uint8_t*)fb.memory;
    if (send_buf == NULL) return;

    memcpy(send_buf, buffer->memory, size);

    for (uint32_t i = 0; i < size; i += mul / div) {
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

int vg_lite_save_png(const char* name, vg_lite_buffer_t* buffer)
{
    int status = 0;

#ifndef FREERTOS

#if defined(VG_3D_ENABLE) && VG_3D_ENABLE
    vg_lite_buffer_t* linearBuffer;
    uint8_t needResolveToLinear = buffer->private_buffer != NULL && (buffer->msaa_enable || buffer->tiled);
    if (needResolveToLinear)
    {
        /* Without libGLESv2 in the process there is nothing to resolve
        ** with; */
        if (!_gl_helpers())
        {
            fprintf(stderr,
                    "vg_lite_save_png: buffer needs a GL resolve, but the"
                    " libGLESv2 helpers are not available\n");
            status = 0;
        }
        else
        {
            linearBuffer = MALLOC(sizeof(vg_lite_buffer_t));
            memset(linearBuffer, 0, sizeof(vg_lite_buffer_t));
            _p_glResolveToLinearVIV(buffer, linearBuffer);
            status = _save_png(name, linearBuffer);
            _p_glDeleteRenderTargetVIV(linearBuffer);
            FREE(linearBuffer);
        }
    }
    else
#endif
    {
        status = _save_png(name, buffer);
    }

#else /* Defined FREERTOS */

#if ENABLE_UART_OUTPUT_TGA
    uart_send_tga_image(buffer);
#endif

#endif

    vg_lite_crc32_verify_buffer(name, buffer);

    return status;
}
