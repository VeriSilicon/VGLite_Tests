#include "replayAPI.h"

typedef int FunctionIdx_t;
#define FUNC_IDX(func)  _##func##_dump_idx
#define _vg_lite_init_dump_idx                        (FunctionIdx_t)1
#define _vg_lite_close_dump_idx                       (FunctionIdx_t)2
#define _vg_lite_finish_dump_idx                      (FunctionIdx_t)3
#define _vg_lite_flush_dump_idx                       (FunctionIdx_t)4
#define _vg_lite_allocate_dump_idx                    (FunctionIdx_t)5
#define _vg_lite_free_dump_idx                        (FunctionIdx_t)6
#define _vg_lite_upload_buffer_dump_idx               (FunctionIdx_t)7
#define _vg_lite_map_dump_idx                         (FunctionIdx_t)8
#define _vg_lite_unmap_dump_idx                       (FunctionIdx_t)9
#define _vg_lite_flush_mapped_buffer_dump_idx         (FunctionIdx_t)10
#define _vg_lite_clear_dump_idx                       (FunctionIdx_t)11
#define _vg_lite_blit_dump_idx                        (FunctionIdx_t)12
#define _vg_lite_blit_rect_dump_idx                   (FunctionIdx_t)13
#define _vg_lite_blit2_dump_idx                       (FunctionIdx_t)14
#define _vg_lite_draw_dump_idx                        (FunctionIdx_t)15
#define _vg_lite_upload_path_dump_idx                 (FunctionIdx_t)16
#define _vg_lite_draw_pattern_dump_idx                (FunctionIdx_t)17
#define _vg_lite_draw_grad_dump_idx                   (FunctionIdx_t)18
#define _vg_lite_draw_linear_grad_dump_idx            (FunctionIdx_t)19 
#define _vg_lite_draw_radial_grad_dump_idx            (FunctionIdx_t)20 
#define _vg_lite_set_scissor_dump_idx                 (FunctionIdx_t)21 
#define _vg_lite_enable_scissor_dump_idx              (FunctionIdx_t)22 
#define _vg_lite_disable_scissor_dump_idx             (FunctionIdx_t)23
#define _vg_lite_source_global_alpha_dump_idx         (FunctionIdx_t)24 
#define _vg_lite_dest_global_alpha_dump_idx           (FunctionIdx_t)25
#define _vg_lite_set_color_key_dump_idx               (FunctionIdx_t)26
#define _vg_lite_enable_dither_dump_idx               (FunctionIdx_t)27
#define _vg_lite_disable_dither_dump_idx              (FunctionIdx_t)28
#define _vg_lite_set_tess_buffer_dump_idx             (FunctionIdx_t)29
#define _vg_lite_set_command_buffer_size_dump_idx     (FunctionIdx_t)30
#define _vg_lite_set_command_buffer_dump_idx          (FunctionIdx_t)31
#define _vg_lite_set_pixel_matrix_dump_idx            (FunctionIdx_t)32
#define _vg_lite_gaussian_filter_dump_idx             (FunctionIdx_t)33
#define _vg_lite_enable_masklayer_dump_idx            (FunctionIdx_t)34
#define _vg_lite_disable_masklayer_dump_idx           (FunctionIdx_t)35
#define _vg_lite_set_masklayer_dump_idx               (FunctionIdx_t)36
#define _vg_lite_destroy_masklayer_dump_idx           (FunctionIdx_t)37
#define _vg_lite_create_masklayer_dump_idx            (FunctionIdx_t)38
#define _vg_lite_fill_masklayer_dump_idx              (FunctionIdx_t)39
#define _vg_lite_blend_masklayer_dump_idx             (FunctionIdx_t)40
#define _vg_lite_render_masklayer_dump_idx            (FunctionIdx_t)41
#define _vg_lite_scissor_rects_dump_idx               (FunctionIdx_t)50
#define _vg_lite_set_mirror_dump_idx                  (FunctionIdx_t)51
#define _vg_lite_set_gamma_dump_idx                   (FunctionIdx_t)52
#define _vg_lite_init_grad_dump_idx                   (FunctionIdx_t)53
#define _vg_lite_enable_color_transform_dump_idx      (FunctionIdx_t)54
#define _vg_lite_disable_color_transform_dump_idx     (FunctionIdx_t)55
#define _vg_lite_set_color_transform_dump_idx         (FunctionIdx_t)56
#define _vg_lite_flexa_enable_dump_idx                (FunctionIdx_t)59
#define _vg_lite_flexa_disable_dump_idx               (FunctionIdx_t)60
#define _vg_lite_dump_command_buffer_dump_idx         (FunctionIdx_t)62
#define _vg_lite_update_linear_grad_dump_idx          (FunctionIdx_t)63
#define _vg_lite_clear_linear_grad_dump_idx           (FunctionIdx_t)64
#define _vg_lite_update_grad_dump_idx                 (FunctionIdx_t)65
#define _vg_lite_clear_grad_dump_idx                  (FunctionIdx_t)66
#define _vg_lite_update_radial_grad_dump_idx          (FunctionIdx_t)67
#define _vg_lite_clear_radial_grad_dump_idx           (FunctionIdx_t)68
#define _vg_lite_save_png_dump_idx                    (FunctionIdx_t)69
#define _vg_lite_load_png_dump_idx                    (FunctionIdx_t)70
#define _vg_lite_fb_open_dump_idx                     (FunctionIdx_t)71
#define _vg_lite_fb_close_dump_idx                    (FunctionIdx_t)72
#define _vg_lite_load_raw_yuv_dump_idx                (FunctionIdx_t)73
#define _vg_lite_yv12toyv24_dump_idx                  (FunctionIdx_t)74
#define _vg_lite_yv12toyv16_dump_idx                  (FunctionIdx_t)75
#define _vg_lite_load_raw_dump_idx                    (FunctionIdx_t)76
#define _vg_lite_load_raw_byline_dump_idx             (FunctionIdx_t)77
#define _vg_lite_save_raw_dump_idx                    (FunctionIdx_t)78
#define _vg_lite_save_raw_byline_dump_idx             (FunctionIdx_t)79
#define _vg_lite_load_pkm_dump_idx                    (FunctionIdx_t)80
#define _vg_lite_load_pkm_info_to_buffer_dump_idx     (FunctionIdx_t)81
#define _vg_lite_load_dev_info_to_buffer_dump_idx     (FunctionIdx_t)82
#define _vg_lite_load_decnano_compressd_data_dump_idx (FunctionIdx_t)83
#define _vg_lite_save_decnano_compressd_data_dump_idx (FunctionIdx_t)84

#define _vg_lite_identity_dump_idx                    (FunctionIdx_t)86
#define _vg_lite_translate_dump_idx                   (FunctionIdx_t)87
#define _vg_lite_scale_dump_idx                       (FunctionIdx_t)88
#define _vg_lite_rotate_dump_idx                      (FunctionIdx_t)89
#define _vg_lite_get_transform_matrix_dump_idx        (FunctionIdx_t)90
#define _vg_lite_set_tess_buffer_dump_idx             (FunctionIdx_t)91
#define _vg_lite_set_command_buffer_dump_idx          (FunctionIdx_t)92
#define _vg_lite_get_mem_size_dump_idx                (FunctionIdx_t)93
#define _vg_lite_get_parameter_dump_idx               (FunctionIdx_t)94
#define _vg_lite_frame_delimiter_dump_idx             (FunctionIdx_t)95
#define _vg_lite_cache_command_dump_idx               (FunctionIdx_t)96
#define _vg_lite_split_path_dump_idx                  (FunctionIdx_t)97
#define _vg_lite_set_dump_api_dump_idx                (FunctionIdx_t)98

#define _vg_lite_get_info_dump_idx                     (FunctionIdx_t)99
#define _vg_lite_get_product_info_dump_idx             (FunctionIdx_t)100
#define _vg_lite_query_feature_dump_idx                (FunctionIdx_t)101
#define _vg_lite_get_register_dump_idx                 (FunctionIdx_t)102
#define _vg_lite_copy_image_dump_idx                   (FunctionIdx_t)103
#define _vg_lite_set_stroke_dump_idx                   (FunctionIdx_t)104
#define _vg_lite_update_stroke_dump_idx                (FunctionIdx_t)105
#define _vg_lite_set_path_type_dump_idx                (FunctionIdx_t)106
#define _vg_lite_clear_path_dump_idx                   (FunctionIdx_t)107
#define _vg_lite_init_path_dump_idx                    (FunctionIdx_t)108
#define _vg_lite_init_arc_path_dump_idx                (FunctionIdx_t)109
#define _vg_lite_get_path_length_dump_idx              (FunctionIdx_t)110
#define _vg_lite_append_path_dump_idx                  (FunctionIdx_t)111
#define _vg_lite_set_CLUT_dump_idx                     (FunctionIdx_t)112
#define _vg_lite_get_grad_matrix_dump_idx              (FunctionIdx_t)113
#define _vg_lite_set_grad_dump_idx                     (FunctionIdx_t)114
#define _vg_lite_get_linear_grad_matrix_dump_idx       (FunctionIdx_t)115
#define _vg_lite_set_linear_grad_dump_idx              (FunctionIdx_t)116
#define _vg_lite_get_radial_grad_matrix_dump_idx       (FunctionIdx_t)117
#define _vg_lite_set_radial_grad_dump_idx              (FunctionIdx_t)118
#define _vg_lite_dump_png_dump_idx                     (FunctionIdx_t)119
#define _vg_lite_set_target_mesh_dump_idx              (FunctionIdx_t)120
#define _vg_lite_flexa_set_consumer_dump_idx           (FunctionIdx_t)121
#define _vg_lite_flexa_set_producer_dump_idx           (FunctionIdx_t)122
#define _vg_lite_flexa_stop_consumer_dump_idx          (FunctionIdx_t)123
#define _vg_lite_flexa_stop_producer_dump_idx          (FunctionIdx_t)124

DumpVGLHandler dump_vgl_handler;

#define USE_EXTERNAL_BUFFER        0
#define USE_EXTERNAL_SPECIAL_BUFFER       0

#if USE_EXTERNAL_BUFFER
#define CONFIG_SIZE 466
int custom_buffer_num = 2;
int use_buffer_idex = 0;
static uint8_t fb_mem_one[CONFIG_SIZE * CONFIG_SIZE * 4];
static vg_lite_buffer_t fb_one = {
    .memory = fb_mem_one
};
static uint8_t fb_mem_two[CONFIG_SIZE * CONFIG_SIZE * 4];
static vg_lite_buffer_t fb_two = {
    .memory = fb_mem_two
};
vg_lite_buffer_t* buffer_nums[] = { &fb_one, &fb_two };
#endif

#if USE_EXTERNAL_SPECIAL_BUFFER
char use_buffer_flag = 1;
#endif

char* vgl_error_type[] =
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
#define VGL_CHECK(Function) \
    error = Function; \
    if (IS_ERROR(error)) \
    { \
        printf("[%s: %d] error type is %s\n", \
                __func__, __LINE__, vgl_error_type[error]);\
        goto ErrorHandler; \
    }
#define VGL_UTIL_CHECK(Function, SuccessFlag) \
    if(Function != SuccessFlag){ \
        printf("[%s: %d] %s calling failed\n", \
            __func__, __LINE__, #Function); \
        goto ErrorHandler; \
    }

void multiply(vg_lite_matrix_t * matrix, vg_lite_matrix_t * mult)
{
    if (matrix == NULL || mult == NULL)
        return;

    vg_lite_matrix_t temp;
    int row, column;

    /* Process all rows. */
    for (row = 0; row < 3; row++) {
        /* Process all columns. */
        for (column = 0; column < 3; column++) {
            /* Compute matrix entry. */
            temp.m[row][column] = (matrix->m[row][0] * mult->m[0][column])
                + (matrix->m[row][1] * mult->m[1][column])
                + (matrix->m[row][2] * mult->m[2][column]);
        }
    }

    /* Copy temporary matrix into result. */
    memcpy(matrix, &temp, sizeof(vg_lite_float_t) * 9);
}

vg_lite_error_t dump_vgl_replay(uint8_t* vgl, size_t bytes, vg_lite_buffer_t* fb, vg_lite_matrix_t matrix, vg_lite_float_t scale_x, 
    vg_lite_float_t scale_y, vg_lite_rectangle_t rectangle, vg_lite_matrix_t extra_matrix, vg_lite_buffer_t* special_buffer) {
    vg_lite_error_t error = VG_LITE_SUCCESS;

    /* Initialize handler. */
    dump_vgl_handler.bufferNum = 0;
    dump_vgl_handler.lgradEXNum = 0;
    
    /* Parse. */
    size_t offset = 0;

    int draw_gradient_flag = 0;
    int clear_grad_flag = 0;
    int init_grad_flag = 0;

#define READ_PARAM(param, type)\
    do{\
        ALIGN_TO(offset, alignof(type));\
        param = *(type*)(vgl + offset);\
        offset += sizeof(param);\
    }while(0)
#define READ_BYTES(ptr, bytes, alignto)\
    do{\
        ALIGN_TO(offset, alignto);\
        ptr = (void*)(vgl + offset);\
        offset += bytes;\
    }while(0)
#define READ_FUNTION(idx)\
    do{\
        ALIGN_TO(offset, alignof(FunctionIdx_t));\
        idx = *(FunctionIdx_t*)(vgl + offset);\
        offset += sizeof(FunctionIdx_t);\
    }while(0)
#define READ_BUFFER(buf)\
    do{\
        int _idx;\
        READ_PARAM(_idx, int);\
        buf = dump_vgl_handler.buffer[_idx];\
    }while(0)
#define READ_PATH(path)\
    do{\
        READ_BYTES(path, sizeof(vg_lite_path_t), alignof(vg_lite_path_t));\
        READ_BYTES(path->path, path->path_length, 4);\
        READ_BYTES(path->stroke_path, path->stroke_size, 4);\
    }while(0)

    while (offset < bytes) {
        FunctionIdx_t func;
        READ_FUNTION(func);
        switch (func)
        {
        case FUNC_IDX(vg_lite_init): {
            vg_lite_int32_t tess_width, tess_height;
            READ_PARAM(tess_width, vg_lite_int32_t);
            READ_PARAM(tess_height, vg_lite_int32_t);
            VGL_CHECK(vg_lite_init(tess_width, tess_height));
            break;
        }
        case FUNC_IDX(vg_lite_close): {
#if !USE_EXTERNAL_SPECIAL_BUFFER
            VGL_CHECK(vg_lite_close());
#endif
            break;
        }
        case FUNC_IDX(vg_lite_finish): {
            VGL_CHECK(vg_lite_finish());
            break;
        }
        case FUNC_IDX(vg_lite_flush): {
            VGL_CHECK(vg_lite_flush());
            break;
        }
        case FUNC_IDX(vg_lite_allocate): {
            vg_lite_buffer_t* buffer;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t), 
                alignof(vg_lite_buffer_t));
            if (!init_grad_flag) {
#if USE_EXTERNAL_BUFFER
                if (custom_buffer_num)
                {
                    uint8_t* mem_ptr = buffer_nums[use_buffer_idex]->memory;
                    memcpy(buffer_nums[use_buffer_idex], buffer, sizeof(vg_lite_buffer_t));
                    buffer_nums[use_buffer_idex]->memory = mem_ptr;
                    VGL_CHECK(vg_lite_map(buffer_nums[use_buffer_idex], VG_LITE_MAP_USER_MEMORY, -1));
                    dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer_nums[use_buffer_idex];
                    custom_buffer_num--;
                    use_buffer_idex++;
                }
                else
                {
                    VGL_CHECK(vg_lite_allocate(buffer));
                    dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
                }
#else
#if USE_EXTERNAL_SPECIAL_BUFFER
                if (use_buffer_flag && special_buffer) 
                {                    
                    dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = special_buffer;
                    use_buffer_flag = 0;
                }
                else
#endif
                {
                    VGL_CHECK(vg_lite_allocate(buffer));
                    dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
                }
#endif
            }
            else {
                init_grad_flag = 0;
            }
            break;
        }
        case FUNC_IDX(vg_lite_free): {
            vg_lite_buffer_t* buffer;
            READ_BUFFER(buffer);
            if (!clear_grad_flag) {
#if USE_EXTERNAL_SPECIAL_BUFFER
                if (buffer != special_buffer)
#endif
                {
                    VGL_CHECK(vg_lite_free(buffer));
                }    
            }
            clear_grad_flag = 0;
            break;
        }
        case FUNC_IDX(vg_lite_upload_buffer): {
            vg_lite_buffer_t* buffer;
            vg_lite_uint8_t* data[3];
            vg_lite_uint32_t stride[3];
            READ_BUFFER(buffer);
            READ_PARAM(stride[0], vg_lite_uint32_t);
            READ_PARAM(stride[1], vg_lite_uint32_t);
            READ_PARAM(stride[2], vg_lite_uint32_t);
            READ_BYTES(data[0], stride[0], alignof(vg_lite_uint8_t));
            READ_BYTES(data[1], stride[1], alignof(vg_lite_uint8_t));
            READ_BYTES(data[2], stride[2], alignof(vg_lite_uint8_t));
            VGL_CHECK(vg_lite_upload_buffer(buffer, data, stride));
            break;
        }
        case FUNC_IDX(vg_lite_map): {
            vg_lite_buffer_t* buffer;
            vg_lite_map_flag_t flag;
            int32_t fd;
            {   // Read CPU buffer
                READ_BYTES(buffer, sizeof(vg_lite_buffer_t), 
                    alignof(vg_lite_buffer_t));
                /* Refer to warp_user_memory case, buffer memory align to 64 Bytes. */
                READ_BYTES(buffer->memory, buffer->stride * buffer->height, 64);
            }
            READ_PARAM(flag, vg_lite_map_flag_t);
            READ_PARAM(fd, int32_t);
            VGL_CHECK(vg_lite_map(buffer, flag, fd));
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_unmap): {
            vg_lite_buffer_t* buffer;
            READ_BUFFER(buffer);
            VGL_CHECK(vg_lite_unmap(buffer));
            break;
        }
        case FUNC_IDX(vg_lite_flush_mapped_buffer): {
            vg_lite_buffer_t* buffer;
            READ_BUFFER(buffer);
            VGL_CHECK(vg_lite_flush_mapped_buffer(buffer));
            break;
        }
        case FUNC_IDX(vg_lite_clear): {
            vg_lite_buffer_t* target;
            char hasRect;
            vg_lite_rectangle_t* rect = NULL;
            vg_lite_color_t color;
            READ_BUFFER(target);
            READ_PARAM(hasRect, char);
            if(hasRect)
                READ_BYTES(rect, sizeof(vg_lite_rectangle_t), 
                    alignof(vg_lite_rectangle_t));
            READ_PARAM(color, vg_lite_color_t);
            VGL_CHECK(vg_lite_clear(target, rect, color));
            break;
        }
        case FUNC_IDX(vg_lite_blit): {
            vg_lite_buffer_t* target;
            vg_lite_buffer_t* source;
            char hasMatrix;
            vg_lite_matrix_t* matrix = NULL;
            vg_lite_blend_t blend;
            vg_lite_color_t color;
            vg_lite_filter_t filter;
            vg_lite_pointer srcbuf_handle, srcbuf_memory;
            vg_lite_uint32_t srcbuf_address;

            READ_BUFFER(target);

            /* Restore the source buffer. */
            READ_BUFFER(source);
            srcbuf_handle = source->handle;
            srcbuf_memory = source->memory;
            srcbuf_address = source->address;
            READ_BYTES(source, sizeof(vg_lite_buffer_t), alignof(vg_lite_buffer_t));
            source->handle = srcbuf_handle;
            source->memory = srcbuf_memory;
            source->address = srcbuf_address;
            /* Load the memory data of src buffer. */
            memcpy(source->memory, (void*)(vgl + offset), source->stride* source->height);
            offset += source->stride * source->height;

            READ_PARAM(hasMatrix, char);
            if (hasMatrix)
                READ_BYTES(matrix, sizeof(vg_lite_matrix_t), 
                    alignof(vg_lite_matrix_t));

            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(color, vg_lite_color_t);
            READ_PARAM(filter, vg_lite_filter_t);
#if IMAGE_CONTROL
            multiply(matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_blit(target, source, matrix, blend, color, 
                filter));
            break;
        }
        case FUNC_IDX(vg_lite_blit_rect): {
            vg_lite_buffer_t* target;
            vg_lite_buffer_t* source;
            char hasRect;
            vg_lite_rectangle_t* rect = NULL;
            char hasMatrix;
            vg_lite_matrix_t* matrix = NULL;
            vg_lite_blend_t blend;
            vg_lite_color_t color;
            vg_lite_filter_t filter;
            READ_BUFFER(target);
            READ_BUFFER(source);
            READ_PARAM(hasRect, char);
            if (hasRect)
                READ_BYTES(rect, sizeof(vg_lite_rectangle_t), 
                    alignof(vg_lite_rectangle_t));
            READ_PARAM(hasMatrix, char);
            if (hasMatrix)
                READ_BYTES(matrix, sizeof(vg_lite_matrix_t),
                    alignof(vg_lite_matrix_t));
            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(color, vg_lite_color_t);
            READ_PARAM(filter, vg_lite_filter_t);
#if  IMAGE_CONTROL
            multiply(matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_blit_rect(target, source, rect, matrix, blend, 
                color, filter));
            break;
        }
        case FUNC_IDX(vg_lite_blit2): {
            vg_lite_buffer_t* target;
            vg_lite_buffer_t* source0, * source1;
            char hasMatrix0, hasMatrix1;
            vg_lite_matrix_t* matrix0 = NULL, * matrix1 = NULL;
            vg_lite_blend_t blend;
            vg_lite_filter_t filter;
            READ_BUFFER(target);
            READ_BUFFER(source0);
            READ_BUFFER(source1);
            READ_PARAM(hasMatrix0, char);
            if (hasMatrix0)
                READ_BYTES(matrix0, sizeof(vg_lite_matrix_t),
                    alignof(vg_lite_matrix_t));
            READ_PARAM(hasMatrix1, char);
            if (hasMatrix1)
                READ_BYTES(matrix1, sizeof(vg_lite_matrix_t),
                    alignof(vg_lite_matrix_t));
            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(filter, vg_lite_filter_t);
#if  IMAGE_CONTROL
            multiply(matrix0, &extra_matrix);
            multiply(matrix1, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_blit2(target, source0, source1, matrix0, matrix1,
                blend, filter));
            break;
        }
        case FUNC_IDX(vg_lite_draw): {
            vg_lite_buffer_t* target;
            vg_lite_path_t* path;
            vg_lite_fill_t fill_rule;
            vg_lite_matrix_t* matrix;
            vg_lite_blend_t blend;
            vg_lite_color_t color;
            READ_BUFFER(target);
            READ_PATH(path);
            READ_PARAM(fill_rule, vg_lite_fill_t);
            READ_BYTES(matrix, sizeof(vg_lite_matrix_t),
                alignof(vg_lite_matrix_t));
            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(color, vg_lite_color_t);
#if  IMAGE_CONTROL
            multiply(matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_draw(target, path, fill_rule, matrix, blend, 
                color));
            break;
        }
        case FUNC_IDX(vg_lite_upload_path): {
            vg_lite_path_t* path;
            READ_PATH(path);
            VGL_CHECK(vg_lite_upload_path(path));
            break;
        }
        case FUNC_IDX(vg_lite_draw_pattern): {
            vg_lite_buffer_t* target;
            vg_lite_path_t* path;
            vg_lite_fill_t fill_rule;
            char hasMatrix0, hasMatrix1;
            vg_lite_matrix_t* path_matrix = NULL;
            vg_lite_buffer_t* pattern_image;
            vg_lite_matrix_t* pattern_matrix = NULL;
            vg_lite_blend_t blend;
            vg_lite_pattern_mode_t pattern_mode;
            vg_lite_color_t  pattern_color;
            vg_lite_color_t  color;
            vg_lite_filter_t filter;
            READ_BUFFER(target);
            READ_PATH(path);
            READ_PARAM(fill_rule, vg_lite_fill_t);
            READ_PARAM(hasMatrix0, char);
            if(hasMatrix0)
                READ_BYTES(path_matrix, sizeof(vg_lite_matrix_t),
                    alignof(vg_lite_matrix_t));
            READ_BUFFER(pattern_image);
            READ_PARAM(hasMatrix1, char);
            if (hasMatrix1)
                READ_BYTES(pattern_matrix, sizeof(vg_lite_matrix_t),
                    alignof(vg_lite_matrix_t));
            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(pattern_mode, vg_lite_pattern_mode_t);
            READ_PARAM(pattern_color, vg_lite_color_t);
            READ_PARAM(color, vg_lite_color_t);
            READ_PARAM(filter, vg_lite_filter_t);
#if  IMAGE_CONTROL
            multiply(path_matrix, &extra_matrix);
            multiply(pattern_matrix, &extra_matrix);
#endif
            if (!draw_gradient_flag) {
                VGL_CHECK(vg_lite_draw_pattern(target, path, fill_rule, path_matrix,
                    pattern_image, pattern_matrix, blend, pattern_mode,
                    pattern_color, color, filter));
            }

            draw_gradient_flag = 0;
            break;
        }
        case FUNC_IDX(vg_lite_update_linear_grad): {
            vg_lite_ext_linear_gradient_t* grad;
            READ_BYTES(grad, sizeof(vg_lite_ext_linear_gradient_t),
                alignof(vg_lite_ext_linear_gradient_t));
            VGL_CHECK(vg_lite_update_linear_grad(grad));
            dump_vgl_handler.lgradEX[dump_vgl_handler.lgradEXNum++] = grad;
            break;
        }
        case FUNC_IDX(vg_lite_draw_linear_grad): {
            vg_lite_buffer_t* target;
            vg_lite_path_t* path;
            vg_lite_fill_t fill_rule;
            vg_lite_matrix_t* path_matrix;
            vg_lite_ext_linear_gradient_t* grad;
            vg_lite_matrix_t* grad_matrix;
            vg_lite_color_t paint_color;
            vg_lite_blend_t blend;
            vg_lite_filter_t filter;
            READ_BUFFER(target);
            READ_PATH(path);
            READ_PARAM(fill_rule, vg_lite_fill_t);
            READ_BYTES(path_matrix, sizeof(vg_lite_matrix_t), 
                alignof(vg_lite_matrix_t));
            {
                int idx;
                READ_PARAM(idx, int);
                grad = dump_vgl_handler.lgradEX[idx];
            }
            READ_BYTES(grad_matrix, sizeof(vg_lite_matrix_t), 
                alignof(vg_lite_matrix_t));
            memcpy(&grad->matrix, grad_matrix, sizeof(vg_lite_matrix_t));
            READ_PARAM(paint_color, vg_lite_color_t);
            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(filter, vg_lite_filter_t);
#if  IMAGE_CONTROL
            multiply(path_matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_draw_linear_grad(target, path, fill_rule, 
                path_matrix, grad, paint_color, blend, filter));
            break;
        }
        case FUNC_IDX(vg_lite_clear_linear_grad): {
            vg_lite_ext_linear_gradient_t* grad;
            {
                int idx;
                READ_PARAM(idx, int);
                grad = dump_vgl_handler.lgradEX[idx];
            }
            VGL_CHECK(vg_lite_clear_linear_grad(grad));
            break;
        }
        case FUNC_IDX(vg_lite_init_grad): {
            init_grad_flag = 1;
            break;
        }
        case FUNC_IDX(vg_lite_update_grad): {
            vg_lite_linear_gradient_t* grad;
            READ_BYTES(grad, sizeof(vg_lite_linear_gradient_t), 
                alignof(vg_lite_linear_gradient_t));
            int count = grad->count;
            vg_lite_init_grad(grad);
            grad->count = count;
            VGL_CHECK(vg_lite_update_grad(grad));
            dump_vgl_handler.lgrad[dump_vgl_handler.lgradNum++] = grad;
            break;
        }
        case FUNC_IDX(vg_lite_draw_grad): {
            vg_lite_buffer_t* target;
            vg_lite_path_t* path;
            vg_lite_fill_t fill_rule;
            vg_lite_matrix_t* path_matrix;
            vg_lite_linear_gradient_t* grad;
            vg_lite_matrix_t* grad_matrix;
            vg_lite_blend_t blend;
            READ_BUFFER(target);
            READ_PATH(path);
            READ_PARAM(fill_rule, vg_lite_fill_t);
            READ_BYTES(path_matrix, sizeof(vg_lite_matrix_t),
                alignof(vg_lite_matrix_t));
            {
                int idx;
                READ_PARAM(idx, int);
                grad = dump_vgl_handler.lgrad[idx];
            }
            READ_BYTES(grad_matrix, sizeof(vg_lite_matrix_t),
                alignof(vg_lite_matrix_t));
            memcpy(&grad->matrix, grad_matrix, sizeof(vg_lite_matrix_t));
            READ_PARAM(blend, vg_lite_blend_t);
#if  IMAGE_CONTROL
            multiply(path_matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_draw_grad(target, path, fill_rule, path_matrix, 
                grad, blend));

            draw_gradient_flag = 1;
            break;
        }
        case FUNC_IDX(vg_lite_clear_grad): {
            vg_lite_linear_gradient_t* grad;
            {
                int idx;
                READ_PARAM(idx, int);
                grad = dump_vgl_handler.lgrad[idx];
            }
            vg_lite_clear_grad(grad);
            clear_grad_flag = 1;
            break;
        }
        case FUNC_IDX(vg_lite_update_radial_grad): {
            vg_lite_radial_gradient_t* grad;
            READ_BYTES(grad, sizeof(vg_lite_radial_gradient_t),
                alignof(vg_lite_matrix_t));
            VGL_CHECK(vg_lite_update_radial_grad(grad));
            dump_vgl_handler.rgrad[dump_vgl_handler.rgradNum++] = grad;
            break;
        }
        case FUNC_IDX(vg_lite_draw_radial_grad): {
            vg_lite_buffer_t* target;
            vg_lite_path_t* path;
            vg_lite_fill_t fill_rule;
            vg_lite_matrix_t* path_matrix;
            vg_lite_radial_gradient_t* grad;
            vg_lite_matrix_t* grad_matrix;
            vg_lite_color_t paint_color;
            vg_lite_blend_t blend;
            vg_lite_filter_t filter;
            READ_BUFFER(target);
            READ_PATH(path);
            READ_PARAM(fill_rule, vg_lite_fill_t);
            READ_BYTES(path_matrix, sizeof(vg_lite_matrix_t),
                alignof(vg_lite_matrix_t));
            {
                int idx;
                READ_PARAM(idx, int);
                grad = dump_vgl_handler.rgrad[idx];
            }
            READ_BYTES(grad_matrix, sizeof(vg_lite_matrix_t),
                alignof(vg_lite_matrix_t));
            memcpy(&grad->matrix, grad_matrix, sizeof(vg_lite_matrix_t));
            READ_PARAM(paint_color, vg_lite_color_t);
            READ_PARAM(blend, vg_lite_blend_t);
            READ_PARAM(filter, vg_lite_filter_t);
#if  IMAGE_CONTROL
            multiply(path_matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_draw_radial_grad(target, path, fill_rule, 
                path_matrix, grad, paint_color, blend, filter));
            break;
        }
        case FUNC_IDX(vg_lite_clear_radial_grad): {
            vg_lite_radial_gradient_t* grad;
            {
                int idx;
                READ_PARAM(idx, int);
                grad = dump_vgl_handler.rgrad[idx];
            }
            VGL_CHECK(vg_lite_clear_radial_grad(grad));
            break;
        }
        case FUNC_IDX(vg_lite_set_scissor): {
            vg_lite_int32_t x, y, right, bottom;
            READ_PARAM(x, vg_lite_int32_t);
            READ_PARAM(y, vg_lite_int32_t);
            READ_PARAM(right, vg_lite_int32_t);
            READ_PARAM(bottom, vg_lite_int32_t);
            VGL_CHECK(vg_lite_set_scissor(x, y, right, bottom));
            break;
        }
        case FUNC_IDX(vg_lite_enable_scissor): {
            VGL_CHECK(vg_lite_enable_scissor());
            break;
        }
        case FUNC_IDX(vg_lite_disable_scissor): {
            VGL_CHECK(vg_lite_disable_scissor());
            break;
        }
        case FUNC_IDX(vg_lite_source_global_alpha): {
            vg_lite_global_alpha_t alpha_mode;
            vg_lite_uint8_t alpha_value;
            READ_PARAM(alpha_mode, vg_lite_global_alpha_t);
            READ_PARAM(alpha_value, vg_lite_uint8_t);
            VGL_CHECK(vg_lite_source_global_alpha(alpha_mode, alpha_value));
            break;
        }
        case FUNC_IDX(vg_lite_dest_global_alpha): {
            vg_lite_global_alpha_t alpha_mode;
            vg_lite_uint8_t alpha_value;
            READ_PARAM(alpha_mode, vg_lite_global_alpha_t);
            READ_PARAM(alpha_value, vg_lite_uint8_t);
            VGL_CHECK(vg_lite_dest_global_alpha(alpha_mode, alpha_value));
            break;
        }
        case FUNC_IDX(vg_lite_set_color_key): {
            vg_lite_color_key_t* colorkey;
            READ_BYTES(colorkey, sizeof(vg_lite_color_key4_t),
                alignof(vg_lite_color_key4_t));
            VGL_CHECK(vg_lite_set_color_key(colorkey));
            break;
        }
        case FUNC_IDX(vg_lite_enable_dither): {
            VGL_CHECK(vg_lite_enable_dither());
            break;
        }
        case FUNC_IDX(vg_lite_disable_dither): {
            VGL_CHECK(vg_lite_disable_dither());
            break;
        }
        case FUNC_IDX(vg_lite_set_pixel_matrix): {
            vg_lite_float_t* matrix;
            vg_lite_pixel_channel_enable_t* channel;
            READ_BYTES(matrix, sizeof(vg_lite_pixel_matrix_t),
                alignof(vg_lite_pixel_matrix_t));
            READ_BYTES(channel, sizeof(vg_lite_pixel_channel_enable_t),
                alignof(vg_lite_pixel_channel_enable_t));
#if  IMAGE_CONTROL
            multiply(matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_set_pixel_matrix(matrix, channel));
            break;
        }
        case FUNC_IDX(vg_lite_gaussian_filter): {
            vg_lite_float_t w0, w1, w2;
            READ_PARAM(w0, vg_lite_float_t);
            READ_PARAM(w1, vg_lite_float_t);
            READ_PARAM(w2, vg_lite_float_t);
            VGL_CHECK(vg_lite_gaussian_filter(w0, w1, w2));
            break;
        }
        case FUNC_IDX(vg_lite_enable_masklayer): {
            VGL_CHECK(vg_lite_enable_masklayer());
            break;
        }
        case FUNC_IDX(vg_lite_disable_masklayer): {
            VGL_CHECK(vg_lite_disable_masklayer());
            break;
        }
        case FUNC_IDX(vg_lite_set_masklayer): {
            vg_lite_buffer_t* masklayer;
            vg_lite_int32_t x, y;
            READ_BUFFER(masklayer);
            READ_PARAM(x, vg_lite_int32_t);
            READ_PARAM(y, vg_lite_int32_t);
            VGL_CHECK(vg_lite_set_masklayer(masklayer, 0, 0));
            break;
        }
        case FUNC_IDX(vg_lite_destroy_masklayer): {
            vg_lite_buffer_t* masklayer;
            READ_BUFFER(masklayer);
            VGL_CHECK(vg_lite_destroy_masklayer(masklayer));
            break;
        }
        case FUNC_IDX(vg_lite_create_masklayer): {
            vg_lite_buffer_t* masklayer;
            vg_lite_uint32_t width, height;
            READ_BUFFER(masklayer);
            READ_PARAM(width, vg_lite_uint32_t);
            READ_PARAM(height, vg_lite_uint32_t);
            VGL_CHECK(vg_lite_create_masklayer(masklayer, width, height));
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = masklayer;
            break;
        }
        case FUNC_IDX(vg_lite_fill_masklayer): {
            vg_lite_buffer_t* masklayer; 
            char hasRect;
            vg_lite_rectangle_t* rect = NULL;
            vg_lite_uint8_t value;
            READ_BUFFER(masklayer);
            READ_PARAM(hasRect, char);
            if (hasRect)
                READ_BYTES(rect, sizeof(vg_lite_rectangle_t),
                    alignof(vg_lite_rectangle_t));
            READ_PARAM(value, vg_lite_uint8_t);
            VGL_CHECK(vg_lite_fill_masklayer(masklayer, rect, value));
            break;
        }
        case FUNC_IDX(vg_lite_blend_masklayer): {
            vg_lite_buffer_t* dst_masklayer;
            vg_lite_buffer_t* src_masklayer;
            vg_lite_mask_operation_t operation;
            char hasRect;
            vg_lite_rectangle_t* rect = NULL;
            READ_BUFFER(dst_masklayer);
            READ_BUFFER(src_masklayer);
            READ_PARAM(operation, vg_lite_mask_operation_t);
            READ_PARAM(hasRect, char);
            if (hasRect)
                READ_BYTES(rect, sizeof(vg_lite_rectangle_t),
                    alignof(vg_lite_rectangle_t));
            VGL_CHECK(vg_lite_blend_masklayer(
                dst_masklayer, src_masklayer, operation, rect));
            break;
        }
        case FUNC_IDX(vg_lite_render_masklayer): {
            vg_lite_buffer_t* masklayer;
            vg_lite_mask_operation_t operation;
            vg_lite_path_t* path;
            vg_lite_fill_t fill_rule;
            vg_lite_color_t color;
            char hasMatrix;
            vg_lite_matrix_t* matrix = NULL;
            READ_BUFFER(masklayer);
            READ_PARAM(operation, vg_lite_mask_operation_t);
            READ_PATH(path);
            READ_PARAM(fill_rule, vg_lite_fill_t);
            READ_PARAM(color, vg_lite_color_t);
            READ_PARAM(hasMatrix, char);
            if (hasMatrix)
                READ_BYTES(matrix, sizeof(vg_lite_matrix_t),
                    alignof(vg_lite_rectangle_t));
#if  IMAGE_CONTROL
            multiply(matrix, &extra_matrix);
#endif
            VGL_CHECK(vg_lite_render_masklayer(
                masklayer, operation, path, fill_rule, color, matrix));
            break;
        }
        case FUNC_IDX(vg_lite_scissor_rects): {
            vg_lite_buffer_t* target;
            vg_lite_uint32_t nums;
            vg_lite_rectangle_t* rect;
            READ_BUFFER(target);
            READ_PARAM(nums, vg_lite_uint32_t);
            READ_BYTES(rect, sizeof(vg_lite_rectangle_t) * nums,
                alignof(vg_lite_rectangle_t));
            VGL_CHECK(vg_lite_scissor_rects(target, nums, rect));
            break;
        }
        case FUNC_IDX(vg_lite_set_mirror): {
            vg_lite_orientation_t orientation;
            READ_PARAM(orientation, vg_lite_orientation_t);
            VGL_CHECK(vg_lite_set_mirror(orientation));
            break;
        }
        case FUNC_IDX(vg_lite_set_gamma): {
            vg_lite_gamma_conversion_t gamma_value;
            READ_PARAM(gamma_value, vg_lite_gamma_conversion_t);
            VGL_CHECK(vg_lite_set_gamma(gamma_value));
            break;
        }
        case FUNC_IDX(vg_lite_enable_color_transform): {
            VGL_CHECK(vg_lite_enable_color_transform());
            break;
        }
        case FUNC_IDX(vg_lite_disable_color_transform): {
            VGL_CHECK(vg_lite_disable_color_transform());
            break;
        }
        case FUNC_IDX(vg_lite_set_color_transform): {
            vg_lite_color_transform_t* values;
            READ_BYTES(values, sizeof(vg_lite_color_transform_t),
                alignof(vg_lite_color_transform_t));
            VGL_CHECK(vg_lite_set_color_transform(values));
            break;
        }
        case FUNC_IDX(vg_lite_flexa_enable): {
            VGL_CHECK(vg_lite_flexa_enable());
            break;
        }
        case FUNC_IDX(vg_lite_flexa_disable): {
            VGL_CHECK(vg_lite_flexa_disable());
            break;
        }
        case FUNC_IDX(vg_lite_dump_command_buffer): {
            VGL_CHECK(vg_lite_dump_command_buffer());
            break;
        }
        case FUNC_IDX(vg_lite_save_png): {
            size_t bytes;
            const char* name;
            vg_lite_buffer_t* buffer;
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            READ_BUFFER(buffer);
            VGL_UTIL_CHECK(vg_lite_save_png(name, buffer), 1);
            printf("%s image generation!\n", name);
            break;
        }
        case FUNC_IDX(vg_lite_load_png): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t), 
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_png(buffer, name), 1);
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_fb_open): {
            vg_lite_buffer_t* buffer;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            buffer = vg_lite_fb_open();
            if (buffer == NULL) {
                printf("[%s: %d] vg_lite_fb_open() calling failed\n",
                    __func__, __LINE__);
                    goto ErrorHandler;
            }
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_fb_close): {
            vg_lite_buffer_t* buffer;
            READ_BUFFER(buffer);
            vg_lite_fb_close(buffer);
            break;
        }
        case FUNC_IDX(vg_lite_load_raw_yuv): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_raw_yuv(buffer, name), 0);
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_yv12toyv24): {
            vg_lite_buffer_t* buffer1, * buffer2;
            READ_BUFFER(buffer1);
            READ_BUFFER(buffer2);
            VGL_UTIL_CHECK(vg_lite_yv12toyv24(buffer1, buffer2), 0);
            break;
        }
        case FUNC_IDX(vg_lite_yv12toyv16): {
            vg_lite_buffer_t* buffer1, * buffer2;
            READ_BUFFER(buffer1);
            READ_BUFFER(buffer2);
            VGL_UTIL_CHECK(vg_lite_yv12toyv16(buffer1, buffer2), 0);
            break;
        }
        case FUNC_IDX(vg_lite_load_raw): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_raw(buffer, name), 0);
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_load_raw_byline): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_raw_byline(buffer, name), 0);
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_save_raw): {
            size_t bytes;
            const char* name;
            vg_lite_buffer_t* buffer;
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            READ_BUFFER(buffer);
            VGL_UTIL_CHECK(vg_lite_save_raw(name, buffer), 0);
            break;
        }
        case FUNC_IDX(vg_lite_save_raw_byline): {
            size_t bytes;
            const char* name;
            vg_lite_buffer_t* buffer;
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            READ_BUFFER(buffer);
            VGL_UTIL_CHECK(vg_lite_save_raw_byline(name, buffer), 0);
            break;
        }
        case FUNC_IDX(vg_lite_load_pkm): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BUFFER(buffer);
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_pkm(buffer, name), 0);
            break;
        }
        case FUNC_IDX(vg_lite_load_pkm_info_to_buffer): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_pkm_info_to_buffer(buffer, name), 0);
            break;
        }
        case FUNC_IDX(vg_lite_load_dev_info_to_buffer): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_dev_info_to_buffer(buffer, name), 0);
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_load_decnano_compressd_data): {
            vg_lite_buffer_t* buffer;
            size_t bytes;
            const char* name;
            READ_BYTES(buffer, sizeof(vg_lite_buffer_t),
                alignof(vg_lite_buffer_t));
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            VGL_UTIL_CHECK(vg_lite_load_decnano_compressd_data(buffer, name), 0);
            dump_vgl_handler.buffer[dump_vgl_handler.bufferNum++] = buffer;
            break;
        }
        case FUNC_IDX(vg_lite_save_decnano_compressd_data): {
            size_t bytes;
            const char* name;
            vg_lite_buffer_t* buffer;
            READ_PARAM(bytes, size_t);
            READ_BYTES(name, bytes, alignof(char));
            READ_BUFFER(buffer);
            VGL_UTIL_CHECK(vg_lite_save_decnano_compressd_data(name, buffer), 0);
            break;
        }
        case FUNC_IDX(vg_lite_set_command_buffer_size): {
  
            vg_lite_uint32_t size;
            READ_PARAM(size, vg_lite_uint32_t);
            VGL_CHECK(vg_lite_set_command_buffer_size(size));
            break;
        }
        case FUNC_IDX(vg_lite_identity): {
            vg_lite_matrix_t* matrix;
            READ_BYTES(matrix, sizeof(vg_lite_matrix_t), alignof(vg_lite_matrix_t));
            VGL_CHECK(vg_lite_identity(matrix));
            break;
        }
        case FUNC_IDX(vg_lite_translate): {
            vg_lite_float_t x, y;
            vg_lite_matrix_t* matrix;
            READ_PARAM(x, vg_lite_float_t);
            READ_PARAM(y, vg_lite_float_t);
            READ_BYTES(matrix, sizeof(vg_lite_matrix_t), alignof(vg_lite_matrix_t));
            VGL_CHECK(vg_lite_translate(x, y, matrix));
            break;
        }
        case FUNC_IDX(vg_lite_scale): {
            vg_lite_float_t scale_x, scale_y;
            vg_lite_matrix_t* matrix;
            READ_PARAM(scale_x, vg_lite_float_t);
            READ_PARAM(scale_y, vg_lite_float_t);
            READ_BYTES(matrix, sizeof(vg_lite_matrix_t), alignof(vg_lite_matrix_t));
            VGL_CHECK(vg_lite_scale(scale_x, scale_y, matrix));
            break;
        }
        case FUNC_IDX(vg_lite_rotate): {
            vg_lite_float_t degrees;
            vg_lite_matrix_t* matrix;
            READ_PARAM(degrees, vg_lite_float_t);
            READ_BYTES(matrix, sizeof(vg_lite_matrix_t), alignof(vg_lite_matrix_t));
            VGL_CHECK(vg_lite_rotate(degrees, matrix));
            break;
        }
        case FUNC_IDX(vg_lite_get_transform_matrix): {
            vg_lite_float_point4_t src, dst;
            vg_lite_matrix_t* mat;

            ALIGN_TO(offset, alignof(vg_lite_float_point4_t));
            memcpy(&src, vgl + offset, sizeof(vg_lite_float_point4_t));
            offset += sizeof(vg_lite_float_point4_t);

            ALIGN_TO(offset, alignof(vg_lite_float_point4_t));
            memcpy(&dst, vgl + offset, sizeof(vg_lite_float_point4_t));
            offset += sizeof(vg_lite_float_point4_t);

            READ_BYTES(mat, sizeof(vg_lite_matrix_t), alignof(vg_lite_matrix_t));
            VGL_CHECK(vg_lite_get_transform_matrix(src, dst, mat));
            break;
        }
        case FUNC_IDX(vg_lite_set_tess_buffer): {
            vg_lite_uint32_t physical, size;
            READ_PARAM(physical, vg_lite_uint32_t);
            READ_PARAM(size, vg_lite_uint32_t);
            VGL_CHECK(vg_lite_set_tess_buffer(physical, size));
            break;
        }
        case FUNC_IDX(vg_lite_set_command_buffer): {
            vg_lite_uint32_t physical, size;
            READ_PARAM(physical, vg_lite_uint32_t);
            READ_PARAM(size, vg_lite_uint32_t);
            VGL_CHECK(vg_lite_set_command_buffer(physical, size));
            break;
        }
        case FUNC_IDX(vg_lite_get_mem_size): {
            break;
        }
        case FUNC_IDX(vg_lite_get_parameter): {
            break;
        }
        case FUNC_IDX(vg_lite_frame_delimiter): {
            vg_lite_frame_flag_t flag;
            READ_PARAM(flag, vg_lite_frame_flag_t);
            VGL_CHECK(vg_lite_frame_delimiter(flag));
            break;
        }
        case FUNC_IDX(vg_lite_cache_command): {
            break;
        }
        case FUNC_IDX(vg_lite_split_path): {
            vg_lite_uint32_t endis;
            READ_PARAM(endis, vg_lite_uint32_t);
            VGL_CHECK(vg_lite_split_path(endis));
            break;
        }
        case FUNC_IDX(vg_lite_set_dump_api): {
            vg_lite_char flag;
            READ_PARAM(flag, vg_lite_char);
            VGL_CHECK(vg_lite_set_dump_api(flag));
            break;
        }
        case FUNC_IDX(vg_lite_get_info): {
            break;
        }
        case FUNC_IDX(vg_lite_get_product_info): {
            break;
        }
        case FUNC_IDX(vg_lite_query_feature): {
            vg_lite_feature_t feature;
            READ_PARAM(feature, vg_lite_feature_t);
            break;
        }
        case FUNC_IDX(vg_lite_get_register): {
            vg_lite_uint32_t address;
            READ_PARAM(address, vg_lite_uint32_t);
            break;
        }
        case FUNC_IDX(vg_lite_copy_image): {
            vg_lite_buffer_t* target, *source;
            vg_lite_int32_t sx, sy, dx, dy;
            vg_lite_uint32_t width, height;
            READ_BUFFER(target);
            READ_BUFFER(source);
            READ_PARAM(sx, vg_lite_int32_t);
            READ_PARAM(sy, vg_lite_int32_t);
            READ_PARAM(dx, vg_lite_int32_t);
            READ_PARAM(dy, vg_lite_int32_t);
            READ_PARAM(width, vg_lite_uint32_t);
            READ_PARAM(height, vg_lite_uint32_t);
            VGL_CHECK(vg_lite_copy_image(target, source, sx, sy, dx, dy, width, height));
            break;
        }
        case FUNC_IDX(vg_lite_set_stroke): {
            vg_lite_path_t* path;
            vg_lite_cap_style_t cap_style;
            vg_lite_join_style_t join_style;
            vg_lite_float_t line_width, miter_limit, dash_phase;
            vg_lite_float_t* dash_pattern = NULL;
            vg_lite_uint32_t pattern_count;
            vg_lite_color_t color;
            READ_PATH(path);
            READ_PARAM(cap_style, vg_lite_cap_style_t);
            READ_PARAM(join_style, vg_lite_join_style_t);
            READ_PARAM(line_width, vg_lite_float_t);
            READ_PARAM(miter_limit, vg_lite_float_t);
            READ_PARAM(pattern_count, vg_lite_uint32_t);
            if (pattern_count > 0) {
                READ_BYTES(dash_pattern, pattern_count * sizeof(vg_lite_float_t), alignof(vg_lite_float_t));
            }
            READ_PARAM(dash_phase, vg_lite_float_t);
            READ_PARAM(color, vg_lite_color_t);
            VGL_CHECK(vg_lite_set_stroke(path, cap_style, join_style, line_width, miter_limit, dash_pattern, pattern_count, dash_phase, color));
            break;
        }
        case FUNC_IDX(vg_lite_update_stroke): {
            vg_lite_path_t* path;
            READ_PATH(path);
            VGL_CHECK(vg_lite_update_stroke(path));
            break;
        }
        case FUNC_IDX(vg_lite_set_path_type): {
            vg_lite_path_t* path;
            vg_lite_path_type_t path_type;
            READ_PATH(path);
            READ_PARAM(path_type, vg_lite_path_type_t);
            VGL_CHECK(vg_lite_set_path_type(path, path_type));
            break;
        }
        case FUNC_IDX(vg_lite_clear_path): {
            vg_lite_path_t* path;
            READ_PATH(path);
            VGL_CHECK(vg_lite_clear_path(path));
            break;
        }
        case FUNC_IDX(vg_lite_init_path): {
            vg_lite_path_t* path;
            vg_lite_format_t format;
            vg_lite_quality_t quality;
            vg_lite_uint32_t length;
            vg_lite_pointer data = NULL;
            vg_lite_float_t min_x, min_y, max_x, max_y;
            READ_PARAM(format, vg_lite_format_t);
            READ_PARAM(quality, vg_lite_quality_t);
            READ_PARAM(length, vg_lite_uint32_t);
            if (data && length > 0) {
                READ_BYTES(data, length, 1);
            }
            READ_PARAM(min_x, vg_lite_float_t);
            READ_PARAM(min_y, vg_lite_float_t);
            READ_PARAM(max_x, vg_lite_float_t);
            READ_PARAM(max_y, vg_lite_float_t);
            break;
        }
        case FUNC_IDX(vg_lite_init_arc_path): {
            vg_lite_path_t* path;
            vg_lite_format_t format;
            vg_lite_quality_t quality;
            vg_lite_uint32_t length;
            vg_lite_pointer data = NULL;
            vg_lite_float_t min_x, min_y, max_x, max_y;
            READ_PARAM(format, vg_lite_format_t);
            READ_PARAM(quality, vg_lite_quality_t);
            READ_PARAM(length, vg_lite_uint32_t);
            if (data && length > 0) {
                READ_BYTES(data, length, 1);
            }
            READ_PARAM(min_x, vg_lite_float_t);
            READ_PARAM(min_y, vg_lite_float_t);
            READ_PARAM(max_x, vg_lite_float_t);
            READ_PARAM(max_y, vg_lite_float_t);
            break;
        }
        case FUNC_IDX(vg_lite_get_path_length): {
            vg_lite_uint8_t* opcode = NULL;
            vg_lite_uint32_t count;
            vg_lite_format_t format;
            READ_PARAM(count, vg_lite_uint32_t);
            if (opcode && count > 0) {
                READ_BYTES(opcode, count, alignof(vg_lite_uint8_t));
            }
            READ_PARAM(format, vg_lite_format_t);
            break;
        }
        case FUNC_IDX(vg_lite_append_path): {
            vg_lite_path_t* path;
            vg_lite_uint8_t* opcode = NULL;
            vg_lite_pointer data = NULL;
            vg_lite_uint32_t seg_count;
            READ_PATH(path);
            READ_PARAM(seg_count, vg_lite_uint32_t);
            if (opcode && seg_count > 0) {
                READ_BYTES(opcode, seg_count, alignof(vg_lite_uint8_t));
            }
            if (data && seg_count > 0) {
                READ_BYTES(data, seg_count * sizeof(vg_lite_float_t), alignof(vg_lite_float_t));
            }
            break;
        }
        case FUNC_IDX(vg_lite_set_CLUT): {
            vg_lite_uint32_t count;
            vg_lite_uint32_t* colors = NULL;
            READ_PARAM(count, vg_lite_uint32_t);
            if (colors && count > 0) {
                READ_BYTES(colors, count * sizeof(vg_lite_uint32_t), alignof(vg_lite_uint32_t));
            }
            break;
        }
        case FUNC_IDX(vg_lite_get_grad_matrix): {
            break;
        }
        case FUNC_IDX(vg_lite_set_grad): {
            vg_lite_uint32_t count;
            vg_lite_uint32_t* colors = NULL;
            vg_lite_uint32_t* stops = NULL;
            READ_PARAM(count, vg_lite_uint32_t);
            if (colors && count > 0) {
                READ_BYTES(colors, count * sizeof(vg_lite_uint32_t), alignof(vg_lite_uint32_t));
            }
            if (stops && count > 0) {
                READ_BYTES(stops, count * sizeof(vg_lite_uint32_t), alignof(vg_lite_uint32_t));
            }
            break;
        }
        case FUNC_IDX(vg_lite_get_linear_grad_matrix): {
            break;
        }
        case FUNC_IDX(vg_lite_set_linear_grad): {
            vg_lite_uint32_t count;
            vg_lite_color_ramp_t* color_ramp = NULL;
            vg_lite_linear_gradient_parameter_t grad_param;
            vg_lite_gradient_spreadmode_t spread_mode;
            vg_lite_uint8_t pre_mult;
            READ_PARAM(count, vg_lite_uint32_t);
            if (color_ramp && count > 0) {
                READ_BYTES(color_ramp, count * sizeof(vg_lite_color_ramp_t), alignof(vg_lite_color_ramp_t));
            }

            ALIGN_TO(offset, alignof(vg_lite_radial_gradient_parameter_t));
            memcpy(&grad_param, vgl + offset, sizeof(vg_lite_radial_gradient_parameter_t));
            offset += sizeof(vg_lite_radial_gradient_parameter_t);

            READ_PARAM(spread_mode, vg_lite_gradient_spreadmode_t);
            READ_PARAM(pre_mult, vg_lite_uint8_t);
            break;
        }
        case FUNC_IDX(vg_lite_get_radial_grad_matrix): {
            break;
        }
        case FUNC_IDX(vg_lite_set_radial_grad): {
            vg_lite_uint32_t count;
            vg_lite_color_ramp_t* color_ramp = NULL;
            vg_lite_radial_gradient_parameter_t grad_param;
            vg_lite_gradient_spreadmode_t spread_mode;
            vg_lite_uint8_t pre_mult;
            READ_PARAM(count, vg_lite_uint32_t);
            if (color_ramp && count > 0) {
                READ_BYTES(color_ramp, count * sizeof(vg_lite_color_ramp_t), alignof(vg_lite_color_ramp_t));
            }

            ALIGN_TO(offset, alignof(vg_lite_radial_gradient_parameter_t));
            memcpy(&grad_param, vgl + offset, sizeof(vg_lite_radial_gradient_parameter_t));
            offset += sizeof(vg_lite_radial_gradient_parameter_t);

            READ_PARAM(spread_mode, vg_lite_gradient_spreadmode_t);
            READ_PARAM(pre_mult, vg_lite_uint8_t);
            break;
        }
        case FUNC_IDX(vg_lite_dump_png): {
            break;
        }
        case FUNC_IDX(vg_lite_set_target_mesh): {
            vg_lite_mesh_mode_t mesh_mode;
            vg_lite_uint32_t mesh_size, mesh_count;
            READ_PARAM(mesh_mode, vg_lite_mesh_mode_t);
            READ_PARAM(mesh_size, vg_lite_uint32_t);
            READ_PARAM(mesh_count, vg_lite_uint32_t);
            break;
        }
        case FUNC_IDX(vg_lite_flexa_set_consumer): {
            vg_flexa_config_t flexa_cfg;
            vg_lite_buffer_t* buffer;
            ALIGN_TO(offset, alignof(vg_flexa_config_t));
            memcpy(&flexa_cfg, vgl + offset, sizeof(vg_flexa_config_t));
            offset += sizeof(vg_flexa_config_t);
            READ_BUFFER(buffer);
            VGL_CHECK(vg_lite_flexa_set_consumer(&flexa_cfg, buffer));
            break;
        }
        case FUNC_IDX(vg_lite_flexa_set_producer): {
            vg_flexa_config_t flexa_cfg;
            vg_lite_buffer_t* buffer;
            ALIGN_TO(offset, alignof(vg_flexa_config_t));
            memcpy(&flexa_cfg, vgl + offset, sizeof(vg_flexa_config_t));
            offset += sizeof(vg_flexa_config_t);
            READ_BUFFER(buffer);
            VGL_CHECK(vg_lite_flexa_set_producer(&flexa_cfg, buffer));
            break;
        }
        case FUNC_IDX(vg_lite_flexa_stop_consumer): {
            vg_flexa_config_t flexa_cfg;
            ALIGN_TO(offset, alignof(vg_flexa_config_t));
            memcpy(&flexa_cfg, vgl + offset, sizeof(vg_flexa_config_t));
            offset += sizeof(vg_flexa_config_t);
            VGL_CHECK(vg_lite_flexa_stop_consumer(&flexa_cfg));
            break;
        }
        case FUNC_IDX(vg_lite_flexa_stop_producer): {
            vg_flexa_config_t flexa_cfg;
            ALIGN_TO(offset, alignof(vg_flexa_config_t));
            memcpy(&flexa_cfg, vgl + offset, sizeof(vg_flexa_config_t));
            offset += sizeof(vg_flexa_config_t);
            VGL_CHECK(vg_lite_flexa_stop_producer(&flexa_cfg));
            break;
        }
        
        default:
            /* Error: invalid argument. */
            VGL_CHECK(VG_LITE_INVALID_ARGUMENT);
            break;
        }
    }

ErrorHandler:
    return error;
}

//void test_func(int a) {
//    printf("%d\n", a);
//}