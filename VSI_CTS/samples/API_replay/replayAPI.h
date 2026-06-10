#include "vg_lite.h"
#include "dumpAPI.h"
#define IMAGE_CONTROL   0

vg_lite_error_t dump_vgl_replay(uint8_t* vgl, size_t bytes, vg_lite_buffer_t* fb, vg_lite_matrix_t matrix, 
    vg_lite_float_t scale_x, vg_lite_float_t scale_y, vg_lite_rectangle_t rectangle, vg_lite_matrix_t  extra_matrix, vg_lite_buffer_t* buffer);

extern int vg_lite_save_png(const char* name, vg_lite_buffer_t* buffer);
extern int vg_lite_load_png(vg_lite_buffer_t* buffer, const char* name);
extern vg_lite_buffer_t* vg_lite_fb_open(void);
extern void vg_lite_fb_close(vg_lite_buffer_t* buffer);
extern int vg_lite_load_raw_yuv(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_yv12toyv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2);
extern int vg_lite_yv12toyv16(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2);
extern int vg_lite_yv12tonv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2);
extern int vg_lite_nv12tonv24(vg_lite_buffer_t* buffer1, vg_lite_buffer_t* buffer2);
extern int vg_lite_load_raw(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_load_raw_byline(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_save_raw(const char* name, vg_lite_buffer_t* buffer);
extern int vg_lite_save_raw_byline(const char* name, vg_lite_buffer_t* buffer);
extern int vg_lite_load_pkm(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_load_pkm_info_to_buffer(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_load_dev_info_to_buffer(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_load_decnano_compressd_data(vg_lite_buffer_t* buffer, const char* name);
extern int vg_lite_save_decnano_compressd_data(const char* name, vg_lite_buffer_t* buffer);
extern int vg_lite_save_decnano_2_0_compressd_data(const char* name, vg_lite_buffer_t* buffer);
extern int vg_lite_load_png_bytes(vg_lite_buffer_t* buffer, unsigned char* png_bytes, size_t png_len);