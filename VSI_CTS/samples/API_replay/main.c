#define _CRT_SECURE_NO_WARNINGS
#include"stdio.h"
#include"string.h"
#include"stdlib.h"
#include"vg_lite.h"
#include"replayAPI.h"

void* vgl;
int bytes;

vg_lite_buffer_t dstbuff;
vg_lite_buffer_t* fb = &dstbuff;

vg_lite_matrix_t matrix = {
     .m = {{1, 0, 0},
           {0, 1, 0},
           {0, 0, 1}}
};

float scale_x = 1, scale_y = 1;
vg_lite_rectangle_t rect = { 0, 0, 0, 0 };

void* aligned_malloc(size_t bytes, size_t alignto) {
    int offset;
    void* p1, ** p2;

    offset = alignto - 1 + sizeof(void*);
    p1 = malloc(bytes + offset);
    if (p1 == NULL) return NULL;
    p2 = (void**)(((size_t)p1 + offset) & ~(alignto - 1));
    p2[-1] = p1;
    return p2;
}

void aligned_free(void* p2) {
    void* p1;

    p1 = ((void**)p2)[-1];
    free(p1);
}

void readFile(const char* fp) {
    FILE* file;
    file = fopen(fp, "rb");
    if (file == NULL) {
        /* Error: file not found. */
        printf("%s not found.\n", fp);
        return;
    }
    fseek(file, 0, SEEK_END);
    bytes = ftell(file);
    fseek(file, 0, SEEK_SET);
    vgl = aligned_malloc(bytes, 8);
    if (vgl == NULL) {
        /* Error: out of memory. */
        printf("Out of memory.\n");
        return;
    }
    fread(vgl, 1, bytes, file);
    fclose(file);
}

int main(int argc, char** argv) {
    vg_lite_error_t error;
    char* filename = NULL;

    printf("Reading file...\n");
    filename = argv[1];
    readFile(filename);
    if (vgl == NULL) return 0;
    printf("Reading success!\n");

    vg_lite_set_dump_api(0);
    
    vg_lite_matrix_t extra_matrix;
    vg_lite_identity(&extra_matrix);

#if  IMAGE_CONTROL
    vg_lite_translate(0, 0, &extra_matrix);
    vg_lite_scale(1, 1, &extra_matrix);
    vg_lite_rotate(0, &extra_matrix);
#endif

    printf("Rendering...\n");
    error = dump_vgl_replay(vgl, bytes, &dstbuff, matrix, scale_x, scale_y, rect, extra_matrix, NULL);

    if (error == VG_LITE_SUCCESS)
        printf("Rendering finish!\n");
    else
        printf("Rendering fail!\n");

    aligned_free(vgl);
	return 1;
}